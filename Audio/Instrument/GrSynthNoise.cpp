//
//  GrSynthNoise.cpp
//  GrLib
//
//  Created by Roald Christesen on 03.09.16.
//

#include "GrSynthNoise.h"
#include "GrSynthNoiseEditor.h"

#include "GrAudio.h"
#include "GrSignal.h"
#include "GrWave.h"
#include "GrPartials.h"
#include "GrMusicRenderNote.h"
#include "GrPerlinNoise.h"



GrSynthConnectorSetupData GrSynthNoise::gConnectorSetupData[] = {
	{ "Amplitude", GrSynthConnector::FLAG_INPUT_ALL, -22.0f, 0.0f, -90.0f },
	{ "Audio Output", GrSynthConnector::FLAG_OUTPUT_AUDIO, 0.0f, 39.0f, 180.0f },
	{ nullptr }
};

GrParamSetupData GrSynthNoise::gParamSetupData[] = {
	{ PARAM_MODE, "Mode", 0, 0, MODE_COUNT - 1 },
	{ PARAM_MIN_DISTANCE, "MinDistance", 0, 0, 10000 },
	{ PARAM_MAX_DISTANCE, "MinDistance", 0, 0, 10000 },
	{ PARAM_RELEASE_TIME, "ReleaseTime", 0, 0, 1000 },
	{ PARAM_SPEED, "ReleaseTime", 0, 0, 1000 },
	{ -1 }
};



GrSynthEditor *GrSynthNoise::gEditor = nullptr;



GrSynthNoise::GrSynthNoise(GrModularSynth *modularSynth) noexcept : GrSynthModule(modularSynth) {

	if (!gEditor)
		gEditor = new GrSynthNoiseEditor();
	setEditor(gEditor);

	initConnectors(gConnectorSetupData);
	initParams(gParamSetupData);

	setCategory(ModuleCategory::Oscillator);
	setFlags(FLAG_OUTPUT_IS_AUDIO | FLAG_FORCED_TRIGGER | FLAG_BIPOLAR);
    setColor(GrModularSynth::colorAtIndex(GrModularSynth::OSC_COLOR_INDEX));
}



GrSynthNoise::~GrSynthNoise() noexcept {
}



gr_err_t GrSynthNoise::validateSpecific() noexcept {

	return Gr::ERR_NONE;
}



void GrSynthNoise::clearConnections() noexcept {
	
	GrSynthModule::clearConnections();
}



bool GrSynthNoise::checkConnections() noexcept {
	
	if (!isConnected()) {

		mInputModules[CIN_AMP] = connect(CIN_AMP);
		
		setConnected();
		setUsedInNetwork();
	}
	
	return true;	// Is an oscillator
}



void GrSynthNoise::triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept {

	triggerInput(CIN_AMP, renderNote, length);
}



i32_t GrSynthNoise::trim(i32_t length) noexcept {
	
	adjustRenderLength(length);
	
	trimInput(CIN_AMP, length);

	return length;
}



bool GrSynthNoise::render(const GrMusicRenderNote *renderNote) noexcept {
	
	bool result = true;

	if (shouldRender(renderNote)) {

		try {
			checkRenderRequirements(renderNote,
									mRenderLength,
									RENDER_FLAG_START_WRITE_BUFFER | RENDER_FLAG_NEEDS_PITCH_LUT);
			
			initInputReaders(renderNote);
			
			i32_t noiseMode = getMode();

			if (noiseMode == MODE_WHITE) {
			
				for (i32_t sampleIndex = 0; sampleIndex < mRenderLength; sampleIndex++) {
					readInputs();
					r32_t value = Gr::whiteNoise();
					if (mInputReaders[CIN_AMP].mUsed)
						value *= mInputReaders[CIN_AMP]._mValue;

					writeToBuffer(value);
				}
			}
			else if (noiseMode == MODE_PERLIN) {

				// TODO: Which parameters for Perlin Noise?
				
				GrPerlinNoise perlinNoise;
				r64_t step = 1.0 / (getSpeed().real64() * 100);
				r64_t x = Gr::random(step * 100.0f);
				r64_t y = Gr::random(step * 100.0f);
				r64_t z = Gr::random(step * 100.0f);
				for (i32_t sampleIndex = 0; sampleIndex < mRenderLength; sampleIndex++) {
					readInputs();
					r32_t value = perlinNoise.noise(x, y, z) * 2.0 - 1.0;
					if (mInputReaders[CIN_AMP].mUsed)
						value *= mInputReaders[CIN_AMP]._mValue;
					writeToBuffer(value);
					mBuffer->fadeIn(0, 20);
					x += step;
					y += step;
					z += step;
				}
			}
			else if (noiseMode == MODE_CLICKS) {
				
				i32_t minN = (i32_t)(getMinDistance().real64() * mSampleRate / 1000.0);
				i32_t maxN = (i32_t)(getMaxDistance().real64() * mSampleRate / 1000.0);
				Gr::swapMinInt32(minN, maxN);
				i32_t count = 0;
				r64_t value = 0.0;
				r64_t f = GrSignal::releaseCoef(1.0, 0.0, GrAudio::gEnvelopeMinLevel, mSampleRate, getReleaseTime().real64() / 1000.0);
				for (i32_t sampleIndex = 0; sampleIndex < mRenderLength; sampleIndex++) {

					readInputs();

					if (count <= 0) {
						value += 1.0f;
						count = Gr::randomInt32(minN, maxN);
					}

					if (value > FLT_EPSILON) {
						if (mInputReaders[CIN_AMP].mUsed)
							value *= mInputReaders[CIN_AMP]._mValue;
						writeToBuffer(value * Gr::randomBipolar());
						value *= f;
					}
					else {
						writeToBuffer(0.0f);
					}
					
					count--;
				}
			}
			
			renderDone();			
		}
		catch (gr_err_t excValue) {
			result = !renderErrOccurred(excValue);
		}
	}
	
	return result;
}



void GrSynthNoise::saveSpecificData(GrFile *file) {
	
    GrFile::checkBeforeWriting(file);
}
