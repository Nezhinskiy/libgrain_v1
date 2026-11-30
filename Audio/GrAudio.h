//
//  GrAudio.h
//  GrLib
//
//  Created by Roald Christesen on 27.03.14.
//

#ifndef __GrAudio_h__
#define __GrAudio_h__

#include "Gr.h"
#include "GrRefOb.h"
#include "GrVec2.h"
#include "GrVec3.h"



class GrRGB;
class GrLUT1;
class GrLUT2;



class GrAudioFilterBand {
	
protected:
	r32_t mFreg = 1000.0;
	r32_t mWidth = 100.0;
	r32_t mDB = 0.0;
};



class GrAudio {

public:
	enum {
		PITCH_C0 = 12,
		PITCH_C1 = 24,
		PITCH_C2 = 36,
		PITCH_C3 = 48,
		PITCH_C4 = 60,
		PITCH_C5 = 72,
		PITCH_C6 = 84,
		PITCH_C7 = 96,
		PITCH_C8 = 108,

		PITCH_A = 69,		// A @ 440 Hz
		PITCH_A_SHARP,
		PITCH_B,
		PITCH_C,
		PITCH_C_SHARP,
		PITCH_D,
		PITCH_D_SHARP,
		PITCH_E,
		PITCH_F,
		PITCH_F_SHARP,
		PITCH_G,
		PITCH_G_SHARP,

		PITCH_D_FLAT = PITCH_C_SHARP,
		PITCH_E_FLAT = PITCH_D_SHARP,
		PITCH_G_FLAT = PITCH_F_SHARP,
		PITCH_A_FLAT = PITCH_G_SHARP,
		PITCH_B_FLAT = PITCH_A_SHARP,

		PITCH_CLASS_A = 0,
		PITCH_CLASS_A_SHARP,
		PITCH_CLASS_B,
		PITCH_CLASS_C,
		PITCH_CLASS_C_SHARP,
		PITCH_CLASS_D,
		PITCH_CLASS_D_SHARP,
		PITCH_CLASS_E,
		PITCH_CLASS_F,
		PITCH_CLASS_F_SHARP,
		PITCH_CLASS_G,
		PITCH_CLASS_G_SHARP,

		PITCH_CLASS_D_FLAT = PITCH_CLASS_C_SHARP,
		PITCH_CLASS_E_FLAT = PITCH_CLASS_D_SHARP,
		PITCH_CLASS_G_FLAT = PITCH_CLASS_F_SHARP,
		PITCH_CLASS_A_FLAT = PITCH_CLASS_G_SHARP,
		PITCH_CLASS_B_FLAT = PITCH_CLASS_A_SHARP,
		

		C = 0,
		C_SHARP = 1,
		D_FLAT = 1,
		D = 2,
		D_SHARP = 3,
		E_FLAT = 3,
		E = 4,
		F = 5,
		F_SHARP = 6,
		G_FLAT = 6,
		G = 7,
		G_SHARP = 8,
		A_FLAT = 8,
		A = 9,
		A_SHARP = 10,
		B_FLAT = 10,
		B = 11,

		PITCHES_PER_OCTAVE = 12,

		PIANO_LOWEST_PITCH = 21,			// A0
		PIANO_HIGHEST_PITCH = 108,			// C8
		PIANO_KEY_COUNT = 108 - 21 + 1,		// A0 - C8

		BOESENDORFER_IMPERIAL_LOWEST_PITCH = 12,		// C0
		BOESENDORFER_IMPERIAL_HIGHEST_PITCH = 108,		// C8
		BOESENDORFER_IMPERIAL_KEY_COUNT = 108 - 12 + 1,	// C0 - C8

		MIDI_PITCH_COUNT = 128,		// 0 to 127


		// MIDI pitches of GM (General MIDI) drumset
		
