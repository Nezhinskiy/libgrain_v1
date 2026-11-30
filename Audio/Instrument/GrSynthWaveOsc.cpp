//
//  GrSynthWaveOsc.cpp
//  GrLib
//
//  Created by Roald Christesen on 25.07.16.
//

#include "GrSynthWaveOsc.h"
#include "GrSynthWaveOscEditor.h"

#include "GrAudio.h"
#include "GrSignal.h"
#include "GrWave.h"
#include "GrPartials.h"
#include "GrMusicRenderNote.h"
#include "GrModularSynthView.h"



GrSynthConnectorSetupData GrSynthWaveOsc::gConnectorSetupData[] = {
	{ "FM", GrSynthConnector::FLAG_INPUT_ALL, -22.0f, 0.0f, -90.0f },
	{ "Audio Output", GrSynthConnector::FLAG_OUTPUT_AUDIO, 0.0f, 39.0f, 180.0f },
	{ nullptr }
};

GrParamSetupData GrSynthWaveOsc::gParamSetupData[] = {
	{ PARAM_TRANSPOSE_SWITCH, (char *)"TransposeSwitch" },
	{ PARAM_TRANSPOSE, (char *)"Transpose", 0, -128, 128, 0, 0 },
	{ PARAM_TUNE_SWITCH, (char *)"TuneSwitch" },
	{ PARAM_TUNE, (char *)"Tune", 0, -50, 50, 0, 2 },
	{ PARAM_RANDOM_SWITCH, (char *)"RandomSwitch" },
	{ PARAM_RANDOM, (char *)"Random", 0, 0, 10, 0, 2 },
	{ PARAM_PITCH_SCALE_SWITCH, (char *)"PitchScaleSwitch" },
	{ PARAM_PITCH_SCALE, (char *)"PitchScale", 1, -10, 10 },
	{ PARAM_PITCH_SCALE_PIVOT, (char *)"PitchScalePivot", 60, 1, 140 },
	{ PARAM_ANALOG_SWITCH, (char *)"AnalogSwitch" },
	{ PARAM_ANALOG_RATE, (char *)"AnalogRate" },
	{ PARAM_ANALOG_AMOUNT, (char *)"AnalogAmount", 0, 0, 100, 0, 2},
	{ -1 }
};

GrSynthEditor *GrSynthWaveOsc::gEditor = nullptr;



GrSynthWaveOsc::GrSynthWaveOsc(GrModularSynth *modularSynth, i32_t resolution, i32_t waveCount) noexcept : GrSynthModule(modularSynth) {

	if (!gEditor)
		gEditor = new GrSynthWaveOscEditor();
	setEditor(gEditor);

	initConnectors(gConnectorSetupData);
	initParams(gParamSetupData);

	mCategory = ModuleCategory::Oscillator;
	setFlags(FLAG_OUTPUT_IS_AUDIO | FLAG_FORCED_TRIGGER | FLAG_BIPOLAR);
	
    setColor(GrModularSynth::colorAtIndex(GrModularSynth::OSC_COLOR_INDEX));


	for (i32_t i = 0; i < MAX_WAVE_COUNT; i++)
		mWavePtr[i] = nullptr;

	mWaveLookUpInfo.setUp(mSampleRate);

	_mErrCode = addWaves(resolution, waveCount);
	
	
	
	// ***********

	GrWave *wave = getWave(0);
	if (wave) {
		wave->clear(1);
		wave->addSaw(1);
		wave->clear(40);
		wave->addSaw(40);
		wave->highVersions(40, 127, 6);
		wave->normalizeAll();
		wave->finalize();
	}

	wave = getWave(1);
	if (wave) {
		wave->clear(1);
		wave->addSquare(1);
		wave->clear(40);
		wave->addSquare(40);
		wave->highVersions(40, 127, 6);
		wave->normalizeAll();
		wave->finalize();
	}

	wave = getWave(2);
	if (wave) {
		wave->clear(1);
		wave->addSaw(1);
		wave->clear(40);
		wave->addSaw(40);
		wave->highVersions(40, 127, 6);
		wave->normalizeAll();
		wave->finalize();
	}

	mWaveTableSize = 3;
	mWaveTableIndices[0] = 0;
	mWaveTableIndices[1] = 1;
	mWaveTableIndices[2] = 2;
	mWaveTableDurations[0] = 100;
	mWaveTableDurations[1] = 200;
	mWaveTableDurations[2] = 200;
	mLoopMode = LoopMode::Both;
	mLoopStartIndex = 1;
	mAttackEndIndex = 1;
}



