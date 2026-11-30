//
//  GrainSynthFilter.mm
//  Grain
//
//  Created by Roald Christesen on 11.09.17.
//  Copyright (c) 2016 Roald Christesen. All rights reserved.
//

#include "GrainSynthFilter.h"
#include "GrainSynthFilterEditor.h"

#include "Grain.h"
#include "GrainLog.h"

#include "GrainAudio.h"
#include "GrainAudioBuffer.h"
#include "GrainSynthWire.h"

#include "GrainMusicRenderNote.h"

#include "GrainFilterSynthLP.h"
#include "GrainFilterMoogLadder.h"
#include "GrainFilterButterworth.h"
#include "GrainFilterBandPass.h"




GrainSynthConnectorSetUpData GrainSynthFilter::gConnectorSetUpData[CONNECTOR_COUNT] = {
	{ "Input", GrainSynthConnector::FLAG_INPUT_AUDIO, 0.0f, -39.0f, 0.0f },
	{ "Frequency 1", GrainSynthConnector::FLAG_INPUT_ALL, -22.0f, -15.0f, -90.0f },
	{ "Frequency 2", GrainSynthConnector::FLAG_INPUT_ALL, -22.0f, 0.0f, -90.0f },
	{ "Resonance", GrainSynthConnector::FLAG_INPUT_ALL, -22.0f, 15.0f, -90.0f },
	{ "Output", GrainSynthConnector::FLAG_OUTPUT_AUDIO, 0.0f, 39.0f, 180.0f }
};



GrainSynthEditor *GrainSynthFilter::gEditor = nullptr;



GrainSynthFilterTypeDescription GrainSynthFilter::gFilterDescriptions[FILTER_TYPE_COUNT] = {
	{ "LP 24 dB", true, false, (int32_t)FilterType::LowPass_24 },
	{ "4-Pole LP", true, false, (int32_t)FilterType::Moog_24 },
	{ "BW LP 12 dB", false, false, (int32_t)FilterType::BW_LowPass },
	{ "BW HP 12 dB", false, false, (int32_t)FilterType::BW_HighPass },
	{ "BW Band-pass", false, true, (int32_t)FilterType::BW_BandPass },
	{ "BW Band-stop", false, true, (int32_t)FilterType::BW_BandStop },
	{ "Band-pass", false, true, (int32_t)FilterType::BandPass_1 }
};




GrainSynthFilter::GrainSynthFilter(GrainAudioModularSynth *modularSynth) noexcept : GrainSynthModule(modularSynth) {
	
	if (!gEditor)
		gEditor = new GrainSynthFilterEditor();

	initConnectors(gConnectorSetUpData, CONNECTOR_COUNT);

	
	ivCategory = ModuleCategory::Filter;
	setFlags(FLAG_OUTPUT_IS_AUDIO | FLAG_NORMALIZE_BEFORE_RENDER | FLAG_FORCED_RENDER | FLAG_BIPOLAR);

	
	ivColor.setHSV(182.0f / 360, 0.65f, 0.6f);

	setDefault();


	// Filter

	_ivFilterSynthLP = new GrainFilterSynthLP(ivSampleRate);
	_ivFilterMoogLadder = new GrainFilterMoogLadder(ivSampleRate);
	_ivFilterButterworth = new GrainFilterButterworth(ivSampleRate);
	_ivFilterBandPass = new GrainFilterBandPass(ivSampleRate);
	
	ivFilter = _ivFilterSynthLP;
}



GrainSynthFilter::~GrainSynthFilter() noexcept {
	
	delete ivFilter;
}



void GrainSynthFilter::writeLog(const char *name, int16_t indent, FILE *stream) const noexcept {
	
	GrainSynthModule::writeLog(name ? name : "GrainSynthFilter", indent, stream);
	
	GrainLog log(stream, indent + 1);

	log.fix("ivPitchA", ivPitchA);
	log.fix("ivPitchB", ivPitchB);
	log.fix("ivAmount", ivAmount);
	log.fix("ivVelocity", ivVelocity);
	log.booleanYesNo("ivVelocity", ivVelocityInvert);
	
	log.right();
	for (int32_t i = 0; i < MOD_COUNT; i++) {
		log.fix("ivModAmount", ivModAmount[i]);
		log.booleanYesNo("ivEnvFlag", ivEnvFlag[i]);
	}

	log.left();
	log.fix("ivResonance", ivResonance);
}



