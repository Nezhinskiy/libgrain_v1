//
//  GrSynthFilter.cpp
//  GrLib
//
//  Created by Roald Christesen on 22.08.16.
//

#include "GrSynthFilter.h"
#include "GrSynthFilterEditor.h"

#include "GrAudio.h"
#include "GrSignal.h"
#include "GrSynthWire.h"

#include "GrMusicRenderNote.h"

#include "GrFilterLP.h"
#include "GrFilterLadder.h"
#include "GrFilterButterworth.h"
#include "GrFilterBandPass.h"
#include "GrFilterAllPass.h"



GrSynthConnectorSetupData GrSynthFilter::gConnectorSetupData[] = {
	{ "Input", GrSynthConnector::FLAG_INPUT_AUDIO, 0, -40, 0 },
	{ "Pitch Mod 1", GrSynthConnector::FLAG_INPUT_ALL, -22, -15, -90 },
	{ "Pitch Mod 2", GrSynthConnector::FLAG_INPUT_ALL, -22, 0, -90 },
	{ "Resonance/Range", GrSynthConnector::FLAG_INPUT_ALL, -22, 15, -90 },
	{ "Output", GrSynthConnector::FLAG_OUTPUT_AUDIO, 0, 40, 180 },
	{ nullptr }
};


GrParamSetupData GrSynthFilter::gParamSetupData[] = {
	{ PARAM_FILTER_TYPE, "Type", 0, 0, FILTER_TYPE_COUNT - 1 },
	{ PARAM_PITCH_A, "PitchA", 12, 0, 140, 0, 2 },
	{ PARAM_PITCH_B, "PitchB", 60, 0, 140, 0, 2 },
	{ PARAM_PITCH_RANGE, "PitchRange", 1, 0.1, 48, 0.1, 2 },
	{ PARAM_KEY_TRACK_SWITCH, "KeyTrackSwitch" },
	{ PARAM_KEY_TRACK, "KeyTrack", 50, -100, 100, 0, 2 },
	{ PARAM_RESONANCE_SWITCH, "ResonanceSwitch" },
	{ PARAM_RESONANCE, "Resonance", 0, 0, 100, 0, 2 },
	{ PARAM_AMOUNT, "Amount", 0, 0, 100, 0, 2 },
	{ PARAM_VELOCITY, "Velocity", 0, 0, 100, 0, 2 },
	{ PARAM_VELOCITY_INVERT, "VelocityInvert" },
	{ PARAM_MOD_FREQ_1_SWITCH, "Mod1Switch" },
	{ PARAM_MOD_FREQ_1_AMOUNT, "Mod1Amount", 0, 0, 200, 0, 2 },
	{ PARAM_MOD_FREQ_2_SWITCH, "Mod2Switch" },
	{ PARAM_MOD_FREQ_2_AMOUNT, "Mod2Amount", 0, 0, 200, 0, 2 },
    { PARAM_STAGES, "Stages", 2, 2, 10 },
    { PARAM_FEEDBACK_SWITCH, "FeedbackSwitch", 0, 0, FILTER_TYPE_COUNT - 1 },
    { PARAM_FEEDBACK, "Feedback", 0, 0, 100, 0, 2, 1, 10 },
	{ -1 }
};


GrSynthEditor *GrSynthFilter::gEditor = nullptr;



GrSynthFilterTypeDescription GrSynthFilter::gFilterDescriptions[FILTER_TYPE_COUNT] = {
	{ "LP 24 dB", true, false, (i32_t)FilterType::LowPass_24 },
	{ "LP Ladder", true, false, (i32_t)FilterType::Ladder_24 },
	{ "BW LP 12 dB", false, false, (i32_t)FilterType::BW_LowPass },
	{ "BW HP 12 dB", false, false, (i32_t)FilterType::BW_HighPass },
	{ "BW Band Pass", false, true, (i32_t)FilterType::BW_BandPass },
	{ "BW Band Stop", false, true, (i32_t)FilterType::BW_BandStop },
	{ "Band Pass", false, true, (i32_t)FilterType::BandPass_1 },
	{ "All Pass", false, false, (i32_t)FilterType::AllPass },
};




GrSynthFilter::GrSynthFilter(GrModularSynth *modularSynth) noexcept : GrSynthModule(modularSynth) {
	
	if (!gEditor)
		gEditor = new GrSynthFilterEditor();
	setEditor(gEditor);

	initConnectors(gConnectorSetupData);
	initParams(gParamSetupData);
	
	setCategory(ModuleCategory::Filter);
	setFlags(FLAG_OUTPUT_IS_AUDIO | FLAG_NORMALIZE_BEFORE_RENDER | FLAG_FORCED_RENDER | FLAG_BIPOLAR);
    setColor(GrModularSynth::colorAtIndex(GrModularSynth::FILTER_COLOR_INDEX));
}



