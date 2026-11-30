//
//  GrSynthEnv.cpp
//  GrLib
//
//  Created by Roald Christesen on 25.07.16.
//

#include "GrSynthEnv.h"
#include "GrSynthEnvEditor.h"

#include "GrAudio.h"
#include "GrSignal.h"
#include "GrBezier.h"
#include "GrLUT1.h"



GrSynthConnectorSetupData GrSynthEnv::gConnectorSetupData[] = {
	{ "Speed", GrSynthConnector::FLAG_INPUT_MOD_CONTROL, -22, -10, -90 },
	{ "Amount", GrSynthConnector::FLAG_INPUT_ALL, -22, 10, -90 },
	{ "Output", GrSynthConnector::FLAG_OUTPUT_MODULATION, 39, 0, 90 },
	{ nullptr }
};

GrParamSetupData GrSynthEnv::gParamSetupData[] = {
	{ PARAM_ATTACK, (char *)"Attack", 100, 0, 1000, 0, 2 },
	{ PARAM_ATTACK_SECONDS, (char *)"AttackSeconds", 0, 0, 100, 0, 0 },
	{ PARAM_DECAY, (char *)"Decay", 500, 0, 1000, 0, 2 },
	{ PARAM_DECAY_SECONDS, (char *)"DecaySeconds", 0, 0, 100, 0, 0 },
	{ PARAM_RELEASE, (char *)"Release", 100, 0, 1000, 0, 2 },
	{ PARAM_RELEASE_SECONDS, (char *)"ReleaseSeconds", 0, 0, 100, 0, 0 },
	{ PARAM_ONE_SHOT, (char *)"OneShot" },
	{ -1 }
};

GrSynthEditor *GrSynthEnv::gEditor = nullptr;



GrSynthEnv::GrSynthEnv(GrModularSynth *modularSynth) noexcept : GrSynthModule(modularSynth) {
	
	if (!gEditor)
		gEditor = new GrSynthEnvEditor();
	setEditor(gEditor);

	initConnectors(gConnectorSetupData);
	initParams(gParamSetupData);

	
	mCategory = ModuleCategory::Envelope;
	setFlags(FLAG_FORCED_TRIGGER | FLAG_FORCED_RENDER);

    setColor(GrModularSynth::colorAtIndex(GrModularSynth::ENV_COLOR_INDEX));
	
	mAttackLUT = new GrLUT1(mLUTSize);
	mDecayLUT = new GrLUT1(mLUTSize);
}



GrSynthEnv::~GrSynthEnv() noexcept {
	
    GR_RELEASE(mBezierValueCurve);

	delete mAttackLUT;
	delete mDecayLUT;
}



void GrSynthEnv::resetSpecialParams() noexcept {

	if (!mBezierValueCurve)
		mBezierValueCurve = new GrBezierValueCurve();
	
	if (mBezierValueCurve) {
	
		mBezierValueCurve->setMode(GrBezierValueCurve::Mode::Envelope);

		mBezierValueCurve->addPoint(0, 0, 0, 0, 0, 0, GrBezier::PointType::Linear, GrBezierValueCurvePoint::Status::FixedEnd);
		mBezierValueCurve->addPoint(0.1, 0.7, 0, 0, 0, 0, GrBezier::PointType::Linear, GrBezierValueCurvePoint::Status::Undeletable);
		mBezierValueCurve->addPoint(0.2, 0.7, 0, 0, 0, 0, GrBezier::PointType::Linear);
		mBezierValueCurve->addPoint(1, 0, 0, 0, 0, 0, GrBezier::PointType::Linear);
		mBezierValueCurve->setLimits(0, 100000, -1, 1);
		
		mBezierValueCurve->setDecayBeginIndex(1);
	}

	mValueCurveViewportRange.set(-0.07, 1.15, -0.15, 1.07);
}



gr_err_t GrSynthEnv::validateSpecific() noexcept {
	
	if (!mBezierValueCurve)
		return ERR_NO_BEZIER_CURVE;

	return Gr::ERR_NONE;
}



void GrSynthEnv::clearConnections() noexcept {
	
	GrSynthModule::clearConnections();
	
	mState = State::Attack;
}



bool GrSynthEnv::checkConnections() noexcept {
	
	if (!isConnected()) {
		
		connect(CIN_SPEED);
		connect(CIN_AMOUNT);
		
		setConnected();
		setUsedInNetwork();
	}
	
	return false;	// Never has an oscillator
}



