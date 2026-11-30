//
//  GrSynthModule.cpp
//  GrLib
//
//  Created by Roald Christesen on 25.07.16.
//

#include "GrSynthModule.h"

#include "GrApp.h"
#include "GrAudio.h"
#include "GrMusicRenderNote.h"
#include "GrMusicNote.h"
#include "GrAudioInstrument.h"
#include "GrModularSynth.h"
#include "GrSignal.h"
#include "GrWave.h"
#include "GrPartials.h"
#include "GrBezier.h"
#include "GrFilterLP.h"
#include "GrGraphicContext.h"
#include "GrTimeStamp.h"
#include "GrCSVString.h"

#include "GrSynthEditor.h"
#include "GrSynthConnectorEditor.h"
#include "GrSynthWire.h"



GrParamSetupData GrSynthConnector::gParamSetupData[] = {
    { PARAM_LOW, "Low", 0, -500, 500, 0, 2, 1, 10 },
    { PARAM_HIGH, "High", 100, -500, 500, 0, 2, 1, 10 },
    { PARAM_MODULATION, "ModIntensity", 0, 0, 100, 0, 2, 1, 10 },
    { PARAM_MODULATION_SOURCE, "ModSource", (i32_t)GrSynthConnector::ModSource::Velocity },
    { PARAM_MODULATION_INVERT, "ModInverted", 0 },
    { PARAM_STATIC_MODE, "StaticMode", 0 },
    { PARAM_BIT_DEPTH, "BitDepth", 32, 1, 32, 1, 1, 1 },
    { PARAM_SAMPLE_STEP, "SampleStep", 1, 1, 32, 1, 1, 1 },
    { -1 }
};



/*
 *
 *	GrSynthConnector
 *
 ********************************************************************************/


GrSynthConnectorEditor *GrSynthConnector::gEditor = nullptr;



void GrSynthConnector::instrumentChanged() noexcept {
	
	if (mOwnerModule)
		mOwnerModule->instrumentChanged();
}



GrView *GrSynthConnector::editorView() noexcept {

	if (!gEditor) {
		gEditor = new GrSynthConnectorEditor();
	}
	
	if (gEditor) {
		gEditor->setModuleConnector(this);
	}
	
	return (GrView *)gEditor;
}



r32_t GrSynthConnector::readControlValue(const GrMusicRenderNote *renderNote) noexcept {
	
	if (mInputModule) {
	
		r32_t value = mInputModule->controlValue();
		initProcess(renderNote);
		process(&value);
		return value;
	}

	return 0;
}



void GrSynthConnector::initProcess(const GrMusicRenderNote *renderNote) noexcept {
	
    r32_t low = this->low();
    r32_t high = this->high();

    _mProcessScale = (high - low) / 100;
	_mProcessOffset = low / 100;
	_mProcessModIntensity = modIntensity() / 100;
	
	if (_mProcessModIntensity > FLT_EPSILON && renderNote) {
		
		GrMusicNote *note = renderNote->getNote();
		if (note) {
			
			r32_t dynamic = 0;
			
			switch (modSource()) {
					
				case ModSource::Velocity:
					dynamic = note->velocity();
					break;
					
				case ModSource::NoteA:
					dynamic = note->variableA();
					break;
					
				case ModSource::NoteB:
					dynamic = note->variableB();
					break;
					
				case ModSource::NoteC:
					dynamic = note->variableC();
					break;
					
				case ModSource::NoteD:
					dynamic = note->variableD();
					break;

				case ModSource::Random:
					dynamic = Gr::random();
					break;
			}
			
			_mProcessScale *= Gr::lerpf(1, modInverted() ? 1.0f - dynamic : dynamic, _mProcessModIntensity);
		}
	}
	
	_mProcessBitDepth = bitDepth();
	_mProcessBitDepthF = std::pow(2, _mProcessBitDepth - 2);
	_mProcessBitDepthFInv = 1.0f / _mProcessBitDepthF;

	_mProcessFlag = _mProcessScale < 0.999 || _mProcessScale > 1.001 || _mProcessOffset < -0.001 || _mProcessOffset > 0.001;
}



