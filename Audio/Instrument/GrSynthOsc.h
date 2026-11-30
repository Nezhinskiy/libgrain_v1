//
//  GrSynthOsc.h
//  GrLib
//
//  Created by Roald Christesen on 25.09.16.
//

#ifndef __GrSynthOsc_h__
#define __GrSynthOsc_h__

#include "GrSynthModule.h"
#include "GrWave.h"
#include "Gr.h"



class GrSynthOsc : public GrSynthModule {
	
public:
	enum {
		WAVE_SINE = 0,			// Perfect sine wave (rendered by sin function)
		WAVE_TRIANGLE,
		WAVE_SAW,
		WAVE_SQUARE,
		WAVE_SAWSQUARE,
		WAVE_SOFT_SAW_12DB,
		WAVE_SOFT_SAW_24DB,
		WAVE_SOFT_SQUARE_12DB,
		WAVE_SOFT_SQUARE_24DB,
		WAVE_PULSE_2,
		WAVE_PULSE_5,
		WAVE_PULSE_10,
		WAVE_PULSE_20,
		WAVE_PULSE_30,
		WAVE_PULSE_40,
		WAVE_RECTIFIED_SINE,
		WAVE_ABSOLUTE_SINE,
		WAVE_ALTERNATING_SINE,
		WAVE_CAMEL_SINE,
		WAVE_NUCLEUS,
		WAVE_FIBONACCI,
		WAVE_CUSTOM,
		WAVE_COUNT,
		WAVE_FIRST = 0,
		WAVE_LAST = WAVE_COUNT - 1,

		PITCH_MOD_COUNT = 2
	};
	
	enum {
		WAVE_RESOLUTION = 4096,
		BASE_PITCH = 10,
		HIGHEST_PITCH = 127,
		PITCH_STEP = 1
	};
	
	enum {
		DRIVE_OFF = 0,
		DRIVE_1,
		DRIVE_2
	};
    
    // Module inputs and outputs
	
	enum {
		CIN_PITCH_1 = 0,
		CIN_PITCH_2,
		CIN_PHASE,
		CIN_WAVE_SHAPE,
		CIN_AMP,
		CIN_DRIVE,
        CIN_FEEDBACK,
		COUT_AUDIO
	};
	
    // Module parameters

    enum {
		PARAM_WAVE = 0,
		PARAM_PHASE_SWITCH,
		PARAM_PHASE,
		PARAM_PHASE_RANDOM,
		PARAM_TRANSPOSE_SWITCH,
		PARAM_TRANSPOSE,
		PARAM_TUNE_SWITCH,
		PARAM_TUNE,
		PARAM_RANDOM_SWITCH,
		PARAM_RANDOM,
		PARAM_PITCH_SCALE_SWITCH,
		PARAM_PITCH_SCALE,
		PARAM_PITCH_SCALE_PIVOT,
		PARAM_MOD1_SWITCH,
		PARAM_MOD1_AMOUNT,
		PARAM_MOD2_SWITCH,
		PARAM_MOD2_AMOUNT,
		PARAM_WAVE_MOD_SWITCH,
		PARAM_WAVE_MOD_AMOUNT,
		PARAM_WAVE_MOD_SPAN,
		PARAM_INVERT_WAVE,
		PARAM_INVERT_POLARITY,
		PARAM_TUNE_BEAT,
		PARAM_HARD_ATTACK,
		PARAM_HARMONIC,
		PARAM_DRIVE_MODE,
		PARAM_DRIVE_AMOUNT,
		PARAM_BIT_DEPTH_SWITCH,
		PARAM_BIT_DEPTH,
		PARAM_MULTI_SWITCH,
		PARAM_MULTI_COUNT,
		PARAM_DISTRIBUTION,
		PARAM_DISTRIBUTION_POW,
        PARAM_FEEDBACK_AMOUNT,
        PARAM_FEEDBACK_DELAY
	};
	

protected:
	static GrSynthConnectorSetupData gConnectorSetupData[];
	static GrParamSetupData gParamSetupData[];
	static GrSynthEditor *gEditor;

	static bool gWavesInitialized;
	static GrWave *gWaves[WAVE_COUNT];
	GrWave *mCustomWave = nullptr;
    
    r32_t _mFeedbackSample = 0.0f;

public:
	GrSynthOsc(GrModularSynth *modularSynth) noexcept;
	virtual ~GrSynthOsc() noexcept;

	virtual const char *className() const noexcept override { return "GrSynthOsc"; }
	virtual const char *typeName() const noexcept override { return "OSC"; }

