//
//  GrSynthModule.h
//  GrLib
//
//  Created by Roald Christesen on 25.07.16.
//

/**
 *  @brief Superclass for audio synthesizer modules in a modular synthesizer.
 *
 *  This class represents the building blocks of a modular synthesizer. The modules are connected by wires, which facilitate the signal flow.
 *  Each module typically consists of at least one output and can have optional inputs. The inputs and outputs can carry audio or control signals.
 *  Examples of typical modules found in classic synthesizers include oscillators, filters, amplifiers, envelopes, and more.
 */


#ifndef __GrSynthModule_h__
#define __GrSynthModule_h__

#include "Gr.h"
#include "GrFlags.h"
#include "GrVec2.h"
#include "GrFixVec2.h"
#include "GrRGB.h"
#include "GrRect.h"
#include "GrPosRect.h"
#include "GrRefOb.h"
#include "GrPos.h"
#include "GrFile.h"
#include "GrCSVString.h"
#include "GrParamSetupData.h"

#include "GrModularSynth.h"
#include "GrModularSynthView.h"



class GrWave;
class GrSignal;
class GrAudioSpatSys;
class GrAudioInstrument;
class GrSynthEditor;
class GrSynthModule;
class GrSynthWire;
class GrSynthConnector;
class GrMusicRenderNote;
class GrSynthConnectorEditor;



class GrSynthModuleReader {

public:
	GrSynthModule *mModule = nullptr;
	GrSynthWire *mWire = nullptr;

	bool mUsed = false;						// true, if connection is used
	bool mValid = false;
	bool mReadsControlValue = false;		// true, if module output is a single control value
	bool mReadsControlValueDone = false;
	bool mReadsAudio = false;				// true, if module output is audio
	bool mModifyByConnector = false;		// true, if the connector modifies the signal
	bool mModulationMode = false;
	
	i32_t mPos = 0;
	i32_t mLastPos = 0;
	i32_t mLength = 0;
	r32_t *mBasePtr = nullptr;
	r32_t *mPtr = nullptr;
	i32_t mErrCount = 0;
	r32_t mControlValue = 0.0f;				// The value, if the module outputs a static control value
	i32_t mReadOverflow = 0;
	r32_t mAbsMax = 0.0f;
	r32_t mScaleFactor = 1.0f;
	bool mMustScale = false;
	bool mClampMinFlag = false;
	bool mClampMaxFlag = false;
	r32_t mClampMinValue = 0.0f;
	r32_t mClampMaxValue = 1.0f;
	r32_t mConnectorScale = 1.0f;
	r32_t mConnectorOffset = 0.0f;
	i32_t mBitDepth = 32;
	i32_t mSampleStep = 1;

	r32_t _mValue = 0.0f;
	r32_t _mBitDepthF = 1.0f;
	r32_t _mBitDepthFInv = 1.0f;
	i32_t _mSampleStepCountDown = 0;
	

public:
	GrSynthModuleReader() noexcept {}
	GrSynthModuleReader(GrSynthModule *module, GrSynthConnector *connector, const GrMusicRenderNote *renderNote) noexcept;

	bool init(GrSynthModule *module, GrSynthConnector *connector, const GrMusicRenderNote *renderNote) noexcept;
	void reset() noexcept {
		mPtr = mBasePtr;
		mPos = 0;
	}
	
	void setClampMin(r32_t value) noexcept { mClampMinValue = value; mClampMinFlag = true; }
	void setClampMax(r32_t value) noexcept { mClampMaxValue = value; mClampMaxFlag = true; }
	void setClamp(r32_t min, r32_t max) noexcept {
		mClampMinValue = min;
		mClampMinFlag = true;
		mClampMaxValue = max;
		mClampMaxFlag = true;
	}

	void read() noexcept;
	void skip() noexcept;
	void modify() noexcept;
	
	bool isValid() const noexcept { return mValid; }
	bool isInvalid() const noexcept { return !mValid; }
};



class GrSynthConnectorSetupData {

public:
	const char *mName = nullptr;    //!< Name of connector for UI
	u32_t mFlags = 0x0;
	r32_t mPosX = 0;                //!< Relative position of connector, used in graphic representation
	r32_t mPosY = 0;
	r32_t mDirection = 0;           //!< Direction of the connector in degree. 0 = up, -90 = left, 180 = down, 270 = right
};



class GrSynthConnector : public GrOb {
    
    friend class GrSynthModule;
    
public:
    
    enum {
        IO_GROUP_SHIFT = 12,
        IO_MASK = 0xFFFFFF,
        INPUT_MASK = 0xFFF,
        OUTPUT_MASK = 0xFFF000,
        
        // Input type flags
        
        FLAG_INPUT_AUDIO = 0x1,
        FLAG_INPUT_CONTROL_VALUE = 0x2,
        FLAG_INPUT_MODULATION = 0x4,
        FLAG_INPUT_LINK = 0x8,
        FLAG_INPUT_MOD_CONTROL = FLAG_INPUT_MODULATION | FLAG_INPUT_CONTROL_VALUE,
        FLAG_INPUT_ALL_BUT_AUDIO = 0x6,
        FLAG_INPUT_ALL = FLAG_INPUT_AUDIO | FLAG_INPUT_CONTROL_VALUE | FLAG_INPUT_MODULATION,
        
        // Output type flags
        
