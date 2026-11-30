//
//  GrSynthAmp.cpp
//  GrLib
//
//  Created by Roald Christesen on 14.08.16.
//

#include "GrSynthAmp.h"
#include "GrSynthAmpEditor.h"

#include "GrAudio.h"
#include "GrSignal.h"
#include "GrMusicRenderNote.h"

#include "GrModularSynthView.h"



GrSynthConnectorSetupData GrSynthAmp::gConnectorSetupData[] = {
	{ "Input", GrSynthConnector::FLAG_INPUT_AUDIO, 0, -39, 0 },
	{ "Amp 1", GrSynthConnector::FLAG_INPUT_ALL, -22, -15, -90 },
	{ "Amp 2", GrSynthConnector::FLAG_INPUT_ALL, -22, 0, -90 },
	{ "Drive", GrSynthConnector::FLAG_INPUT_ALL, -22, 15, -90 },
	{ "Output", GrSynthConnector::FLAG_OUTPUT_AUDIO, 0, 39, 180 },
	{ nullptr }
};

GrParamSetupData GrSynthAmp::gParamSetupData[] = {
	{ PARAM_AMOUNT, (char *)"Amount", 100, 0, 100, 0, 2 },
	{ PARAM_VELOCITY, (char *)"Velocity", 0, 0, 100, 0, 2 },
	{ PARAM_VELOCITY_INVERT, (char *)"VelocityInv" },
	{ PARAM_MOD1_SWITCH, (char *)"Mod1Switch", 1 },
	{ PARAM_MOD2_SWITCH, (char *)"Mod2Switch", 1 },
	{ PARAM_DRIVE_MODE, (char *)"DriveMode", 0, 0, 2 },
	{ PARAM_DRIVE_AMOUNT, (char *)"DriveAmount", 0, 0, 100, 0, 2 },
	{ -1 }
};

GrSynthEditor *GrSynthAmp::gEditor = nullptr;



GrSynthAmp::GrSynthAmp(GrModularSynth *modularSynth) noexcept : GrSynthModule(modularSynth) {
	
	if (!gEditor)
		gEditor = new GrSynthAmpEditor();
	setEditor(gEditor);

	initConnectors(gConnectorSetupData);
	initParams(gParamSetupData);

	mCategory = ModuleCategory::Amplifier;
	setFlags(FLAG_OUTPUT_IS_AUDIO | FLAG_BIPOLAR);

    setColor(GrModularSynth::colorAtIndex(GrModularSynth::AMP_COLOR_INDEX));
}



GrSynthAmp::~GrSynthAmp() noexcept {
}



void GrSynthAmp::clearConnections() noexcept {
	
	GrSynthModule::clearConnections();

	for (i32_t i = 0; i < CIN_AMP_COUNT; i++)
		mEnvFlag[i] = false;
}



bool GrSynthAmp::checkConnections() noexcept {

	if (!isConnected()) {

		connect(CIN_AUDIO, true);
		removeInput(CIN_AMP_1);
		removeInput(CIN_AMP_2);

		if (hasOscillator()) {
		
			for (i32_t i = 0; i < CIN_AMP_COUNT; i++) {
				i32_t cIndex = CIN_AMP_1 + i;
				connect(cIndex);
				if (inputExists(cIndex)) {
					mEnvFlag[i] = inputIsEnvelope(cIndex);
				}
			}

			connect(CIN_DRIVE);
			
			setUsedInNetwork();
		}

		setConnected();
	}

	return hasOscillator();
}



bool GrSynthAmp::triggerModInput(i32_t inputIndex, const GrMusicRenderNote *renderNote, i32_t length) noexcept {

	if (inputIndex >= CIN_AMP_1 && inputIndex <= CIN_AMP_2) {
		
		if (inputExists(inputIndex)) {
			triggerInput(inputIndex, renderNote, length);

			if (inputIsEnvelope(inputIndex)) {
				i32_t envLength = inputEnvLength(inputIndex);
				if (mEnvLength < 0)
					mEnvLength = envLength;
				else if (envLength < mEnvLength)
					mEnvLength = envLength;

				return true;
			}
		}
	}

	return false;
}



void GrSynthAmp::triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept {

	bool modByEnvelopeFlag = false;
	modByEnvelopeFlag |= triggerModInput(CIN_AMP_1, renderNote, length);
	modByEnvelopeFlag |= triggerModInput(CIN_AMP_2, renderNote, length);

	if (modByEnvelopeFlag) {
		if (length < 0 || mEnvLength < length)
			length = mEnvLength;
	}
	else if (length < 0)
		length = renderNote->getSamplesNeeded();

	triggerInput(CIN_AUDIO, renderNote, length);
	triggerInput(CIN_DRIVE, renderNote, length);

	adjustReqLength(length);
}



