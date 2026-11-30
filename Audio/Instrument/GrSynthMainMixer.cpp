//
//  GrSynthMainMixer.cpp
//  GrLib
//
//  Created by Roald Christesen on 01.08.17.
//

#include "GrSynthMainMixer.h"
#include "GrSynthMainMixerEditor.h"

#include "GrAudio.h"
#include "GrAudioSpatSys.h"
#include "GrSignal.h"
#include "GrMusicRenderNote.h"
#include "GrModularSynth.h"
#include "GrModularSynthView.h"
#include "GrGraphicContext.h"
#include "GrSimpleSlider.h"



GrSynthConnectorSetupData GrSynthMainMixer::gConnectorSetupData[] = {
	{ "Input 1", GrSynthConnector::FLAG_INPUT_AUDIO, 0.0f, -47.0f, 0.0f },
	{ "Input 2", GrSynthConnector::FLAG_INPUT_AUDIO, 0.0f, -47.0f, 00.0f },
	{ "Input 3", GrSynthConnector::FLAG_INPUT_AUDIO, 0.0f, -47.0f, 0.0f },
	{ "Input 4", GrSynthConnector::FLAG_INPUT_AUDIO, 0.0f, -47.0f, 0.0f },
	{ "Input 5", GrSynthConnector::FLAG_INPUT_AUDIO, 0.0f, -47.0f, 0.0f },
	{ "Input 6", GrSynthConnector::FLAG_INPUT_AUDIO, 0.0f, -47.0f, 0.0f },
	{ "Input 7", GrSynthConnector::FLAG_INPUT_AUDIO, 0.0f, -47.0f, 0.0f },
	{ "Input 8", GrSynthConnector::FLAG_INPUT_AUDIO, 0.0f, -47.0f, 0.0f },
	{ "Audio Output", GrSynthConnector::FLAG_OUTPUT_AUDIO | GrSynthConnector::FLAG_HIDDEN, 0.0f, 47.0f, 180.0f },
	{ nullptr }
};

