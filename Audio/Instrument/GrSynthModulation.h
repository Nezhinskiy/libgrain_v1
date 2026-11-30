//
//  GrSynthModulation.h
//  GrLib
//
//  Created by Roald Christesen on 15.10.16.
//

#ifndef __GrSynthModulation_h__
#define __GrSynthModulation_h__

#include "GrSynthModule.h"
#include "GrWave.h"
#include "Gr.h"



class GrSynthModulation : public GrSynthModule {
	
public:
	
	enum {
		CIN_AUDIO = 0,
		COUT
	};
	
	enum {
		PARAM_CENTER = 0,		// Center in cent
		PARAM_RANGE,			// Range in cent
		PARAM_RATE,				// Modulation rate in Hz
		PARAM_MIX
	};



protected:
	
	static GrSynthConnectorSetupData gConnectorSetupData[];
	static GrParamSetupData gParamSetupData[];
	static GrSynthEditor *gEditor;


public:
	GrSynthModulation(GrModularSynth *modularSynth) noexcept;
	virtual ~GrSynthModulation() noexcept;

	virtual const char *className() const noexcept override { return "GrSynthModulation"; }
	virtual const char *typeName() const noexcept override { return "Modulation"; }

	static GrParamSetupData *getParamSetupData(i32_t index) noexcept { return &gParamSetupData[index]; }


	// Parameter get/set
	
	GrFix getCenter() const noexcept { return paramFix(PARAM_CENTER); }
	GrFix getRange() const noexcept { return paramFix(PARAM_RANGE); }
	GrFix getRate() const noexcept { return paramFix(PARAM_RATE); }
	GrFix getMix() const noexcept { return paramFix(PARAM_MIX); }

	bool setCenter(GrFix &value) noexcept { return setParam(PARAM_CENTER, value); }
	bool setRange(GrFix &value) noexcept { return setParam(PARAM_RANGE, value); }
	bool setRate(GrFix &value) noexcept { return setParam(PARAM_RATE, value); }
	bool setMix(GrFix &value) noexcept { return setParam(PARAM_MIX, value); }

	
	//
	
	virtual gr_err_t validateSpecific() noexcept override;

	virtual void clearConnections() noexcept override;
	virtual bool checkConnections() noexcept override;

	virtual void triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept override;
	virtual i32_t trim(i32_t length) noexcept override;
	virtual bool render(const GrMusicRenderNote *renderNote) noexcept override;

	virtual void saveSpecificData(GrFile *file) override;
//	virtual void readData(GrFile *file) noexcept override;
};



#endif