void GrSynthConnector::process(r32_t *value) noexcept {

	r32_t v = *value;

	if (_mProcessFlag)
		v = v * _mProcessScale + _mProcessOffset;
		
	if (_mProcessBitDepth < 32) {
		if (v >= 0)
			v = _mProcessBitDepthFInv * (i32_t)(v * _mProcessBitDepthF + 0.5f);
		else
			v = _mProcessBitDepthFInv * (i32_t)(v * _mProcessBitDepthF - 0.5f);
	}
	
//	if (mClampMinFlag && _mValue < mClampMinValue)		// TODO: ...
//		_mValue = mClampMinValue;
		
//		if (mClampMaxFlag && _mValue > mClampMaxValue)	// TODO: ...
//			_mValue = mClampMaxValue;
	
	*value = v;
}



void GrSynthConnector::saveData(GrFile *file) {

    if (GrParamGroup::countNonDefault(_mParamGroup) > 0) {
        file->writeClass("Connector");
        file->writeLineInt32("ID", mIndex);
        GrParamGroup::writeAllParams(_mParamGroup, file);
        file->writeClassEnd();
    }
}



gr_err_t GrSynthConnector::fileReaderSetValue(GrFileReader *reader) noexcept {
    
    auto part = reader->lastPartFromStack();
    
    if (part->type() == GrFileReaderPart::VALUE) {

        if (part->param() == "ID") {
            i32_t connectorIndex = part->value().int32();
            if (auto connector = mOwnerModule->connectorPtrAtIndex(connectorIndex)) {
                reader->setLastReceiver(mOwnerModule->connectorPtrAtIndex(connectorIndex));
            }
            else {
                return Gr::ERR_FATAL;  // TODO: Specify error!
            }
        }
        else {
            i32_t i = 0;
            while (gParamSetupData[i].mUid >= 0) {
                if (!strcmp(gParamSetupData[i].mName, part->param().utf8())) {
                    _mParamGroup->setParamFix(i, part->value().fix());
                    return Gr::SUCCESS;
                }
                i++;
            }
        }
    }
        
    return Gr::SUCCESS;
}



/*
 *
 *	GrSynthModuleReader
 *
 ********************************************************************************/


GrSynthModuleReader::GrSynthModuleReader(GrSynthModule *module, GrSynthConnector *connector, const GrMusicRenderNote *renderNote) noexcept {
	
	init(module, connector, renderNote);
}



bool GrSynthModuleReader::init(GrSynthModule *module, GrSynthConnector *connector, const GrMusicRenderNote *renderNote) noexcept {
	
	mValid = false;
	mReadsAudio = false;
	mReadsControlValueDone = false;
	mErrCount = 0;
	
    mModule = module;
	mWire = connector ? connector->mInputWire : nullptr;

	
	mModifyByConnector = false;
	
	if (connector) {
		connector->initProcess(renderNote);
		
		mConnectorScale = connector->_mProcessScale;
		mConnectorOffset = connector->_mProcessOffset;
		mModifyByConnector = connector->_mProcessFlag;

		mBitDepth = connector->bitDepth();
		mSampleStep = connector->sampleStep();
		
		_mBitDepthF = std::pow(2, mBitDepth - 2);
		_mBitDepthFInv = 1.0f / _mBitDepthF;
		_mSampleStepCountDown = 0;
	}
	
	mPos = 0;
	mLastPos = 0;
	mLength = 0;
	mReadOverflow = 0;
	mAbsMax = 0;
	mMustScale = false;
	mScaleFactor = 1;
	mClampMinFlag = false;
	mClampMaxFlag = false;
	mClampMinValue = 0;
	mClampMaxValue = 1;
	
	if (module) {

		mReadsAudio = module->isAudioOutput();

		GrSignal *buffer = module->buffer();
        
		if (buffer) {
            if (buffer->dataType() != GrDataType::Real32) {
                mErrCount++;
            }
            if (!buffer->isMono()) {
                mErrCount++;
            }

			mAbsMax = module->bufferMax();
			mMustScale = mAbsMax > 1;
			if (mMustScale) {
				mScaleFactor = 1.0f / mAbsMax;
			}

			mLength = module->sampleCount();
			if (mLength > buffer->length()) {
				mLength = buffer->length();
			}

			mLastPos = mLength - 1;
			mBasePtr = mPtr = buffer->dataPtrReal32();
			mValid = mErrCount == 0;
		}

        mReadsControlValue = module->isControlValueOutput() || connector->staticValueMode();
		if (mReadsControlValue) {
			mControlValue = module->controlValue();
			mValid = true;
		}
	}

	return mValid;
}