        FLAG_OUTPUT_AUDIO = 0x1 << IO_GROUP_SHIFT,
        FLAG_OUTPUT_CONTROL_VALUE = 0x2 << IO_GROUP_SHIFT,
        FLAG_OUTPUT_MODULATION = 0x4 << IO_GROUP_SHIFT,
        FLAG_OUTPUT_LINK = 0x8 << IO_GROUP_SHIFT,
        FLAG_OUTPUT_ALL = OUTPUT_MASK,
        
        FLAG_HIDDEN = 0x1 << (IO_GROUP_SHIFT * 2)
    };
    
    enum {
        PARAM_LOW = 0,
        PARAM_HIGH,
        PARAM_MODULATION,
        PARAM_MODULATION_SOURCE,
        PARAM_MODULATION_INVERT,
        PARAM_STATIC_MODE,
        PARAM_BIT_DEPTH,
        PARAM_SAMPLE_STEP,
        PARAM_COUNT
    };
    
    enum class ModSource : i16_t {
        Velocity = 0,
        NoteA,
        NoteB,
        NoteC,
        NoteD,
        Random,
        Last = Random - 1
    };
    
    
public:
    i32_t mIndex = 0;
    GrString mName;
    i32_t mFlags = 0x0;
    GrVec2d mPos = { 0.0, 0.0 };
    GrVec2d mWireDirection = { 0.0, 1.0 };
    
    //
    
    GrSynthModule *mOwnerModule = nullptr;		// The connections "owner"
    GrSynthModule *mInputModule = nullptr;
    GrSynthWire *mInputWire = nullptr;
    
    //
    
    GrParamGroup *_mParamGroup = nullptr;
    
    //
    
    bool _mProcessFlag = false;
    r32_t _mProcessScale = 0.0f;
    r32_t _mProcessOffset = 0.0f;
    r32_t _mProcessModIntensity = 0.0f;
    i32_t _mProcessBitDepth = 32;
    r32_t _mProcessBitDepthF = 1.0f;
    r32_t _mProcessBitDepthFInv = 0.0f;
    
    
    static GrSynthConnectorEditor *gEditor;
    static GrParamSetupData gParamSetupData[];
    
    
public:
    GrSynthConnector() {
    }

    ~GrSynthConnector() {
    }


    virtual const char *className() const noexcept override { return "GrSynthConnector"; }
        
    static void _memFunc(void *mem, GrMemAllocMode mode) {
        if (mode == GrMemAllocMode::Init) {
            new (mem)GrSynthConnector();
        }
        else if (mode == GrMemAllocMode::Clean) {
        }
    }

    void init() noexcept {
        _mParamGroup = new GrParamGroup(gParamSetupData);
        mName._init();
    }
    
    void setUp(i32_t index, GrSynthConnectorSetupData *data) noexcept {
        
        if (data) {
            
            mIndex = index;
            mName = data->mName;
            mFlags = data->mFlags;
            mPos.set(data->mPosX, data->mPosY);
            
            mWireDirection.set(0, 1);	// Up
            mWireDirection.rotate(data->mDirection + 180);
            
            reset();
        }
    }
    
    void reset() noexcept {
        if (_mParamGroup)
            _mParamGroup->resetParams();
    }
    
    i32_t index() const noexcept { return mIndex; }
    
    GrString name() const noexcept { return mName; }
    GrVec2d pos() const noexcept { return mPos; }
    GrVec2d wireDirection() const noexcept { return mWireDirection; }
    GrSynthModule *ownerModule() const noexcept { return mOwnerModule; }
    GrSynthModule *inputModule() const noexcept { return mInputModule; }
    
    bool isInput() const noexcept { return mFlags & INPUT_MASK; }
    bool isAudioInput() const noexcept { return mFlags & FLAG_INPUT_AUDIO; }
    bool isModifierInput() const noexcept { return mFlags & (FLAG_INPUT_CONTROL_VALUE | FLAG_INPUT_MODULATION); }
    bool isOutput() const noexcept { return mFlags & OUTPUT_MASK; }
    
    void hide() noexcept { mFlags |= FLAG_HIDDEN; }
    void show() noexcept { mFlags &= ~(FLAG_HIDDEN); }
    bool isHidden() const noexcept { return mFlags & FLAG_HIDDEN; }
    bool isVisible() const noexcept { return !(mFlags & FLAG_HIDDEN); }
    
    bool hasIO(u32_t mask) const noexcept { return mFlags & (mask & GrSynthConnector::IO_MASK); }
    
    i32_t destinationMask() const noexcept { return (mFlags & OUTPUT_MASK) >> IO_GROUP_SHIFT; }
    
    bool canConnectWithSource(GrSynthConnector *sourceConnector) noexcept {
        return sourceConnector ? mFlags & sourceConnector->destinationMask() : false;
    }
    
    void rotate(r32_t angle) noexcept {
        mPos.rotate(angle);
        mWireDirection.rotate(angle);
    }
    
    r32_t low() const noexcept { return GrParamGroup::realValue(_mParamGroup, PARAM_LOW); }
    void setLow(GrFix value) noexcept {
        if (GrParamGroup::setParamFix(_mParamGroup, PARAM_LOW, value)) {
            instrumentChanged();
        }
    }
    
    r32_t high() const noexcept { return GrParamGroup::realValue(_mParamGroup, PARAM_HIGH); }
    void setHigh(GrFix value) noexcept {
        if (GrParamGroup::setParamFix(_mParamGroup, PARAM_HIGH, value))
            instrumentChanged();
    }
    
