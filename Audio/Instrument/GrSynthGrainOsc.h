//
//  GrSynthGrainOsc.h
//  GrLib
//
//  Created by Roald Christesen on 20.05.19.
//

#ifndef __GrSynthGrainOsc_h__
#define __GrSynthGrainOsc_h__

#include "GrSynthModule.h"
#include "GrWave.h"
#include "Gr.h"



class GrSynthGrainOsc : public GrSynthModule {
	
public:
	enum {
		CONNECTOR_MOD_1 = 0,
		CONNECTOR_SIGNAL
	};
	

protected:

	// Parameters

	i32_t mA;

	
	// Render values

	r32_t _rA;
	
	
	// Connected modules

	GrSynthModule *_inMod;
	
	static GrSynthConnectorSetupData gConnectorSetupData[];
	static GrParamSetupData gParamSetupData[];
	static GrSynthEditor *gEditor;

	// Static variables

	static bool gA;

	
public:
	GrSynthGrainOsc(GrModularSynth *modularSynth) noexcept;
	virtual ~GrSynthGrainOsc() noexcept;

	virtual const char *className() const noexcept override { return "GrSynthGrainOsc"; }
	virtual const char *typeName() const noexcept override { return "GrainOSC"; }
	

	// Parameter get/set
	
	i32_t getA() const noexcept { return mA; }
	
	void setA(i32_t value) noexcept { setInt32(mA, value); }
	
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
};



#endif