	static GrParamSetupData *getParamSetupData(i32_t index) noexcept { return &gParamSetupData[index]; }


	// Parameter getters

	i32_t getWaveIndex() noexcept { return paramInt(PARAM_WAVE); }
	bool getTransposeSwitch() noexcept { return paramBool(PARAM_TRANSPOSE_SWITCH); }
	i32_t getTranspose() noexcept { return paramInt(PARAM_TRANSPOSE); }
	bool getTuneSwitch() noexcept { return paramBool(PARAM_TUNE_SWITCH); }
	GrFix getTune() noexcept { return paramFix(PARAM_TUNE); }
	bool getRandomSwitch() noexcept { return paramBool(PARAM_RANDOM_SWITCH); }
	GrFix getRandom() noexcept { return paramFix(PARAM_RANDOM); }
	bool getPitchScaleSwitch() noexcept { return paramBool(PARAM_PITCH_SCALE_SWITCH); }
	GrFix getPitchScale() noexcept { return paramFix(PARAM_PITCH_SCALE); }
	GrFix getPitchScalePivot() noexcept { return paramFix(PARAM_PITCH_SCALE_PIVOT); }
	bool getPhaseSwitch() noexcept { return paramBool(PARAM_PHASE_SWITCH); }
	GrFix getPhase() noexcept { return paramFix(PARAM_PHASE); }
	GrFix getPhaseRandom() noexcept { return paramFix(PARAM_PHASE_RANDOM); }
	bool getMod1Switch() noexcept { return paramBool(PARAM_MOD1_SWITCH); }
	GrFix getMod1Amount() noexcept { return paramFix(PARAM_MOD1_AMOUNT); }
	bool getMod2Switch() noexcept { return paramBool(PARAM_MOD2_SWITCH); }
	GrFix getMod2Amount() noexcept { return paramFix(PARAM_MOD2_AMOUNT); }
	bool getWaveModSwitch() noexcept { return paramBool(PARAM_WAVE_MOD_SWITCH); }
	GrFix getWaveModAmount() noexcept { return paramFix(PARAM_WAVE_MOD_AMOUNT); }
	GrFix getWaveModSpan() noexcept { return paramFix(PARAM_WAVE_MOD_SPAN); }
	bool getInvertWave() noexcept { return paramBool(PARAM_INVERT_WAVE); }
	bool getInvertPolarity() noexcept { return paramBool(PARAM_INVERT_POLARITY); }
	bool getTuneBeat() noexcept { return paramBool(PARAM_TUNE_BEAT); }
	bool getHardAttack() noexcept { return paramBool(PARAM_HARD_ATTACK); }
	GrFix getHarmonic() noexcept { return paramFix(PARAM_HARMONIC); }
	i32_t getDriveMode() noexcept { return paramInt(PARAM_DRIVE_MODE); }
	GrFix getDriveAmount() noexcept { return paramFix(PARAM_DRIVE_AMOUNT); }
	bool getBitDepthSwitch() noexcept { return paramBool(PARAM_BIT_DEPTH_SWITCH); }
	i32_t getBitDepth() noexcept { return paramInt(PARAM_BIT_DEPTH); }
	bool getMultiSwitch() noexcept { return paramBool(PARAM_MULTI_SWITCH); }
	i32_t getMultiCount() noexcept { return paramInt(PARAM_MULTI_COUNT); }
	GrFix getDistribution() noexcept { return paramFix(PARAM_DISTRIBUTION); }
	GrFix getDistributionPow() noexcept { return paramFix(PARAM_DISTRIBUTION_POW); }
    GrFix getFeedbackAmount() noexcept { return paramFix(PARAM_FEEDBACK_AMOUNT); }
    GrFix getFeedbackDelay() noexcept { return paramFix(PARAM_FEEDBACK_DELAY); }


	// Parameter setters