void GrSynthModuleReader::read() noexcept {
	
	if (mReadsControlValue) {
		
		if (!mReadsControlValueDone) {

			_mValue = mControlValue;

			modify();
			
			mReadsControlValueDone = true;
		}
	}
	else if (mValid) {

		bool flag = mReadOverflow == 0;

		if (mSampleStep > 1) {
		
			_mSampleStepCountDown--;
			
			if (_mSampleStepCountDown <= 0) {
				_mSampleStepCountDown = mSampleStep;
			}
			else {
				flag = false;
			}
		}
		
		
		if (flag) {

			_mValue = *mPtr;

			if (mReadsAudio && mModulationMode) {
				
				if (mMustScale)
					_mValue *= mScaleFactor;
				_mValue = _mValue * 0.5f + 0.5f;
			}

			modify();
		}

		
		if (mPos < mLastPos) {
			mPtr++;
			mPos++;
		}
		else
			mReadOverflow++;
	}
}



void GrSynthModuleReader::modify() noexcept {
	
	if (mModifyByConnector)
		_mValue = _mValue * mConnectorScale + mConnectorOffset;
		
	if (mBitDepth < 32) {
		if (_mValue >= 0)
			_mValue = (i32_t)(_mValue * _mBitDepthF + 0.5f) * _mBitDepthFInv;
		else
			_mValue = (i32_t)(_mValue * _mBitDepthF - 0.5f) * _mBitDepthFInv;
	}
	
	if (mClampMinFlag && _mValue < mClampMinValue)
		_mValue = mClampMinValue;
			
	if (mClampMaxFlag && _mValue > mClampMaxValue)
		_mValue = mClampMaxValue;
}



/*
 *
 *	GrSynthModule
 *
 ********************************************************************************/


GrSynthModule::GrSynthModule(GrModularSynth *modularSynth) noexcept : GrRefOb() {

	mModularSynth = modularSynth;
	mSampleRate = mModularSynth ? mModularSynth->getSampleRate() : 0;
}



GrSynthModule::~GrSynthModule() noexcept {
	
	if (mModularSynth) {
		mModularSynth->removeWires(this);
	}

	delete mBuffer;
}



void GrSynthModule::initParams(GrParamSetupData *data) noexcept {

	mParamCount = 0;
	_mParamSetupData = data;
	
	if (data) {
		
		while (data[mParamCount].mUid >= 0) {
			mParamCount++;
		}
		
		mParam = (GrFix *)malloc(sizeof(GrFix) * mParamCount);
        for (i32_t i = 0; i < mParamCount; i++) {
            new (&mParam[i])GrFix();
        }
		resetParams();
	}
}



void GrSynthModule::resetParams() noexcept {

	for (i32_t i = 0; i < mParamCount; i++) {
		mParam[i] = _mParamSetupData[i].mDefault;
	}
	
	resetSpecialParams();
}



bool GrSynthModule::setParam(const char *name, const char *value) noexcept {

    if (GrParamSetupData *p = GrParamSetupData::paramSetupDataByName(_mParamSetupData, name)) {
		GrFix newValue(value);
		if (newValue != mParam[p->mUid]) {
			mParam[p->mUid] = newValue;
			return true;
		}
	}

	return false;
}



void GrSynthModule::writeAllParams(GrFile *file) {
    
    for (i32_t i = 0; i < mParamCount; i++) {
        if (mParam[i] != _mParamSetupData[i].mDefault)
            file->writeLineFix(_mParamSetupData[i].mName, mParam[i]);
    }
}