void GrSynthEnv::triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept {

	r32_t speed = 1;
	if (triggerInput(CIN_SPEED, renderNote, length)) {
        if (auto connector = connectorPtrAtIndex(CIN_SPEED)) {
            speed = connector->readControlValue(renderNote);
            if (speed < 0)
                speed = 0;
        }
	}

	if (mEnvLength < 0) {

		mCountDown = renderNote->getSamplesNeeded();
		if (mCountDown > 0) {
		
			if (mBezierValueCurve->modificationCount() > mBezierModificationCount) {
				mBezierValueCurve->fillEnvelopeAttackLUT(mAttackLUT);
				mBezierValueCurve->fillEnvelopeDecayLUT(mDecayLUT);
				mBezierModificationCount = mBezierValueCurve->modificationCount();
			}

			mAttackLength = sampleCountFromSeconds(_rAttack * speed);
			mDecayLength = sampleCountFromSeconds(_rDecay * speed);
		
			mCurrentValue = 0;
			if (mAttackLength > 0) {
				mState = State::Attack;
				mCurrentValue = mAttackLUT->getFirstValue();
				_setLUTAccess(mAttackLength);
			}
			else if (mDecayLength > 0) {
				mState = State::Decay;
				mCurrentValue = mDecayLUT->getFirstValue();
				_setLUTAccess(mDecayLength);
			}
			else {
				mState = getOneShot() ? State::Release : State::Sustain;
				mCurrentValue = mDecayLUT->getLastValue();
				if (mCurrentValue <= FLT_EPSILON) {
					mCurrentValue = 0.0;
					mEnvLength = 0;
					return;
				}
			}
		

			// Compute release

			if (getOneShot()) {
				mReleaseStartValue = mDecayLUT->getLastValue();
			}
			else {
				if (mAttackLength > 0 && mCountDown < mAttackLength) {
					mReleaseStartValue = mAttackLUT->lookUp((r32_t)mCountDown / mAttackLength);
				}
				else if (mDecayLength > 0 && (mCountDown - mAttackLength) < mDecayLength) {
					mReleaseStartValue = mDecayLUT->lookUp((r32_t)(mCountDown - mAttackLength) / mDecayLength);
				}
				else {
					mReleaseStartValue = mDecayLUT->getLastValue();
				}
			}


			mReleaseCoef = GrSignal::releaseCoef(1.0, 0.0, GrAudio::gEnvelopeMinLevel, mSampleRate, _rRelease * speed);
			mReleaseLength = (i32_t)GrSignal::releaseLength(mReleaseStartValue, 0.0, GrAudio::gEnvelopeMinLevel, mReleaseCoef);

			if (getOneShot()) {
				mEnvLength = mAttackLength + mDecayLength + mReleaseLength;
			}
			else {
				mEnvLength = renderNote->getSamplesNeeded() + mReleaseLength;
			}

			triggerInput(CIN_AMOUNT, renderNote, length);
		
			mBufferGrowStep = mSampleRate;
		}
	}
}



void GrSynthEnv::initRenderValues(const GrMusicRenderNote *renderNote) noexcept {
	
	_rOneShot = getOneShot();
	_rAttack = getAttack().real32() * 0.001f + getAttackSeconds().real32();
	_rDecay = getDecay().real32() * 0.001f + getDecaySeconds().real32();
	_rRelease = getRelease().real32() * 0.001f + getReleaseSeconds().real32();
}



i32_t GrSynthEnv::trim(i32_t length) noexcept {
	
	if (inputExists(CIN_AMOUNT)) {
		trimInput(CIN_AMOUNT, length);
	}

	return length;
}



bool GrSynthEnv::render(const GrMusicRenderNote *renderNote) noexcept {
	
	bool result = true;

	if (shouldRender(renderNote)) {

		try {
			
			checkRenderRequirements(renderNote, mEnvLength + mBufferGrowStep, RENDER_FLAG_START_WRITE_BUFFER);
	
			initInputReaders(renderNote);

            
			while (process()) {

				readInputs();
				
                if (mInputReaders[CIN_AMOUNT].mUsed) {
                    mCurrentValue *= mInputReaders[CIN_AMOUNT]._mValue;
                }
				
				writeToBuffer(mCurrentValue);
            }
			
			renderDone();
		}
		catch (gr_err_t excValue) {
			result = !renderErrOccurred(excValue);
		}
	}


	return result;
}