GrParamSetupData GrSynthMainMixer::gParamSetupData[] = {
	{ PARAM_LEVEL1, (char *)"Level1", 100, 0, 100, 0, 2 },
	{ PARAM_LEVEL2, (char *)"Level2", 0, 0, 100, 0, 2 },
	{ PARAM_LEVEL3, (char *)"Level3", 0, 0, 100, 0, 2 },
	{ PARAM_LEVEL4, (char *)"Level4", 0, 0, 100, 0, 2 },
	{ PARAM_LEVEL5, (char *)"Level5", 0, 0, 100, 0, 2 },
	{ PARAM_LEVEL6, (char *)"Level6", 0, 0, 100, 0, 2 },
	{ PARAM_LEVEL7, (char *)"Level7", 0, 0, 100, 0, 2 },
	{ PARAM_LEVEL8, (char *)"Level8", 0, 0, 100, 0, 2 },
    { PARAM_PAN1, (char *)"Pan1", 0, -180, 180, 0, 2 },
    { PARAM_PAN2, (char *)"Pan2", 0, -180, 180, 0, 2 },
    { PARAM_PAN3, (char *)"Pan3", 0, -180, 180, 0, 2 },
    { PARAM_PAN4, (char *)"Pan4", 0, -180, 180, 0, 2 },
    { PARAM_PAN5, (char *)"Pan5", 0, -180, 180, 0, 2 },
    { PARAM_PAN6, (char *)"Pan6", 0, -180, 180, 0, 2 },
    { PARAM_PAN7, (char *)"Pan7", 0, -180, 180, 0, 2 },
    { PARAM_PAN8, (char *)"Pan8", 0, -180, 180, 0, 2 },
    { PARAM_SPAT_DISTANCE1, (char *)"Distance1", 1, 0, 2, 0, 2 },
    { PARAM_SPAT_DISTANCE2, (char *)"Distance2", 1, 0, 2, 0, 2 },
    { PARAM_SPAT_DISTANCE3, (char *)"Distance3", 1, 0, 2, 0, 2 },
    { PARAM_SPAT_DISTANCE4, (char *)"Distance4", 1, 0, 2, 0, 2 },
    { PARAM_SPAT_DISTANCE5, (char *)"Distance5", 1, 0, 2, 0, 2 },
    { PARAM_SPAT_DISTANCE6, (char *)"Distance6", 1, 0, 2, 0, 2 },
    { PARAM_SPAT_DISTANCE7, (char *)"Distance7", 1, 0, 2, 0, 2 },
    { PARAM_SPAT_DISTANCE8, (char *)"Distance8", 1, 0, 2, 0, 2 },
    { PARAM_SPAT_ELEVATION1, (char *)"Elevation1", 0, -2, 2, 0, 2 },
    { PARAM_SPAT_ELEVATION2, (char *)"Elevation2", 0, -2, 2, 0, 2 },
    { PARAM_SPAT_ELEVATION3, (char *)"Elevation3", 0, -2, 2, 0, 2 },
    { PARAM_SPAT_ELEVATION4, (char *)"Elevation4", 0, -2, 2, 0, 2 },
    { PARAM_SPAT_ELEVATION5, (char *)"Elevation5", 0, -2, 2, 0, 2 },
    { PARAM_SPAT_ELEVATION6, (char *)"Elevation6", 0, -2, 2, 0, 2 },
    { PARAM_SPAT_ELEVATION7, (char *)"Elevation7", 0, -2, 2, 0, 2 },
    { PARAM_SPAT_ELEVATION8, (char *)"Elevation8", 0, -2, 2, 0, 2 },
    { PARAM_MUTE1, (char *)"Mute1", 0, 0, 1 },
    { PARAM_MUTE2, (char *)"Mute2", 0, 0, 1 },
    { PARAM_MUTE3, (char *)"Mute3", 0, 0, 1 },
    { PARAM_MUTE4, (char *)"Mute4", 0, 0, 1 },
    { PARAM_MUTE5, (char *)"Mute5", 0, 0, 1 },
    { PARAM_MUTE6, (char *)"Mute6", 0, 0, 1 },
    { PARAM_MUTE7, (char *)"Mute7", 0, 0, 1 },
    { PARAM_MUTE8, (char *)"Mute8", 0, 0, 1 },
    { PARAM_SOLO1, (char *)"Solo1", 0, 0, 1 },
    { PARAM_SOLO2, (char *)"Solo2", 0, 0, 1 },
    { PARAM_SOLO3, (char *)"Solo3", 0, 0, 1 },
    { PARAM_SOLO4, (char *)"Solo4", 0, 0, 1 },
    { PARAM_SOLO5, (char *)"Solo5", 0, 0, 1 },
    { PARAM_SOLO6, (char *)"Solo6", 0, 0, 1 },
    { PARAM_SOLO7, (char *)"Solo7", 0, 0, 1 },
    { PARAM_SOLO8, (char *)"Solo8", 0, 0, 1 },
	{ -1 }
};



GrSynthEditor *GrSynthMainMixer::gEditor = nullptr;



GrSynthMainMixer::GrSynthMainMixer(GrModularSynth *modularSynth) noexcept : GrSynthModule(modularSynth) {
	
	if (!gEditor)
		gEditor = new GrSynthMainMixerEditor();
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



GrSynthMainMixer::~GrSynthMainMixer() noexcept {
}



void GrSynthMainMixer::updateDimensions() noexcept {
	
	mWidth = _mChannelCount * _mChannelWidth + _mChannelWidth;
	r32_t x = -(r32_t)_mChannelCount / 2 * _mChannelWidth + _mChannelWidth / 2;

	for (i32_t channel = 0; channel < _mChannelCount; channel++) {
        if (auto connector = connectorPtrAtIndex(CIN_CH1 + channel)) {
            connector->mPos.mX = x;
            x += _mChannelWidth;
        }
	}
}



void GrSynthMainMixer::drawSpecific(GrModularSynthView *view, GrGraphicContext &gc, bool highlightMode) noexcept {
	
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
			mSlider[channel].setValue(level(PARAM_LEVEL1 + channel).real32());
			mSlider[channel].setMute(!isChannelEnabled(channel));
			mSlider[channel].draw(view, gc);
		}
	}
}



bool GrSynthMainMixer::inputShouldRead(i32_t inputIndex) noexcept {
    
    if (inputExists(inputIndex)) {
        if (inputIndex >= CIN_CH1 && inputIndex <= CIN_CH8) {
            return doesChannelRender(inputIndex - CIN_CH1);
        }
    }
    
    return false;
}



void GrSynthMainMixer::clearConnections() noexcept {
	
	GrSynthModule::clearConnections();
	
	_mConnectedChannelMask = 0x0;
}