void GrSynthModule::initConnectors(GrSynthConnectorSetupData *data) noexcept {

	mConnectorCount = 0;
	mInputCount = 0;
	mOutputCount = 0;

    try {
        if (data) {
            
            i32_t index = 0;
            while (data[index].mName != nullptr) {
                index++;
            }
            
            mConnectorCount = index;
            mConnectors.reserve(mConnectorCount);
            
            for (i32_t i = 0; i < mConnectorCount; i++) {
                if (auto connector = new GrSynthConnector()) {
                    connector->init();
                    connector->setUp(i, &data[i]);
                    connector->mOwnerModule = this;
                    connector->mInputModule = nullptr;
                    connector->mInputWire = nullptr;
                    
                    if (connector->isInput())
                        mInputCount++;
                    
                    if (connector->isOutput())
                        mOutputCount++;
                    
                    mConnectors.push_back(*connector);
                    
                    delete connector;
                }
            }
        }
        
        
        //	Allocate memory for all inputs (module pointers and input readers)
        
        if (mInputCount > 0) {
            mInputModules = (GrSynthModule **)malloc(sizeof(GrSynthModule *) * mInputCount);
            if (mInputModules != nullptr) {
                for (i32_t i = 0; i < mInputCount; i++)
                    mInputModules[i] = nullptr;
            }
            
            mInputReaders = (GrSynthModuleReader *)malloc(sizeof(GrSynthModuleReader) * mInputCount);
            mUsedInputReaders = (GrSynthModuleReader **)malloc(sizeof(GrSynthModuleReader *) * mInputCount);
        }
    }
    catch (gr_err_t excValue) {
        
    }
    catch (const std::exception &e) {
        // Todo: Message to app
        std::cerr << "GrSynthModule::initConnectors std::exception: " << e.what() << std::endl; // TODO:!!!!
    }
}



void GrSynthModule::clearConnections() noexcept {
	
	removeConnected();
	removeUsedInNetwork();
	removeHasOscillator();

    for (auto &connector : mConnectors) {
        if (connector.isInput()) {
            connector.mInputModule = nullptr;
            connector.mInputWire = nullptr;
        }
	}
}



bool GrSynthModule::triggerInput(i32_t inputIndex, const GrMusicRenderNote *renderNote, i32_t length) noexcept {

	if (inputShouldTrigger(inputIndex)) {
		return mInputModules[inputIndex]->_trigger(renderNote, length);
	}

	return false;
}



bool GrSynthModule::_trigger(const GrMusicRenderNote *renderNote, i32_t length) noexcept {
	
	if (renderNote && hasFlag(FLAG_FORCED_TRIGGER | FLAG_HAS_OSCILLATOR)) {

		if (mTriggerCount < 1) {

			// First time trigger initialisation
			
			mTriggerVelocity = renderNote->getVelocity();
			mBufferGrowStep = mSampleRate * 4;	// 4 Seconds
		}

		if (!isMainMixer()) {
			adjustReqLength(length < 0 ? renderNote->getSamplesNeeded() : length);
		}

		if (length < 0) {
			removeFlags(FLAG_LIMITED_LENGTH);
		}

		if (mTriggerCount == 0)
			initRenderValues(renderNote);

		triggerSpecific(renderNote, length);

		mTriggerCount++;
	}

	
	return mTriggerCount > 0;
}



void GrSynthModule::triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept {

	for (i32_t i = 0; i < mInputCount; i++) {
		if (inputShouldTrigger(i))
			triggerInput(i, renderNote, length);
	}
}



bool GrSynthModule::shouldRender(const GrMusicRenderNote *renderNote) noexcept {

	if (!isRendered() && renderNote != nullptr) {
		if (renderNote->getSamplesNeeded() > 0) {
			if (mReqLength > 0 || isForcedRender()) {
				mRenderStartTime = Gr::timeStamp();	// TODO:!!!!
				return true;
			}
		}
	}

	return false;
}



GrSignal *GrSynthModule::inputBuffer(i32_t inputIndex) noexcept {

	return inputExists(inputIndex) ? mInputModules[inputIndex]->buffer() : nullptr;
}



r32_t *GrSynthModule::inputBufferPtr(i32_t inputIndex) noexcept {

	return inputExists(inputIndex) ? mInputModules[inputIndex]->buffer()->dataPtrReal32() : nullptr;
}



i32_t GrSynthModule::trim(i32_t length) noexcept {

	adjustRenderLength(length);
	
	for (i32_t i = 0; i < mInputCount; i++) {
		if (inputShouldTrim(i))
			mInputModules[i]->trim(length);
	}

	return length;
}



i32_t GrSynthModule::trimInput(i32_t inputIndex, i32_t length) noexcept {

	if (inputShouldTrim(inputIndex)) {
		return mInputModules[inputIndex]->trim(length);
	}

	return length;
}