GrSynthWaveOsc::~GrSynthWaveOsc() noexcept {

	for (i32_t i = 0; i < mWaveCount; i++)
		delete mWavePtr[i];
}



const char *GrSynthWaveOsc::getLoopModeName() const noexcept {

	static const char *name[] = { "None", "Forward", "Backward", "Both", "Random" };
	return (i16_t)mLoopMode >= 0 && mLoopMode <= LoopMode::Last ? name[(i16_t)mLoopMode] : "Unknown";
}



GrWave *GrSynthWaveOsc::getWave(i32_t index) const noexcept {

	return index >= 0 && index < mWaveCount ? mWavePtr[index] : nullptr;
}



i32_t GrSynthWaveOsc::getSegmentLength(i32_t index) const noexcept {
	
	if (index < 0 || index >= mWaveTableSize)
		return 10;
	
	i32_t length = sampleCountFromSeconds(mWaveTableDurations[index]);

	return GR_MAX(length, 10);
}



void GrSynthWaveOsc::setWaveA(i32_t index) noexcept {

	if (index >= 0 || index < mWaveTableSize) {
		mIndexA = index;
		mWaveA = mWavePtr[mWaveTableIndices[index]];
	}
	else {
		mIndexA = -1;
		mWaveA = nullptr;
	}

	mWaveAFlag = mWaveA != nullptr;
}



void GrSynthWaveOsc::setWaveB(i32_t index) noexcept {
	
	if (index >= 0 || index < mWaveTableSize) {
		mIndexB = index;
		mWaveB = mWavePtr[mWaveTableIndices[index]];
	}
	else {
		mIndexB = -1;
		mWaveB = nullptr;
	}
	
	mWaveBFlag = mWaveB != nullptr;
}



void GrSynthWaveOsc::lookUpA() noexcept {

	mSampleA = mWaveAFlag ? mWaveA->lookUp(mWaveLookUpInfo) : 0.0f;
}

	
	
void GrSynthWaveOsc::lookUpB() noexcept {
		
	mSampleB = mWaveBFlag ? mWaveB->lookUp(mWaveLookUpInfo) : 0.0f;
}



gr_err_t GrSynthWaveOsc::validateSpecific() noexcept {
	
	if (mWaveCount > MAX_WAVE_COUNT || mWaveTableSize > MAX_WAVETABLE_SIZE)
		return Gr::ERR_FATAL;

	if (mWaveCount < 1)
		return ERR_NO_WAVES;

	for (i32_t i = 0; i < mWaveCount; i++) {
		if (!mWavePtr[i])
			return ERR_NO_WAVE_DATA;
	}

	for (i32_t i = 0; i < mWaveTableSize; i++) {
		if (mWaveTableIndices[i] < 0 || mWaveTableIndices[i] >= mWaveCount)
			return ERR_WAVE_TABLE_INDEX_ERROR;
	}

	if (mLoopStartIndex < 0 || mLoopStartIndex > mWaveTableSize - 1)
		return ERR_LOOP_ERROR;

	if (mAttackEndIndex < 0 || mAttackEndIndex > mWaveTableSize - 1)
		return ERR_ATTACK_ERROR;

	return Gr::ERR_NONE;
}



void GrSynthWaveOsc::clearConnections() noexcept {
	
	GrSynthModule::clearConnections();
}



bool GrSynthWaveOsc::checkConnections() noexcept {
	
	if (!isConnected()) {
		
		setConnected();
		setUsedInNetwork();
		
		_inFM = connect(CONNECTOR_FM, true);
	}
	
	return true;	// Is an oscillator
}



