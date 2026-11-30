//
//  GrSynthEnsembleOsc.h
//  GrLib
//
//  Created by Roald Christesen on 01.01.19.
//

#ifndef __GrSynthEnsembleOsc_h__
#define __GrSynthEnsembleOsc_h__

#include "GrSynthModule.h"
#include "GrWave.h"
#include "Gr.h"
#include "GrFix.h"



class GrSynthEnsembleOsc : public GrSynthModule {
	
public:
	enum {
		ERR_INVALID = Gr::ERR_SPECIFIC,
	};
	
	enum {
		CONNECTOR_SIGNAL = 0
	};


protected:
	
	// Parameter
	
	GrFix mA;
	
	
	//
	
	static GrSynthConnectorSetupData gConnectorSetupData[];
	static GrParamSetupData gParamSetupData[];
	static GrSynthEditor *gEditor;

	
public:
	GrSynthEnsembleOsc(GrModularSynth *modularSynth) noexcept;
	virtual ~GrSynthEnsembleOsc() noexcept;

	virtual const char *className() const noexcept override { return "GrSynthEnsembleOsc"; }
	virtual const char *typeName() const noexcept override { return "EnsembleOSC"; }

	
	// Parameter get/set
	
	GrFix getA() const noexcept { return mA; }

	void setA(GrFix value) noexcept { setFix(mA, value); }

	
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

	void drawSpecific(GrModularSynthView *view, GrGraphicContext &gc, bool highlightMode) noexcept override;

	//
};



#endif
