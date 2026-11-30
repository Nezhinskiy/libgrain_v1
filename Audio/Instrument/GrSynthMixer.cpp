//
//  GrSynthMixer.cpp
//  GrLib
//
//  Created by Roald Christesen on 13.08.16.
//

#include "GrSynthMixer.h"
#include "GrSynthMixerEditor.h"

#include "GrAudio.h"
#include "GrSignal.h"
#include "GrMusicRenderNote.h"
#include "GrModularSynthView.h"
#include "GrGraphicContext.h"
#include "GrSimpleSlider.h"



GrSynthConnectorSetupData GrSynthMixer::gConnectorSetupData[] = {
	{ "Input 1", GrSynthConnector::FLAG_INPUT_AUDIO, 0.0f, -47.0f, 0.0f },
	{ "Input 2", GrSynthConnector::FLAG_INPUT_AUDIO, 0.0f, -47.0f, 00.0f },
	{ "Input 3", GrSynthConnector::FLAG_INPUT_AUDIO, 0.0f, -47.0f, 0.0f },
	{ "Input 4", GrSynthConnector::FLAG_INPUT_AUDIO, 0.0f, -47.0f, 0.0f },
	{ "Input 5", GrSynthConnector::FLAG_INPUT_AUDIO, 0.0f, -47.0f, 0.0f },
	{ "Input 6", GrSynthConnector::FLAG_INPUT_AUDIO, 0.0f, -47.0f, 0.0f },
	{ "Input 7", GrSynthConnector::FLAG_INPUT_AUDIO, 0.0f, -47.0f, 0.0f },
	{ "Input 8", GrSynthConnector::FLAG_INPUT_AUDIO, 0.0f, -47.0f, 0.0f },
	{ "Audio Output", GrSynthConnector::FLAG_OUTPUT_AUDIO, 0.0f, 47.0f, 180.0f },
	{ nullptr }
};

GrParamSetupData GrSynthMixer::gParamSetupData[] = {
	{ PARAM_LEVEL_1, (char *)"Level1", 0, 0, 100, 0, 2, 1, 10 },
	{ PARAM_LEVEL_2, (char *)"Level2", 0, 0, 100, 0, 2, 1, 10 },
	{ PARAM_LEVEL_3, (char *)"Level3", 0, 0, 100, 0, 2, 1, 10 },
	{ PARAM_LEVEL_4, (char *)"Level4", 0, 0, 100, 0, 2, 1, 10 },
	{ PARAM_LEVEL_5, (char *)"Level5", 0, 0, 100, 0, 2, 1, 10 },
	{ PARAM_LEVEL_6, (char *)"Level6", 0, 0, 100, 0, 2, 1, 10 },
	{ PARAM_LEVEL_7, (char *)"Level7", 0, 0, 100, 0, 2, 1, 10 },
	{ PARAM_LEVEL_8, (char *)"Level8", 0, 0, 100, 0, 2, 1, 10 },
	{ PARAM_MUTE_1, (char *)"Mute1", 0, 0, 1 },
	{ PARAM_MUTE_1, (char *)"Mute2", 0, 0, 1 },
	{ PARAM_MUTE_1, (char *)"Mute3", 0, 0, 1 },
	{ PARAM_MUTE_1, (char *)"Mute4", 0, 0, 1 },
	{ PARAM_MUTE_1, (char *)"Mute5", 0, 0, 1 },
	{ PARAM_MUTE_1, (char *)"Mute6", 0, 0, 1 },
	{ PARAM_MUTE_1, (char *)"Mute7", 0, 0, 1 },
	{ PARAM_MUTE_1, (char *)"Mute8", 0, 0, 1 },
	{ -1 }
};

GrSynthEditor *GrSynthMixer::gEditor = nullptr;



GrSynthMixer::GrSynthMixer(GrModularSynth *modularSynth) noexcept : GrSynthModule(modularSynth) {
	
	if (!gEditor)
		gEditor = new GrSynthMixerEditor();
	setEditor(gEditor);

	initConnectors(gConnectorSetupData);
	initParams(gParamSetupData);

	updateDimensions();

	
	mCategory = ModuleCategory::Mixer;
	setFlags(FLAG_OUTPUT_IS_AUDIO | FLAG_FORCED_RENDER | FLAG_BIPOLAR);
	mInputCount = _mChannelCount;
	mHeight = 80.0f;

    setColor(GrModularSynth::colorAtIndex(GrModularSynth::MIXER_COLOR_INDEX));
}



GrSynthMixer::~GrSynthMixer() noexcept {
}



void GrSynthMixer::updateDimensions() noexcept {
	
	mWidth = _mChannelCount * _mChannelWidth + _mChannelWidth;
	r32_t x = -(r32_t)_mChannelCount / 2 * _mChannelWidth + _mChannelWidth / 2;

	for (i32_t channel = 0; channel < _mChannelCount; channel++) {
        if (auto connector = connectorPtrAtIndex(CIN_1 + channel)) {
            connector->mPos.mX = x;
            x += _mChannelWidth;
        }
	}
}



