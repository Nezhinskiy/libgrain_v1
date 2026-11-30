//
//  GrSynthText.cpp
//  GrLib
//
//  Created by Roald Christesen on 04.01.2023
//

#include "GrSynthText.h"
#include "GrSynthTextEditor.h"




GrSynthConnectorSetupData GrSynthText::gConnectorSetupData[] = {
	{ nullptr }
};

GrParamSetupData GrSynthText::gParamSetupData[] = {
	{ -1 }
};

GrSynthEditor *GrSynthText::gEditor = nullptr;



GrSynthText::GrSynthText(GrModularSynth *modularSynth) noexcept : GrSynthModule(modularSynth) {

	if (!gEditor)
		gEditor = new GrSynthTextEditor();
	setEditor(gEditor);

    mText = "This is a modular synthesizer";
    
    initConnectors(gConnectorSetupData);
	initParams(gParamSetupData);

	mCategory = ModuleCategory::Utility;
    setFlags(FLAG_FORCED_TRIGGER | FLAG_FORCED_RENDER | FLAG_OUTPUT_IS_CONTROL_VALUE);  // FLAG_CUSTOM_SHAPE


	mWidth = mHeight = 12.0f;
    setColor(255, 255, 255);
}



GrSynthText::~GrSynthText() noexcept {
}



gr_err_t GrSynthText::validateSpecific() noexcept {

	return Gr::ERR_NONE;
}



void GrSynthText::clearConnections() noexcept {
	
	GrSynthModule::clearConnections();
}



bool GrSynthText::checkConnections() noexcept {
	
	if (!isConnected()) {

		setConnected();
		setUsedInNetwork();
	}

	return false;	// Never has an oscillator
}



void GrSynthText::triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept {

	if (isFirstTimeTrigger()) {
	}
}



bool GrSynthText::render(const GrMusicRenderNote *renderNote) noexcept {

	bool result = true;
	
	if (shouldRender(renderNote)) {
	}
	
	return result;
}



void GrSynthText::drawSpecific(GrModularSynthView *view, GrGraphicContext &gc, bool highlightMode) noexcept {
	
    
    r32_t alpha = drawAlpha(highlightMode);
    r32_t scale = view->getScale();

    GrRectd textRect1(mViewRect.mX, mViewRect.centerY() - 4, mViewRect.mWidth, 16);

    const char *str[] = {
        "“I have an important message to deliver to all the cute people",
        "all over the world. If you're out there and you're cute, maybe",
        "you're beautiful. I just want to tell you somethin' — there's more",
        "of us UGLY MOTHERFUCKERS than you are, hey-y, so watch out.”"
    };
    
    gc.save();
    gc.scale(textRect1, 1.6);
    for (int i = 0; i < 4; i++) {
        gc.drawTextInRect(str[i], textRect1, GrAlignment::Center, view->font(), mColor, alpha);
        textRect1.moveDown();
    }
 
    gc.restore();
}



void GrSynthText::saveSpecificData(GrFile *file) {
}
