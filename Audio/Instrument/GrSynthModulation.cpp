//
//  GrSynthModulation.cpp
//  GrLib
//
//  Created by Roald Christesen on 15.10.16.
//

#include "GrSynthModulation.h"
#include "GrSynthModulationEditor.h"

#include "GrAudio.h"
#include "GrSignal.h"
#include "GrWave.h"
#include "GrSignalChorus.h"
#include "GrPartials.h"
#include "GrMusicRenderNote.h"
#include "GrPerlinNoise.h"



GrSynthConnectorSetupData GrSynthModulation::gConnectorSetupData[] = {
	{ "Audio Input", GrSynthConnector::FLAG_INPUT_AUDIO, 0.0f, -39.0f, 0.0f },
	{ "Audio Output", GrSynthConnector::FLAG_OUTPUT_AUDIO, 0.0f, 39.0f, 180.0f },
	{ nullptr }
};

GrParamSetupData GrSynthModulation::gParamSetupData[] = {
	{ PARAM_CENTER, (char *)"Center", 0, -10, 10, 0, 2 },
	{ PARAM_RANGE, (char *)"Range", 1, 0, 10, 0, 2 },
	{ PARAM_RATE, (char *)"Rate", 1, 0, 10, 0, 2 },
	{ PARAM_MIX, (char *)"MIX", 50, 0, 100, 0, 2 },
	{ -1 }
};

GrSynthEditor *GrSynthModulation::gEditor = nullptr;



GrSynthModulation::GrSynthModulation(GrModularSynth *modularSynth) noexcept : GrSynthModule(modularSynth) {

	if (!gEditor)
		gEditor = new GrSynthModulationEditor();
	setEditor(gEditor);

	initConnectors(gConnectorSetupData);
	initParams(gParamSetupData);

	mCategory = ModuleCategory::Modulator;
	setFlags(FLAG_OUTPUT_IS_AUDIO | FLAG_FORCED_RENDER | FLAG_BIPOLAR);
	
    setColor(GrModularSynth::colorAtIndex(GrModularSynth::EFFECT_COLOR_INDEX));
}



GrSynthModulation::~GrSynthModulation() noexcept {
}



gr_err_t GrSynthModulation::validateSpecific() noexcept {

	return Gr::ERR_NONE;
}



void GrSynthModulation::clearConnections() noexcept {
	
	GrSynthModule::clearConnections();
}



bool GrSynthModulation::checkConnections() noexcept {
	
	if (!isConnected()) {
		
		connect(CIN_AUDIO, true);

		if (hasOscillator())
			setUsedInNetwork();
		
		setConnected();
	}
	
	return hasOscillator();
}



void GrSynthModulation::triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept {

	if (triggerInput(CIN_AUDIO, renderNote, length)) {
		adjustReqLength(inputReqLength(CIN_AUDIO));
	}
}



i32_t GrSynthModulation::trim(i32_t length) noexcept {
	
	if (inputExists(CIN_AUDIO))
		length = trimInput(CIN_AUDIO, length);

	adjustRenderLength(length);
		
	return length;
}



bool GrSynthModulation::render(const GrMusicRenderNote *renderNote) noexcept {
	
	bool result = true;
	
	if (shouldRender(renderNote)) {
		
		try {
			
            Gr::exc(!inputExists(CIN_AUDIO), Gr::SUCCESS);

			initInputReaders(renderNote);

			i32_t length = inputSampleCount(CIN_AUDIO);
            Gr::exc(length < 1, Gr::SUCCESS);

			checkRenderRequirements(renderNote, length, RENDER_FLAG_START_WRITE_BUFFER | RENDER_FLAG_NEEDS_PITCH_LUT);
				

			mBuffer->copySamples(inputBuffer(CIN_AUDIO), length, 0, 0, 0, 0);

			GrSignalChorus chorus;
			chorus.setPitchCenter(getCenter().real32());
			chorus.setPitchRange(getRange().real32());
			chorus.setModulationRate(getRate().real32());
			chorus.setMix(getMix().real32() / 100.0f);
			chorus.applyToChannel(mBuffer, 0, 0, length);
			
			mSampleCount = length;

			renderDone();
		}
		catch (gr_err_t excValue) {
			result = !renderErrOccurred(excValue);
		}
	}
	
	return result;
}



void GrSynthModulation::saveSpecificData(GrFile *file) {
	
    GrFile::checkBeforeWriting(file);
}
