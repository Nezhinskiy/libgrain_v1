//
//  GrSynthBlender.cpp
//  GrLib
//
//  Created by Roald Christesen on 12.04.17.
//

#include "GrSynthBlender.h"
#include "GrSynthBlenderEditor.h"

#include "GrAudio.h"
#include "GrSignal.h"
#include "GrWave.h"
#include "GrPartials.h"
#include "GrMusicRenderNote.h"



GrSynthConnectorSetupData GrSynthBlender::gConnectorSetupData[] = {
	{ "Input 1", GrSynthConnector::FLAG_INPUT_AUDIO, 0.0f },	// Positions and rotation will be calculated later
	{ "Input 2", GrSynthConnector::FLAG_INPUT_AUDIO, 0.0f },
	{ "Input 3", GrSynthConnector::FLAG_INPUT_AUDIO, 0.0f },
	{ "Input 4", GrSynthConnector::FLAG_INPUT_AUDIO, 0.0f },
	{ "Blend", GrSynthConnector::FLAG_INPUT_ALL, -21.0f, 0.0f, -90.0f },
	{ "Audio Output", GrSynthConnector::FLAG_OUTPUT_AUDIO, 0.0f, 39.0f, 180.0f },
	{ nullptr }
};

GrParamSetupData GrSynthBlender::gParamSetupData[] = {
	{ PARAM_LEVEL_1, "Level1", 100, 0, 100, 0, 2 },
	{ PARAM_LEVEL_2, "Level2", 100, 0, 100, 0, 2 },
	{ PARAM_LEVEL_3, "Level3", 100, 0, 100, 0, 2 },
	{ PARAM_LEVEL_4, "Level4", 100, 0, 100, 0, 2 },
	{ -1 }
};

GrSynthEditor *GrSynthBlender::gEditor = nullptr;



GrSynthBlender::GrSynthBlender(GrModularSynth *modularSynth) noexcept : GrSynthModule(modularSynth) {

	if (!gEditor)
		gEditor = new GrSynthBlenderEditor();
	setEditor(gEditor);

	initConnectors(gConnectorSetupData);
	initParams(gParamSetupData);


	for (i32_t i = 0; i < INPUT_COUNT; i++) {
        if (auto connector = connectorPtrAtIndex(i)) {
            r32_t angle = -45.0f + 30.0f * i;
            connector->mPos.set(0.0f, -39.0f);
            connector->mPos.rotate(angle);
            connector->mWireDirection.rotate(angle);
        }
	}
	
	
	mCategory = ModuleCategory::Mixer;
	setFlags(FLAG_OUTPUT_IS_AUDIO | FLAG_FORCED_RENDER | FLAG_BIPOLAR | FLAG_CIRCLE);
	
    setColor(GrModularSynth::colorAtIndex(GrModularSynth::MIXER_COLOR_INDEX));
}



GrSynthBlender::~GrSynthBlender() noexcept {
}



gr_err_t GrSynthBlender::validateSpecific() noexcept {

	return Gr::ERR_NONE;
}



void GrSynthBlender::clearConnections() noexcept {
	
	GrSynthModule::clearConnections();
}



bool GrSynthBlender::checkConnections() noexcept {
	
	if (!isConnected()) {

		for (i32_t i = 0; i < INPUT_COUNT; i++) {
			connect(CIN_CH_1 + i, true);
			
//			if (_inS[i]) {
//				if (!_inS[i]->hasOscillator() && !_inS[i]->isOscillator())
//					_inS[i] = nullptr;	// Don´t use this input
//			}
		}

		if (hasOscillator()) {
			connect(CIN_BLEND);
		}

		if (inputExists(CIN_BLEND))
			setUsedInNetwork();

		setConnected();
	}
	
	return hasOscillator();
}



void GrSynthBlender::triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept {


	for (i32_t i = 0; i < INPUT_COUNT; i++) {
		if (inputShouldTrigger(i))
			if (triggerInput(i, renderNote, length)) {
				adjustReqLength(inputReqLength(i));
			}
		
//		if (trigger(_inS[i], renderNote, length)) {		// TODO:XXXX
//			adjustReqLength(_inS[i]->getReqLength());
//		}
	}

	triggerInput(CIN_BLEND, renderNote, reqLength());
}