void GrSynthModule::initInputReaders(const GrMusicRenderNote *renderNote) {

    Gr::exc(mInputReaders == nullptr, Gr::ERR_FATAL);

	mUsedInputCount = 0;

	for (i32_t i = 0; i < mInputCount; i++) {

		if (inputShouldRead(i)) {

			GrSynthModule *input = mInputModules[i];
            Gr::exc(!input, Gr::ERR_FATAL);

			input->render(renderNote);	// TODO: Has this to be done here? Should it be more specific?

			mInputReaders[i].init(input, connectorPtrAtIndex(i), renderNote);
            if (mInputReaders[i].isValid()) {
                mInputReaders[i].mModulationMode = inputIsModulationMode(i);
                mInputReaders[i].mUsed = true;
                mUsedInputReaders[mUsedInputCount] = &mInputReaders[i];
                mUsedInputCount++;
            }
		}
		else {
			mInputReaders[i].mUsed = false;
		}
	}
}



void GrSynthModule::resetInputReaders(const GrMusicRenderNote *renderNote) {

	if (mInputReaders != nullptr) {
		for (i32_t i = 0; i < mInputCount; i++) {
			mInputReaders[i].reset();
		}
	}
}



void GrSynthModule::readInputs() noexcept {

	for (i32_t i = 0; i < mUsedInputCount; i++) {
		mUsedInputReaders[i]->read();
	}
}



void GrSynthModule::checkRenderRequirements(const GrMusicRenderNote *renderNote, i32_t requestedLength, i32_t flags) {

    Gr::exc(!renderNote, Gr::ERR_BAD_ARGS);

	if (requestedLength < 0) {
		requestedLength = renderNote->getSamplesNeeded();
		// TODO:!!! Extra buffer for release state of sound???
	}

    Gr::exc(!checkBuffer(requestedLength), ERR_BUFFER_CANT_GROW);

	if (flags & RENDER_FLAG_START_WRITE_BUFFER) {
        Gr::exc(!startWriteToBuffer(), ERR_CANT_START_WRITE_BUFFER);
	}

	if (flags & RENDER_FLAG_NEEDS_PITCH_LUT) {
		mRenderPitchLUT = renderNote->getPitchLUT();
        Gr::exc(!mRenderPitchLUT, ERR_PITCH_LUT_IS_NULL);
	}
}



void GrSynthModule::renderDone() noexcept {

	setRendered();
	mRenderEndTime = Gr::timeStamp();
	mRenderTotalTime += mRenderEndTime - mRenderStartTime;

	setFlags(FLAG_MUST_COMPUTE_MAX);
}



bool GrSynthModule::isConnector(void *ptr) noexcept {

    for (auto &connector : mConnectors) {
        if (&connector == ptr) {
            return true;
        }
	}
	
	return false;
}



i32_t GrSynthModule::connectorIndexByName(const GrString &name) const noexcept {

    r32_t index = 0;
    for (auto &connector : mConnectors) {
        if (connector.name() == name) {
            return index;
        }
        index++;
    }
    
    return -1;
}



size_t GrSynthModule::bufferSize() const noexcept {
	
	return mBuffer ? mBuffer->dataSize() : 0;
}



r32_t GrSynthModule::bufferMax() noexcept {

	if (hasFlag(FLAG_MUST_COMPUTE_MAX) && mBuffer) {
		
		mBufferMax = mBuffer->absMax(0, mSampleCount);
		removeFlags(FLAG_MUST_COMPUTE_MAX);
	}

	return mBufferMax;
}



void GrSynthModule::connect(i32_t index, GrSynthModule *module, GrSynthWire *wire) noexcept {
	
	if (hasConnector(index)) {
		if (module != connectedInputModule(index)) {
            if (auto connector = connectorPtrAtIndex(index)) {
                connector->mInputModule = module;
                connector->mInputWire = wire;
            }
		}
	}
}



void GrSynthModule::hideOutputs() noexcept {
	
    for (auto &connector : mConnectors) {
        if (connector.isOutput()) {
            connector.hide();
        }
	}
}



void GrSynthModule::instrumentChanged() noexcept {
	
	if (mModularSynth) {
		// TODO: !!!!
	}
}



bool GrSynthModule::checkBuffer(i32_t capacity, i32_t channelCount) noexcept {
	
	if (mBuffer) {

		// Check number of channels

		if (channelCount != mBuffer->channelCount()) {
			delete mBuffer;
			mBuffer = nullptr;
		}
	}

	if (!mBuffer) {
		mBuffer = new GrSignal(channelCount, mSampleRate, GrDataType::Real32, capacity);
		if (!mBuffer) {
			_mErrCode = Gr::ERR_MEM_CANT_ALLOCATE;
			return false;
		}
	}
	else {
		if (mBuffer->growIfNeeded(capacity)) {
			_mErrCode = Gr::ERR_MEM_CANT_GROW;
			return false;
		}
	}

	return true;
}