void GrainSynthFilter::clearConnections() noexcept {
	
	GrainSynthModule::clearConnections();

	for (int32_t i = 0; i < MOD_COUNT; i++)
		ivEnvFlag[i] = false;
}



bool GrainSynthFilter::checkConnections() noexcept {

	if (!isConnected()) {
		
		_inS = getConnectedInputModuleAndCheckConnections(CONNECTOR_IN, true);

		for (int32_t i = 0; i < MOD_COUNT; i++)
			_inMod[i] = nullptr;
			
		_inResonance = nullptr;
		

		if (hasOscillator()) {
			
			for (int32_t i = 0; i < MOD_COUNT; i++) {
				_inMod[i] = getConnectedInputModuleAndCheckConnections(CONNECTOR_MOD_1 + i);
				if (_inMod[i]) {
					ivEnvFlag[i] = _inMod[i]->isEnvelope();
				}
			}
			
			_inResonance = getConnectedInputModuleAndCheckConnections(CONNECTOR_RESONANCE);
			
			setUsedInNetwork();
		}
		
		setConnected();
	}
	
	return hasOscillator();
}



void GrainSynthFilter::triggerSpecific(const GrainMusicRenderNote *renderNote, int32_t length) noexcept {
	
	if (trigger(_inS, renderNote, length)) {
		adjustReqLength(_inS->getReqLength());
	}

	for (int32_t i = 0; i < MOD_COUNT; i++) {
		trigger(_inMod[i], renderNote, ivReqLength);
	}
	
	trigger(_inResonance, renderNote, ivReqLength);
}



int32_t GrainSynthFilter::trim(int32_t length) noexcept {

	if (_inS)
		length = _inS->trim(length);

	adjustRenderLength(length);

	for (int32_t i = 0; i < MOD_COUNT; i++) {
		if (ivModSwitch[i] && _inMod[i]) {
			_inMod[i]->trim(length);
		}
	}
	
	if (_inResonance)
		_inResonance->trim(length);

	return length;
}



void GrainSynthFilter::initRenderValues(const GrainMusicRenderNote *renderNote) noexcept {
	
	_rPitchA = ivPitchA.getReal32();
	_rPitchB = ivPitchB.getReal32();
	_rPitchRange = ivPitchRange.getReal32();
	_rKeybTrack = ivKeybTrack.getReal32() / 100.0f;
	_rResonance = ivResonance.getReal32() / 100.0f;
	_rAmount = ivAmount.getReal32() / 100.0f;
	_rVelocity = ivVelocity.getReal32() / 100.0f;

	for (int32_t i = 0; i < MOD_COUNT; i++) {
		_rModAmount[i] = ivModAmount[i].getReal32() / 100.0f;
	}
	
		
	_rHasRange = hasFreqRange();
}