GrSynthFilter::~GrSynthFilter() noexcept {
}



void GrSynthFilter::clearConnections() noexcept {
	
	GrSynthModule::clearConnections();
}



bool GrSynthFilter::checkConnections() noexcept {

	if (!isConnected()) {

		connect(CIN_AUDIO, true);
		removeInput(CIN_FREQ_MOD_1);
		removeInput(CIN_FREQ_MOD_2);
		removeInput(CIN_RESONANCE);

		if (hasOscillator()) {
			
			for (i32_t i = 0; i < CIN_FREQ_MOD_COUNT; i++) {
				connect(CIN_FREQ_MOD_1 + i);
			}
			
			connect(CIN_RESONANCE);
			
			setUsedInNetwork();
		}
		
		setConnected();
	}
	
	return hasOscillator();
}



void GrSynthFilter::triggerSpecific(const GrMusicRenderNote *renderNote, i32_t length) noexcept {
	
	if (triggerInput(CIN_AUDIO, renderNote, length)) {
		adjustReqLength(inputReqLength(CIN_AUDIO));
	}

	for (i32_t i = 0; i < CIN_FREQ_MOD_COUNT; i++) {
		triggerInput(CIN_FREQ_MOD_1 + i, renderNote, mReqLength);
	}
	
	triggerInput(CIN_RESONANCE, renderNote, mReqLength);
}



i32_t GrSynthFilter::trim(i32_t length) noexcept {

	if (inputExists(CIN_AUDIO))
		length = trimInput(CIN_AUDIO, length);

	adjustRenderLength(length);

	if (getMod1Switch() && inputExists(CIN_FREQ_MOD_1))
		trimInput(CIN_FREQ_MOD_1, length);

	if (getMod2Switch() && inputExists(CIN_FREQ_MOD_2))
		trimInput(CIN_FREQ_MOD_2, length);

	if (inputExists(CIN_RESONANCE))
		trimInput(CIN_RESONANCE, length);

	return length;
}



void GrSynthFilter::initRenderValues(const GrMusicRenderNote *renderNote) noexcept {
	
	_rPitchA = getPitchA().real32();
	_rPitchB = getPitchB().real32();
	_rPitchRange = getPitchRange().real32() / 2.0f;
	_rKeybTrackSwitch = getKeybTrackSwitch();
	_rKeybTrack = getKeybTrack().real32() / 100.0f;
	_rResoncanceSwitch = getResonanceSwitch();
	_rResonance = _rResoncanceSwitch ? getResonance().real32() / 100.0f : 0.0f;
	_rAmount = getAmount().real32() / 100.0f;
	_rVelocity = getVelocity().real32() / 100.0f;
	_rVelocityInvert = getVelocityInvert();
	_rModSwitch[0] = getMod1Switch();
	_rModAmount[0] = getMod1Amount().real32() / 100.0f;
	_rModSwitch[1] = getMod2Switch();
	_rModAmount[1] = getMod2Amount().real32() / 100.0f;
	_rUseResonance = _rResoncanceSwitch && hasResonance() && _rResonance > GR_AUDIO_MIN_PARAM_VALUE;
	_rUseResonanceMod = _rUseResonance && inputExists(CIN_RESONANCE);
	_rEffectiveResonance = _rUseResonance ? _rResonance : 0.0f;
	_rHasRange = hasFreqRange();
    _rUseRangeMod = _rHasRange && inputExists(CIN_RESONANCE);
	_rRangeValue = 1.0f;
    _rFeedbackSwitch = getFeedbackSwitch();
    _rFeedback = _rFeedbackSwitch ? getFeedback().real32() / 100.0f : 0.0f;
    _rUseFeedback = _rFeedbackSwitch && _rFeedback > GR_AUDIO_MIN_PARAM_VALUE;
    _rStageCount = getStages();
}



