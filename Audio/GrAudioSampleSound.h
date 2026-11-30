//
//  GrAudioSampleSound.h
//	grainlib
//
//  Created by Roald Christesen on 06.04.16.
//

#ifndef __GrAudioSampleSound_h__
#define __GrAudioSampleSound_h__

#include "Gr.h"
#include "GrFix.h"
#include "GrRefOb.h"
#include "GrString.h"
#include "GrArray.h"
#include "GrVec2.h"
#include "GrAudio.h"
#include "GrSignal.h"



class GrAudioSampleSound;



class GrAudioSampleSoundReader {
	
	friend class GrAudioSampleSound;


protected:
	GrAudioSampleSound *mSound = nullptr;
	GrSignal *mBuffer = nullptr;

	r32_t mSoundFreq = 0.0f;
	i32_t mSampleCount = 0;
	bool mCanRead = false;
	GrPos mPos;
	bool mLoopFlag = false;
	i32_t mLoopStart = 0;
	i32_t mLoopEnd = 0;
	i32_t mLoopDistance = 0;
	bool mCrossfadeFlag = false;
	i32_t mCrossfade = 0;
	i32_t mCrossfadeStart = 0;
	i32_t mCrossfadeDistance = 0;
	r32_t mSampleRateFactor = 1.0f;

public:
	r32_t read(r32_t pitch) noexcept;
};



class GrAudioSampleSound {

public:
	
protected:
	i32_t mPitch = GrAudio::PITCH_C4;		// Pitch, must be greater than 0
	GrFix mTune = 0;						// Tuning in cent
	GrFix mAmplitude = 1;					// Scale of amplitude
	i32_t mSampleStart = 0;					// Sound start sample position
	i32_t mLoopStart = -1;					// Loop start sample position
	i32_t mLoopEnd = -1;					// Loop end sample position
	i32_t mCrossfade = 0;					// Loop crossfade span width

	GrSignal *mBuffer = nullptr;
	char *mDirPath = nullptr;
	char *mFileName = nullptr;
	
	gr_err_t mLoadErr = Gr::ERR_NONE;


public:
	GrAudioSampleSound(r32_t pitch, r32_t tune, const GrString &dirPath, const GrString &fileName) noexcept;
	~GrAudioSampleSound() noexcept;
	
	
	void init() noexcept;

	i32_t getPitch() const noexcept { return mPitch; }
	GrFix getTune() const noexcept { return mTune; }
	GrFix getAmplitude() const noexcept { return mAmplitude; }
	i32_t getSampleStart() const noexcept { return mSampleStart; }
	i32_t getLoopStart() const noexcept { return mLoopStart; }
	i32_t getLoopEnd() const noexcept { return mLoopEnd; }
	i32_t getCrossfade() const noexcept { return mCrossfade; }


	bool isValidLoop() const noexcept {
		return
			mLoopStart >= 0 &&
			mLoopStart < mBuffer->length() &&
			mLoopEnd > mLoopStart &&
			mLoopEnd < mBuffer->length();
	}
	
	void setLoop(i32_t start, i32_t end, i32_t crossfade) noexcept {
		mLoopStart = start;
		mLoopEnd = end;
		mCrossfade = crossfade;
	}
	void setLoopStart(i32_t start) noexcept { mLoopStart = start; }
	void setLoopEnd(i32_t end) noexcept { mLoopEnd = end; }
	
	gr_err_t load() noexcept;

	bool startRead(r32_t pitch, r32_t velocity, i32_t sampleRate, GrAudioSampleSoundReader &outReader) noexcept;
};



#endif  /* __GrAudioSampleSound_h__ */