    r32_t modIntensity() const noexcept { return GrParamGroup::realValue(_mParamGroup, PARAM_MODULATION); }
    void setModIntensity(GrFix value) noexcept {
        if (GrParamGroup::setParamFix(_mParamGroup, PARAM_MODULATION, value))
            instrumentChanged();
    }
    
    ModSource modSource() const noexcept { return (ModSource)GrParamGroup::intValue(_mParamGroup, PARAM_MODULATION_SOURCE); }
    void setModSource(ModSource value) noexcept {
        if (GrParamGroup::setParamInt(_mParamGroup, PARAM_MODULATION_SOURCE, (i32_t)value))
            instrumentChanged();
    }
    
    bool modInverted() const noexcept { return GrParamGroup::boolValue(_mParamGroup, PARAM_MODULATION_INVERT); }
    void setModInverted(bool value) noexcept {
        if (GrParamGroup::setParamBool(_mParamGroup, PARAM_MODULATION_INVERT, value))
            instrumentChanged();
    }
    
    bool staticValueMode() const noexcept { return GrParamGroup::boolValue(_mParamGroup, PARAM_STATIC_MODE); }
    void setStaticValueMode(bool value) noexcept {
        if (GrParamGroup::setParamBool(_mParamGroup, PARAM_STATIC_MODE, value))
            instrumentChanged();
    }
    
    i32_t bitDepth() const noexcept { return GrParamGroup::intValue(_mParamGroup, PARAM_BIT_DEPTH); }
    void setBitDepth(GrFix value) noexcept {
        if (GrParamGroup::setParamFix(_mParamGroup, PARAM_BIT_DEPTH, value))
            instrumentChanged();
    }
    
    i32_t sampleStep() const noexcept { return GrParamGroup::intValue(_mParamGroup, PARAM_SAMPLE_STEP); }
    void setSampleStep(GrFix value) noexcept {
        if (GrParamGroup::setParamFix(_mParamGroup, PARAM_SAMPLE_STEP, value))
            instrumentChanged();
    }
    
    void instrumentChanged() noexcept;
    
    
    GrView *editorView() noexcept;
    
    
    r32_t readControlValue(const GrMusicRenderNote *renderNote) noexcept;
    
    void initProcess(const GrMusicRenderNote *renderNote) noexcept;
    void process(r32_t *value) noexcept;
    
    void saveData(GrFile *file);
    
    virtual gr_err_t fileReaderSetValue(GrFileReader *reader) noexcept override;
};



class GrSynthModule : public GrRefOb {
	
	friend class GrSynthConnector;

public:
	
	enum {
		ERR_NO_BUFFER = Gr::ERR_SPECIFIC,
		ERR_BUFFER_CANT_GROW,
		ERR_BUFFER_ERROR,
		ERR_CANT_START_WRITE_BUFFER,
		ERR_CANT_WRITE_TO_BUFFER,
		ERR_PITCH_LUT_IS_NULL,
		ERR_MISSING_SPAT_SYS,
	};

	enum class ModuleCategory : i16_t {
		Generic = 0,
		Oscillator,
		Envelope,
		Amplifier,
		Filter,
		Mixer,
		Modulator,
		Utility
	};
	
	enum {
		RENDER_FLAG_START_WRITE_BUFFER = 0x1 << 0,
		RENDER_FLAG_NEEDS_PITCH_LUT = 0x1 << 1
	};

	
	enum {
		FLAG_HIDDEN = 0x1 << 0,
		FLAG_SELECTED = 0x1 << 1,
		FLAG_HIGHLIGTED = 0x1 << 2,
		FLAG_LOCKED = 0x1 << 3,
		FLAG_SOLO = 0x1 << 4,
		FLAG_MUTED = 0x1 << 5,
		FLAG_BYPASSED = 0x1 << 6,

		FLAG_OUTPUT_IS_AUDIO = 0x1 << 7,
		FLAG_OUTPUT_IS_CONTROL_VALUE = 0x1 << 8,
		FLAG_BIPOLAR = 0x1 << 9,
		
		FLAG_NORMALIZE_BEFORE_RENDER = 0x1 << 10,
		FLAG_FORCED_TRIGGER = 0x1 << 11,
		FLAG_FORCED_RENDER = 0x1 << 12,
		
		FLAG_CONNECTED = 0x1 << 13,
		FLAG_IN_NETWORK = 0x1 << 14,
		
		FLAG_HAS_OSCILLATOR = 0x1 << 15,
		FLAG_HAS_ENVELOPE = 0x1 << 16,
		
		FLAG_RENDERED = 0x1 << 17,
		FLAG_MUST_COMPUTE_MAX = 0x1 << 18,
		FLAG_LIMITED_LENGTH = 0x1 << 19,
		
		FLAG_MUST_VALIDATE = 0x1 << 20,
		FLAG_VALID = 0x1 << 21,
		
		FLAG_CIRCLE = 0x1 << 22,
		FLAG_CUSTOM_SHAPE = 0x1 << 23
	};
	

protected:
	GrModularSynth *mModularSynth = nullptr;
	GrView *mInstrumentView = nullptr;

	i32_t mUid = -1;				// Undefined
	GrString mName;
	i32_t mSampleRate = 44100;
	r32_t mTriggerVelocity = 1.0f;

	
	// Parameters