		ACOUSTIC_BASS_DRUM = 35,
		BASS_DRUM,
		SIDE_STICK,
		ACOUSTIC_SNARE,
		HAND_CLAP,
		ELECTRIC_SNARE,
		LOW_FLOOR_TOM,
		CLOSED_HI_HAT,
		HIGH_FLOOR_TOM,
		PEDAL_HI_HAT,
		LOW_TOM,
		OPEN_HI_HAT,
		LOW_MID_TOM,
		HI_MID_TOM,
		CRASH_CYMBAL_1,
		HIGH_TOM,
		RIDE_CYMBAL_1,
		CHINESE_CYMBAL,
		RIDE_BELL,
		TAMBOURINE,
		SPLASH_CYMBAL,
		COWBELL,
		CRASH_CYMBAL_2,
		VIBRASLAP,
		RIDE_CYMBAL_2,
		HI_BONGO,
		LOW_BONGO,
		MUTE_HI_CONGA,
		OPEN_HI_CONGA,
		LOW_CONGA,
		HIGH_TIMBALE,
		LOW_TIMBALE,
		HIGH_AGOGO,
		LOW_AGOGO,
		CABASA,
		MARACAS,
		SHORT_WHISTLE,
		LONG_WHISTLE,
		HORT_GUIRO,
		LONG_GUIRO,
		CLAVES,
		HI_WOOD_BLOCK,
		LOW_WOOD_BLOCK,
		MUTE_CUICA,
		OPEN_CUICA,
		MUTE_TRIANGLE,
		OPEN_TRIANGLE,
	};
	
	
	
	enum {
		MIN_SAMPLE_RATE = 1,
		MAX_SAMPLE_RATE = 384000,

		PITCH_TO_FREQ_RESOLUTION = 20000,
		PITCH_TO_FREQ_DENONIMATOR = 100,

		PITCH_STRING_LENGTH = 20
	};


	
public:
	static const r64_t gEnvelopeMinLevel;
	static GrLUT1 *gAmplitudeFromLevelLUT;
	static GrLUT1 *gReleaseLUT;
	static GrLUT1 *gReleaseDurationLUT;
	

public:
	static void _init() noexcept;
	static void _exit() noexcept;
	
	
	// Musical note

	static r32_t durationForNote(r32_t bpm, r32_t length) noexcept;
	static r32_t samplesNeededForNote(i32_t sampleRate, r32_t bpm, r32_t length) noexcept;


	// Level, Amplitude, Dezibel
	
	static r64_t dezibelFromAmplitude(r64_t amplitude) noexcept;
	static r64_t levelFromAmplitude(r64_t amplitude) noexcept;
	static r64_t amplitudeFromDezibel(r64_t dezibel) noexcept;
	static r64_t levelFromDezibel(r64_t dezibel) noexcept;
	static r64_t dezibelFromLevel(r64_t level) noexcept;
	static r64_t amplitudeFromLevel(r64_t level) noexcept;
	static r32_t amplitudeFromLevelLUT(r64_t level) noexcept;

	
	// Frequency, Pitch
	
	static r32_t freqFromPitch(r32_t pitch, r32_t referenceFreq = 440) noexcept;
	static r32_t freqFromPitchAndOctave(r32_t pitch, i32_t octave, r32_t referenceFreq = 440) noexcept;

	static r32_t pitchFromFreq(r32_t freq, r32_t referenceFreq = 440) noexcept;
	static i32_t pitchClass(r32_t pitch) noexcept;
	static i32_t pitchClass(i32_t pitch) noexcept;
	static i32_t noteClassFromPitch(i32_t pitch) noexcept;
	static i32_t noteClassFromPitch(r32_t pitch) noexcept;
	
	static bool samePitchClass(i32_t pitch, i32_t referencePitch) noexcept;
	static bool pitchIsBlackKey(i32_t pitch) noexcept;
	static bool pitchIsWhiteKey(i32_t pitch) noexcept;
	static i32_t pitchCountBlackKeys(i32_t lowPitch, i32_t highPitch) noexcept;
	static void getPitchString(r32_t pitch, bool centFlag, i32_t strSize, char *outStr) noexcept;