bool GrSynthFilter::render(const GrMusicRenderNote *renderNote) noexcept {
	
	bool result = true;

	if (shouldRender(renderNote)) {

		try {
            Gr::exc(!inputExists(CIN_AUDIO), Gr::SUCCESS);

			initInputReaders(renderNote);

			i32_t renderLength = mRenderLength;
            Gr::exc(renderLength == 0, Gr::SUCCESS);

			if (renderLength < 0)
				renderLength = inputSampleCount(CIN_AUDIO);
			
			bool modUsed[CIN_FREQ_MOD_COUNT];
			for (i32_t i = 0; i < CIN_FREQ_MOD_COUNT; i++) {

				modUsed[i] = _rModSwitch[i] && inputExists(CIN_FREQ_MOD_1 + i) && _rModAmount[i] > GR_AUDIO_MIN_PARAM_VALUE;
			}

			checkRenderRequirements(renderNote, renderLength, RENDER_FLAG_START_WRITE_BUFFER | RENDER_FLAG_NEEDS_PITCH_LUT);
			

			// Filter type
			
			switch (getFilterType()) {
				case FilterType::LowPass_24:
					mFilter = &_mFilterLP;
					break;

				case FilterType::Ladder_24:
                    mFilter = &_mFilterLadder;
					break;

				case FilterType::BW_LowPass:
					mFilter = &_mFilterButterworth;
					_mFilterButterworth.setFilterType(GrFilterButterworth::FilterType::LowPass);
					break;
					
				case FilterType::BW_HighPass:
					mFilter = &_mFilterButterworth;
					_mFilterButterworth.setFilterType(GrFilterButterworth::FilterType::HighPass);
					break;

				case FilterType::BW_BandPass:
					mFilter = &_mFilterButterworth;
					_mFilterButterworth.setFilterType(GrFilterButterworth::FilterType::BandPass);
					break;

				case FilterType::BW_BandStop:
					mFilter = &_mFilterButterworth;
					_mFilterButterworth.setFilterType(GrFilterButterworth::FilterType::BandStop);
					break;

				case FilterType::BandPass_1:
					mFilter = &_mFilterBandPass;
					_mFilterBandPass.setFilterType(GrFilterBandPass::FilterType::BandPass1);
					break;

				case FilterType::AllPass:
					mFilter = &_mFilterAllPass;
					break;
			}


			// TODO: Velocity Curve Mapping

			r32_t amount = effectiveAmount(_rAmount, _rVelocity, _rVelocityInvert);

			r32_t inScale = inputBufferScale(CIN_AUDIO);
			r32_t inScaleBack = 1.0f / inScale;
			

			_rHasRange = hasFreqRange();

			if (_rUseResonanceMod || _rUseRangeMod) {
                Gr::exc(mInputReaders[CIN_RESONANCE].isInvalid(), Gr::ERR_FATAL);
			}


			// Init filter settings

			mFilter->setSampleRate(mSampleRate);
            mFilter->setStageCount(_rStageCount);
            mFilter->setFeedback(_rFeedback, false);
			mFilter->reset();
			mResetMode = true;

			for (i32_t i = 0; i < renderLength; i++) {

				readInputs();

				if (_rUseResonanceMod) {
					_rEffectiveResonance = mInputReaders[CIN_RESONANCE]._mValue * _rResonance;
				}
				else if (_rUseRangeMod) {
					_rRangeValue = mInputReaders[CIN_RESONANCE]._mValue;
				}

				r32_t filterAmount = amount;
				
				if (modUsed[0]) {
					filterAmount += mInputReaders[CIN_FREQ_MOD_1]._mValue * _rModAmount[0];
				}
				
				if (modUsed[1]) {
					filterAmount += mInputReaders[CIN_FREQ_MOD_2]._mValue * _rModAmount[1];
				}

				_setFilterByLerp(filterAmount);

				writeToBuffer(mFilter->process(mInputReaders[CIN_AUDIO]._mValue * inScale) * inScaleBack);
			}
			
			renderDone();
		}
		catch (gr_err_t excValue) {
			result = !renderErrOccurred(excValue);
		}
	}
	
	return result;
}



void GrSynthFilter::_setFilterByLerp(r32_t t) noexcept {

	r32_t pitch = Gr::lerpf(_rPitchA, _rPitchB, t);

	if (_rKeybTrackSwitch) {
		pitch += mRenderPitchLUT->getValueAtIndex(mProcessSampleIndex) * _rKeybTrack;
	}
	

	if (mResetMode)
		mResetMode = false;
	else {
		if (pitch < mCurrentPitch - 1.0f) {
			pitch = mCurrentPitch - 1.0f;
		}
		else if (pitch > mCurrentPitch + 1.0f) {
			pitch = mCurrentPitch + 1.0f;
		}
	}

	mCurrentPitch = pitch;
	
	if (_rHasRange) {
		r32_t f = _rRangeValue;
		r32_t fInv = 1.0f - f;
		r32_t a = fInv * 0.25f + f * _rPitchRange;
		if (a < 0.5f)
			a = 0.5f;
		
		r32_t lowFreq = GrAudio::freqFromPitch(pitch - a);
		r32_t highFreq = GrAudio::freqFromPitch(pitch + a);
		mFilter->setFreqRange(lowFreq, highFreq);
	}
    else {
        mFilter->setFreq(GrAudio::freqFromPitch(pitch), _rEffectiveResonance);
    }
    
    if (_rUseFeedback) {
        mFilter->setFeedback(_rFeedback, false);
    }
}



void GrSynthFilter::saveSpecificData(GrFile *file) {
	
    GrFile::checkBeforeWriting(file);
}
