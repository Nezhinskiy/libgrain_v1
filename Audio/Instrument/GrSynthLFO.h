//
//  GrSynthLFO.h
//  GrLib
//
//  Created by Roald Christesen on 12.12.16.
//

#ifndef __GrSynthLFO_h__
#define __GrSynthLFO_h__

#include "GrSynthModule.h"
#include "GrWave.h"
#include "Gr.h"



class GrFilterButterworth;



class GrSynthLFO : public GrSynthModule {
	
public:

	enum {
		CIN_FREQ = 0,
		CIN_AMP,
		COUT,
		
		CIN_COUNT = 2
	};
	
	enum {
		WAVE_SINE = 0,			// Sine wave (computed by sin function)
		WAVE_TRIANGLE,
		WAVE_SAW,
		WAVE_SAW_UP,
		WAVE_SQUARE,
		WAVE_SH,
		WAVE_COUNT
	};

	enum {
		PARAM_WAVE,
		PARAM_RESTART,
		PARAM_BIPOLAR,
		PARAM_FREQ,				// LFO frequency in Hz
		PARAM_RANDOM_SWITCH,
		PARAM_RANDOM_FREQ,		// Hz
		PARAM_MOD_FREQ_SWITCH,
		PARAM_MOD_FREQ_AMOUNT,
		PARAM_MOD_AMP_SWITCH,
		PARAM_MOD_AMP_AMOUNT,
		PARAM_DELAY_SWITCH,
		PARAM_DELAY_TIME,		// Seconds
		PARAM_FADE_IN,			// Seconds
		PARAM_MODIFY,			// 
		PARAM_LPF_FREQ			// Lowpass filter frequency in Hz
	};

protected:

	// Render values
	
	i32_t _rWaveform;
	bool _rRestartFlag;
	bool _rBipolarFlag;
	r32_t _rFreq;
	bool _rRandomSwitch;
	r32_t _rRandomFreq;
	bool _rDelayFlag;
	r32_t _rDelay;
	r32_t _rFadeIn;
	r32_t _rLPFFreq;
	bool _rUseModify;
	r32_t _rModifyExponent;
	bool _rModFreqSwitch;
	r32_t _rModFreqAmount;
	bool _rModAmountSwitch;
	r32_t _rModAmountAmount;
	r32_t _rSampleAndHoldValue;

	//
	
	
	GrFilterButterworth *mLowPassFilter = nullptr;

	static GrSynthConnectorSetupData gConnectorSetupData[];
	static GrParamSetupData gParamSetupData[];
	static GrSynthEditor *gEditor;

	static bool gWavesInitialized;
	static GrWave *gWaves[WAVE_COUNT];
	
	
public:
	GrSynthLFO(GrModularSynth *modularSynth) noexcept;
	virtual ~GrSynthLFO() noexcept;

	virtual const char *className() const noexcept override { return "GrSynthLFO"; }
	virtual const char *typeName() const noexcept override { return "LFO"; }

	static GrParamSetupData *getParamSetupData(i32_t index) noexcept { return &gParamSetupData[index]; }


	// Parameter getters

	i32_t getWaveform() const noexcept { return paramInt(PARAM_WAVE); }
	bool getRestartSwitch() const noexcept { return paramBool(PARAM_RESTART); }
	bool getBipolarSwitch() const noexcept { return paramBool(PARAM_BIPOLAR); }
	GrFix getFreq() const noexcept { return paramFix(PARAM_FREQ); }
	bool getRandomSwitch() const noexcept { return paramBool(PARAM_RANDOM_SWITCH); }
	GrFix getRandomFreq() const noexcept { return paramFix(PARAM_RANDOM_FREQ); }
	bool getDelaySwitch() const noexcept { return paramBool(PARAM_DELAY_SWITCH); }
	GrFix getDelay() const noexcept { return paramFix(PARAM_DELAY_TIME); }
	GrFix getFadeIn() const noexcept { return paramFix(PARAM_FADE_IN); }
	bool getModFreqSwitch() const noexcept { return paramBool(PARAM_MOD_FREQ_SWITCH); }
	GrFix getModFreqAmount() const noexcept { return paramFix(PARAM_MOD_FREQ_AMOUNT); }
	bool getModAmountSwitch() const noexcept { return paramBool(PARAM_MOD_AMP_SWITCH); }
	GrFix getModAmountAmount() const noexcept { return paramFix(PARAM_MOD_AMP_AMOUNT); }
	GrFix getModify() const noexcept { return paramFix(PARAM_MODIFY); }
	GrFix getLPFFreq() const noexcept { return paramFix(PARAM_LPF_FREQ); }


	// Parameter setters

	bool setWaveform(i32_t value) noexcept { return setParam(PARAM_WAVE, value); }
	bool setRestart(bool value) noexcept { return setParam(PARAM_RESTART, value); }
	bool setBipolar(bool value) noexcept { return setParam(PARAM_BIPOLAR, value); }
	bool setFreq(GrFix &value) noexcept { return setParam(PARAM_FREQ, value); }
	bool setRandomSwitch(bool value) noexcept { return setParam(PARAM_RANDOM_SWITCH, value); }
	bool setRandomFreq(GrFix &value) noexcept { return setParam(PARAM_RANDOM_FREQ, value); }
	bool setDelaySwitch(bool value) noexcept { return setParam(PARAM_DELAY_SWITCH, value); }
	bool setDelay(GrFix &value) noexcept { return setParam(PARAM_DELAY_TIME, value); }
	bool setFadeIn(GrFix &value) noexcept { return setParam(PARAM_FADE_IN, value); }
	bool setModFreqSwitch(bool value) noexcept { return setParam(PARAM_MOD_FREQ_SWITCH, value); }
	bool setModFreqAmount(GrFix &value) noexcept { return setParam(PARAM_MOD_FREQ_AMOUNT, value); }
	bool setModAmountSwitch(bool value) noexcept { return setParam(PARAM_MOD_AMP_SWITCH, value); }
	bool setModAmountAmount(GrFix &value) noexcept { return setParam(PARAM_MOD_AMP_AMOUNT, value); }
	bool setModify(GrFix &value) noexcept { return setParam(PARAM_MODIFY, value); }
	bool setLPFFreq(GrFix &value) noexcept { return setParam(PARAM_LPF_FREQ, value); }


	//

	virtual gr_err_t validateSpecific() noexcept override;

	virtual void clearConnections() noexcept override;
	virtual bool checkConnections() noexcept override;
	virtual void triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept override;
	virtual void initRenderValues(const GrMusicRenderNote *renderNote) noexcept override;
	virtual i32_t trim(i32_t length) noexcept override;
	virtual bool render(const GrMusicRenderNote *renderNote) noexcept override;

	virtual void saveSpecificData(GrFile *file) override;
//	virtual void readData(GrFile *file) noexcept override;

	virtual void drawSpecific(GrModularSynthView *view, GrGraphicContext &gc, bool highlightMode) noexcept override;
	
	
	inline r32_t computeValue(r64_t t) noexcept;
};



#endif