bool GrainSynthFilter::render(const GrainMusicRenderNote *renderNote) noexcept {
	
	bool result = true;

	if (shouldRender(renderNote)) {

		try {
			
			if (!_inS)
				GRAIN_THROW(Grain::SUCCESS);

			int32_t length = ivRenderLength;
			if (length == 0)
				GRAIN_THROW(Grain::SUCCESS);

			_inS->render(renderNote);

			if (length < 0)
				length = _inS->getSampleCount();


			real32_t signalValue, modValue[MOD_COUNT], resonanceValue;
			GrainSynthModuleReader signalReader, modReader[MOD_COUNT], resonanceReader;

			signalReader.init(_inS, &ivConnectors[CONNECTOR_IN], renderNote, &signalValue);
			if (signalReader.isInvalid())
				GRAIN_THROW(Grain::ERR_FATAL);


			bool modUsed[MOD_COUNT];
			for (int32_t i = 0; i < MOD_COUNT; i++) {

				modUsed[i] = ivModSwitch[i] && _inMod[i];
				if (modUsed[i]) {
					_inMod[i]->render(renderNote);
					modReader[i].init(_inMod[i], &ivConnectors[CONNECTOR_MOD_1 + i], renderNote, &modValue[i]);
					if (modReader[i].isInvalid())
						GRAIN_THROW(Grain::ERR_FATAL);
				}
			}
			
			if (_inResonance)
				_inResonance->render(renderNote);
				

			checkRenderRequirements(renderNote, length,
									RENDER_FLAG_START_WRITE_BUFFER | RENDER_FLAG_NEEDS_PITCH_LUT);
			
	
			_rEffectiveResonance = 0.0f;
			if (ivResonanceSwitch) {
				_rEffectiveResonance = _rResonance;
			}
			
			ivFilter->setFreq(1000.0f, _rEffectiveResonance);
			ivFilter->reset();


			// Filter type
			
			switch (getFilterType()) {
				case FilterType::LowPass_24:
					ivFilter = _ivFilterSynthLP;
					break;

				case FilterType::Moog_24:
					ivFilter = _ivFilterMoogLadder;
					break;

				case FilterType::BW_LowPass:
					ivFilter = _ivFilterButterworth;
					_ivFilterButterworth->setFilterType(GrainFilterButterworth::FilterType::LowPass);
					break;
					
				case FilterType::BW_HighPass:
					ivFilter = _ivFilterButterworth;
					_ivFilterButterworth->setFilterType(GrainFilterButterworth::FilterType::HighPass);
					break;

				case FilterType::BW_BandPass:
					ivFilter = _ivFilterButterworth;
					_ivFilterButterworth->setFilterType(GrainFilterButterworth::FilterType::BandPass);
					break;

				case FilterType::BW_BandStop:
					ivFilter = _ivFilterButterworth;
					_ivFilterButterworth->setFilterType(GrainFilterButterworth::FilterType::BandStop);
					break;

				case FilterType::BandPass_1:
					ivFilter = _ivFilterBandPass;
					_ivFilterBandPass->setFilterType(GrainFilterBandPass::FilterType::BandPass1);
					break;
			}


			// TODO:!!!!! Velocity Curve Mapping
			//

			real32_t amount = effectiveAmount(_rAmount, _rVelocity, ivVelocityInvert);

			real32_t inScale = _inS->getBufferScale();
			real32_t inScaleBack = 1.0f / inScale;
			
			_rHasRange = hasFreqRange();
			
			bool useResonance = ivResonanceSwitch && _inResonance != nullptr;
			if (useResonance) {
				resonanceReader.init(_inResonance, &ivConnectors[CONNECTOR_RESONANCE], renderNote, &resonanceValue);
				if (resonanceReader.isInvalid())
					GRAIN_THROW(Grain::ERR_FATAL);
			}
			

			ivResetMode = true;

			if (modUsed[0] && modUsed[1]) {	// Two extern modulators

				for (int32_t i = 0; i < length; i++) {

					signalReader.read();
					modReader[0].read();
					modReader[1].read();

					if (useResonance) {
						resonanceReader.read();
						_rEffectiveResonance = resonanceValue * _rResonance;
					}

					_setFilterByLerp(amount + modValue[0] * _rModAmount[0] + modValue[1] * _rModAmount[1]);
					if (i == 0)
						ivFilter->reset();

					real32_t v = ivFilter->processSample(signalValue * inScale) * inScaleBack;
					writeToBuffer(v);
				}
			}
			else if (modUsed[0] || modUsed[1]) {	// One extern modulator

				GrainSynthModuleReader *modReaderPtr = modUsed[0] ? &modReader[0] : &modReader[1];
				real32_t *modValuePtr = modUsed[0] ? &modValue[0] : &modValue[1];
				real32_t modAmountValue = modUsed[0] ? _rModAmount[0] : _rModAmount[1];

				for (int32_t i = 0; i < length; i++) {
					
					signalReader.read();
					modReaderPtr->read();

					if (useResonance) {
						resonanceReader.read();
						_rEffectiveResonance = resonanceValue * _rResonance;
					}

					_setFilterByLerp(amount + *modValuePtr * modAmountValue);
					if (i == 0)
						ivFilter->reset();

					real32_t v = ivFilter->processSample(signalValue * inScale) * inScaleBack;
					writeToBuffer(v);
				}
			}
			else {	// No extern modulation

				for (int32_t i = 0; i < length; i++) {
					
					signalReader.read();
	
					if (useResonance) {
						resonanceReader.read();
						_rEffectiveResonance = resonanceValue * _rResonance;
					}

					_setFilterByLerp(amount);
					if (i == 0)
						ivFilter->reset();
					
					real32_t v = ivFilter->processSample(signalValue * inScale) * inScaleBack;
					writeToBuffer(v);
				}
			}

			renderDone();
		}
		catch (grain_err_t excValue) {
			result = !renderErrOccurred(excValue);
		}
	}
	
	return result;
}