void GrSynthWaveOsc::triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept {
	
//	trigger(_inFM, renderNote, length);	// TODO:XXXX
	
	mWaveLookUpInfo.mPitch = -1.0f;	// Undefined
	mWaveLookUpInfo.mPos = 0.0f;
	

	if (mWaveTableSize == 1) {
		setWaveA(0);
		setWaveB(-1);
		mHoldWave = true;
		mWaveCountDown = mWaveLength = getSegmentLength(0);
	}
	else {
        mAttackEndIndex = Gr::clampInt32(mAttackEndIndex, 0, mWaveTableSize - 1);
		
		i32_t indexA = 0;
		i32_t indexB = 1;

		if (mAttackEndIndex > 0) {
			i32_t attackLength = 0;
			for (i32_t i = 0; i < mAttackEndIndex; i++) {
				attackLength += getSegmentLength(i);
			}
				
			i32_t startIndex = (i32_t)((1.0 - mTriggerVelocity) * attackLength);
				
			i32_t waveStartIndex = 0;
			for (i32_t i = 0; i < mAttackEndIndex; i++) {
				i32_t segmentLength = getSegmentLength(i);
				i32_t waveEndIndex = waveStartIndex + segmentLength - 1;
				if (startIndex >= waveStartIndex && startIndex <= waveEndIndex) {
					indexA = i;
					indexB = (i + 1 >= mWaveTableSize) ? mLoopStartIndex : i + 1;
					mWaveCountDown = mWaveLength = waveEndIndex - startIndex;
					mWaveLookUpInfo.mPos = Gr::clampReal32(1.0f - (r32_t)(startIndex - waveStartIndex) / segmentLength);
					break;
				}
				waveStartIndex = waveEndIndex + 1;
			}
		}
		else {
			indexA = 0;
			indexB = 1;
		}
		
		setWaveA(indexA);
		setWaveB(indexB);
		mHoldWave = false;
	}
}



i32_t GrSynthWaveOsc::trim(i32_t length) noexcept {
	
	adjustRenderLength(length);
	return length;
}



