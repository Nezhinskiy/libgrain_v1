//
//  GrSynthText.h
//  GrLib
//
//  Created by Roald Christesen on 04.01.2023
//

#ifndef __GrSynthText_h__
#define __GrSynthText_h__

#include "GrSynthModule.h"
#include "Gr.h"



class GrSynthText : public GrSynthModule {
	
protected:
	
	static GrSynthConnectorSetupData gConnectorSetupData[];
	static GrParamSetupData gParamSetupData[];
	static GrSynthEditor *gEditor;

    GrString mText;
	
public:
    GrSynthText(GrModularSynth *modularSynth) noexcept;
	virtual ~GrSynthText() noexcept;

	virtual const char *className() const noexcept override { return "GrSynthText"; }
	virtual const char *typeName() const noexcept override { return "Text"; }
	
	static GrParamSetupData *getParamSetupData(i32_t index) noexcept { return &gParamSetupData[index]; }


	// Parameter getters

	

	// Parameter setters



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