void GrSynthEnv::setDecayBeginIndex(i32_t index) noexcept {
	
	if (mBezierValueCurve)
		mBezierValueCurve->setDecayBeginIndex(index);
}



void GrSynthEnv::addPoint(r32_t x, r32_t y, r32_t leftAngle, r32_t leftDistance, r32_t rightAngle, r32_t rightDistance, GrBezier::PointType pointType, GrBezierValueCurvePoint::Status status) noexcept {
	
	if (mBezierValueCurve)
		mBezierValueCurve->addPoint(x, y, leftAngle, leftDistance, rightAngle, rightDistance, pointType, status);
}



bool GrSynthEnv::process() noexcept {
	
	switch (mState) {

		case State::Terminated:
			return false;
		
		case State::Attack:
			mCurrentValue = mAttackLUT->lookUp(mLUTPos);
			mLUTPos += mLUTStep;
			if (mLUTPos >= 1) {
				if (mDecayLength > 0) {
					mState = State::Decay;
					_setLUTAccess(mDecayLength);
				}
				else {
					mState = _rOneShot ? State::Release : State::Sustain;
					mReleaseValue = mCurrentValue;
				}
			}
			break;
			
		case State::Decay:
			mCurrentValue = mDecayLUT->lookUp(mLUTPos);
			mLUTPos += mLUTStep;
			if (mLUTPos >= 1) {
				mState = _rOneShot ? State::Release : State::Sustain;
				mReleaseValue = mCurrentValue;
			}
			break;
		
		case State::Sustain:
			break;

		case State::Release:
			mReleaseValue *= mReleaseCoef;
			mCurrentValue = mReleaseValue;
			if (mCurrentValue < GrAudio::gEnvelopeMinLevel) {
				mState = State::Terminated;
			}
			break;
	}
	

	mCountDown--;

	if (!_rOneShot && mCountDown == 0) {

		if (mReleaseLength > 0) {
			mState = State::Release;
			mReleaseValue = mCurrentValue;
		}
		else {
			mState = State::Terminated;
		}
	}

	if (mCurrentValue < 0)
		mCurrentValue = 0;

	return mState != State::Terminated;
}



void GrSynthEnv::_setLUTAccess(i32_t length) noexcept {

	mLUTPos = 0;
	mLUTStep = length > 0 ? 1.0L / length : 1;
}



void GrSynthEnv::saveSpecificData(GrFile *file) {
	
	file->writeLineRangeRectHex("ViewRange", mValueCurveViewportRange);
	mBezierValueCurve->saveData(file);
}


/*
gr_err_t GrSynthEnv::fileReaderSetCustomValue(GrFileReader *reader) noexcept {
   
    if (auto part = reader->lastPartFromStack()) {
        
        if (part->type() == GrFileReaderPart::VALUE) {
            
            // The first 3 values must be standard values for uid, position x and position y in viewport
            
            if (part->paramCount() < 1) {
                switch (part->valueCountOfObject()) {
                    case 1:
                        this->mUid = part->value().int32();
                        break;
                    case 2: {
                        switch (part->valueCountOfArray()) {
                            case 1:
                                this->mPos.mX = part->value().real64();
                                break;
                            case 2:
                                this->mPos.mY = part->value().real64();
                                break;
                        }
                        break;
                    }
                }
            }
            else {
                i32_t i = 0;
                while (_mParamSetupData[i].mId >= 0) {
                    if (!strcmp(_mParamSetupData[i].mName, part->param().utf8())) {
                        mParam[i] = part->value().fix();
                        return Gr::SUCCESS;
                    }
                    i++;
                }
            }
        }
    }

    return Gr::SUCCESS;
}
*/


gr_err_t GrSynthEnv::fileReaderNewObject(GrFileReader *reader) noexcept {
    
    if (auto part = reader->lastPartFromStack()) {
        if (part->value() == "BezierValueCurve") {
            mBezierValueCurve->removeAllPoints();
            reader->pushReceiver(mBezierValueCurve);
            return Gr::SUCCESS;
        }
    }

    return Gr::ERR_FILE_UNSUPPORTED_CONTENT;
}