bool GrSynthModule::startWriteToBuffer() noexcept {
	
	mSampleCount = 0;
	mProcessSampleIndex = 0;
	mBufferWritePtr = nullptr;

	if (mBuffer) {
		mBufferWritePtr = mBuffer->dataPtrReal32();
	}

	return mBufferWritePtr != nullptr;
}



bool GrSynthModule::setWritePosition(i32_t pos) noexcept {

	mBufferWritePtr = nullptr;

	if (mBuffer) {
		mSampleCount = pos;
		mProcessSampleIndex = pos;
		mBufferWritePtr = mBuffer->dataPtrReal32(0, pos);
	}
	
	return mBufferWritePtr != nullptr;
}



bool GrSynthModule::writeToBuffer(r32_t value) noexcept {

	if (mSampleCount > mBufferCapacity) {
		i32_t newBufferCapacity = mSampleCount + mBufferGrowStep;
		if (!checkBuffer(newBufferCapacity))
			return false;

		mBufferCapacity = mBuffer->length();
		mBufferWritePtr = mBuffer->dataPtrReal32(0, mSampleCount);
	}

	if (GR_IS_NAN(value))
		value = 0;

	*mBufferWritePtr++ = value;
	mSampleCount++;
	mProcessSampleIndex++;

	return true;
}



bool GrSynthModule::add(const GrSignal *src, int offset, i32_t length, r32_t level) noexcept {

	// TODO:!!!!!
	//	mBUffer->
	return false;
}



bool GrSynthModule::add(const GrSignal *src, const GrPos &samplePos, i32_t length, r32_t level) noexcept {
	
	// TODO:!!!!!
	return false;
}



bool GrSynthModule::mixBuffer(GrSynthModule *module, r32_t level) {

	bool result = false;

	if (module && level > FLT_MIN) {
		
		i32_t sampleCount = GR_MIN(module->sampleCount(), mSampleCount);
        Gr::exc(!checkBuffer(sampleCount), ERR_BUFFER_CANT_GROW);	// TODO:!!!! This is a fatal error


		r32_t amplitude = GrAudio::amplitudeFromLevel(level);

		GrSignal *sBuffer = module->buffer();
		GrSignal *dBuffer = buffer();

		if (sBuffer && dBuffer) {

            Gr::exc(dBuffer->length() < sampleCount, Gr::ERR_FATAL);
				
			r32_t *s = sBuffer->dataPtrReal32();
			r32_t *d = dBuffer->dataPtrReal32();
		
			for (i32_t sampleIndex = 0; sampleIndex < sampleCount; sampleIndex++) {
				*d++ += *s++ * amplitude;
			}
			
			result = true;
		}
	}
	
	return result;
}



void GrSynthModule::fadeIn(r32_t seconds) noexcept {
	
	if (mBuffer) {
		i32_t length = GR_MIN(mSampleCount, seconds * mSampleRate);
		if (length > 0)
			mBuffer->fadeIn(0, length);
	}
}



void GrSynthModule::fadeOut(r32_t seconds) noexcept {

	if (mBuffer) {
		i32_t length = GR_MIN(mSampleCount, seconds * mSampleRate);
		if (length > 0)
			mBuffer->fadeOut(mSampleCount - length, length);
	}
}



r32_t GrSynthModule::effectiveAmount(r32_t amount, r32_t velocity, bool inverted) const noexcept {
	
	r32_t v = amount * velocity * (inverted ? (1.0f - mTriggerVelocity) : mTriggerVelocity);
	return Gr::lerpf(amount, v, Gr::clampReal32(velocity));
}



