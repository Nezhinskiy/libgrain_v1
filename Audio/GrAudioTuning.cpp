//
//  GrAudioTuning.cpp
//  GrLib
//
//  Created by Roald Christesen on 05.05.15.
//

#include "GrAudioTuning.h"



GrAudioTuning::GrAudioTuning() noexcept : GrRefOb() {
	
	_mPitchLUT = new GrLUT1(GrAudio::MIDI_PITCH_COUNT);
	reset();
}



GrAudioTuning::~GrAudioTuning() noexcept {
	
	delete _mPitchLUT;
}



void GrAudioTuning::reset() noexcept {
	
	resetOctave();
	resetIndividual();
}



void GrAudioTuning::resetOctave() noexcept {
	
	for (i32_t i = 0; i < GrAudio::PITCHES_PER_OCTAVE; i++)
		mOctaveTuning[i] = 0;

	_mMustUpdate = true;
}



void GrAudioTuning::resetIndividual() noexcept {
	
	for (i32_t i = 0; i < GrAudio::MIDI_PITCH_COUNT; i++)
		mIndividualTuning[i] = 0;

	_mMustUpdate = true;
}



void GrAudioTuning::justIntonationOctave() noexcept {
	
	// Reine Stimmung, 15. Jahrhundert

	static r64_t values[] = { 0, 112, 204, 316, 386, 498, 590, 702, 814, 884, 1018, 1088, 1200 };

	for (i32_t i = 0; i < GrAudio::PITCHES_PER_OCTAVE; i++)
		mOctaveTuning[i] = values[i] - 100 * i;
	
	_mMustUpdate = true;
}



void GrAudioTuning::tuneOctaveKey(i32_t key, r32_t tuning) noexcept {
	
	if (key >= 0 && key <= 11) {
		mOctaveTuning[key] = tuning;
		_mMustUpdate = true;
	}
}



void GrAudioTuning::tuneIndividualPitch(i32_t pitch, r32_t tuning) noexcept {
	
	if (pitch >= 0 && pitch < GrAudio::MIDI_PITCH_COUNT) {
		mIndividualTuning[pitch] = tuning;
		_mMustUpdate = true;
	}
}



r32_t GrAudioTuning::getTunedPitch(r32_t pitch) noexcept {

	if (!_mPitchLUT)
		return pitch;	// Should never happen! For safety reason

	if (_mMustUpdate)
		_updateLUT();

	return _mPitchLUT->lookUp(pitch / (GrAudio::MIDI_PITCH_COUNT - 1));
}



void GrAudioTuning::_updateLUT() noexcept {
	
	if (!_mMustUpdate)
		return;

	if (!_mPitchLUT)
		return;		// Should never happen! For safety reason


	i32_t key = 0;	// 0 = C, 1 = C#, 2 = D ...

	for (i32_t pitch = 0; pitch < GrAudio::MIDI_PITCH_COUNT; pitch++) {
		r32_t freq = GrAudio::freqFromPitch(pitch);
		r32_t tunedFreq = GrAudio::shiftetFreqByCent(freq, mOctaveTuning[key]);
		tunedFreq = GrAudio::shiftetFreqByCent(tunedFreq, mIndividualTuning[pitch]);
		r32_t tunedPitch = GrAudio::pitchFromFreq(tunedFreq);
		
		_mPitchLUT->setValueAtIndex(tunedPitch, pitch);

		key++;
		if (key == 12)	// Start over with C again
			key = 0;
	}
	
	_mMustUpdate = false;
}
