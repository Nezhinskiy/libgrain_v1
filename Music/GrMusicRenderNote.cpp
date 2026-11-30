//
//  GrMusicRenderNote.cpp
//  GrLib
//
//  Created by Roald Christesen on 13.04.14.
//

#include "GrMusicRenderNote.h"
#include "GrMusicRenderSegment.h"
#include "GrSignal.h"
#include "GrMusicNote.h"
#include "GrAudioInstrument.h"
#include "GrAudio.h"
#include "GrAudioTuning.h"
#include "GrMusicScore.h"
#include "GrMusicPart.h"



GrMusicRenderNote::GrMusicRenderNote(i32_t initialSize) noexcept : GrRefOb() {

	GR_CLAMP(initialSize, 0, INT32_MAX);

	_checkBuffers(initialSize);
}



GrMusicRenderNote::~GrMusicRenderNote() noexcept {

	delete mPitchLUT;
	delete mAmplitudeLUT;
}



gr_err_t GrMusicRenderNote::_checkBuffers(i32_t neededSampleCount) noexcept {

	if (neededSampleCount > mMaxSampleCount) {
		
		try {

			gr_err_t errCode;

			mMaxSampleCount = neededSampleCount + mRBExtraSampleCount;


			// Pitch LUT
		
			if (!mPitchLUT) {
				mPitchLUT = new GrLUT1(mMaxSampleCount);
                Gr::exc(!mPitchLUT, ERR_UNABLE_TO_ALLOCATE_PITCH_LUT);
			}

			errCode = mPitchLUT->setResolution(mMaxSampleCount);
            Gr::exc(errCode, ERR_UNABLE_TO_SET_PITCH_LUT_RESOLUTION);

			if (!mPitchLUT->getSamplesPtr()) {
				delete mPitchLUT;
				mPitchLUT = nullptr;
                Gr::exc(ERR_UNABLE_TO_ALLOCATE_PITCH_LUT);
			}
		

			// Amplitude LUT

			if (!mAmplitudeLUT) {
				mAmplitudeLUT = new GrLUT1(mMaxSampleCount);
				if (!mAmplitudeLUT)
                    Gr::exc(ERR_UNABLE_TO_ALLOCATE_AMPLITUDE_LUT);
			}
			
			errCode = mAmplitudeLUT->setResolution(mMaxSampleCount);
            Gr::exc(errCode, ERR_UNABLE_TO_SET_AMPLITUDE_LUT_RESOLUTION);
			
			if (!mAmplitudeLUT->getSamplesPtr()) {
				delete mAmplitudeLUT;
				mAmplitudeLUT = nullptr;
                Gr::exc(ERR_UNABLE_TO_ALLOCATE_AMPLITUDE_LUT);
			}
		}
		catch (gr_err_t excValue) {
			return excValue;
		}
	}

	return Gr::SUCCESS;
}



r32_t GrMusicRenderNote::getFreq() const noexcept {
	
	return mNote->mFreq;
}



r32_t GrMusicRenderNote::getPitch() const noexcept {

	return mNote->pitch();
}



r32_t GrMusicRenderNote::getVelocity() const noexcept {

	r32_t f = mNote->mVariables[GrMusicNote::VARIABLE_RANDOM_VELOCITY];
	if (f < FLT_EPSILON)
		return mNote->mVelocity;
	else
		return mNote->mVelocity * (1.0f - f) + Gr::random() * f;
}



GrVec3f GrMusicRenderNote::getAudioLocation() const noexcept {
	
	return mNote->mLocation;
}



r32_t GrMusicRenderNote::getAmplitude() const noexcept {
	
	return GrAudio::amplitudeFromLevel(getVelocity());
}



gr_err_t GrMusicRenderNote::setRenderBuffer(GrSignal *renderBuffer) noexcept {

	if (mRenderBuffer == renderBuffer) {		// No change
		if (renderBuffer != nullptr) {
			mRBSampleRate = renderBuffer->sampleRate();
			mRBExtraSampleCount = mExtraSamplesSeconds > 0.0f ? (i32_t)(mExtraSamplesSeconds * mRBSampleRate) : 0;
		}
		return Gr::SUCCESS;
	}

	if (mRenderBuffer)
		GR_RELEASE(mRenderBuffer);
	
	if (renderBuffer != nullptr) {
		GR_RETAIN(renderBuffer);
		mRenderBuffer = renderBuffer;
		mRBSampleRate = renderBuffer->sampleRate();
		mRBExtraSampleCount = mExtraSamplesSeconds > 0.0f ? (i32_t)(mExtraSamplesSeconds * mRBSampleRate) : 0;
	}
	else {
		mRenderBuffer = nullptr;
		mRBSampleRate = 0;
	}

	return Gr::SUCCESS;
}



