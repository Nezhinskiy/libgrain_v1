//
//  GrSynthRandom.cpp
//  GrLib
//
//  Created by Roald Christesen on 27.09.16.
//

#include "GrSynthRandom.h"
#include "GrSynthRandomEditor.h"

#include "GrAudio.h"
#include "GrSignal.h"
#include "GrMusicRenderNote.h"



GrSynthConnectorSetupData GrSynthRandom::gConnectorSetupData[] = {
	{ "Output", GrSynthConnector::FLAG_OUTPUT_CONTROL_VALUE, 31.0f, 0.0f, 90.0f },
	{ nullptr }
};

GrParamSetupData GrSynthRandom::gParamSetupData[] = {
	{ PARAM_MIN, "Min", 0, -100, 100, 0, 2 },
	{ PARAM_MAX, "Max", 100, -100, 100, 0, 2 },
	{ PARAM_STEPS, "Steps", 0, 0, 100 },
	{ -1 }
};

GrSynthEditor *GrSynthRandom::gEditor = nullptr;



GrSynthRandom::GrSynthRandom(GrModularSynth *modularSynth) noexcept : GrSynthModule(modularSynth) {

	if (!gEditor)
		gEditor = new GrSynthRandomEditor();
	setEditor(gEditor);

	initConnectors(gConnectorSetupData);
	initParams(gParamSetupData);

	mCategory = ModuleCategory::Utility;
	setFlags(FLAG_FORCED_TRIGGER | FLAG_FORCED_RENDER | FLAG_OUTPUT_IS_CONTROL_VALUE);

	mWidth = mHeight = 48.0f;
    setColor(GrModularSynth::colorAtIndex(GrModularSynth::MOD_COLOR_INDEX));
}



GrSynthRandom::~GrSynthRandom() noexcept {
}



gr_err_t GrSynthRandom::validateSpecific() noexcept {

	return Gr::ERR_NONE;
}



void GrSynthRandom::clearConnections() noexcept {
	
	GrSynthModule::clearConnections();
}



bool GrSynthRandom::checkConnections() noexcept {
	
	if (!isConnected()) {

		setConnected();
		setUsedInNetwork();
	}

	return false;	// Never has an oscillator
}



void GrSynthRandom::triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept {

	if (isFirstTimeTrigger()) {

		r64_t v = Gr::random();
		i32_t steps = getSteps();
		if (steps > 0) {
			v = std::round(v * steps) / steps;
		}
		
		r32_t min = getMin().real32() / 100.0f;
		r32_t max = getMax().real32() / 100.0f;
		
		mControlValue = v * (max - min) + min;
	}
}



bool GrSynthRandom::render(const GrMusicRenderNote *renderNote) noexcept {

	bool result = true;
	
	if (shouldRender(renderNote)) {
	}
	
	return result;
}



void GrSynthRandom::drawSpecific(GrModularSynthView *view, GrGraphicContext &gc, bool highlightMode) noexcept {
	
	r32_t alpha = drawAlpha(highlightMode);

	GrRectd textRect(mViewRect.mX, mViewRect.mY + 4, mViewRect.mWidth, (mViewRect.mHeight - 8) / 3);
	
    char buffer[20];

    getMin().toStr(buffer, 20, GR_FIX_DECIMAL_PRECISION);

    gc.drawTextInRect(buffer, textRect, GrAlignment::Center, view->font(), mColor, alpha);
	textRect.moveDown();

	getMax().toStr(buffer, 20, GR_FIX_DECIMAL_PRECISION);

    gc.drawTextInRect(buffer, textRect, GrAlignment::Center, view->font(), mColor, alpha);

	textRect.moveDown();

	snprintf(buffer, 20, "%d", getSteps());

    gc.drawTextInRect(buffer, textRect, GrAlignment::Center, view->font(), mColor, alpha);
}



void GrSynthRandom::saveSpecificData(GrFile *file) {
	
    GrFile::checkBeforeWriting(file);
}