	GrFix *mParam = nullptr;
	i32_t mParamCount = 0;
    GrParamSetupData *_mParamSetupData = nullptr;
	

	// Connections

	i32_t mConnectorCount = 0;
    std::vector<GrSynthConnector> mConnectors;
	i32_t mConnectorHitIndex = -1;
	i32_t mConnectorEditIndex = -1;
	i32_t mInputCount = 0;
	i32_t mUsedInputCount = 0;
	i32_t mOutputCount = 0;
	GrSynthModule **mInputModules = nullptr;
	GrSynthModuleReader *mInputReaders = nullptr;
	GrSynthModuleReader **mUsedInputReaders = nullptr;

	ModuleCategory mCategory = ModuleCategory::Generic;
	
	GrFlags mFlags;

	i32_t mTriggerCount = 0;			// Counts how often the module has been triggered

	i32_t mReqLength = -1;				// Number of samples requested by childs
	i32_t mEnvLength = -1;				// Undefined
	i32_t mRenderLength = -1;			// How many samples the module must render

	i32_t mSampleCount = 0;				// Number of rendered samples
	i32_t mProcessSampleIndex = 0;

	
	i32_t mRenderErrCount = 0;
	GrLUT1 *mRenderPitchLUT = nullptr;

	
	gr_err_t _mValidationErrCode = Gr::ERR_NONE;
	
	gr_err_t _mErrCode = Gr::ERR_NONE;

	GrSignal *mBuffer = nullptr;
	i32_t mBufferCapacity = 0;
	i32_t mBufferGrowStep = 44100;
	r32_t *mBufferWritePtr = nullptr;
	r32_t mBufferMax = 0.0f;
	r32_t mControlValue = 0.0f;
	
	GrVec2d mPos = { 0.0, 0.0 };
	r32_t mWidth = 70.0f;
	r32_t mHeight = 70.0f;
	
	r32_t mConnectorRadius = 2.5f;
	r32_t mConnectorDistanceFactor = 1.0f;
	GrRGB mColor;
	
	GrRectd mViewRect;

	GrVec2d mRememberedPos;


	gr_time_t mRenderStartTime = 0;
	gr_time_t mRenderEndTime = 0;
	gr_time_t mRenderTotalTime = 0;
	

	GrSynthEditor *_mEditor = nullptr;


public:
	GrSynthModule(GrModularSynth *modularSynth) noexcept;
    virtual ~GrSynthModule() noexcept;
    

	virtual const char *className() const noexcept override { return "GrSynthModule"; }
	virtual const char *typeName() const noexcept { return "Module"; }
	virtual void setSampleRate(i32_t sampleRate) noexcept { mSampleRate = sampleRate; }
	

	// Flags
		
	bool hasFlag(u32_t flag) const noexcept { return mFlags.hasFlag(flag); }
	bool hasAllFlags(u32_t flags) const noexcept { return mFlags.hasAllFlags(flags); }
	bool setFlags(u32_t flags) noexcept { return mFlags.setFlags(flags); }
	bool removeFlags(u32_t flags) noexcept { return mFlags.removeFlags(flags); }

	
	bool isValid() noexcept { validate(); return hasFlag(FLAG_VALID); }
	void validate() noexcept {
		if (mustValidate()) {
			_mValidationErrCode = validateSpecific();
			if (_mValidationErrCode == Gr::ERR_NONE)
				setValid();
			removeMustValidate();
		}
	}
	virtual gr_err_t validateSpecific() noexcept { return Gr::ERR_NONE; }

	virtual void clearConnections() noexcept;
	virtual bool checkConnections() noexcept { return false; }
	
	void adjustRenderLength(i32_t length) noexcept {
		if ((length > 0 && mRenderLength < 0) || length > mRenderLength)
			mRenderLength = length;
	}

	
	bool isFirstTimeTrigger() const noexcept { return mTriggerCount == 0; }
	
	bool triggerInput(i32_t inputIndex, const GrMusicRenderNote *renderNote, i32_t length) noexcept;
	bool _trigger(const GrMusicRenderNote *renderNote, i32_t length) noexcept;
	virtual void triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept;

	virtual void initRenderValues(const GrMusicRenderNote *renderNote) noexcept {}


	// Input module related methods
	
	virtual bool inputShouldTrim(i32_t inputIndex) noexcept { return inputExists(inputIndex); }
	virtual bool inputShouldTrigger(i32_t inputIndex) noexcept { return inputExists(inputIndex); }
	virtual bool inputShouldRead(i32_t inputIndex) noexcept { return inputExists(inputIndex); }
	virtual bool inputIsModulationMode(i32_t inputIndex) noexcept { return false; }


	GrSynthModule *inputModuleAtIndex(i32_t inputIndex) noexcept {
		return inputExists(inputIndex) ? mInputModules[inputIndex] : nullptr;
	}

	bool inputExists(i32_t inputIndex) noexcept {
        if (mInputModules == nullptr || inputIndex < 0 || inputIndex >= mInputCount) {
            return false;
        }
		return mInputModules[inputIndex] != nullptr;
	}
	
	bool inputIsAudio(i32_t inputIndex) noexcept {
		if (inputExists(inputIndex)) {
			return mInputModules[inputIndex]->isAudioOutput();
		}
		return false;
	}

