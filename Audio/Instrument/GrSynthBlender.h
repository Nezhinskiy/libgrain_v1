//
//  GrSynthBlender.h
//  GrLib
//
//  Created by Roald Christesen on 12.04.17.
//

#ifndef __GrSynthBlender_h__
#define __GrSynthBlender_h__

#include "GrSynthModule.h"
#include "GrWave.h"
#include "Gr.h"



class GrSynthBlender : public GrSynthModule {
	
public:
	
	enum {
		CIN_CH_1 = 0,
		CIN_CH_2,
		CIN_CH_3,
		CIN_CH_4,
		CIN_BLEND,
		COUT,
		
		INPUT_COUNT = 4,
		INPUT_LAST = CIN_CH_4
	};

	enum {
		PARAM_LEVEL_1 = 0,
		PARAM_LEVEL_2,
		PARAM_LEVEL_3,
		PARAM_LEVEL_4
	};

protected:

	static GrSynthConnectorSetupData gConnectorSetupData[];
	static GrParamSetupData gParamSetupData[];
	static GrSynthEditor *gEditor;
	
	
public:
	GrSynthBlender(GrModularSynth *modularSynth) noexcept;
	virtual ~GrSynthBlender() noexcept;

	virtual const char *className() const noexcept override { return "GrSynthBlender"; }
	virtual const char *typeName() const noexcept override { return "Blender"; }
	
	static GrParamSetupData *getParamSetupData(i32_t index) noexcept { return &gParamSetupData[index]; }


	// Parameter get/set
	
	GrFix getLevel(i32_t channel) const noexcept {
		if (channel >= 0 && channel < INPUT_COUNT)
			return paramFix(PARAM_LEVEL_1 + channel);
		return GrFix();
	}
	
	bool setLevel(i32_t channel, GrFix &value) noexcept {
		if (channel >= 0 && channel < INPUT_COUNT) {
			return setParam(PARAM_LEVEL_1 + channel, value);
		}
		return false;
	}

	
	//
	
	virtual gr_err_t validateSpecific() noexcept override;

	virtual void clearConnections() noexcept override;
	virtual bool checkConnections() noexcept override;

	virtual void triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept override;
	virtual i32_t trim(i32_t length) noexcept override;
	virtual bool render(const GrMusicRenderNote *renderNote) noexcept override;

	virtual void saveSpecificData(GrFile *file) override;
//	virtual void readData(GrFile *file) noexcept override;
	
	virtual void drawSpecific(GrModularSynthView *view, GrGraphicContext &gc, bool highlightMode) noexcept override;

};



#endif