bool GrSynthWaveOsc::render(const GrMusicRenderNote *renderNote) noexcept {
	
	bool result = true;

	if (shouldRender(renderNote)) {
		
		try {

			i32_t length = mRenderLength;
			
			checkRenderRequirements(renderNote,
									length,
									RENDER_FLAG_START_WRITE_BUFFER | RENDER_FLAG_NEEDS_PITCH_LUT);
			
			mWaveLookUpInfo.setPitch(0);
			
			r32_t fmValue;
			GrSynthModuleReader fmReader;

			
			_analogInit();

			
			if (_inFM) {
				_inFM->render(renderNote);
//				fmReader.init(_inFM, &mConnectors[CONNECTOR_FM], renderNote, &fmValue);
			}

			r32_t pitchOffset = getTune().real32() + getTranspose().real32() + getRandom().real32() * Gr::randomBipolar();

			for (i32_t sampleIndex = 0; sampleIndex < length; sampleIndex++) {

				r32_t pitch = mRenderPitchLUT->getValueAtIndex(sampleIndex) + pitchOffset;

				if (getAnalogSwitch()) {
					pitch += mAnalogDelta;
					_analog();
				}

/*
				if (_inFM) {
					fmReader.read();
					pitch += fmValue * _rFMAmount;	// TODO: ...
				}
*/

				GR_CLAMP(pitch, 0.1f, 140.0f);	// TODO: Why 140?
				if (pitch != mWaveLookUpInfo.mPitch) {
					mWaveLookUpInfo.setPitch(pitch);
				}


				mWaveLookUpInfo.stepForward();
				if (mHoldWave) {
					lookUpA();
					mCurrentValue = mSampleA;
				}
				else {
					if (mWaveCountDown <= 0) {
						
						i32_t waveIndexA = mIndexA + 1;
						i32_t waveIndexB = mIndexB + 1;
						
						if (waveIndexB >= mWaveTableSize) {
							waveIndexA = mWaveTableSize - 1;
							waveIndexB = mLoopStartIndex;
							
							if (mLoopMode == LoopMode::None || mLoopStartIndex == mWaveTableSize - 1) {
								mHoldWave = true;
							}
						}
						else {
							if (waveIndexA >= mWaveTableSize) {
								if (mLoopMode == LoopMode::None) {
									waveIndexA = mWaveTableSize - 1;
									mHoldWave = true;
								}
								else
									waveIndexA = mLoopStartIndex;
							}
						}

						setWaveA(waveIndexA);
						setWaveB(waveIndexB);
						mWaveCountDown = mWaveLength = getSegmentLength(mIndexA);
					}
					
					lookUpA();
					lookUpB();
					r32_t f = Gr::clampReal32((r32_t)mWaveCountDown / mWaveLength);
					mWaveCountDown--;
					
					mCurrentValue = f * mSampleA + (1.0f - f) * mSampleB;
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



void GrSynthWaveOsc::drawSpecific(GrModularSynthView *view, GrGraphicContext &gc, bool highlightMode) noexcept {

	
	GrRGB textColor(1.0f);
	r32_t alpha = highlightMode && !isSelected() && !isHighlighted() ? 0.2f : 0.7f;
	
	GrRectd textRect = mViewRect;
	
    gc.save();
    gc.scale(textRect, view->getScale() * 1.4);

	char buffer[20];
	snprintf(buffer, 20, "%d", getTranspose().int32());
    gc.drawTextInRect(buffer, textRect, GrAlignment::Center, view->font(), textColor, alpha);

    gc.restore();
}



i32_t GrSynthWaveOsc::addWaveTableSegment(i32_t waveIndex, r32_t duration) noexcept {
	
	i32_t segmentIndex = mWaveTableSize;
	if (segmentIndex < 0 || segmentIndex >= MAX_WAVETABLE_SIZE)
		return -1;
	
	if (waveIndex < 0 || waveIndex >= MAX_WAVE_COUNT)
		return -2;
	
	mWaveTableIndices[segmentIndex] = waveIndex;
	mWaveTableDurations[segmentIndex] = GR_MAX(duration, 1.0f);
	mWaveTableSize++;

	setMustValidate();

	return segmentIndex;
}



bool GrSynthWaveOsc::setWaveTableSegment(i32_t segmentIndex, i32_t waveIndex, r32_t duration) noexcept {
	
	if (segmentIndex < 0 || segmentIndex >= MAX_WAVETABLE_SIZE)
		return false;

	if (waveIndex < 0 || waveIndex >= MAX_WAVE_COUNT)
		return false;
	
	mWaveTableIndices[segmentIndex] = waveIndex;
	mWaveTableDurations[segmentIndex] = GR_MAX(duration, 1.0f);
	
	setMustValidate();
	
	return true;
}



gr_err_t GrSynthWaveOsc::addWave(i32_t resolution, i32_t *outIndex) noexcept {
	
	if (outIndex)
		*outIndex = -1;

	if (mWaveCount >= MAX_WAVE_COUNT)
		return Gr::ERR_SPECIFIC;

	GrWave *wave = new GrWave(resolution, mSampleRate);
	if (!wave)
		return Gr::ERR_MEM_CANT_ALLOCATE;

	mWavePtr[mWaveCount] = wave;
	
	if (outIndex)
		*outIndex = mWaveCount;
		
	mWaveCount++;
	setMustValidate();

	return Gr::SUCCESS;
}



gr_err_t GrSynthWaveOsc::addWaves(i32_t resolution, i32_t count) noexcept {
	
	gr_err_t errCode = Gr::ERR_NONE;

	for (i32_t i = 0; i < count; i++) {
		errCode = addWave(resolution);
		if (errCode)
			break;
	}
	
	return errCode;
}



void GrSynthWaveOsc::_analogInit() noexcept {

	mAnalogCountDown = mSampleRate / (getAnalogRate().real32() * 1000);
	mAnalogDelta = 0.0f;
	mAnalogMaxDelta = getAnalogAmount().real32();
	mAnalogMinDelta = -getAnalogAmount().real32();
}



void GrSynthWaveOsc::_analog() noexcept {

	mAnalogCountDown--;
	
	if (mAnalogCountDown <= 0) {
		_analogRandom();
	}

	mAnalogDelta += mAnalogStep;

	if (mAnalogDelta > mAnalogMaxDelta) {
		_analogRandom();
		if (mAnalogStep > 0.0f)
			mAnalogStep = -mAnalogStep;
	}
	else if (mAnalogDelta < mAnalogMinDelta) {
		_analogRandom();
		if (mAnalogStep < 0.0f)
			mAnalogStep = -mAnalogStep;
	}
}



void GrSynthWaveOsc::_analogRandom() noexcept {

	mAnalogCountDown = (r32_t)mSampleRate / 1000.0 * getAnalogRate().real32();
	mAnalogStep = Gr::random(mAnalogMaxDelta) / mAnalogCountDown;
}



void GrSynthWaveOsc::saveSpecificData(GrFile *file) {
	
    GrFile::checkBeforeWriting(file);

    file->writeClass("Module");
    file->writeClassEnd();
}