	static r32_t pitchIntervalAsCent(r32_t pitchA, r32_t pitchB) noexcept;
	static r32_t freqIntervalAsCent(r32_t freqA, r32_t freqB) noexcept;
	static r32_t shiftetFreqByCent(r32_t freq, r32_t cent) noexcept;
	static r32_t shiftetPitchByCent(r32_t pitch, r32_t cent) noexcept;

	static r32_t loopFreq(i32_t sampleRate, i32_t sampleCount) noexcept;

	
	// Utilities
	
	static r64_t interauralSampleDelay(i32_t sampleRate, r32_t level) noexcept;
	
    static r64_t amplitudeAttenuation(r64_t db, r64_t distance) noexcept;
	static r64_t levelAttenuation(r64_t db, r64_t distance) noexcept;
	static r64_t dbAttenuation(r64_t db, r64_t distance) noexcept;
    
    static r64_t soundIntensity(r64_t initialIntensity, r64_t attenuation, r64_t distance) {

        // Convert attenuation from dB/m to a linear scale
        r64_t linearAttenuation = std::pow(10, (attenuation / 10.0) * distance);
        
        // Calculate and return final intensity
        return initialIntensity / linearAttenuation;
    }
};



class GrAudioLocationSystem : public GrRefOb {		// TODO: Not needed anymore!

public:
	enum {
		MAX_CHANNEL_COUNT = 8
	};

	
protected:
	GrAudioListeningSystem mListeningSystem = GrAudioListeningSystem::Stereo;
	GrVec3d mAudioLocation = { 0.0, 1.0, 0.0 };
	r32_t mAttenuation = 0.5f;
	r32_t mLevels[MAX_CHANNEL_COUNT];

	bool _mMustUpdate = true;
	
	static GrLUT2 *_gQuadraLUT;


public:
	GrAudioLocationSystem() noexcept;
	GrAudioLocationSystem(GrAudioListeningSystem listeningSystem) noexcept;
	~GrAudioLocationSystem() noexcept {}

	
	virtual const char *className() const noexcept override { return "GrAudioLocationSystem"; }

	
	GrVec3d getAudioLocation() const noexcept { return mAudioLocation; }
	GrVec3d getAudioPos() const noexcept { return mAudioLocation.locToPos(); }

	void setListeningSystem(GrAudioListeningSystem listeningSystem) noexcept;
	bool setByChannelCount(i16_t channelCount) noexcept;
	void setMono() noexcept { mListeningSystem = GrAudioListeningSystem::Mono; }
	void setStereo() noexcept { mListeningSystem = GrAudioListeningSystem::Stereo; }
	void setQuadra() noexcept { mListeningSystem = GrAudioListeningSystem::Quadra; }
	GrAudioListeningSystem getListeningSystem() const noexcept { return mListeningSystem; }

	void setAttenuation(r32_t attenuation) noexcept { mAttenuation = attenuation; }
	r32_t getAttenuation() const noexcept { return mAttenuation; }

	void setAudioLocation(const GrVec3d &audioLocation) noexcept {
		mAudioLocation = audioLocation;
		_mMustUpdate = true;
	}

	void setAudioPos(const GrVec3d &audioPos) noexcept {
		mAudioLocation = audioPos.posToLoc();
		_mMustUpdate = true;
	}

	void rotatePos(r64_t angle) noexcept {
		mAudioLocation.rotateZ(-angle);		// Clockwise rotation!
		_mMustUpdate = true;
	}

	
	void _update() noexcept;
	r32_t getLevel(i32_t index) noexcept;
	void lookUpLevels(r32_t *outLevels) noexcept;

	static GrRGB getColorForLocation(const GrVec2f &location) noexcept;
	static GrRGB getColorForPos(const GrVec2f &pos) noexcept;
};



#endif  /* __GrAudio_h__ */
