//
//  GrSynthADSR.cpp
//  GrLib
//
//  Created by Roald Christesen on 17.09.16.
//

#include "GrSynthADSR.h"
#include "GrSynthADSREditor.h"

#include "GrAudio.h"
#include "GrSignal.h"
#include "GrWave.h"
#include "GrPartials.h"
#include "GrMusicRenderNote.h"
#include "GrMusicNote.h"

#include "GrView.h"
#include "GrLabel.h"
#include "GrKnob.h"
#include "GrTextField.h"
#include "GrPosRect.h"



GrSynthConnectorSetupData GrSynthADSR::gConnectorSetupData[] = {
	{ "Speed", GrSynthConnector::FLAG_INPUT_MOD_CONTROL, -22, -10, -90 },
	{ "Amount", GrSynthConnector::FLAG_INPUT_ALL, -22, 10, -90 },
	{ "Output", GrSynthConnector::FLAG_OUTPUT_MODULATION, 39, 0, 90 },
	{ nullptr }
};

GrParamSetupData GrSynthADSR::gParamSetupData[] = {
	{ PARAM_DELAY_SWITCH, (char *)"DelaySwitch" },
	{ PARAM_DELAY, (char *)"Delay", 0, 0, 1000, 0, 2 },
	{ PARAM_DELAY_SECONDS, (char *)"DelaySeconds", 0, 0, 100, 0, 0 },
	{ PARAM_ATTACK, (char *)"AttackTime", 0, 0, 1000, 0, 2 },
	{ PARAM_ATTACK_SECONDS, (char *)"AttackSeconds", 0, 0, 100, 0, 0 },
	{ PARAM_HOLD_SWITCH, (char *)"HoldSwitch" },
	{ PARAM_HOLD, (char *)"Hold", 0, 0, 1000, 0, 2 },
	{ PARAM_HOLD_SECONDS, (char *)"HoldSeconds", 0, 0, 100, 0, 0 },
	{ PARAM_DECAY, (char *)"Decay", 500, 0, 1000, 0, 2 },
	{ PARAM_DECAY_SECONDS, (char *)"DecaySeconds", 0, 0, 100, 0, 0 },
	{ PARAM_SUSTAIN_SWITCH, (char *)"SustainSwitch", 1 },
	{ PARAM_SUSTAIN_LEVEL, (char *)"Sustain", 50, 0, 100, 0, 2 },
	{ PARAM_RELEASE_SWITCH, (char *)"ReleaseSwitch", 1 },
	{ PARAM_RELEASE, (char *)"Release", 100, 0, 1000, 0, 2 },
	{ PARAM_RELEASE_SECONDS, (char *)"ReleaseSeconds", 0, 0, 100, 0, 0 },
	{ PARAM_FADE_IN, (char *)"FadeIn", 0, 0, 1000, 0, 2 },
	{ PARAM_FADE_OUT, (char *)"FadeOut", 0, 0, 1000, 0, 2 },
	{ PARAM_ONE_SHOT, (char *)"OneShot" },
	{ PARAM_AUTO_LENGTH, (char *)"AutoLength" },
	{ PARAM_ATTACK_EXPONENT, (char *)"AttackExponent", 1, 1, 10, 0, 2 },
	{ PARAM_ATTACK_CONVEX, (char *)"AttackConvec", 0, 0, 1 },
	{ -1 }
};



GrSynthEditor *GrSynthADSR::gEditor = nullptr;



GrSynthADSR::GrSynthADSR(GrModularSynth *modularSynth) noexcept : GrSynthModule(modularSynth) {

	if (gEditor == nullptr)
		gEditor = new GrSynthADSREditor();
	setEditor(gEditor);

	initConnectors(gConnectorSetupData);
	initParams(gParamSetupData);

	setCategory(ModuleCategory::Envelope);
	setFlags(FLAG_FORCED_TRIGGER | FLAG_FORCED_RENDER);
	setColor(GrModularSynth::colorAtIndex(GrModularSynth::ENV_COLOR_INDEX));
}



GrSynthADSR::~GrSynthADSR() noexcept {
}



gr_err_t GrSynthADSR::validateSpecific() noexcept {

	return Gr::ERR_NONE;
}



void GrSynthADSR::clearConnections() noexcept {
	
	GrSynthModule::clearConnections();
}