gr_err_t GrMusicRenderNote::setNote(GrMusicRenderSegment *renderSegment, GrAudioInstrument *instrument, GrMusicRenderSegmentNote *note, GrMusicRenderSegmentNote *nextNote, i32_t partEndSampleIndex) noexcept {

    if (renderSegment == nullptr || instrument == nullptr || note == nullptr) {
        return Gr::ERR_NULL_DATA;
    }

	mRenderSegmentNote = note;
	mNote = note->mNote;

	mShouldRender = true;
	
	
	// Start, end and duration of the note and start of following blocking note

	mStartSampleIndex = INT32_MAX;
	mEndSampleIndex = INT32_MIN;

//	i32_t sampleOffset = renderSegment->getSampleIndexOfNoteInPart(mRenderSegmentNote->mOffset);
	i64_t posOffset = mRenderSegmentNote->mOffset;

	
	i32_t maxSampleIndex = renderSegment->getSampleIndexOfNoteInPart(note->mMaxEndPos);
    if (maxSampleIndex > partEndSampleIndex) {
        maxSampleIndex = partEndSampleIndex;
    }
	
	GrMusicNote *currNote = mNote;
	while (currNote != nullptr) {
		i32_t sampleIndex = renderSegment->getSampleIndexOfNoteInPart(currNote->pos() + posOffset);
        if (sampleIndex < mStartSampleIndex) {
            mStartSampleIndex = sampleIndex;
        }

		sampleIndex = renderSegment->getSampleIndexOfNoteInPart(currNote->endPos() + posOffset);
        if (sampleIndex > maxSampleIndex) {
            sampleIndex = maxSampleIndex;
        }
        if (sampleIndex > mEndSampleIndex) {
            mEndSampleIndex = sampleIndex;
        }

		currNote = currNote->mFollowing;
	}

	
    mSampleCount = mEndSampleIndex - mStartSampleIndex + 1;

    if (nextNote != nullptr) {
		mNextNoteStartSampleIndex = renderSegment->getSampleIndexOfNoteInPart(nextNote->getPos());
		mSamplesNeededToNextNote = mNextNoteStartSampleIndex - mStartSampleIndex;
		
        if (mNextNoteStartSampleIndex < mEndSampleIndex) {
            mEndSampleIndex = mNextNoteStartSampleIndex;
        }
	}
	else {
		mNextNoteStartSampleIndex = INT32_MAX;
		mSamplesNeededToNextNote = INT32_MAX;
	}



	// Render buffer related information about the note

	mRBEndSampleIndex = mEndSampleIndex - mStartSampleIndex;
	

	// Sustain pedal

	i32_t sustainPedalReleaseSampleIndex = renderSegment->getSustainPedalReleaseSampleIndex(mEndSampleIndex);
	if (sustainPedalReleaseSampleIndex > mEndSampleIndex) {
		mRBEndSampleIndex = sustainPedalReleaseSampleIndex - mStartSampleIndex;
	}

	
	mRBSamplesNeeded = mRBEndSampleIndex + 1;
	if (mRBEndSampleIndex < 0) {
		mShouldRender = false;
		return Gr::SUCCESS;
	}


	// Check buffers

	gr_err_t errCode = _checkBuffers(mRBSamplesNeeded);
    if (errCode != Gr::SUCCESS) {
        return errCode;
    }

	
	// Build the pitch lookup table

	i32_t maxRealeaseSampleCount = (i32_t)(instrument->getMaxReleaseTime() * mRBSampleRate);

	errCode = mPitchLUT->setResolution(mRBSamplesNeeded + maxRealeaseSampleCount);
    if (errCode != Gr::SUCCESS) {
        return Gr::ERR_SPECIFIC + 2;
    }
	mPitchLUT->clear(FLT_MAX);

	
	currNote = note->mNote;
	while (currNote != nullptr) {
		
		i32_t sIndex = renderSegment->getSampleIndexOfNoteInPart(currNote->pos() + posOffset) - mStartSampleIndex;
		i32_t eIndex = renderSegment->getSampleIndexOfNoteInPart(currNote->endPos() + posOffset) - mStartSampleIndex;
		
		r32_t pitch = currNote->pitch();
		instrument->tunePitch(pitch);

		r32_t randomPitch = currNote->mVariables[GrMusicNote::VARIABLE_RANDOM_PITCH];
		if (randomPitch > FLT_EPSILON) {
			r32_t cent = randomPitch * 100.0f * Gr::randomBipolar();
			pitch = GrAudio::shiftetPitchByCent(pitch, cent);
		}

		mPitchLUT->setValues(pitch, sIndex, eIndex);
		
		currNote = currNote->mFollowing;
	}

	
	// Fill gaps
	
	mPitchLUT->interpolateGaps(&mRBMinPitch, &mRBMaxPitch);
	mRBMinFreq = GrAudio::freqFromPitch(mRBMinPitch) * mFreqScale;
	mRBMaxFreq = GrAudio::freqFromPitch(mRBMaxPitch) * mFreqScale;

	
	// Vibrato

	if (instrument->canUseVibrato()) {

		// TODO:!!!!!

		mPitchLUT->vibrato(mRBSampleRate,
						   mRBSamplesNeeded + maxRealeaseSampleCount,	// n
						   0,							// offset
						   mNote->mVibratoLevel,		// amount, semitones
						   mNote->mVibratoFreq,			// freq
						   mNote->mVibratoDelay,		// delay
						   mNote->mVibratoDelay,		// attack
						   1.0f,						// duration
						   1.0f);						// release
	}

	return Gr::SUCCESS;
}


