//
//  GrSynthConvolver.cpp
//  GrLib
//
//  Created by Roald Christesen on 16.04.17.
//

#include "GrSynthConvolver.h"
#include "GrSynthConvolverEditor.h"

#include "GrAudio.h"
#include "GrSignal.h"
#include "GrWave.h"
#include "GrPartials.h"
#include "GrMusicRenderNote.h"
#include "GrFFT.h"



GrSynthConnectorSetupData GrSynthConvolver::gConnectorSetupData[] = {
	{ "Input", GrSynthConnector::FLAG_INPUT_AUDIO, 0.0f, -39.0f, 0.0f },
	{ "Link In", GrSynthConnector::FLAG_INPUT_LINK, -22.0f, 0.0f, -90.0f },
	{ "Link Out", GrSynthConnector::FLAG_OUTPUT_LINK, 39.0f, 0.0f, 90.0f },
	{ "Output", GrSynthConnector::FLAG_OUTPUT_AUDIO, 0.0f, 39.0f, 180.0f },
	{ nullptr }
};

GrParamSetupData GrSynthConvolver::gParamSetupData[] = {
	{ PARAM_CHANNEL, (char *)"Channel", 0, 0, 3 },
	{ PARAM_MIX, (char *)"Mix", 100, 0, 100 },
	{ PARAM_LEVEL, (char *)"Level", 100, 0, 500 },
	{ -1 }
};

GrSynthEditor *GrSynthConvolver::gEditor = nullptr;



GrSynthConvolver::GrSynthConvolver(GrModularSynth *modularSynth) noexcept : GrSynthModule(modularSynth) {

	if (!gEditor)
		gEditor = new GrSynthConvolverEditor();
	setEditor(gEditor);

	initConnectors(gConnectorSetupData);
	initParams(gParamSetupData);

	mCategory= ModuleCategory::Modulator;
	setFlags(FLAG_OUTPUT_IS_AUDIO | FLAG_FORCED_RENDER | FLAG_BIPOLAR);
	
    setColor(GrModularSynth::colorAtIndex(GrModularSynth::EFFECT_COLOR_INDEX));

	mIRBuffer = nullptr;
	mIRViewportRange.set(0, 44100, -1.1, 1.1);
}



GrSynthConvolver::~GrSynthConvolver() noexcept {
	
	delete mIRBuffer;
}



i32_t GrSynthConvolver::getChannelCount() noexcept {
	
	GrSynthConvolver *usedConvolver = getUsedConvolver();
	return usedConvolver->mIRBuffer ? usedConvolver->mIRBuffer->channelCount() : 0;
}



void GrSynthConvolver::validateChannel() noexcept {

	i32_t lastChannel = getChannelCount() - 1;
	if (getChannel() > lastChannel)
		setChannel(lastChannel);
}



GrSynthConvolver *GrSynthConvolver::getLinkedConvolver() noexcept {
	
	GrSynthConvolver *link = (GrSynthConvolver *)inputModuleAtIndex(CIN_LINK);
	if (link) {
		while (link->getLinkedConvolver()) {
			link = link->getLinkedConvolver();
		}
	}
	
	return link;
}



GrSynthConvolver *GrSynthConvolver::getUsedConvolver() noexcept {
	
	GrSynthConvolver *convolver = (GrSynthConvolver *)this;
	if (convolver) {
		while (convolver->getLinkedConvolver()) {
			convolver = convolver->getLinkedConvolver();
		}
	}

	return convolver;
}



void GrSynthConvolver::loadImpulseResponseFromFile(const GrString &filePath) noexcept {
	
    GR_RELEASE(mIRBuffer);
	mPath.clear();

	mIRBuffer = GrSignal::createFromFile(filePath);
	if (mIRBuffer) {

		if (mIRBuffer->sampleRate() != mSampleRate) {
		
			gr_err_t errCode = mIRBuffer->changeSampleRate(mSampleRate);
            if (errCode != Gr::SUCCESS) {
                GR_RELEASE(mIRBuffer);
            }
		}
		
		if (mIRBuffer) {
			mIRBuffer->normalize();
		}
		
		mPath.set(filePath);
	}
	
	
	instrumentChanged();
}



gr_err_t GrSynthConvolver::validateSpecific() noexcept {

	return Gr::ERR_NONE;
}



void GrSynthConvolver::clearConnections() noexcept {
	
	GrSynthModule::clearConnections();
}