	bool inputIsEnvelope(i32_t inputIndex) noexcept {
		if (inputExists(inputIndex)) {
			return mInputModules[inputIndex]->isEnvelope();
		}
		return false;
	}

	void removeInput(i32_t inputIndex) noexcept {
		if (inputExists(inputIndex))
			mInputModules[inputIndex] = nullptr;
	}

	i32_t inputReqLength(i32_t inputIndex) noexcept {
		return inputExists(inputIndex) ? mInputModules[inputIndex]->reqLength() : 0;
	}
	
	i32_t inputEnvLength(i32_t inputIndex) noexcept {
		return inputExists(inputIndex) ? mInputModules[inputIndex]->envLength() : 0;
	}

	i32_t inputSampleCount(i32_t inputIndex) noexcept {
		return inputExists(inputIndex) ? mInputModules[inputIndex]->sampleCount() : 0;
	}
	
	r32_t inputControlValue(i32_t inputIndex) noexcept {
		return inputExists(inputIndex) ? mInputModules[inputIndex]->controlValue() : 1.0f;
	}
	
	GrSignal *inputBuffer(i32_t inputIndex) noexcept;
	r32_t *inputBufferPtr(i32_t inputIndex) noexcept;

	r32_t inputBufferScale(i32_t inputIndex) noexcept {
		return inputExists(inputIndex) ? mInputModules[inputIndex]->bufferScale() : 1.0f;
	}

	virtual i32_t trim(i32_t length) noexcept;
	i32_t trimInput(i32_t inputIndex, i32_t length) noexcept;

	void initInputReaders(const GrMusicRenderNote *renderNote);
	void resetInputReaders(const GrMusicRenderNote *renderNote);
	void readInputs() noexcept;
	inline r32_t inputValueFast(i32_t inputIndex) noexcept { return mInputReaders[inputIndex]._mValue; }

	virtual bool render(const GrMusicRenderNote *renderNote) noexcept { return false; }
	virtual bool shouldRender(const GrMusicRenderNote *renderNote) noexcept;
	r32_t controlValue() noexcept { return mControlValue; }
	
	virtual void checkRenderRequirements(const GrMusicRenderNote *renderNote, i32_t requestedLength, i32_t flags);
	
	virtual void renderDone() noexcept;
	virtual bool renderErrOccurred(gr_err_t errCode) noexcept {
		if (errCode != Gr::SUCCESS)
			mRenderErrCount++;
		return errCode != Gr::SUCCESS;
	}


	// Parameter
	
	void initParams(GrParamSetupData *data) noexcept;
	
	void resetParams() noexcept;
	virtual void resetSpecialParams() noexcept {}
	bool setParam(const char *name, const char *value) noexcept;
	void writeAllParams(GrFile *file);

	bool paramBool(i32_t index) const noexcept {
		return (mParam != nullptr && index >= 0 && index < mParamCount) ? (bool)mParam[index].int32() : false;
	}

	i32_t paramInt(i32_t index) const noexcept {
		return (mParam != nullptr && index >= 0 && index < mParamCount) ? mParam[index].int32() : 0;
	}

	r64_t paramReal(i32_t index) const noexcept {
		return (mParam != nullptr && index >= 0 && index < mParamCount) ? mParam[index].real64() : 0;
	}

	GrFix paramFix(i32_t index) const noexcept {
		return (mParam != nullptr && index >= 0 && index < mParamCount) ? mParam[index] : GrFix(0);
	}
	
	bool setParam(i32_t index, bool value) noexcept { return setParam(index, (i32_t)value); }

	bool setParam(i32_t index, i32_t value) noexcept {
		if (mParam != nullptr && index >= 0 && index < mParamCount) {
            GrParamSetupData *sud = &_mParamSetupData[index];
			i32_t min = sud->mMin.int32();
			i32_t max = sud->mMax.int32();
			if (mParam[index].setInt32(value < min ? min : (value > max ? max : value))) {
				instrumentChanged();
				return true;
			}
		}
		return false;
	}

	bool setParam(i32_t index, r64_t value) noexcept {
		if (mParam != nullptr && index >= 0 && index < mParamCount) {
            GrParamSetupData *sud = &_mParamSetupData[index];
			r64_t min = sud->mMin.real64();
			r64_t max = sud->mMax.real64();
			if (mParam[index].setReal64(value < min ? min : (value > max ? max : value))) {
				instrumentChanged();
				return true;
			}
		}
		return false;
	}

	bool setParam(i32_t index, const GrFix &value) noexcept {
		if (mParam != nullptr && index >= 0 && index < mParamCount) {
            GrParamSetupData *sud = &_mParamSetupData[index];
			GrFix min = sud->mMin;
			GrFix max = sud->mMax;
			if (mParam[index].set(value < min ? min : (value > max ? max : value))) {
				instrumentChanged();
				return true;
			}
		}
		return false;
	}


	// Connector
	
	void initConnectors(GrSynthConnectorSetupData *data) noexcept;
	
	i32_t connectorCount() const noexcept { return mConnectorCount; }
	i32_t inputCount() const noexcept { return mInputCount; }
	i32_t outputCount() const noexcept { return mOutputCount; }

    const GrSynthConnector *immutableConnectorPtrAtIndex(i32_t index) const noexcept {
        return index >= 0 && index < mConnectors.size() ? &mConnectors[index] : nullptr;
    }

    GrSynthConnector *connectorPtrAtIndex(i32_t index) noexcept {
        return index >= 0 && index < mConnectors.size() ? &mConnectors[index] : nullptr;
	}
	