bool GrSynthADSR::checkConnections() noexcept {
	
	if (!isConnected()) {

		connect(CIN_SPEED);
		connect(CIN_AMOUNT);

		setConnected();
		setUsedInNetwork();
	}
	
	return false;	// Never has an oscillator
}



void GrSynthADSR::triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept {

	if (mEnvLength < 0) {

		mADSR.setSampleRate(mSampleRate);

		// Speed

		r32_t speed = 1;
		if (triggerInput(CIN_SPEED, renderNote, length)) {
            if (auto connector = connectorPtrAtIndex(CIN_SPEED)) {
                speed = connector->readControlValue(renderNote);
                if (speed < 0)
                    speed = 0;
            }
		}
		
		mADSR.setSpeed(speed);

		mADSR.setAmount(1);
		mADSR.setGateLength(renderNote->getSamplesNeeded());
		mADSR.mustUpdate();

		mEnvLength = mADSR.getTotalSampleCount();

		
		triggerInput(CIN_AMOUNT, renderNote, mEnvLength);
		trimInput(CIN_AMOUNT, mEnvLength);
	}
}



void GrSynthADSR::initRenderValues(const GrMusicRenderNote *renderNote) noexcept {
	
	mADSR.setDelay(getDelay().real32() / 1000 + getDelaySeconds().real32());
	mADSR.setAttack(getAttack().real32() / 1000 + getAttackSeconds().real32());
	mADSR.setHold(getHold().real32() / 1000 + getHoldSeconds().real32());
	mADSR.setDecay(getDecay().real32() / 1000 + getDecaySeconds().real32());
	mADSR.setSustain(getSustainLevel().real32() / 100);
	mADSR.setRelease(getRelease().real32() / 1000 + getReleaseSeconds().real32());
	mADSR.setAttackExponent(getAttackExponent().real32());
	
	mADSR.setUseDelay(getDelaySwitch());
	mADSR.setUseHold(getHoldSwitch());
	mADSR.setUseSustain(getSustainSwitch());
	mADSR.setUseRelease(getReleaseSwitch());
	mADSR.setOneShot(getOneShot());
	mADSR.setAttackConvex(getAttackConvex());

	if (getAutoLength()) {
		mADSR.setFixDuration((r64_t)renderNote->getSampleCount() / mSampleRate);
	}
	else
		mADSR.setFixDuration(-1);

	mADSR.mustUpdate();
}



i32_t GrSynthADSR::trim(i32_t length) noexcept {
	
	if (inputExists(CIN_AMOUNT)) {
		trimInput(CIN_AMOUNT, length);
	}
	
	return length;
}



bool GrSynthADSR::render(const GrMusicRenderNote *renderNote) noexcept {
	
	bool result = true;
	
	if (shouldRender(renderNote) && mEnvLength > 0) {

		try {

			checkRenderRequirements(renderNote, mEnvLength + mBufferGrowStep, 0x0);
			
			initInputReaders(renderNote);
			
            
            // printf("GrSynthADSR::render getSampleCount = %d, mEnvLength = %d\n", mBuffer->getSampleCount(), mEnvLength);    // TODO:!!!! Remove this debug message
			
            mADSR.fillSignal(mBuffer, mEnvLength);
			mSampleCount = mADSR.getRenderedSampleCount();

			if (mInputReaders[CIN_AMOUNT].mUsed) {
				
				GrSynthModuleReader *amountReader = &mInputReaders[CIN_AMOUNT];

				r32_t *d = mBuffer->dataPtrReal32();
				for (i32_t i = 0; i < mSampleCount; i++) {
					amountReader->read();
					*d++ *= amountReader->_mValue;
				}
			}

			
			// Fade in and out

			i32_t n = Gr::clampInt32(getFadeIn().real32() * 0.001f * mSampleRate, 0, mSampleCount / 2);
			if (n > 0)
				mBuffer->fadeIn(0, n);
			n = Gr::clampInt32(getFadeOut().real32() * 0.001f * mSampleRate, 0, mSampleCount / 2);
			if (n > 0)
				mBuffer->fadeOut(mSampleCount - n, n);

			renderDone();
		}
		catch (gr_err_t excValue) {
			result = !renderErrOccurred(excValue);
		}
	}

	return result;
}



void GrSynthADSR::adsrChanged() noexcept {

	mADSR.mustUpdate();
	instrumentChanged();
}



void GrSynthADSR::saveSpecificData(GrFile *file) {
	
    GrFile::checkBeforeWriting(file);
}