bool GrSynthAmp::inputShouldTrim(i32_t inputIndex) noexcept {
	
	if (!inputExists(inputIndex))
		return false;

	switch (inputIndex) {
		case CIN_AMP_1:
		case CIN_AMP_2:
			if (_rModSwitch[inputIndex - CIN_AMP_1]) {
				return !inputIsEnvelope(inputIndex);
			}
			return false;
			
		case CIN_DRIVE:
			return _rDriveMode != DRIVE_OFF;
	}
	
	return true;
}



bool GrSynthAmp::inputShouldTrigger(i32_t inputIndex) noexcept {
	
	if (inputExists(inputIndex)) {

		switch (inputIndex) {
			case CIN_AMP_1:
			case CIN_AMP_2:
				return _rModSwitch[inputIndex - CIN_AMP_1];
				
			default:
				return true;
		}
	}

	return false;
}



bool GrSynthAmp::inputShouldRead(i32_t inputIndex) noexcept {
	
	if (!inputExists(inputIndex))
		return false;

	switch (inputIndex) {
		case CIN_AMP_1: return _rModUsed[0];
		case CIN_AMP_2: return _rModUsed[1];
		case CIN_DRIVE: return _rDriveUsed;
	}
	
	return true;
}



bool GrSynthAmp::inputIsModulationMode(i32_t inputIndex) noexcept {
	
	switch (inputIndex) {
		case CIN_AMP_1:
		case CIN_AMP_2:
		case CIN_DRIVE:
			return true;
	}
	
	return false;
}



void GrSynthAmp::initRenderValues(const GrMusicRenderNote *renderNote) noexcept {
	
	_rAmount = paramReal(PARAM_AMOUNT) / 100;
	_rVelocity = paramReal(PARAM_VELOCITY)/ 100;
	_rVelocityInvert = paramBool(PARAM_VELOCITY_INVERT);

	_rModSwitch[0] = paramBool(PARAM_MOD1_SWITCH);
	_rModUsed[0] = _rModSwitch[0];

	_rModSwitch[1] = paramBool(PARAM_MOD2_SWITCH);
	_rModUsed[1] = _rModSwitch[1];

	_rDriveMode = paramInt(PARAM_DRIVE_MODE);
	_rDriveAmount = paramReal(PARAM_DRIVE_AMOUNT) / 100;
	_rDriveUsed = _rDriveMode != DRIVE_OFF && _rDriveAmount > GR_AUDIO_MIN_PARAM_VALUE;
}



i32_t GrSynthAmp::trim(i32_t length) noexcept {
	
	if (length < 1 || mEnvLength < length)
		length = mEnvLength;

	trimInput(CIN_AUDIO, length);

	adjustRenderLength(length);

	trimInput(CIN_AMP_1, length);
	trimInput(CIN_AMP_2, length);
	trimInput(CIN_DRIVE, length);

	return length;
}



bool GrSynthAmp::render(const GrMusicRenderNote *renderNote) noexcept {

	bool result = true;
	
	if (shouldRender(renderNote)) {

		try {
			
			if (!inputExists(CIN_AUDIO))		// No signal, nothing to render
                Gr::exc(Gr::SUCCESS);
			
			initInputReaders(renderNote);

			i32_t renderLength = mRenderLength;
			
			checkRenderRequirements(renderNote, renderLength, RENDER_FLAG_START_WRITE_BUFFER);

			r32_t velocity = Gr::lerpf(1, _rVelocityInvert ? 1.0f - mTriggerVelocity : mTriggerVelocity, _rVelocity);
			r32_t level = _rAmount * velocity;


			bool mod1Flag = _rModUsed[0] * mInputReaders[CIN_AMP_1].mUsed;
			bool mod2Flag = _rModUsed[1] * mInputReaders[CIN_AMP_2].mUsed;
			
			r32_t signalValue = 0;
			for (i32_t i = 0; i < renderLength; i++) {
				
				readInputs();

				signalValue = mInputReaders[CIN_AUDIO]._mValue * level;
				
				if (mod1Flag) {
					signalValue *= mInputReaders[CIN_AMP_1]._mValue;
				}

				if (mod2Flag) {
					signalValue *= mInputReaders[CIN_AMP_2]._mValue;
				}

				
				if (_rDriveUsed) {

					r32_t f = _rDriveAmount;
					if (mInputReaders[CIN_DRIVE].mUsed)
						f *= mInputReaders[CIN_DRIVE]._mValue;

					switch (_rDriveMode) {
						case DRIVE_1:
							signalValue = GrSignal::drive1(signalValue, 5, f);
							break;

						case DRIVE_2:
							signalValue = GrSignal::drive2(signalValue, f);
							break;
					}
				}
				
				writeToBuffer(signalValue);

			}

			mSampleCount = renderLength;
			renderDone();
		}
		catch (gr_err_t excValue) {
			result = !renderErrOccurred(excValue);
		}
	}
	
	return result;
}



void GrSynthAmp::drawSpecific(GrModularSynthView *view, GrGraphicContext &gc, bool highlightMode) noexcept {

//	gc.save();
//	gc.restore();
}



void GrSynthAmp::saveSpecificData(GrFile *file) {
	
    GrFile::checkBeforeWriting(file);
}