    GrSynthConnector *hitConnector() noexcept {
        return connectorPtrAtIndex(mConnectorHitIndex);
    }

    const GrSynthConnector *immutableHitConnector() const noexcept {
		return immutableConnectorPtrAtIndex(mConnectorHitIndex);
	}


	bool hasConnector(i32_t index) const noexcept {
		return index >= 0 && index < mConnectors.size();
	}

    GrString connectorName(i32_t index) const noexcept {
        if (auto connector = immutableConnectorPtrAtIndex(index)) {
            return connector->mName;
        }
		else
            return GrString::emptyString();
	}

	
    GrVec2d connectorPos(i32_t connectorIndex) const noexcept {
        GrVec2d pos;
        if (auto connector = immutableConnectorPtrAtIndex(connectorIndex)) {
            pos = connector->mPos + mPos;
        }
        return pos;
    }

    GrVec2d connectorPos(const GrSynthConnector *connector) const noexcept {
        GrVec2d pos;
		if (connector != nullptr) {
			pos = connector->mPos + mPos;
		}
		return pos;
	}
		
		
	GrVec2d hitConnectorPos() const noexcept {
		return connectorPos(mConnectorHitIndex);
	}


	GrVec2d connectorDirection(i32_t index) const noexcept {
		return hasConnector(index) ? immutableConnectorPtrAtIndex(index)->mWireDirection : GrVec2d();
	}

		
		
	bool connectorIsInput(i32_t index) const noexcept {
        return hasConnector(index) ? immutableConnectorPtrAtIndex(index)->isInput() : false;
	}

    bool connectorIsAudioInput(i32_t index) const noexcept {
        return hasConnector(index) ? immutableConnectorPtrAtIndex(index)->isAudioInput() : false;
	}

	bool connectorIsModifierInput(i32_t index) const noexcept {
        return hasConnector(index) ? immutableConnectorPtrAtIndex(index)->isModifierInput() : false;
	}
	

	GrSynthModule *connectedInputModule(i32_t index) const noexcept {
        return hasConnector(index) ? immutableConnectorPtrAtIndex(index)->mInputModule : nullptr;
	}


	GrSynthModule *connect(i32_t index, bool checkOscillator = false) noexcept {
		GrSynthModule *module = connectedInputModule(index);
		if (module) {
			module->checkConnections();
			if (checkOscillator) {
				if (module->hasOscillator() || module->isOscillator())
					setHasOscillator(true);
			}
				
		}
		mInputModules[index] = module;
		return module;
	}
		
		
	bool isConnector(void *ptr) noexcept;


	i32_t connectorHitIndex() const noexcept { return mConnectorHitIndex; }
	void setConnectorHitIndex(i32_t index) noexcept { mConnectorHitIndex = index; }
	void resetConnectorHitIndex() noexcept { mConnectorHitIndex = -1; }

	i32_t connectorEditIndex() const noexcept { return mConnectorEditIndex; }
	void setConnectorEditIndex(i32_t index) noexcept { mConnectorEditIndex = index; }
	void resetConnectorEditIndex() noexcept { mConnectorEditIndex = -1; }
	GrSynthConnector *editConnector() noexcept {
		mConnectorEditIndex = mConnectorHitIndex;
		return connectorPtrAtIndex(mConnectorEditIndex);
	}

    i32_t connectorIndexByName(const GrString &name) const noexcept;
    
    
	//

	GrModularSynth *modularSynth() const noexcept { return mModularSynth; }
	GrAudioSpatSys *spatSys() noexcept {
		return mModularSynth ? mModularSynth->getSpatSys() : nullptr;
	}
	
	i32_t uid() const noexcept { return mUid; }
    GrString name() const noexcept { return mName; }
    const char* nameUtf8() const noexcept { return mName.utf8(); }
	i32_t sampleRate() const noexcept { return mSampleRate; }
	gr_err_t errCode() const noexcept { return _mErrCode; }
	i32_t sampleCount() const noexcept { return mSampleCount; }
	GrSignal *buffer() const noexcept { return mBuffer; }
	size_t bufferSize() const noexcept;
    GrVec2d pos() const noexcept { return mPos; }
    r32_t minX() const noexcept { return mPos.mX - mWidth / 2; }
    r32_t minY() const noexcept { return mPos.mY - mHeight / 2; }
    r32_t maxX() const noexcept { return mPos.mX + mWidth / 2; }
    r32_t maxY() const noexcept { return mPos.mY + mHeight / 2; }
    r32_t width() const noexcept { return mWidth; }
	r32_t height() const noexcept { return mHeight; }
	GrRectd rect() const noexcept {
		return GrRectd(mPos.mX - mWidth / 2, mPos.mY - mHeight / 2, mWidth, mHeight);
	}
	

	i32_t reqLength() const noexcept { return mReqLength; }
	void setReqLength(i32_t length) noexcept { mReqLength = length; }
	void adjustReqLength(i32_t length) noexcept {
		if (length > mReqLength)
			mReqLength = length;
	}

	
	i32_t envLength() const noexcept { return mEnvLength; }
	
	
	bool hasInputHit() const noexcept { return mConnectorHitIndex >= 0 && connectorIsInput(mConnectorHitIndex); }

