//
//  GrSynthSampler.h
//  GrLib
//
//  Created by Roald Christesen on 03.09.16.
//

#ifndef __GrSynthSampler_h__
#define __GrSynthSampler_h__

#include "GrSynthModule.h"
#include "Gr.h"



class GrAudioSampleMap;



class GrSynthSampler : public GrSynthModule {
	
public:
	
	enum {
		CIN_PITCH_1 = 0,
		CIN_PITCH_2,
		COUT
	};
	
	enum {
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

		PARAM_INVERT_POLARITY,
		PARAM_TUNE_BEAT,
		PARAM_DRIVE_MODE,
		PARAM_DRIVE_AMOUNT,
		PARAM_BIT_DEPTH_SWITCH,
		PARAM_BIT_DEPTH,
	};


protected:
	
	// Parameter
		
	GrAudioSampleMap *mSampleMap = nullptr;
	

	// Render values
	
	bool _rTransposeSwitch;
	i32_t _rTranspose;
	bool _rTuneSwitch;
	bool _rTuneBeat;
	r32_t _rTune;
	bool _rRandomSwitch;
	r32_t _rRandom;
	bool _rPitchScaleSwitch;
	r32_t _rPitchScale;
	r32_t _rPitchScalePivot;
	bool _rPitchModUsed[2];
	r32_t _rPitchModAmount[2];
	

	static GrSynthConnectorSetupData gConnectorSetupData[];
	static GrParamSetupData gParamSetupData[];
	static GrSynthEditor *gEditor;

	
public:
	GrSynthSampler(GrModularSynth *modularSynth) noexcept;
	virtual ~GrSynthSampler() noexcept;

	virtual const char *className() const noexcept override { return "GrSynthSampler"; }
	virtual const char *typeName() const noexcept override { return "SampleOSC"; }

	static GrParamSetupData *getParamSetupData(i32_t index) noexcept { return &gParamSetupData[index]; }

	
	// Parameter get/set
	
	bool getTransposeSwitch() noexcept { return paramBool(PARAM_TRANSPOSE_SWITCH); }
	i32_t getTranspose() noexcept { return paramInt(PARAM_TRANSPOSE); }
	bool getTuneSwitch() noexcept { return paramBool(PARAM_TUNE_SWITCH); }
	GrFix getTune() noexcept { return paramFix(PARAM_TUNE); }
	bool getRandomSwitch() noexcept { return paramBool(PARAM_RANDOM_SWITCH); }
	GrFix getRandom() noexcept { return paramFix(PARAM_RANDOM); }
	bool getPitchScaleSwitch() noexcept { return paramBool(PARAM_PITCH_SCALE_SWITCH); }
	GrFix getPitchScale() noexcept { return paramFix(PARAM_PITCH_SCALE); }
	GrFix getPitchScalePivot() noexcept { return paramFix(PARAM_PITCH_SCALE_PIVOT); }
	bool getPitchMod1Switch() noexcept { return paramBool(PARAM_MOD1_SWITCH); }
	GrFix getPitchMod1Amount() noexcept { return paramFix(PARAM_MOD1_AMOUNT); }
	bool getPitchMod2Switch() noexcept { return paramBool(PARAM_MOD2_SWITCH); }
	GrFix getPitchMod2Amount() noexcept { return paramFix(PARAM_MOD2_AMOUNT); }
	bool getInvertPolarity() noexcept { return paramBool(PARAM_INVERT_POLARITY); }
	bool getTuneBeat() noexcept { return paramBool(PARAM_TUNE_BEAT); }
	i32_t getDriveMode() noexcept { return paramInt(PARAM_DRIVE_MODE); }
	GrFix getDriveAmount() noexcept { return paramFix(PARAM_DRIVE_AMOUNT); }
	bool getBitDepthSwitch() noexcept { return paramBool(PARAM_BIT_DEPTH_SWITCH); }
	i32_t getBitDepth() noexcept { return paramInt(PARAM_BIT_DEPTH); }


	// Parameter setters

	bool setTransposeSwitch(bool value) noexcept { return setParam(PARAM_TRANSPOSE_SWITCH, value); }
	bool setTranspose(i32_t value) noexcept { return setParam(PARAM_TRANSPOSE, value); }
	bool setTuneSwitch(bool value) noexcept { return setParam(PARAM_TUNE_SWITCH, value); }
	bool setTune(GrFix &value) noexcept { return setParam(PARAM_TUNE, value); }
	bool setRandomSwitch(bool value) noexcept { return setParam(PARAM_RANDOM_SWITCH, value); }
	bool setRandom(GrFix &value) noexcept { return setParam(PARAM_RANDOM, value); }
	bool setPitchScaleSwitch(bool value) noexcept { return setParam(PARAM_PITCH_SCALE_SWITCH, value); }
	bool setPitchScale(GrFix &value) noexcept { return setParam(PARAM_PITCH_SCALE, value); }
	bool setPitchScalePivot(GrFix &value) noexcept { return setParam(PARAM_PITCH_SCALE_PIVOT, value); }
	bool setPitchMod1Switch(bool value) noexcept { return setParam(PARAM_MOD1_SWITCH, value); }
	bool setPitchMod1Amount(GrFix &value) noexcept { return setParam(PARAM_MOD1_AMOUNT, value); }
	bool setPitchMod2Switch(bool value) noexcept { return setParam(PARAM_MOD2_SWITCH, value); }
	bool setPitchMod2Amount(GrFix &value) noexcept { return setParam(PARAM_MOD2_AMOUNT, value); }
	bool setInvertPolarity(bool value) noexcept { return setParam(PARAM_INVERT_POLARITY, value); }
	bool setTuneBeat(bool value) noexcept { return setParam(PARAM_TUNE_BEAT, value); }
	bool setDriveMode(i32_t value) noexcept { return setParam(PARAM_DRIVE_MODE, value); }
	bool setDriveAmount(GrFix &value) noexcept { return setParam(PARAM_DRIVE_AMOUNT, value); }
	bool setBitDepthSwitch(bool value) noexcept { return setParam(PARAM_BIT_DEPTH_SWITCH, value); }
	bool setBitDepth(i32_t value) noexcept { return setParam(PARAM_BIT_DEPTH, value); }


	GrAudioSampleMap *getSampleMap() noexcept { return mSampleMap; }

	
	//

	virtual gr_err_t validateSpecific() noexcept override;

	virtual bool inputShouldTrim(i32_t inputIndex) noexcept override;
	virtual bool inputShouldRead(i32_t inputIndex) noexcept override;

	virtual void clearConnections() noexcept override;
	virtual bool checkConnections() noexcept override;
//	virtual void triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept override;
	virtual void initRenderValues(const GrMusicRenderNote *renderNote) noexcept override;
	virtual bool render(const GrMusicRenderNote *renderNote) noexcept override;

	virtual void saveSpecificData(GrFile *file) override;
//	virtual void readData(GrFile *file) noexcept override;

	virtual void drawSpecific(GrModularSynthView *view, GrGraphicContext &gc, bool highlightMode) noexcept override;
};



#endif