bool GrSynthMainMixer::checkConnections() noexcept {
	
	if (!isConnected()) {

		for (i32_t channel = 0; channel < _mChannelCount; channel++) {
			GrSynthModule *module = connect(CIN_CH1 + channel, true);
			if (module) {
				_mConnectedChannelMask |= 0x1 << channel;
			}
		}

		if (_mConnectedChannelMask != 0x0) {

			setUsedInNetwork();
			setHasOscillator();
		}

		setConnected();
	}

	return hasOscillator();
}



void GrSynthMainMixer::triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept {

	for (i32_t channel = 0; channel < _mChannelCount; channel++) {
		if (doesChannelRender(channel)) {
			triggerInput(CIN_CH1 + channel, renderNote, length);
		}
	}
}



i32_t GrSynthMainMixer::trim(i32_t length) noexcept {
	
	i32_t maxLength = 0;

	for (i32_t channel = 0; channel < _mChannelCount; channel++) {

		if (doesChannelRender(channel)) {

			i32_t channelLength = trimInput(CIN_CH1 + channel, length);
			if (channelLength > maxLength)
				maxLength = channelLength;
		}
	}
	
	adjustRenderLength(maxLength);
	
	return maxLength;
}



bool GrSynthMainMixer::render(const GrMusicRenderNote *renderNote) noexcept {

	bool result = true;

	if (shouldRender(renderNote)) {
		
		try {
			i32_t maxModuleSampleCount = 0;
			u16_t channelMask = 0x0;

			initInputReaders(renderNote);

            GrAudioSpatSys *spatSys = this->spatSys();
            Gr::exc(!spatSys, ERR_MISSING_SPAT_SYS);


            // Render channels

			for (i32_t channel = 0; channel < _mChannelCount; channel++) {
			
				if (doesChannelRender(channel)) {

                    if (GrSynthModule *module = getChannelModule(channel)) {

						if (module->render(renderNote)) {
							i32_t n = module->sampleCount();
							if (n > 0)
								channelMask |= 0x1 << channel;
							if (n > maxModuleSampleCount)
								maxModuleSampleCount = n;
						}
					}
				}
			}


			// Mix channels
			
			if (maxModuleSampleCount > 0) {

                mSampleCount = maxModuleSampleCount;
				checkRenderRequirements(renderNote, mSampleCount, 0x0);
				if (!checkBuffer(maxModuleSampleCount, spatSys->getSpeakerCount())) {
                    Gr::exc(ERR_BUFFER_ERROR);
				}

				mBuffer->clear(maxModuleSampleCount);

				for (i32_t channel = 0; channel < _mChannelCount; channel++) {
					if (channelMask & (0x1 << channel)) {
						mixChannel(renderNote, channel);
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



bool GrSynthMainMixer::isChannelConnected(i32_t channel) const noexcept {

	return isChannel(channel) ? getChannelModule(channel) != nullptr : false;
}



bool GrSynthMainMixer::doesChannelRender(i32_t channel) const noexcept {
	
	if (GrSynthModule *module = getChannelModule(channel)) {
        
		if (module->hasOscillator() || module->isOscillator()) {
            if (level(channel).isPositive()) {
                return isChannelEnabled(channel);
/*
                if (mSolo[channel]) {
                    return true;
                }
                else if (!isInSoloState() && !mMute[channel]) {
                    return true;
                }
 */
            }
		}
	}

	return false;
}



bool GrSynthMainMixer::isChannelEnabled(i32_t channel) const noexcept {

    return (solo(channel) || (!isInSoloState() && !mute(channel)));
}




GrSynthModule *GrSynthMainMixer::getChannelModule(i32_t channel) const noexcept {
	
	return connectedInputModule(CIN_CH1 + channel);
}



GrString GrSynthMainMixer::getChannelModuleName(i32_t channel) const noexcept {
	
	GrSynthModule *module = getChannelModule(channel);
	return module ? module->name() : GrString::emptyString();
}



void GrSynthMainMixer::mixChannel(const GrMusicRenderNote *renderNote, i32_t channel) {

    if (isChannel(channel) && renderNote) {

		GrSynthModule *module = getChannelModule(channel);
		GrAudioSpatSys *spatSys = this->spatSys();

		r32_t mixAmplitude = getChannelAmplitude(channel);
				
		if (module && spatSys && mixAmplitude > FLT_MIN) {

			i32_t outChannelCount = spatSys->getSpeakerCount();
			i32_t srcSampleCount = module->sampleCount();

			i32_t spatialIndex = getSpatialIndex(channel);
			bool useSpatialEffect = spatialIndex > 0;
//			i32_t spatialMode = useSpatialEffect ? getSpatialMode(spatialIndex) : SPATIAL_MODE_OFF;

			GrSignal *srcBuffer = module->buffer();
			GrSignal *desBuffer = buffer();
			
			if (srcBuffer && desBuffer) {

                Gr::exc(desBuffer->length() < srcSampleCount, Gr::ERR_FATAL);

				if (!useSpatialEffect) {
					
                    auto noteAudioLocation = renderNote->getAudioLocation();
                    noteAudioLocation.mX += this->pan(channel).real32();
                    
                    // TODO: Animation by Connectors

                    spatSys->setLocation(noteAudioLocation);
					r32_t levels[GrAudioSpatSys::MAX_SPEAKERS];
					for (i32_t i = 0; i < outChannelCount; i++) {
						levels[i] = spatSys->getSpeakerLevel(i) * mixAmplitude;
					}

					i32_t dStep = desBuffer->sampleStep();
					for (i32_t i = 0; i < outChannelCount; i++) {
						if (levels[i] > FLT_MIN) {
							r32_t *s = srcBuffer->dataPtrReal32();
							r32_t *d = desBuffer->dataPtrReal32(i);
							r32_t l = levels[i];
							for (i32_t i = 0; i < srcSampleCount; i++) {
								*d += *s++ * l;
								d += dStep;
							}
						}
					}
				}
				else {
					//	i32_t startSampleIndex = renderNote->getStartSampleIndex();

					/*
					// TODO:#####
					// als.randomize(mSpatialRandom[spatialIndex].getReal32() / 100.0f);

					r64_t anglePerSample = 0.0;
					r64_t startAngle = 0.0;
					r64_t angle = 0.0;
					r64_t cycleDegree = 360.0;
				
					switch (spatialMode) {
						case SPATIAL_MODE_ROTATE:
							cycleDegree = 360.0;
							break;
						
						case SPATIAL_MODE_PAN:
						case SPATIAL_MODE_MOVE_FRONT_BACK:
						case SPATIAL_MODE_MOVE_LEFT_RIGHT:
						case SPATIAL_MODE_MOVE_DIAGONAL:
							cycleDegree = M_TAU;
							break;
					}

					anglePerSample = getSpatialSpeed(spatialIndex).getReal64() * cycleDegree / mSampleRate;
					startAngle = startSampleIndex * anglePerSample;
					startAngle = startAngle - (i64_t)(startAngle / cycleDegree) * cycleDegree;
					if (!getSpatialRestart(spatialIndex))
						angle = startAngle;

					GrVec3d startPos = als.getAudioPos();		// Start position for each channel
				
					r64_t spatialSpanAngle = useSpatialEffect ? getSpatialAmount(spatialIndex).getReal64() : 0.0;
				
					r32_t *s = sBuffer->getDataPtrReal32();
					r32_t *d = dBuffer->getDataPtrReal32();

					for (i32_t sampleIndex = 0; sampleIndex < sampleCount; sampleIndex++) {

						als.lookUpLevels(levels);

						als.setAudioPos(startPos);

						switch (spatialMode) {
							case SPATIAL_MODE_ROTATE:
								als.rotatePos(angle);
								break;
								
							case SPATIAL_MODE_PAN:
								als.rotatePos(std::sin(angle) * spatialSpanAngle);
								break;
								
							case SPATIAL_MODE_MOVE_FRONT_BACK:
								// als.scalePosY(std::sin(angle));
								break;
								
							case SPATIAL_MODE_MOVE_LEFT_RIGHT:
								// als.scalePosX(std::sin(angle));
								break;
								
							case SPATIAL_MODE_MOVE_DIAGONAL:
								// TODO:!!!!!
								break;
						}
						
						angle += anglePerSample;
						if (angle > cycleDegree)
							angle -= cycleDegree;
						else if (angle < -cycleDegree)
							angle += cycleDegree;

						for (i32_t c = 0; c < 4; c++) {
							*d++ += *s * levels[c] * mixAmplitude;
						}
						
						s++;
					}
					*/
				}
			}
		}
	}
}



void GrSynthMainMixer::saveSpecificData(GrFile *file) {
	
    GrFile::checkBeforeWriting(file);
}