	GrRGB color() const noexcept { return mColor; }
    void setColor(const GrRGB &color) { mColor = color; }
	void setColor(u8_t r, u8_t g, u8_t b) { mColor.setUInt8(r, g, b); }
	
	r32_t triggerVelocity() const noexcept { return mTriggerVelocity; }
	
	r32_t bufferMax() noexcept;

	r32_t bufferScale() noexcept {
		mBufferMax = bufferMax();
		return mBufferMax < 1.0f ? 1.0f : 1.0f / mBufferMax;
	}


	bool isForcedRender() const noexcept { return mFlags.hasFlag(FLAG_FORCED_RENDER); }
	
	bool isBypassed() const noexcept { return hasFlag(FLAG_BYPASSED); }
	void setBypassed(bool flag) noexcept { if (setFlags(FLAG_BYPASSED)) instrumentChanged(); }
	
	bool isVisible() const noexcept { return !hasFlag(FLAG_HIDDEN); }
	void hide() noexcept { setFlags(FLAG_HIDDEN); }
	void show() noexcept { removeFlags(FLAG_HIDDEN); }

	bool isSelected() const noexcept { return hasFlag(FLAG_SELECTED); }
	void select() noexcept { setFlags(FLAG_SELECTED); }
	void deselect() noexcept { removeFlags(FLAG_SELECTED); }

	bool isHighlighted() const noexcept { return hasFlag(FLAG_HIGHLIGTED); }
	void highlight() noexcept { setFlags(FLAG_HIGHLIGTED); }
	void dehighlight() noexcept { removeFlags(FLAG_HIGHLIGTED); }

	bool isLocked() const noexcept { return hasFlag(FLAG_LOCKED); }
	void lock() noexcept { setFlags(FLAG_LOCKED); }
	void unlock() noexcept { removeFlags(FLAG_LOCKED); }

	bool isMuted() const noexcept { return hasFlag(FLAG_MUTED); }
	void mute() noexcept { setFlags(FLAG_MUTED); }
	void unmute() noexcept { removeFlags(FLAG_MUTED); }

	bool isConnected() const noexcept { return hasFlag(FLAG_CONNECTED); }
	void setConnected() noexcept { setFlags(FLAG_CONNECTED); }
	void removeConnected() noexcept { removeFlags(FLAG_CONNECTED); }

	bool isUsedInNetwork() const noexcept { return hasFlag(FLAG_IN_NETWORK); }
	void setUsedInNetwork() noexcept { setFlags(FLAG_IN_NETWORK); }
	void removeUsedInNetwork() noexcept { removeFlags(FLAG_IN_NETWORK); }
	
	bool isAudioOutput() const noexcept { return hasFlag(FLAG_OUTPUT_IS_AUDIO); }
	bool isControlValueOutput() const noexcept { return hasFlag(FLAG_OUTPUT_IS_CONTROL_VALUE); }
	bool isBipolar() const noexcept { return hasFlag(FLAG_BIPOLAR); }

	bool hasOscillator() const noexcept { return hasFlag(FLAG_HAS_OSCILLATOR); }
	void setHasOscillator(bool state) noexcept { mFlags.changeFlags(FLAG_HAS_OSCILLATOR, state); }
	void setHasOscillator() noexcept { setFlags(FLAG_HAS_OSCILLATOR); }
	void removeHasOscillator() noexcept { removeFlags(FLAG_HAS_OSCILLATOR); }

	bool hasEnvelope() const noexcept { return hasFlag(FLAG_HAS_ENVELOPE); }		// TODO:!!!!! evt. raus!
	void setHasEnvelope(bool state) noexcept { mFlags.changeFlags(FLAG_HAS_ENVELOPE, state); }	// TODO:!!!!! evt. raus!
	void setHasEnvelope() noexcept { setFlags(FLAG_HAS_ENVELOPE); }	// TODO:!!!!! evt. raus!
	void removeHasEnvelope() noexcept { removeFlags(FLAG_HAS_ENVELOPE); }	// TODO:!!!!! evt. raus!

	bool isRendered() const noexcept { return hasFlag(FLAG_RENDERED); }
	bool setRendered() noexcept { return setFlags(FLAG_RENDERED); }
	bool removeRendered() noexcept { return removeFlags(FLAG_RENDERED); }

	bool isLimitedLength() const noexcept { return hasFlag(FLAG_LIMITED_LENGTH); }

	bool mustValidate() const noexcept { return hasFlag(FLAG_MUST_VALIDATE); }
	bool setMustValidate() noexcept { return setFlags(FLAG_MUST_VALIDATE); }
	bool removeMustValidate() noexcept { return removeFlags(FLAG_MUST_VALIDATE); }
	
	bool setValid() noexcept { return setFlags(FLAG_VALID); }
	bool removeValid() noexcept { return removeFlags(FLAG_VALID); }


	//
	
	bool setBool(bool &var, bool value) noexcept {
		if (Gr::setBool(var, value)) {
			instrumentChanged();
			return true;
		}
		return false;
	}
	
	bool setInt32(i32_t &var, i32_t value) noexcept {
		if (Gr::setInt32(var, value)) {
			instrumentChanged();
			return true;
		}
		return false;
	}

	bool setReal32(r32_t &var, r32_t value) noexcept {
		if (Gr::setReal32(var, value)) {
			instrumentChanged();
			return true;
		}
		return false;
	}

	bool setFix(GrFix &var, GrFix value) noexcept {
		if (var.set(value)) {
			instrumentChanged();
			return true;
		}
		return false;
	}

