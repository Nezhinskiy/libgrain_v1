//
//  GrSynthRandom.h
//  GrLib
//
//  Created by Roald Christesen on 27.09.16.
//

#ifndef __GrSynthRandom_h__
#define __GrSynthRandom_h__

#include "GrSynthModule.h"
#include "GrWave.h"
#include "Gr.h"



class GrSynthRandom : public GrSynthModule {
	
public:
	
	enum {
		CIN_SIGNAL = 0
	};
	
	enum {
		PARAM_MIN = 0,
		PARAM_MAX,
		PARAM_STEPS
	};


protected:
	
	static GrSynthConnectorSetupData gConnectorSetupData[];
	static GrParamSetupData gParamSetupData[];
	static GrSynthEditor *gEditor;

	
public:
	GrSynthRandom(GrModularSynth *modularSynth) noexcept;
	virtual ~GrSynthRandom() noexcept;

	virtual const char *className() const noexcept override { return "GrSynthRandom"; }
	virtual const char *typeName() const noexcept override { return "Random"; }
	
	static GrParamSetupData *getParamSetupData(i32_t index) noexcept { return &gParamSetupData[index]; }


	// Parameter getters

	GrFix getMin() const noexcept { return paramFix(PARAM_MIN); }
	GrFix getMax() const noexcept { return paramFix(PARAM_MAX); }
	i32_t getSteps() const noexcept { return paramInt(PARAM_STEPS); }
	

	// Parameter setters

	bool setMin(GrFix value) noexcept { return setParam(PARAM_MIN, value); }
	bool setMax(GrFix value) noexcept { return setParam(PARAM_MAX, value); }
	bool setSteps(i32_t value) noexcept { return setParam(PARAM_STEPS, value); }



	virtual gr_err_t validateSpecific() noexcept override;

	virtual void clearConnections() noexcept override;
	virtual bool checkConnections() noexcept override;

	virtual void triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept override;
	virtual bool render(const GrMusicRenderNote *renderNote) noexcept override;

	virtual void saveSpecificData(GrFile *file) override;
//	virtual void readData(GrFile *file) noexcept override;

	virtual void drawSpecific(GrModularSynthView *view, GrGraphicContext &gc, bool highlightMode) noexcept override;
};



#endif