void GrSynthMixer::drawSpecific(GrModularSynthView *view, GrGraphicContext &gc, bool highlightMode) noexcept {
	
	if (view) {
		
		GrRGB bgColor = view->uiColor(Gr::UI_COLOR_EDITOR_BG);
		GrRGB fgColor = view->uiColor(Gr::UI_COLOR_EDITOR_FG);
		GrRGB color = this->color();
		GrRGB dimmedColor(color, bgColor, view->getDimFactor());
		

		if (highlightMode ? (isSelected() || isHighlighted() ? false : true) : false) {
			color.setBlend(bgColor, view->getDimFactor());
			dimmedColor.setBlend(bgColor, view->getDimFactor());
		}


		for (i32_t channel = 0; channel < _mChannelCount; channel++) {
			
			GrRectd r(mPos.mX - _mChannelWidth * _mChannelCount / 2 + channel * _mChannelWidth + 2,
					  mPos.mY - mHeight / 2 + 8 + 4,
					  _mChannelWidth - 4, mHeight - 22);
//			view->transformRectToView(r);
			mSlider[channel].setRect(r);
			mSlider[channel].setColor(color);
			mSlider[channel].setRange(0, 100);
			mSlider[channel].setValue(getLevel(channel).real32());
			mSlider[channel].setMute(getMute(channel));
			mSlider[channel].draw(view, gc);
		}
	}
}



bool GrSynthMixer::inputShouldRead(i32_t inputIndex) noexcept {
	
	if (inputExists(inputIndex)) {
		if (inputIndex >= CIN_FIRST_CHANNEL && inputIndex <= CIN_LAST_CHANNEL) {
			i32_t channel = inputIndex - CIN_FIRST_CHANNEL;
			if (getLevel(channel).isPositive() && !getMute(channel)) {
				return true;
			}
		}
	}
	
	return false;
}



void GrSynthMixer::clearConnections() noexcept {
	
	GrSynthModule::clearConnections();
	
	_mConnectedChannelMask = 0x0;
}



bool GrSynthMixer::checkConnections() noexcept {
	
	if (!isConnected()) {

		for (i32_t channel = 0; channel < _mChannelCount; channel++) {

			if (connect(CIN_1 + channel, true))
				_mConnectedChannelMask |= 0x1 << channel;

			
//			if (GrSynthModule *module = getChannelModule(channel)) {
//				if (module->checkConnections())
//					_mConnectedChannelMask |= 0x1 << channel;
//			}
		}

		if (_mConnectedChannelMask != 0x0) {

			setUsedInNetwork();
			setHasOscillator();
		}

		setConnected();
	}

	return hasOscillator();
}



void GrSynthMixer::triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept {

	for (i32_t channel = 0; channel < _mChannelCount; channel++) {
		if (doesChannelRender(channel))
			triggerInput(CIN_1 + channel, renderNote, length);
	}
}



i32_t GrSynthMixer::trim(i32_t length) noexcept {
	
	i32_t maxLength = 0;
	for (i32_t channel = 0; channel < _mChannelCount; channel++) {

		if (doesChannelRender(channel)) {
		
			i32_t channelLength = trimInput(CIN_1 + channel, length);
			GR_CLAMP_MIN(maxLength, channelLength);
		}
	}

	adjustRenderLength(maxLength);
	
	return maxLength;
}



bool GrSynthMixer::render(const GrMusicRenderNote *renderNote) noexcept {

	bool result = true;

	if (shouldRender(renderNote)) {
		
		try {
			i32_t maxModuleSampleCount = 0;
			u16_t channelMask = 0x0;
			
			initInputReaders(renderNote);

			
			// Max length and channel masks

			for (i32_t channel = 0; channel < _mChannelCount; channel++) {

				if (doesChannelRender(channel)) {
					i32_t n = inputSampleCount(CIN_1 + channel);
					if (n > maxModuleSampleCount)
						maxModuleSampleCount = n;
					if (n > 0)
						channelMask |= 0x1 << channel;
				}
			}
			

			// Mix channels

			if (maxModuleSampleCount > 0) {

				mSampleCount = maxModuleSampleCount;
				checkRenderRequirements(renderNote, mSampleCount, 0x0);
				mBuffer->clear(maxModuleSampleCount);

				for (i32_t channel = 0; channel < _mChannelCount; channel++) {
					if (channelMask & (0x1 << channel)) {
						if (GrSynthModule *module = getChannelModule(channel)) {
							mixBuffer(module, getChannelAmplitude(channel));
						}
					}
				}
			}
			else
				mSampleCount = 0;
			
			renderDone();
		}
		catch (gr_err_t excValue) {
			result = !renderErrOccurred(excValue);
		}
	}
	
	return result;
}



bool GrSynthMixer::doesChannelRender(i32_t channel) const noexcept {
	
	if (GrSynthModule *module = getChannelModule(channel)) {
		if (module->hasOscillator() || module->isOscillator()) {
			if (!getMute(channel) && getLevel(channel).isPositive())
				return true;
		}
	}

	return false;
}



GrString GrSynthMixer::getChannelModuleName(i32_t channel) const noexcept {
	
	GrSynthModule *module = getChannelModule(channel);
	return module ? module->name() : GrString::emptyString();
}



void GrSynthMixer::saveSpecificData(GrFile *file) {
	
    GrFile::checkBeforeWriting(file);
}