	bool setWaveIndex(i32_t value) noexcept { return setParam(PARAM_WAVE, value); }
	bool setTransposeSwitch(bool value) noexcept { return setParam(PARAM_TRANSPOSE_SWITCH, value); }
	bool setTranspose(i32_t value) noexcept { return setParam(PARAM_TRANSPOSE, value); }
	bool setTuneSwitch(bool value) noexcept { return setParam(PARAM_TUNE_SWITCH, value); }
	bool setTune(GrFix &value) noexcept { return setParam(PARAM_TUNE, value); }
	bool setRandomSwitch(bool value) noexcept { return setParam(PARAM_RANDOM_SWITCH, value); }
	bool setRandom(GrFix &value) noexcept { return setParam(PARAM_RANDOM, value); }
	bool setPitchScaleSwitch(bool value) noexcept { return setParam(PARAM_PITCH_SCALE_SWITCH, value); }
	bool setPitchScale(GrFix &value) noexcept { return setParam(PARAM_PITCH_SCALE, value); }
	bool setPitchScalePivot(GrFix &value) noexcept { return setParam(PARAM_PITCH_SCALE_PIVOT, value); }
	bool setPhaseSwitch(bool value) noexcept { return setParam(PARAM_PHASE_SWITCH, value); }
	bool setPhase(GrFix &value) noexcept { return setParam(PARAM_PHASE, value); }
	bool setPhaseRandom(GrFix &value) noexcept { return setParam(PARAM_PHASE_RANDOM, value); }
	bool setMod1Switch(bool value) noexcept { return setParam(PARAM_MOD1_SWITCH, value); }
	bool setMod1Amount(GrFix &value) noexcept { return setParam(PARAM_MOD1_AMOUNT, value); }
	bool setMod2Switch(bool value) noexcept { return setParam(PARAM_MOD2_SWITCH, value); }
	bool setMod2Amount(GrFix &value) noexcept { return setParam(PARAM_MOD2_AMOUNT, value); }
	bool setWaveModSwitch(bool value) noexcept { return setParam(PARAM_WAVE_MOD_SWITCH, value); }
	bool setWaveModAmount(GrFix &value) noexcept { return setParam(PARAM_WAVE_MOD_AMOUNT, value); }
	bool setWaveModSpan(GrFix &value) noexcept { return setParam(PARAM_WAVE_MOD_SPAN, value); }
	bool setInvertWave(bool value) noexcept { return setParam(PARAM_INVERT_WAVE, value); }
	bool setInvertPolarity(bool value) noexcept { return setParam(PARAM_INVERT_POLARITY, value); }
	bool setTuneBeat(bool value) noexcept { return setParam(PARAM_TUNE_BEAT, value); }
	bool setHardAttack(bool value) noexcept { return setParam(PARAM_HARD_ATTACK, value); }
	bool setHarmonic(GrFix &value) noexcept { return setParam(PARAM_HARMONIC, value); }
	bool setDriveMode(i32_t value) noexcept { return setParam(PARAM_DRIVE_MODE, value); }
	bool setDriveAmount(GrFix &value) noexcept { return setParam(PARAM_DRIVE_AMOUNT, value); }
	bool setBitDepthSwitch(bool value) noexcept { return setParam(PARAM_BIT_DEPTH_SWITCH, value); }
	bool setBitDepth(i32_t value) noexcept { return setParam(PARAM_BIT_DEPTH, value); }
	bool setMultiSwitch(bool value) noexcept { return setParam(PARAM_MULTI_SWITCH, value); }
	bool setMultiCount(i32_t value) noexcept { return setParam(PARAM_MULTI_COUNT, value); }
	bool setDistribution(GrFix &value) noexcept { return setParam(PARAM_DISTRIBUTION, value); }
	bool setDistributionPow(GrFix &value) noexcept { return setParam(PARAM_DISTRIBUTION_POW, value); }
    bool setFeedbackAmount(GrFix &value) noexcept { return setParam(PARAM_FEEDBACK_AMOUNT, value); }
    bool setFeedbackDelay(GrFix &value) noexcept { return setParam(PARAM_FEEDBACK_DELAY, value); }

	
	GrWave *getWave() noexcept {
		i32_t waveIndex = getWaveIndex();
		return waveIndex == WAVE_CUSTOM ? mCustomWave : gWaves[waveIndex];
	}



	void loadWaveformFromFile(const GrString &filePath) noexcept;
		
	//


	virtual gr_err_t validateSpecific() noexcept override;
	virtual bool inputShouldTrim(i32_t inputIndex) noexcept override;
	virtual bool inputShouldRead(i32_t inputIndex) noexcept override;

	virtual void clearConnections() noexcept override;
	virtual bool checkConnections() noexcept override;
	virtual void initRenderValues(const GrMusicRenderNote *renderNote) noexcept override;
//	virtual i32_t trim(i32_t length) noexcept override;
	virtual bool render(const GrMusicRenderNote *renderNote) noexcept override;

	virtual void saveSpecificData(GrFile *file) override;
//	virtual void readData(GrFile *file) noexcept override;


	virtual void drawSpecific(GrModularSynthView *view, GrGraphicContext &gc, bool highlightMode) noexcept override;
    
    virtual gr_err_t fileReaderSetValue(GrFileReader *reader) noexcept override;
};



#endif