void GrainSynthFilter::_setFilterByLerp(real32_t t) noexcept {

	real32_t pitch = Grain::lerp(_rPitchA, _rPitchB, t);

	if (ivKeybTrackSwitch) {
		pitch += ivRenderPitchLUT->getValueAtIndex(ivProcessSampleIndex) * _rKeybTrack;
	}
	

	if (ivResetMode)
		ivResetMode = false;
	else {
		if (pitch < ivCurrentPitch - 1.0f) {
			pitch = ivCurrentPitch - 1.0f;
		}
		else if (pitch > ivCurrentPitch + 1.0f) {
			pitch = ivCurrentPitch + 1.0f;
		}
	}

	ivCurrentPitch = pitch;
	
	if (_rHasRange) {
		real32_t lowFreq = GrainAudio::freqFromPitch(pitch - _rPitchRange);
		real32_t highFreq = GrainAudio::freqFromPitch(pitch + _rPitchRange);
		ivFilter->setFreqRange(lowFreq, highFreq);
	}
	else {
		real32_t freq = GrainAudio::freqFromPitch(pitch);
		ivFilter->setFreq(freq, _rEffectiveResonance);
	}
}



GrainView *GrainSynthFilter::getEditorView() const noexcept {
	
	if (gEditor)
		gEditor->setModule((GrainSynthModule *)this);
		
	return gEditor;
}



/*
 *	dataFile
 *
 ****************************************************************************************/



void GrainSynthFilter::saveSpecificData(GrainDataFile *dataFile) {
	
	GrainDataFile::checkWriteableDataFile(dataFile);
	
	dataFile->writeKey("Std");
	dataFile->writeTextInt32((int32_t)ivFilterType, ',');
	dataFile->writeTextFix(ivPitchA, ',');
	dataFile->writeTextFix(ivPitchB, ',');
	dataFile->writeTextFix(ivPitchRange, ',');
	dataFile->writeTextBool(ivKeybTrackSwitch, ',');
	dataFile->writeTextFix(ivKeybTrack, ',');
	dataFile->writeTextBool(ivResonanceSwitch, ',');
	dataFile->writeTextFix(ivResonance, ',');
	dataFile->writeTextFix(ivAmount, ',');
	dataFile->writeTextFix(ivVelocity, ',');
	dataFile->writeTextBool(ivVelocityInvert, ',');

	dataFile->writeTextBool(ivModSwitch[0], ',');
	dataFile->writeTextFix(ivModAmount[0], ',');

	dataFile->writeTextBool(ivModSwitch[1], ',');
	dataFile->writeTextFix(ivModAmount[1]);
}



void GrainSynthFilter::readSpecificDataLine(GrainDataFile *dataFile) {
	
	if (dataFile->isKey("Std")) {
		
		dataFile->nextInt32((int32_t *)&ivFilterType);
		dataFile->nextFix(&ivPitchA);
		dataFile->nextFix(&ivPitchB);
		dataFile->nextFix(&ivPitchRange);
		
		dataFile->nextBool(&ivKeybTrackSwitch);
		dataFile->nextFix(&ivKeybTrack);
		dataFile->nextBool(&ivResonanceSwitch);
		dataFile->nextFix(&ivResonance);
		dataFile->nextFix(&ivAmount);
		dataFile->nextFix(&ivVelocity);
		dataFile->nextBool(&ivVelocityInvert);
		
		dataFile->nextBool(&ivModSwitch[0]);
		dataFile->nextFix(&ivModAmount[0]);
		
		dataFile->nextBool(&ivModSwitch[1]);
		dataFile->nextFix(&ivModAmount[1]);
	}
}