void GrSynthModule::draw(GrModularSynthView *view, GrGraphicContext &gc, bool highlightMode) noexcept {

	if (view) {
		
		GrRGB color = this->color();
		GrRGB bgColor = view->uiColor(Gr::UI_COLOR_EDITOR_BG);
		GrRGB fgColor = view->uiColor(Gr::UI_COLOR_EDITOR_FG);
		
		r32_t alpha = drawAlpha(highlightMode);

//		GrVec2d center = view->posToView(mPos);
//		r32_t width = view->widthToView(mWidth);
//		r32_t height = view->heightToView(mHeight);
        GrVec2d center = mPos;
        r32_t width = mWidth;
        r32_t height = mHeight;
//		r32_t strokeWidth = view->getScale() * 3;
        r32_t strokeWidth = 3.0f;
		GR_CLAMP_MIN(strokeWidth, 1.5f);
//		r32_t connectorRadius = view->widthToView(mConnectorRadius);
        r32_t connectorRadius = mConnectorRadius;


		mViewRect.mX = center.mX - width / 2;
		mViewRect.mY = center.mY - height / 2;
		mViewRect.mWidth = width;
		mViewRect.mHeight = height;
		

		if (hasFlag(FLAG_CUSTOM_SHAPE)) {
			
		}
		else if (hasFlag(FLAG_CIRCLE)) {

            gc.setFillColor(bgColor, alpha * 0.6f);
            gc.fillCircle(center, mViewRect.radius());
			
            gc.setStrokeSolid();
            gc.setStrokeWidth(strokeWidth);
            gc.setStrokeColor(color, alpha);
            gc.strokeCircle(center, mViewRect.radius() - strokeWidth * 0.5f);
		}
		else {
			
            gc.setFillColor(bgColor, alpha * 0.6f);
            gc.fillRect(mViewRect);

            gc.setFillColor(color, alpha);
            gc.fillFrame(mViewRect, strokeWidth);
		}


		drawSpecific(view, gc, highlightMode);

		
		// Connectors

        i32_t connectorIndex = 0;
        for (auto &connector : mConnectors) {
            if (connector.isVisible()) {
                bool hovered = mConnectorHitIndex == connectorIndex;
                
                GrVec2d pos = connectorPos(&connector);
                r32_t radius = hovered ? connectorRadius * 2.6f : connectorRadius;
                
                if (view->isConnectorInEditor(&connector)) {
                    gc.setFillColor(fgColor);
                    gc.fillCircle(pos, radius * 3.3f);
                    gc.setFillColor(bgColor);
                    gc.fillCircle(pos, radius * 2);
                }
                
                gc.setFillColor(color, alpha);
                gc.fillCircle(pos, radius);
            }
            connectorIndex++;
		}
		

		// Label

		r32_t textHeight = 18;
		GrRectd textRect(mViewRect.mX, mViewRect.y() - view->getScale() * textHeight * 1.4f, mViewRect.mWidth, view->getScale() * textHeight);

        gc.save();
		
//		const char *text = getName();

		if (GrApp::isDebugInfoInViews()) {

            char buffer[400];

            if (isUsedInNetwork()) {
				GrVec2d pos = view->posToView(mPos.mX - 15, mPos.mY - 10);
                gc.setFillColor(1, 0, 0, 0.5f);
                gc.fillCircle(pos, strokeWidth);
			}

			if (hasOscillator()) {
				GrVec2d pos = view->posToView(mPos.mX - 5, mPos.mY - 10);
                gc.setFillColor(0, 1, 1, 0.5f);
                gc.fillCircle(pos, strokeWidth);
			}

			GrVec2d pos = view->posToView(mPos.mX + 5, mPos.mY - 10);
            gc.setFillColor(0, 1, 1, 0.5f);
            gc.fillCircle(pos, strokeWidth * (isValid() ? 1 : 3));

			snprintf(buffer, 400, "req %d, env %d, render: %d, sc: %d, uid: %d, trig: %d",
					mReqLength, mEnvLength, mRenderLength, mSampleCount, mUid, mTriggerCount);
//			text = buffer;
            gc.scale(textRect, view->getScale());
            gc.drawTextInRect(buffer, textRect, GrAlignment::Center, view->font(), fgColor, alpha);
		}
		
//		sprintf(buffer, "%d", mUid);	// TODO: ...

//		gc.scale(textRect, view->getScale());
//		gc.drawTextInRect(buffer, textRect, view->getFont(), fgColor, alpha, GrAlignment::Center);

        gc.restore();
	}
}



r32_t GrSynthModule::drawAlpha(bool highlightMode) const noexcept {
	
	return highlightMode && !isSelected() && !isHighlighted() ? 0.25f : 1;
}



bool GrSynthModule::hit(const GrVec2d &pos, r32_t tolerance) const noexcept {
	
	GrRectd moduleRect(mPos.mX - mWidth / 2, mPos.mY - mHeight / 2, mWidth, mHeight);
	return moduleRect.hit(pos);
}



