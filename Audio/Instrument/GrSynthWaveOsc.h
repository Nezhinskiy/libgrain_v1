//
//  GrSynthWaveOsc.h
//  GrLib
//
//  Created by Roald Christesen on 25.07.16.
//

#ifndef __GrSynthWaveOsc_h__
#define __GrSynthWaveOsc_h__

#include "GrSynthModule.h"
#include "GrWave.h"
#include "Gr.h"
#include "GrFix.h"



class GrSynthWaveOsc : public GrSynthModule {
	
public:
	enum {
		MAX_WAVE_COUNT = 32,
		MAX_WAVETABLE_SIZE = 128,

		MIN_PITCH = 0,
		MAX_PITCH = 127,
		PITCH_COUNT = 128,
	};
	
	enum class LoopMode : i16_t {
		None = 0,
		Forward,
		Backward,
		Both,
		Random,
		Last = Random
	};
	
	enum {
		ERR_INVALID = Gr::ERR_SPECIFIC,
		ERR_NO_WAVES,
		ERR_WAVE_TABLE_INCOMPLETE,
		ERR_WAVE_TABLE_INDEX_ERROR,
		ERR_NO_WAVE_DATA,
		ERR_LOOP_ERROR,
		ERR_ATTACK_ERROR
	};
	
	enum {
		CONNECTOR_FM = 0,
		CONNECTOR_SIGNAL
	};

	enum {
		PARAM_TRANSPOSE_SWITCH = 0,
		PARAM_TRANSPOSE,
		PARAM_TUNE_SWITCH,
		PARAM_TUNE,
		PARAM_RANDOM_SWITCH,
		PARAM_RANDOM,
		PARAM_PITCH_SCALE_SWITCH,
		PARAM_PITCH_SCALE,
		PARAM_PITCH_SCALE_PIVOT,
		PARAM_ANALOG_SWITCH,
		PARAM_ANALOG_RATE,
		PARAM_ANALOG_AMOUNT
	};

	
	
protected:
	
	//
	
	GrWave *mWavePtr[MAX_WAVE_COUNT];				// Pointers to the waveforms
	i32_t mWaveCount = 0;
	
	i32_t mWaveTableSize = 0;
	i32_t mWaveTableIndices[MAX_WAVETABLE_SIZE];
	r32_t mWaveTableDurations[MAX_WAVETABLE_SIZE];		// Millisecond
	i32_t mLoopStartIndex = 0;
	i32_t mAttackEndIndex = 0;
	LoopMode mLoopMode = LoopMode::None;
	
	i32_t mIndexA = 0;
	i32_t mIndexB = 0;
	GrWave *mWaveA = nullptr;
	GrWave *mWaveB = nullptr;
	bool mWaveAFlag = false;
	bool mWaveBFlag = false;
	r32_t mSampleA = 0.0f;
	r32_t mSampleB = 0.0f;
	bool mHoldWave = false;
	i32_t mWaveLength = 0;
	i32_t mWaveCountDown = 0;

	r32_t mCurrentValue = 0.0f;
	
	r32_t mAnalogDelta = 0.0f;
	r32_t mAnalogMinDelta = 0.0f;
	r32_t mAnalogMaxDelta = 0.0;
	r32_t mAnalogStep = 0.00002f;
	i32_t mAnalogCountDown = 0;
	
	GrWaveLookUpInfo mWaveLookUpInfo;
	
	GrSynthModule *_inFM = nullptr;
	
	static GrSynthConnectorSetupData gConnectorSetupData[];
	static GrParamSetupData gParamSetupData[];
	static GrSynthEditor *gEditor;

	
public:
	GrSynthWaveOsc(GrModularSynth *modularSynth, i32_t resolution, i32_t waveCount) noexcept;
	virtual ~GrSynthWaveOsc() noexcept;

	virtual const char *className() const noexcept override { return "GrSynthWaveOsc"; }
	virtual const char *typeName() const noexcept override { return "WavetableOSC"; }
	
	
	// Parameter getters
	
	bool getTransposeSwitch() noexcept { return paramBool(PARAM_TRANSPOSE_SWITCH); }
	GrFix getTranspose() noexcept { return paramFix(PARAM_TRANSPOSE); }
	bool getTuneSwitch() noexcept { return paramBool(PARAM_TUNE_SWITCH); }
	GrFix getTune() noexcept { return paramFix(PARAM_TUNE); }
	bool getRandomSwitch() noexcept { return paramBool(PARAM_RANDOM_SWITCH); }
	GrFix getRandom() noexcept { return paramFix(PARAM_RANDOM); }
	bool getPitchScaleSwitch() noexcept { return paramBool(PARAM_PITCH_SCALE_SWITCH); }
	GrFix getPitchScale() noexcept { return paramFix(PARAM_PITCH_SCALE); }
	GrFix getPitchScalePivot() noexcept { return paramFix(PARAM_PITCH_SCALE_PIVOT); }
	bool getAnalogSwitch() noexcept { return paramBool(PARAM_ANALOG_SWITCH); }
	GrFix getAnalogRate() noexcept { return paramFix(PARAM_ANALOG_RATE); }
	GrFix getAnalogAmount() noexcept { return paramFix(PARAM_ANALOG_AMOUNT); }


	bool setTranspose(GrFix &value) noexcept { return setParam(PARAM_TRANSPOSE, value); }
	bool setTune(GrFix &value) noexcept { return setParam(PARAM_TUNE, value); }
	bool setRandom(GrFix &value) noexcept { return setParam(PARAM_RANDOM, value); }

	
	//
	
	const char *getLoopModeName() const noexcept;
	GrWave *getWave(i32_t index) const noexcept;
	i32_t getSegmentLength(i32_t index) const noexcept;
	
	//
	
	void setWaveA(i32_t index) noexcept;
	void setWaveB(i32_t index) noexcept;
	void lookUpA() noexcept;
	void lookUpB() noexcept;

	
	//

	virtual gr_err_t validateSpecific() noexcept override;

	virtual void clearConnections() noexcept override;
	virtual bool checkConnections() noexcept override;
	virtual void triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept override;
	virtual i32_t trim(i32_t length) noexcept override;
	virtual bool render(const GrMusicRenderNote *renderNote) noexcept override;

	virtual void saveSpecificData(GrFile *file) override;
//	virtual void readData(GrFile *file) noexcept override;

	void drawSpecific(GrModularSynthView *view, GrGraphicContext &gc, bool highlightMode) noexcept override;

	//
	
	

	void setLoopMode(LoopMode loopMode) noexcept { mLoopMode = loopMode; }
	void setLoopStartIndex(i32_t index) noexcept {
		mLoopStartIndex = Gr::clampInt32(index, 0, mWaveTableSize - 1);
	}

	void setAttackEndIndex(i32_t index) noexcept {
		mAttackEndIndex = Gr::clampInt32(index, 0, mWaveTableSize - 1);
	}

	i32_t addWaveTableSegment(i32_t waveIndex, r32_t duration) noexcept;
	bool setWaveTableSegment(i32_t segmentIndex, i32_t waveIndex, r32_t duration) noexcept;

	gr_err_t addWave(i32_t resolution, i32_t *outIndex = nullptr) noexcept;
	gr_err_t addWaves(i32_t resolution, i32_t count) noexcept;
	
	void _analogInit() noexcept;
	void _analog() noexcept;
	void _analogRandom() noexcept;
};



#endif
