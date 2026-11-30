//
//  GrSynthSampler.cpp
//  GrLib
//
//  Created by Roald Christesen on 03.09.16.
//

#include "GrSynthSampler.h"
#include "GrSynthSamplerEditor.h"

#include "GrAudio.h"
#include "GrSignal.h"
#include "GrAudioSampleMap.h"
#include "GrAudioSampleSound.h"
#include "GrMusicRenderNote.h"

#include "GrModularSynthView.h"



GrSynthConnectorSetupData GrSynthSampler::gConnectorSetupData[] = {
	{ "Pitch 1", GrSynthConnector::FLAG_INPUT_ALL, -22.0f, -10.0f, -90.0f },
	{ "Pitch 2", GrSynthConnector::FLAG_INPUT_ALL, -22.0f, 10.0f, -90.0f },
	{ "Output", GrSynthConnector::FLAG_OUTPUT_AUDIO, 0.0f, 39.0f, 180.0f },
	{ nullptr }
};


GrParamSetupData GrSynthSampler::gParamSetupData[] = {
	{ PARAM_TRANSPOSE_SWITCH, "TransposeSwitch" },
	{ PARAM_TRANSPOSE, "Transpose", 0, -120, 120, 0, 0, 1, 12 },
	{ PARAM_TUNE_SWITCH, "TuneSwitch" },
	{ PARAM_TUNE, "Tune", 0, -50, 50, 0, 2 },
	{ PARAM_RANDOM_SWITCH, "RandomSwitch" },
	{ PARAM_RANDOM, "Random", 0, 0, 10, 0, 2 },
	{ PARAM_PITCH_SCALE_SWITCH, "PitchScaleSwitch" },
	{ PARAM_PITCH_SCALE, "PitchScale", 1, -10, 10 },
	{ PARAM_PITCH_SCALE_PIVOT, "PitchScalePivot", 60, 1, 140 },
	{ PARAM_MOD1_SWITCH, "Mod1Switch" },
	{ PARAM_MOD1_AMOUNT, "Mod1Amount", 0, -120, 120, 0, 2 },
	{ PARAM_MOD2_SWITCH, "Mod2Switch" },
	{ PARAM_MOD2_AMOUNT, "Mod2Amount", 0, -120, 120, 0, 2 },
	{ PARAM_INVERT_POLARITY, "InvertPolarity" },
	{ PARAM_TUNE_BEAT, "TuneBeat" },
	{ PARAM_DRIVE_MODE, "DriveMode", 0, 0, 2 },
	{ PARAM_DRIVE_AMOUNT, "DriveAmount", 0, 0, 100, 0, 2 },
	{ PARAM_BIT_DEPTH_SWITCH, "BitDepthSwitch" },
	{ PARAM_BIT_DEPTH, "BitDepth", 8, 1, 32, 1, 0 },
	{ -1 }
};

GrSynthEditor *GrSynthSampler::gEditor = nullptr;



GrSynthSampler::GrSynthSampler(GrModularSynth *modularSynth) noexcept : GrSynthModule(modularSynth) {

	if (!gEditor)
		gEditor = new GrSynthSamplerEditor();
	setEditor(gEditor);

	initConnectors(gConnectorSetupData);
	initParams(gParamSetupData);

	mCategory = ModuleCategory::Oscillator;
	setFlags(FLAG_OUTPUT_IS_AUDIO | FLAG_FORCED_TRIGGER | FLAG_BIPOLAR);
	
    setColor(GrModularSynth::colorAtIndex(GrModularSynth::OSC_COLOR_INDEX));

	typedef struct {
		i32_t pitch;
		i32_t loPitch;
		i32_t hiPitch;
		i32_t loVelocity;
		i32_t hiVelocity;
		r32_t tune;
		const char *fileName;
	} A;
	
	
	mSampleMap = new GrAudioSampleMap();
	if (mSampleMap) {
		mSampleMap->updateCells();
	}
}



GrSynthSampler::~GrSynthSampler() noexcept {
}