bool GrSynthConvolver::checkConnections() noexcept {
	
	if (!isConnected()) {
		
		connect(CIN_AUDIO, true);
		connect(CIN_LINK);
		
		if (hasOscillator()) {
			setUsedInNetwork();
		}
		
		setConnected();
	}
	
	return hasOscillator();
}



void GrSynthConvolver::triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept {

	if (triggerInput(CIN_AUDIO, renderNote, length)) {
		adjustReqLength(inputReqLength(CIN_AUDIO));
	}
}



i32_t GrSynthConvolver::trim(i32_t length) noexcept {
	
	if (inputExists(CIN_AUDIO))
		length = trimInput(CIN_AUDIO, length);
		
	if (length > 0 && mIRBuffer)
		length += mIRBuffer->length() - 1;

	adjustRenderLength(length);
		
	return length;
}



bool GrSynthConvolver::render(const GrMusicRenderNote *renderNote) noexcept {
	
	bool result = true;
	
	if (shouldRender(renderNote)) {
		
		try {

			// Parameters
			
			i32_t channel = getChannel();
			r32_t mix = getMix().real32() / 100.0f;
			r32_t level = getLevel().real32() / 100.0f;
			bool bypass = isBypassed() || mix < FLT_EPSILON;

			GrSynthConvolver *linkedConvolver = getLinkedConvolver();
			GrSignal *irBuffer = linkedConvolver ? linkedConvolver->mIRBuffer : mIRBuffer;

			Gr::exc(!inputExists(CIN_AUDIO) || !irBuffer, Gr::SUCCESS);

			initInputReaders(renderNote);

			i32_t length = inputSampleCount(CIN_AUDIO);
			if (!bypass)
				length += irBuffer->length() - 1;

			Gr::exc(length < 1, Gr::SUCCESS);

			checkRenderRequirements(renderNote, length, RENDER_FLAG_START_WRITE_BUFFER);

			GrSignal *signal = inputBuffer(CIN_AUDIO);

			if (bypass) {
				mBuffer->copySamples(signal, inputSampleCount(CIN_AUDIO));
			}
			else {
				if (signal && irBuffer) {

					signal->convolveChannel(0,									// channel
                                            0,                                  // offset
                                            inputSampleCount(CIN_AUDIO),        // length
											irBuffer,							// irSignal
											channel,							// irChannel
                                            0,                                  // irOffset
                                            -1,                                 // irLength
											mBuffer,							// desSignal
                                            0);									// desChannel
											
					r32_t *s = signal->dataPtrReal32();
					r32_t *d = mBuffer->dataPtrReal32();

                    // Blend with original

                    r32_t sf = 1.0f - mix;
                    r32_t df = mix;
                    i32_t n = inputSampleCount(CIN_AUDIO);
                    i32_t i = 0;
                    for (; i < n; i++) {
                        *d = *d * df + *s * sf;
                        d++;
                        s++;
                    }
                    for (; i < length; i++) {
                        *d = *d * df;
                        d++;
                    }
				}
			}

			mSampleCount = length;

			mBuffer->scale(0, length, level);

			renderDone();
		}
		catch (gr_err_t excValue) {
			result = !renderErrOccurred(excValue);
		}
	}
	
	return result;
}



void GrSynthConvolver::drawSpecific(GrModularSynthView *view, GrGraphicContext &gc, bool highlightMode) noexcept {
	
	r32_t alpha = drawAlpha(highlightMode);
	r32_t scale = view->getScale();
	
	char buffer[20];
	snprintf(buffer, 20, "%d", getChannel() + 1);
	
    gc.drawTextInRect(buffer, mViewRect, GrAlignment::Center, view->font(), mColor, alpha);
}



void GrSynthConvolver::emptyingEditor() const noexcept {
	
	if (gEditor) {
		gEditor->emptyingEditor();
	}
}



void GrSynthConvolver::saveSpecificData(GrFile *file) {
	
    file->writeLineString("FilePath", mPath);
}



gr_err_t GrSynthConvolver::fileReaderSetCustomValue(GrFileReader *reader) noexcept {

    if (reader) {

        if (auto part = reader->lastPartFromStack()) {

            if (part->param() == "FilePath") {
                GrString newFilePath;
                if (GrFile::findFilePath(part->value(), reader->fileDirPath(), newFilePath)) {
                    
                    loadImpulseResponseFromFile(newFilePath);
                    if (!mIRBuffer) {
                        // TODO: Error message!
                    }
                }
                else {
                    // TODO: Error message!
                }
            }
        }
    }
    
    return Gr::SUCCESS;
}