	bool setFixVec2(GrFixVec2 &vec, GrFixVec2 value) noexcept {
		if (vec.set(value)) {
			instrumentChanged();
			return true;
		}
		return false;
	}

	
	//

	virtual bool isMainMixer() const noexcept { return false; }
	bool isMixer() const noexcept { return mCategory == ModuleCategory::Mixer; }
	bool isOscillator() const noexcept { return mCategory == ModuleCategory::Oscillator; }
	bool isEnvelope() const noexcept { return mCategory == ModuleCategory::Envelope; }
	bool isAmplifier() const noexcept { return mCategory == ModuleCategory::Amplifier; }
	bool isFilter() const noexcept { return mCategory == ModuleCategory::Filter; }
	void setCategory(ModuleCategory category) noexcept { mCategory = category; }

	bool hasErr() const noexcept { return _mErrCode != Gr::ERR_NONE; }

		
	i32_t sampleCountFromSeconds(r32_t seconds) const noexcept {
		i32_t sampleCount = (i32_t)((r64_t)mSampleRate * seconds);
		return GR_MAX(sampleCount, 0);
	}

		
	void setInstrumentView(GrView *view) noexcept { mInstrumentView = view; }
	GrView *instrumentView() noexcept { return mInstrumentView; }
	
	void setUID(i32_t uid) noexcept { mUid = uid; }

		
    void setName(const GrString &name) noexcept { mName = name; }
	void connect(i32_t index, GrSynthModule *module, GrSynthWire *wire) noexcept;

	void hideOutputs() noexcept;

	void setPos(const GrVec2d pos) noexcept { mPos = pos; }
    void setMinX(r64_t minX) noexcept { mPos.mX = minX + mWidth / 2; }
    void setMinY(r64_t minY) noexcept { mPos.mY = minY + mHeight / 2; }

	void startRenderStatistics() noexcept { mRenderTotalTime = 0; }

	void instrumentChanged() noexcept;

	void rememberPos() noexcept { mRememberedPos = mPos; }
		
	bool checkBuffer(i32_t capacity, i32_t channelCount = 1) noexcept;

	void resetRender() noexcept {
		
		removeRendered();
		
		mTriggerCount = 0;

		mReqLength = -1;
		mRenderLength = -1;
		mEnvLength = -1;

		setFlags(FLAG_LIMITED_LENGTH);
		mSampleCount = 0;
	}
			
	bool startWriteToBuffer() noexcept;
	bool setWritePosition(i32_t pos) noexcept;
	bool writeToBuffer(r32_t value) noexcept;
	bool add(const GrSignal *src, i32_t offset, i32_t length, r32_t level) noexcept;
	bool add(const GrSignal *src, const GrPos &samplePos, i32_t length, r32_t level) noexcept;
	bool mixBuffer(GrSynthModule *module, r32_t level);
		
	void fadeIn(r32_t seconds) noexcept;
	void fadeOut(r32_t seconds) noexcept;


	r32_t effectiveAmount(r32_t amount, r32_t velocity, bool inverted) const noexcept;


	// UI

	virtual void updateDimensions() noexcept {}
	void draw(GrModularSynthView *view, GrGraphicContext &gc, bool highlightMode) noexcept;
	virtual void drawSpecific(GrModularSynthView *view, GrGraphicContext &gc, bool highlightMode) noexcept {}
		
	r32_t drawAlpha(bool highlightMode) const noexcept;


	bool hit(const GrVec2d &pos, r32_t tolerance) const noexcept;
	bool hit(const GrRectd &rect) const noexcept;

	bool hitConnector(const GrVec2d &pos, r32_t tolerance, i32_t ioMask) noexcept;

	bool hitInputConnector(const GrVec2d &pos, r32_t tolerance) noexcept {
		return hitConnector(pos, tolerance, GrSynthConnector::INPUT_MASK);
	}

	bool hitOutputConnector(const GrVec2d &pos, r32_t tolerance) noexcept {
		return hitConnector(pos, tolerance, GrSynthConnector::OUTPUT_MASK);
	}

	bool hitInputConnector(const GrVec2d &pos, r32_t tolerance, const GrSynthModule *sourceModule) noexcept {
		if (sourceModule) {

			if (auto sourceConnector = sourceModule->immutableHitConnector()) {
				return hitConnector(pos, tolerance, sourceConnector->destinationMask());
			}
		}

		return false;
	}


	void drag(const GrVec2d &delta) noexcept;

	void setEditor(GrSynthEditor *editor) noexcept { _mEditor = editor; }

	GrView *editorView() noexcept;

	
	virtual void emptyingEditor() const noexcept {}
	



	//
		
	virtual void saveData(GrFile *file);
	virtual void saveSpecificData(GrFile *file) {}
    virtual void readData(GrFile *file) noexcept {}
	virtual void readConnector(GrFile *file);
    
    virtual gr_err_t fileReaderSetValue(GrFileReader *reader) noexcept override;
    virtual gr_err_t fileReaderNewObject(GrFileReader *reader) noexcept override;
    
    virtual gr_err_t fileReaderSetCustomValue(GrFileReader *reader) noexcept { return Gr::SUCCESS; }
    
    
    // Comparison functions

    static bool compareMinX(const GrSynthModule *m1, const GrSynthModule *m2) {
        return m1->minX() < m2->minX();
    }
};



#endif
