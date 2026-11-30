//
//  GrWave.h
//  GrLib
//
//  Created by Roald Christesen on 30.04.15.
//

#ifndef __GrWave_h__
#define __GrWave_h__

#include "GrOb.h"
#include "GrSignal.h"
#include "GrGraphicContext.h"



class GrView;



class GrWaveLookUpInfo {

public:
	r32_t mSampleRate;
	r32_t mHighestFreq;
	r32_t mHighestPitch;
	r32_t mPitch;
	r32_t mFreq;
	r32_t mPos;
	r32_t mStep;
	r32_t mFreqStepFactor;

	bool mInvertWave = false;
	bool mInvertPolarity = false;
	
public:
	GrWaveLookUpInfo() noexcept;
	GrWaveLookUpInfo(i32_t sampleRate) noexcept;

	void setUp(i32_t sampleRate) noexcept;
	void setPitch(r32_t pitch) noexcept;
	void setFreq(r32_t freq) noexcept;
	void setInvertWave(bool value) noexcept { mInvertWave = value; }
	void setInvertPolarity(bool value) noexcept { mInvertPolarity = value; }
	
	void stepForward() noexcept;
	void setPos(r32_t pos) noexcept;
	void addPos(r32_t value) noexcept;
};



class GrWave : public GrRefOb {

public:
	enum {
		MIN_RESOLUTION = 2,
		MAX_RESOLUTION = INT32_MAX,

		MIN_PITCH = 0,
		MAX_PITCH = 127,
		PITCH_COUNT = 128,
	};

private:
	i32_t mRequestedResolution;
	i32_t mResolution;
	
	i32_t mSampleRate;

	r32_t *mWaveData[PITCH_COUNT];
	size_t mWaveDataSize;

	i32_t mPitchIndexTable[PITCH_COUNT][2];
	
	bool _mMustFinalize = true;
	i32_t _mErrAllocFailedCount = 0;
	i32_t _mErrLooUpIndexCount = 0;

	
public:
	GrWave(i32_t resolution, i32_t sampleRate) noexcept;
	virtual ~GrWave() noexcept;

	virtual const char *className() const noexcept { return "GrWave"; }



	i32_t getResolution() const noexcept { return mResolution; }

	bool isPitch(i32_t pitch) const noexcept { return pitch >= 0 && pitch < PITCH_COUNT; }
	bool hasWave(i32_t pitch) const noexcept { return isPitch(pitch) ? mWaveData[pitch] != nullptr : false; }

	bool checkWave(i32_t pitch) noexcept;
	gr_err_t allocWave(i32_t pitch) noexcept;

	r32_t *getWaveSamplePtr(i32_t pitch) const noexcept;
	i32_t getLowestPitch() const noexcept;
	
	void clear(i32_t pitch) noexcept;
	void setSample(i32_t pitch, i32_t index, r32_t value) noexcept;
	void addSamples(i32_t pitch, r32_t *inputData, r32_t level = 1.0f) noexcept;
	void addTriangle(i32_t pitch, r32_t offset = 0.0f, r32_t level = 1.0f) noexcept;
	void addSaw(i32_t pitch, r32_t offset = 0.0f, r32_t level = 1.0f) noexcept;
	void addSquare(i32_t pitch, r32_t center = 0.5f, r32_t offset = 0.0f, r32_t level = 1.0f) noexcept;
	void addSine(i32_t pitch, i32_t freq = 1, r32_t offset = 0.0f, r32_t level = 1.0f) noexcept;
	void addWhiteNoise(i32_t pitch, r32_t level = 1.0f) noexcept;
	void addSineSeries(i32_t pitch, i32_t freqStart, i32_t freqEnd, i32_t freqStep, r32_t level = 1.0f, r32_t damp = 12.0f) noexcept;
	bool addFromFile(i32_t pitch, const GrString &filePath, r32_t level = 1.0f) noexcept;

	void flipHorizontal(i32_t pitch) noexcept;
	void flipVertical(i32_t pitch) noexcept;
	void absolute(i32_t pitch) noexcept;
		
	void normalize(i32_t pitch, r32_t level = 1.0f) noexcept;
	void normalizeAll(r32_t level = 1.0f) noexcept;

	
	void highVersions(i32_t srcPitch, i32_t lastPitch, i32_t pitchStep) noexcept;
	void highVersion(i32_t pitch, i32_t srcPitch) noexcept;

	
	bool finalize() noexcept;
	
	r32_t lookUp(GrWaveLookUpInfo &info) noexcept;
		
		
	void draw(GrView *view, GrGraphicContext &gc, const GrRectd &rect, i32_t sampleCount = 0) noexcept;
};



#endif  /* __GrWave_h__ */
