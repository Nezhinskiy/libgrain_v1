//
//  GrSynthEnsembleOsc.cpp
//  GrLib
//
//  Created by Roald Christesen on 01.01.19.
//

#include "GrSynthEnsembleOsc.h"
#include "GrSynthEnsembleOscEditor.h"

#include "GrAudio.h"
#include "GrSignal.h"
#include "GrWave.h"
#include "GrPartials.h"
#include "GrMusicRenderNote.h"
#include "GrModularSynthView.h"



GrSynthConnectorSetupData GrSynthEnsembleOsc::gConnectorSetupData[] = {
	{ "Audio Output", GrSynthConnector::FLAG_OUTPUT_AUDIO, 0.0f, 39.0f, 180.0f },
	{ nullptr }
};

GrParamSetupData GrSynthEnsembleOsc::gParamSetupData[] = {
	{ -1 }
};

GrSynthEditor *GrSynthEnsembleOsc::gEditor = nullptr;



GrSynthEnsembleOsc::GrSynthEnsembleOsc(GrModularSynth *modularSynth) noexcept : GrSynthModule(modularSynth) {

	if (!gEditor)
		gEditor = new GrSynthEnsembleOscEditor();
	setEditor(gEditor);

	initConnectors(gConnectorSetupData);
	initParams(gParamSetupData);


	mCategory = ModuleCategory::Oscillator;
	setFlags(FLAG_OUTPUT_IS_AUDIO | FLAG_FORCED_TRIGGER | FLAG_BIPOLAR);
	
    setColor(GrModularSynth::colorAtIndex(GrModularSynth::OSC_COLOR_INDEX));
}



GrSynthEnsembleOsc::~GrSynthEnsembleOsc() noexcept {

}



gr_err_t GrSynthEnsembleOsc::validateSpecific() noexcept {

	return Gr::ERR_NONE;
}



void GrSynthEnsembleOsc::clearConnections() noexcept {
	
	GrSynthModule::clearConnections();
}



bool GrSynthEnsembleOsc::checkConnections() noexcept {
	
	if (!isConnected()) {
		
		setConnected();
		setUsedInNetwork();
	}
	
	return true;	// Is an oscillator
}



void GrSynthEnsembleOsc::triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept {
}



void GrSynthEnsembleOsc::initRenderValues(const GrMusicRenderNote *renderNote) noexcept {
	
//	_rPhase = mPhase.getReal32();
}



i32_t GrSynthEnsembleOsc::trim(i32_t length) noexcept {
	
	adjustRenderLength(length);
	
	return length;
}



bool GrSynthEnsembleOsc::render(const GrMusicRenderNote *renderNote) noexcept {
	
	bool result = true;

	if (shouldRender(renderNote)) {
		
		try {

			i32_t length = mRenderLength;
			
			checkRenderRequirements(renderNote,
									length,
									RENDER_FLAG_START_WRITE_BUFFER | RENDER_FLAG_NEEDS_PITCH_LUT);
			

			for (i32_t sampleIndex = 0; sampleIndex < length; sampleIndex++) {

				writeToBuffer(Gr::randomBipolar());
			}
			
			renderDone();
		}
		catch (gr_err_t excValue) {
			result = !renderErrOccurred(excValue);
		}
	}
	
	return result;
}



void GrSynthEnsembleOsc::drawSpecific(GrModularSynthView *view, GrGraphicContext &gc, bool highlightMode) noexcept {
}



void GrSynthEnsembleOsc::saveSpecificData(GrFile *file) {
	
    GrFile::checkBeforeWriting(file);
}