i32_t GrSynthBlender::trim(i32_t length) noexcept {
	
	i32_t maxLength = 0;
	for (i32_t i = 0; i < INPUT_COUNT; i++) {
		if (inputExists(CIN_CH_1 + i)) {
			i32_t l = trimInput(CIN_CH_1 + i, length);
			GR_CLAMP_MIN(maxLength, l);
		}
	}

	adjustRenderLength(maxLength);
	trimInput(CIN_BLEND, maxLength);
		
	return maxLength;
}



bool GrSynthBlender::render(const GrMusicRenderNote *renderNote) noexcept {
	
	bool result = true;
	
	if (shouldRender(renderNote)) {
		
		try {
			
			if (!inputExists(CIN_BLEND))
                Gr::exc(Gr::ERR_FATAL);

			initInputReaders(renderNote);

			i32_t length = 0;
			i32_t audioInputIndex = 0;
			r32_t levels[INPUT_COUNT];
			r32_t *audioInputPtr[INPUT_COUNT];

			for (i32_t i = 0; i < INPUT_COUNT; i++) {

				if (inputExists(CIN_CH_1 + i)) {

					r32_t level = getLevel(i).real32() / 100;
					i32_t sampleCount = inputSampleCount(CIN_CH_1 + i);
					
					if (sampleCount > 0 && level > FLT_MIN) {
						if (length < sampleCount)
							length = sampleCount;
						levels[audioInputIndex] = level;
						audioInputPtr[audioInputIndex] = &mInputReaders[CIN_CH_1 + i]._mValue;
						audioInputIndex++;
					}
				}
			}

			i32_t audioInputCount = audioInputIndex;

            Gr::exc(length < 1 || audioInputCount < 1, Gr::SUCCESS);


			checkRenderRequirements(renderNote, length, RENDER_FLAG_START_WRITE_BUFFER);
			
				
			if (audioInputCount == 1) {
				
				for (i32_t i = 0; i < length; i++) {
					// TODO: Optimization: Copy buffer and scale
					readInputs();
					writeToBuffer(*audioInputPtr[0] * levels[0]);
				}
			}
			else if (audioInputCount == 2) {

				for (i32_t i = 0; i < length; i++) {
					
					readInputs();
					r32_t blend = mInputReaders[CIN_BLEND]._mValue;

					writeToBuffer(blend * *audioInputPtr[0] * levels[0] + (1.0f - blend) * *audioInputPtr[1] * levels[1]);
				}
			}
			else if (audioInputCount == 3) {

				for (i32_t i = 0; i < length; i++) {
					
					readInputs();
					r32_t blend = mInputReaders[CIN_BLEND]._mValue;

					if (blend < 0.5f) {
						blend += blend;
						writeToBuffer(blend * *audioInputPtr[1] * levels[1] + (1.0f - blend) * *audioInputPtr[2] * levels[2]);
					}
					else {
						blend = blend + blend - 1.0f;
						writeToBuffer(blend * *audioInputPtr[0] * levels[0] + (1.0f - blend) * *audioInputPtr[1] * levels[1]);
					}
				}
			}
			else if (audioInputCount == 4) {

				r32_t threshold1 = 1.0f / 3;
				r32_t threshold2 = 2.0f / 3;
				
				for (i32_t i = 0; i < length; i++) {
					
					readInputs();
					r32_t blend = mInputReaders[CIN_BLEND]._mValue;
					
					if (blend < threshold1) {
						blend *= 3.0f;
						writeToBuffer(blend * *audioInputPtr[2] * levels[2] + (1.0f - blend) * *audioInputPtr[3] * levels[3]);
					}
					else if (blend < threshold2) {
						blend = (blend - threshold1) * 3.0f;
						writeToBuffer(blend * *audioInputPtr[1] * levels[1] + (1.0f - blend) * *audioInputPtr[2] * levels[2]);
					}
					else {
						blend = (blend - threshold2) * 3.0f;
						writeToBuffer(blend * *audioInputPtr[0] * levels[0] + (1.0f - blend) * *audioInputPtr[1] * levels[1]);
					}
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



void GrSynthBlender::drawSpecific(GrModularSynthView *view, GrGraphicContext &gc, bool highlightMode) noexcept {

	GrRGB textColor(1.0f);
//	r32_t alpha = highlightMode && !isSelected() && !isHighlighted() ? 0.2f : 0.7f;
	
	GrRectd textRect = mViewRect;
	
    gc.save();
	
    gc.restore();
}



void GrSynthBlender::saveSpecificData(GrFile *file) {
	
    GrFile::checkBeforeWriting(file);
}