bool GrSynthModule::hit(const GrRectd &rect) const noexcept {
	
	GrRectd moduleRect(mPos.mX - mWidth / 2, mPos.mY - mHeight / 2, mWidth, mHeight);
	return moduleRect.hit(rect);
}



bool GrSynthModule::hitConnector(const GrVec2d &pos, r32_t tolerance, i32_t mask) noexcept {

	mConnectorHitIndex = -1;	// Undefined

    i32_t index = 0;
    for (auto &connector : mConnectors) {
        if (connector.isVisible() && connector.hasIO(mask)) {
            GrVec2d connectorPos = this->connectorPos(&connector);
            if (connectorPos.distance(pos) < mConnectorRadius + tolerance) {
                mConnectorHitIndex = index;
                return true;
            }
        }
        index++;
	}
	
	return false;
}



void GrSynthModule::drag(const GrVec2d &delta) noexcept {

	mPos.mX = mRememberedPos.mX + delta.mX;
	mPos.mY = mRememberedPos.mY + delta.mY;
}



GrView *GrSynthModule::editorView() noexcept {

	if (_mEditor)
		_mEditor->setModule(this);
		
	return _mEditor;
}



void GrSynthModule::saveData(GrFile *file) {
    
    GrFile::checkBeforeWriting(file);
    
    file->writeClass(typeName());
    
    file->beginOpenLineMode();
    file->writeTextInt32(uid());
    file->writeTextVec2(mPos);
    file->writeNewLine();


    if (mName.isNotEmpty())
        file->writeLineString("Name", mName);
    
    
    // Save all connectors
    
    for (auto &connector : mConnectors) {
        if (connector.isInput()) {
            connector.saveData(file);
        }
    }
    
    // Save parameters
    
    writeAllParams(file);
    
    
    // Save specific data
    
    saveSpecificData(file);
    
    file->writeClassEnd();
}



void GrSynthModule::readConnector(GrFile *file) {
/* TODO:!!!!
 GrFile::checkReadableFile(file);

	i32_t connectorIndex = 0;
	if (!file->nextInt32(connectorIndex))
        Gr::exc(Gr::ERR_CSV_CANT_READ);

	GrSynthConnector *connector = getConnector(connectorIndex);
	if (!connector)
        Gr::exc(Gr::ERR_FILE_BAD_CONTENT);

	connector->mIndex = connectorIndex;

	if (!file->nextFix(connector->mScale))
        Gr::exc(Gr::ERR_CSV_CANT_READ);

	if (!file->nextFix(connector->mOffset))
        Gr::exc(Gr::ERR_CSV_CANT_READ);
	
	if (!file->nextFix(connector->mModIntensity))
        Gr::exc(Gr::ERR_CSV_CANT_READ);
	
	if (!file->nextInt16((i16_t &)connector->mModSource))
        Gr::exc(Gr::ERR_CSV_CANT_READ);
	
	if (!file->nextBool(connector->mModInverted))
        Gr::exc(Gr::ERR_CSV_CANT_READ);
	
	if (!file->nextBool(connector->mStaticValueMode))
        Gr::exc(Gr::ERR_CSV_CANT_READ);
	
	if (!file->nextFix(connector->mBitDepth))
        Gr::exc(Gr::ERR_CSV_CANT_READ);
	
	if (!file->nextFix(connector->mSampleStep))
        Gr::exc(Gr::ERR_CSV_CANT_READ);
 */
}



gr_err_t GrSynthModule::fileReaderSetValue(GrFileReader *reader) noexcept {
   
    // TODO: Generalize method for GrOb class
    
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
                while (_mParamSetupData[i].mUid >= 0) {
                    if (!strcmp(_mParamSetupData[i].mName, part->param().utf8())) {
                        mParam[i] = part->value().fix();
                        return Gr::SUCCESS;
                    }
                    i++;
                }
                
                // When the program comes to here, the value is a custom one
                
                fileReaderSetCustomValue(reader);
            }
        }
    }

    return Gr::SUCCESS;
}



gr_err_t GrSynthModule::fileReaderNewObject(GrFileReader *reader) noexcept {
    
    if (auto part = reader->lastPartFromStack()) {
        if (part->value() == "Connector") {
            reader->pushReceiver(this->connectorPtrAtIndex(0));
            return Gr::SUCCESS;
        }
    }

    return Gr::ERR_FILE_UNSUPPORTED_CONTENT;
}