gr_err_t GrSynthSampler::validateSpecific() noexcept {

	return Gr::ERR_NONE;
}



bool GrSynthSampler::inputShouldTrim(i32_t inputIndex) noexcept {
	
	if (inputExists(inputIndex)) {

		switch (inputIndex) {

			case CIN_PITCH_1:
				return getPitchMod1Switch() && getPitchMod1Amount().isNotZero();

			case CIN_PITCH_2:
				return getPitchMod2Switch() && getPitchMod2Amount().isNotZero();
		
			default:
				return true;
		}
	}
	
	return false;
}



bool GrSynthSampler::inputShouldRead(i32_t inputIndex) noexcept {
	
	if (!inputExists(inputIndex))
		return false;

	switch (inputIndex) {

		case CIN_PITCH_1:
			return getPitchMod1Switch() && getPitchMod1Amount().isNotZero();

		case CIN_PITCH_2:
			return getPitchMod2Switch() && getPitchMod2Amount().isNotZero();
	}

	return true;
}



void GrSynthSampler::clearConnections() noexcept {
	
	GrSynthModule::clearConnections();
}



bool GrSynthSampler::checkConnections() noexcept {
	
	if (!isConnected()) {
		
		for (i32_t i = 0; i < mInputCount; i++)
			mInputModules[i] = connect(i);

		setConnected();
		setUsedInNetwork();
	}
	
	return true;	// Is an oscillator
}



void GrSynthSampler::initRenderValues(const GrMusicRenderNote *renderNote) noexcept {
	
	_rTransposeSwitch = getTransposeSwitch();
	_rTranspose = getTranspose();
	_rTuneSwitch = getTuneSwitch();
	_rTuneBeat = getTuneBeat();
	_rTune = getTuneSwitch() ? getTune().real32() / 100 : 0;
	_rRandomSwitch = getRandomSwitch();
	_rRandom = getRandomSwitch() ? getRandom().real32() / 100 : 0;

	_rPitchScaleSwitch = getPitchScaleSwitch();
	_rPitchScale = _rPitchScaleSwitch ? getPitchScale().real32() : 1;
	_rPitchScalePivot = _rPitchScaleSwitch ? getPitchScalePivot().real32() : 60;

	_rPitchModUsed[0] = inputShouldRead(CIN_PITCH_1);
	_rPitchModUsed[1] = inputShouldRead(CIN_PITCH_2);
	_rPitchModAmount[0] = getPitchMod1Amount().real32() / 100;
	_rPitchModAmount[1] = getPitchMod2Amount().real32() / 100;
}



