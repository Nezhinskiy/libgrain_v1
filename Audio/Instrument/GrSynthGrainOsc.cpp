//
//  GrSynthGrainOsc.cpp
//  GrLib
//
//  Created by Roald Christesen on 20.05.19.
//

#include "GrSynthGrainOsc.h"
#include "GrSynthGrainOscEditor.h"

#include "GrAudio.h"
#include "GrSignal.h"
#include "GrWave.h"
#include "GrPartials.h"
#include "GrMusicRenderNote.h"

#include "GrModularSynthView.h"



GrSynthConnectorSetupData GrSynthGrainOsc::gConnectorSetupData[] = {
	{ "Mod 1", GrSynthConnector::FLAG_INPUT_ALL, -22.0f, -19.5f, -90.0f },
	{ "Audio Output", GrSynthConnector::FLAG_OUTPUT_AUDIO, 0.0f, 39.0f, 180.0f },
	{ nullptr }
};

GrParamSetupData GrSynthGrainOsc::gParamSetupData[] = {
	{ -1 }
};

GrSynthEditor *GrSynthGrainOsc::gEditor = nullptr;

bool GrSynthGrainOsc::gA = false;



GrSynthGrainOsc::GrSynthGrainOsc(GrModularSynth *modularSynth) noexcept : GrSynthModule(modularSynth) {
	
	if (!gEditor)
		gEditor = new GrSynthGrainOscEditor();
	setEditor(gEditor);

	initConnectors(gConnectorSetupData);
	initParams(gParamSetupData);

	mCategory = ModuleCategory::Oscillator;
	setFlags(FLAG_OUTPUT_IS_AUDIO | FLAG_FORCED_TRIGGER | FLAG_BIPOLAR);

    setColor(GrModularSynth::colorAtIndex(GrModularSynth::OSC_COLOR_INDEX));
}



GrSynthGrainOsc::~GrSynthGrainOsc() noexcept {
}



gr_err_t GrSynthGrainOsc::validateSpecific() noexcept {

	return Gr::ERR_NONE;
}



void GrSynthGrainOsc::clearConnections() noexcept {
	
	GrSynthModule::clearConnections();
}



bool GrSynthGrainOsc::checkConnections() noexcept {
	
	if (!isConnected()) {

		setConnected();
		setUsedInNetwork();
	}

	return true;	// Is an oscillator
}



void GrSynthGrainOsc::triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept {
}



void GrSynthGrainOsc::initRenderValues(const GrMusicRenderNote *renderNote) noexcept {

	_rA = 0;
}



i32_t GrSynthGrainOsc::trim(i32_t length) noexcept {

	adjustRenderLength(length);
	
	return length;
}



bool GrSynthGrainOsc::render(const GrMusicRenderNote *renderNote) noexcept {

	bool result = true;

	if (shouldRender(renderNote)) {
		
		try {
			checkRenderRequirements(renderNote,
									mRenderLength,
									RENDER_FLAG_START_WRITE_BUFFER | RENDER_FLAG_NEEDS_PITCH_LUT);

			r64_t phase = 0.0;
			r64_t oneHerzStep = 1.0 / sampleRate();
			for (i32_t sampleIndex = 0; sampleIndex < mRenderLength; sampleIndex++) {
				r32_t pitch = mRenderPitchLUT->getValueAtIndex(sampleIndex);
				phase += GrAudio::freqFromPitch(pitch) * oneHerzStep;

				if (phase > 1.0L) {
					writeToBuffer(1.0f);
					phase -= 1.0L;
				}
				else {
					writeToBuffer(0.0f);
				}
			}

			mSampleCount = mRenderLength;
			renderDone();
		}
		catch (gr_err_t excValue) {
			result = !renderErrOccurred(excValue);
		}
	}

	return result;
}



void GrSynthGrainOsc::drawSpecific(GrModularSynthView *view, GrGraphicContext &gc, bool highlightMode) noexcept {
	
    gc.save();
	
    gc.restore();
}



void GrSynthGrainOsc::saveSpecificData(GrFile *file) {
	
}
