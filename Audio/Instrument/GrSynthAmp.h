//
//  GrSynthAmp.h
//  GrLib
//
//  Created by Roald Christesen on 14.08.16.
//

//	TODO:
//	Distortion method in 'render' method

#ifndef __GrSynthAmp_h__
#define __GrSynthAmp_h__

#include "GrSynthModule.h"
#include "Gr.h"
#include "GrFix.h"



class GrWave;
class GrSignal;



class GrSynthAmp : public GrSynthModule {
	
public:
	enum {
		ERR_INVALID_SIGNAL_READER = Gr::ERR_SPECIFIC,
		ERR_INVALID_DRIVE_READER
	};
	
	enum {
		DRIVE_OFF = 0,
		DRIVE_1,
		DRIVE_2,
	};

	enum {
		CIN_AUDIO = 0,
		CIN_AMP_1,
		CIN_AMP_2,
		CIN_DRIVE,
		COUT,
		
		CIN_COUNT = 4,
		CIN_AMP_COUNT = 2
	};


	enum {
		PARAM_AMOUNT = 0,
		PARAM_VELOCITY,
		PARAM_VELOCITY_INVERT,
		PARAM_MOD1_SWITCH,
		PARAM_MOD2_SWITCH,
		PARAM_DRIVE_MODE,
		PARAM_DRIVE_AMOUNT
	};


protected:

	// Render values
	
	r32_t _rAmount;
	r32_t _rVelocity;
	bool _rVelocityInvert;
	bool _rModSwitch[CIN_AMP_COUNT];
	bool _rModUsed[CIN_AMP_COUNT];
	i32_t _rDriveMode;
	r32_t _rDriveAmount;
	bool _rDriveUsed;

	
	//
	
	bool mEnvFlag[CIN_AMP_COUNT] = { false, false };
		
	static GrSynthConnectorSetupData gConnectorSetupData[];
	static GrParamSetupData gParamSetupData[];
	static GrSynthEditor *gEditor;
	

public:
	GrSynthAmp(GrModularSynth *modularSynth) noexcept;
	virtual ~GrSynthAmp() noexcept;

	virtual const char *className() const noexcept override { return "GrSynthAmp"; }
	virtual const char *typeName() const noexcept override { return "Amp"; }

	static GrParamSetupData *getParamSetupData(i32_t index) noexcept { return &gParamSetupData[index]; }


	// Parameter getters
	
	GrFix getAmount() noexcept { return paramFix(PARAM_AMOUNT); }
	GrFix getVelocity() noexcept { return paramFix(PARAM_VELOCITY); }
	bool getVelocityInvert() noexcept { return paramBool(PARAM_VELOCITY_INVERT); }
	bool getMod1Switch() noexcept { return paramBool(PARAM_MOD1_SWITCH); }
	bool getMod2Switch() noexcept { return paramBool(PARAM_MOD2_SWITCH); }
	i32_t getDriveMode() noexcept { return paramInt(PARAM_DRIVE_MODE); }
	GrFix getDriveAmount() noexcept { return paramFix(PARAM_DRIVE_AMOUNT); }
	

	// Parameter setters

	bool setAmount(GrFix &value) noexcept { return setParam(PARAM_AMOUNT, value); }
	bool setVelocity(GrFix &value) noexcept { return setParam(PARAM_VELOCITY, value); }
	bool setVelocityInvert(bool value) noexcept { return setParam(PARAM_VELOCITY_INVERT, value); }
	bool setMod1Switch(bool value) noexcept { return setParam(PARAM_MOD1_SWITCH, value); }
	bool setMod2Switch(bool value) noexcept { return setParam(PARAM_MOD2_SWITCH, value); }
	bool setDriveMode(i32_t value) noexcept { return setParam(PARAM_DRIVE_MODE, value); }
	bool setDriveAmount(GrFix &value) noexcept { return setParam(PARAM_DRIVE_AMOUNT, value); }


	//

	virtual void clearConnections() noexcept override;
	virtual bool checkConnections() noexcept override;

	bool triggerModInput(i32_t inputIndex, const GrMusicRenderNote *renderNote, i32_t length) noexcept;
	virtual void triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept override;
	
	virtual bool inputShouldTrim(i32_t inputIndex) noexcept override;
	virtual bool inputShouldTrigger(i32_t inputIndex) noexcept override;
	virtual bool inputShouldRead(i32_t inputIndex) noexcept override;
	virtual bool inputIsModulationMode(i32_t inputIndex) noexcept override;

	virtual void initRenderValues(const GrMusicRenderNote *renderNote) noexcept override;
	virtual i32_t trim(i32_t length) noexcept override;
	virtual bool render(const GrMusicRenderNote *renderNote) noexcept override;
	
	virtual void saveSpecificData(GrFile *file) override;
//	virtual void readData(GrFile *file) noexcept override;
	
	virtual void drawSpecific(GrModularSynthView *view, GrGraphicContext &gc, bool highlightMode) noexcept override;
};



#endif