bool GrSynthSampler::render(const GrMusicRenderNote *renderNote) noexcept {
	
	bool result = false;

	if (shouldRender(renderNote)) {
		
		try {
			i32_t length = mRenderLength;
			
	
			if (mSampleMap) {
				
				mSampleMap->updateCells();

				checkRenderRequirements(renderNote, length, RENDER_FLAG_START_WRITE_BUFFER | RENDER_FLAG_NEEDS_PITCH_LUT);

				initInputReaders(renderNote);

				
				r32_t pitch = renderNote->getPitch();
				if (_rPitchScaleSwitch)
					pitch = (pitch - _rPitchScalePivot) * _rPitchScale + _rPitchScalePivot;

				r32_t pitchOffset = 0.0f;
				
				if (_rTransposeSwitch)
					pitchOffset += _rTranspose;

				if (_rTuneSwitch && !_rTuneBeat)
					pitchOffset += _rTune;

				if (_rRandomSwitch)
					pitchOffset += _rRandom * Gr::randomBipolar();

				pitch += pitchOffset;

					
				r32_t velocity = renderNote->getVelocity();

				GrAudioSampleSound *sampleSound = mSampleMap->getSound(0, pitch, velocity);
				if (sampleSound) {
					
					GrAudioSampleSoundReader sampleSoundReader;
					
					if (sampleSound->startRead(pitch, velocity, mSampleRate, sampleSoundReader)) {
						
						
						r32_t pitchMod1Value, pitchMod2Value;
						GrSynthModuleReader pitchMod1Reader, pitchMod2Reader;
						bool pitchMod1Used = false;
						bool pitchMod2Used = false;
// TODO: CHECK!!!
/*						if (mPitchMod1Switch && _inPitch1 && _rPitchMod1 > FLT_EPSILON) {
							_inPitch1->render(renderNote);
							pitchMod1Reader.init(_inPitch1, &mConnectors[CONNECTOR_PITCH_MOD1], renderNote, &pitchMod1Value);
							if (pitchMod1Reader.isInvalid())
                                Gr::exc(Gr::ERR_FATAL);
							pitchMod1Used = true;
						}

						if (mPitchMod2Switch && _inPitch2 && _rPitchMod2 > FLT_EPSILON) {
							_inPitch2->render(renderNote);
							pitchMod2Reader.init(_inPitch2, &mConnectors[CONNECTOR_PITCH_MOD2], renderNote, &pitchMod2Value);
							if (pitchMod2Reader.isInvalid())
                                Gr::exc(Gr::ERR_FATAL);
							pitchMod2Used = true;
						}
*/
						
						for (i32_t sampleIndex = 0; sampleIndex < length; sampleIndex++) {
							
							readInputs();
							
							r32_t pitch = mRenderPitchLUT->getValueAtIndex(sampleIndex);
							
							if (_rPitchScaleSwitch)
								pitch = (pitch - _rPitchScalePivot) * _rPitchScale + _rPitchScalePivot;
								
							pitch += pitchOffset;

							if (_rPitchModUsed[0]) {
								pitch += inputValueFast(CIN_PITCH_1) * 12.0f * _rPitchModAmount[0];
							}

							if (_rPitchModUsed[1]) {
								pitch += inputValueFast(CIN_PITCH_2) * 12.0f * _rPitchModAmount[1];
							}
							
							r32_t value = sampleSoundReader.read(pitch);
							
							writeToBuffer(value);
						}
						
						result = true;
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



void GrSynthSampler::drawSpecific(GrModularSynthView *view, GrGraphicContext &gc, bool highlightMode) noexcept {
	
    gc.save();
/*
    r32_t alpha = getDrawAlpha(highlightMode);
    r32_t scale = view->getScale();
	
	GrRect waveRect(mViewRect.mX + scale * 20.0f, mViewRect.getCenterY() - scale * 24, mViewRect.mWidth - scale * 30.0f, scale * 20);
	GrRect textRect1(mViewRect.mX, mViewRect.getCenterY() - scale * 4, mViewRect.mWidth, scale * 16);
	GrRect textRect2(mViewRect.mX, mViewRect.getCenterY() + scale * 12, mViewRect.mWidth, scale * 16);
	
	
	char buffer[20];
	sprintf(buffer, "%d", mTransposeSwitch ? mTranspose : 0);
	
    gc.save();
    gc.scale(textRect1, scale * 1.4);
    gc.drawTextInRect(buffer, textRect1, view->getFont(), mColor, alpha, GrAlignment::Center);
    gc.restore();
	
    mHarmonic.getStr(buffer);
	
    gc.save();
    gc.scale(textRect2, scale);
    gc.drawTextInRect(buffer, textRect2, view->getFont(), mColor, alpha, GrAlignment::Center);
    gc.restore();
	
	GrWave *wave = getWave();
	if (wave) {
		
    gc.setStrokeColor(mColor, alpha);
    gc.setStrokeWidth(scale * 1.5f);
    gc.setStrokeJoinStyle(GrGraphicContext::StrokeJoin::Round);
    gc.setStrokeCapStyle(GrGraphicContext::StrokeCap::Round);
		
		wave->draw((GrView *)view, gc, waveRect, 100);
	}
*/
    gc.restore();
}



void GrSynthSampler::saveSpecificData(GrFile *file) {
	
    GrFile::checkBeforeWriting(file);
}
