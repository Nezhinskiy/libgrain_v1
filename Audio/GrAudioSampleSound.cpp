//
//  GrAudioSampleSound.cpp
//	grainlib
//
//  Created by Roald Christesen on 06.04.16.
//

#include "GrAudioSampleSound.h"



r32_t GrAudioSampleSoundReader::read(r32_t pitch) noexcept {
	
	if (!mCanRead)
		return 0.0f;

	r32_t value = mBuffer->sampleInterpolated(0, mPos);

	if (mCrossfadeFlag && mPos.mI >= mCrossfadeStart) {

		GrPos crossfadePos;
		crossfadePos.mI = mPos.mI - mCrossfadeDistance;
		crossfadePos.mF = mPos.mF;

		r32_t v = mBuffer->sampleInterpolated(0, crossfadePos);
		r32_t f = (mPos.real64Value() - mCrossfadeStart) / mCrossfade;
		value = v * f + value * (1.0f - f);
	}

	r32_t freq = GrAudio::freqFromPitch(pitch);
	mPos.stepForward(freq / mSoundFreq * mSampleRateFactor);
	
	if (mLoopFlag) {
		if (mPos.mI >= mLoopEnd && mPos.mF > 0.0f) {
			if (mCrossfadeFlag)
				mPos.mI -= mCrossfadeDistance;
			else
				mPos.mI -= mLoopDistance;
		}
	}

	return value;
}



GrAudioSampleSound::GrAudioSampleSound(r32_t pitch, r32_t tune, const GrString &dirPath, const GrString &fileName) noexcept {

	mPitch = pitch;
	mTune = tune;
	
	mDirPath = strdup(dirPath.utf8());
	mFileName = strdup(fileName.utf8());
}



GrAudioSampleSound::~GrAudioSampleSound() noexcept {
	
	delete mBuffer;
	free(mDirPath);
	free(mFileName);
}



void GrAudioSampleSound::init() noexcept {

	mPitch = GrAudio::PITCH_C4;
	mTune = 0;
	mAmplitude = 1;
	mSampleStart = 0;
	mLoopStart = 0;
	mLoopEnd = 0;
	mCrossfade = 0;
	mBuffer = nullptr;
	mDirPath = nullptr;
	mFileName = nullptr;
}



gr_err_t GrAudioSampleSound::load() noexcept {
	
	if (mBuffer)
		return Gr::SUCCESS;

	
	gr_err_t errCode = Gr::ERR_NONE;
	
	
	try {
        Gr::exc(!mDirPath, Gr::ERR_FILE_NO_DIR_PATH);
        Gr::exc(!mFileName, Gr::ERR_FILE_NO_FILE_NAME);
		
		size_t filePathLength = strlen(mDirPath) + strlen(mFileName) + 1;
        GrString filePath;
        filePath.setFormatted(4096, "%s/%s", mDirPath, mFileName);
		mBuffer = GrSignal::createFromFile(filePath);
        Gr::exc(!mBuffer, Gr::ERR_FILE_CANT_OPEN);
	}
	catch (gr_err_t excValue) {
		mLoadErr = excValue;
		errCode = excValue;
	}
	
	
	return errCode;
}



bool GrAudioSampleSound::startRead(r32_t pitch, r32_t velocity, i32_t sampleRate, GrAudioSampleSoundReader &outReader) noexcept {
	
	outReader.mCanRead = false;

	if (!mBuffer) {		// Audio buffer does not exist
		load();				// Try to load
		if (!mBuffer)		// Could not be loaded
			return false;	// Start read failed!
	}
	
	outReader.mSound = this;
	outReader.mBuffer = mBuffer;
	outReader.mPos = 0;
	outReader.mPos.setStep(1);

	outReader.mLoopFlag = isValidLoop();
	outReader.mLoopStart = mLoopStart;
	outReader.mLoopEnd = mLoopEnd;
	outReader.mLoopDistance = outReader.mLoopEnd - outReader.mLoopStart;

	outReader.mCrossfade = Gr::clampInt32(mCrossfade, 0, (mLoopEnd - mLoopStart) / 2);
	outReader.mCrossfadeStart = mLoopEnd - outReader.mCrossfade + 1;
	outReader.mCrossfadeFlag = outReader.mCrossfadeStart < outReader.mLoopEnd;
	outReader.mCrossfadeDistance = outReader.mCrossfadeStart - outReader.mLoopStart;
	
	outReader.mSampleCount = 0;
	outReader.mSoundFreq = GrAudio::shiftetFreqByCent(GrAudio::freqFromPitch(mPitch), mTune.real32());
	outReader.mSampleCount = mBuffer->length();
	outReader.mCanRead = outReader.mSampleCount > 0;
	outReader.mSampleRateFactor = sampleRate > 0 ? (r32_t)mBuffer->sampleRate() / sampleRate : 1.0f;

	return outReader.mCanRead;
}




