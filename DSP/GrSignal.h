//
//  GrSignal.h
//  GrLib
//
//  Created by Roald Christesen on 08.08.19.
//

#ifndef __GrSignal_h__
#define __GrSignal_h__

#include "Gr.h"
#include "GrRefOb.h"
#include "GrString.h"
#include "GrOb.h"
#include "GrPos.h"
#include "GrRect.h"
#include "GrVec2.h"
#include "GrVec3.h"
#include "GrRect.h"
#include "GrFFT.h"
#include "GrSignalFile.h"

#import <AudioToolbox/AudioToolbox.h>



// Forward declarations

class GrSignal;
class GrPartials;
class GrFilter;
class GrLUT1;



class GrSignalRegion : public GrRefOb {

public:
	enum {
		COLOR_INDEX_NORMAL = 0,
		COLOR_INDEX_SELECTED,
		COLOR_INDEX_LOCKED,
		COLOR_INDEX_LOCKED_SELECTED,
		COLOR_COUNT
	};

private:
	GrSignal *mSignal = nullptr;
    GrString mName;                     // Optional
	i32_t mChannel = 0;					// -1 for all channels or a specific channel index
	i32_t mLeft = 0;					// Left samplePosition
	i32_t mRight = 0;					// Right samplePosition
	bool mLocked = false;
	GrSignalRegion *mNext = nullptr;	// Pointer to next region or nullptr
	
public:
	GrSignalRegion(GrSignal *signal, const GrString &name, i32_t channel, i32_t left, i32_t right) noexcept;
	~GrSignalRegion() noexcept;

	
	virtual const char *className() const noexcept { return "GrSignalRegion"; }

	i32_t length() const noexcept { return mRight - mLeft + 1; }
	const GrSignal *signal() const noexcept { return mSignal; }
    GrString name() const noexcept { return mName; }
	i32_t channel() const noexcept { return mChannel; }
	i32_t left() const noexcept { return mLeft; }
	i32_t right() const noexcept { return mRight; }
	i32_t center() const noexcept { return mLeft - (mLeft - mRight) / 2; }
	bool isLocked() const noexcept { return mLocked; }
	GrSignalRegion *next() const noexcept { return mNext; }

	i32_t handleColorIndex(bool selected) const noexcept;

	size_t dataSize() const noexcept;
	size_t monoDataSize() const noexcept;
	const void *dataPtr() const noexcept;
	r32_t freq() const noexcept;

	void setName(const GrString name) noexcept { mName = name; }
	void setChannel(i32_t channel) noexcept { mChannel = channel; }
	void setLeftAndRight(i32_t left, i32_t right) noexcept;
	void setLeft(i32_t left) noexcept;
	void setRight(i32_t right) noexcept;
	void setLocked(bool locked) noexcept { mLocked = locked; }
	void toggleLocked() noexcept { mLocked = !mLocked; }
	void lock() noexcept { mLocked = true; }
	void unlock() noexcept { mLocked = false; }

	void setNext(GrSignalRegion *next) noexcept { mNext = next; }

	void slipLeft() noexcept;
	void slipRight() noexcept;

	GrSignal *extractSignal() noexcept;
	GrSignal *extractSignal(bool mono, GrDataType dataType) noexcept;
};



class GrSignalRegionRect : public GrRectd {

public:
	GrSignalRegion *mRegion = nullptr;
};



class GrSignal : public GrRefOb {

public:
	enum class CombineMode {
		Replace = 0,
		Add,
		Subtract,
		Multiply
	};

	enum {
		MAX_CHANNEL_COUNT = 4096		// Maximum number of channels
	};

	enum {
		ERR_COMPUTATION_FAILED = Gr::ERR_SPECIFIC,	// Computation failed
		ERR_UNSUPPORTED_CHANNEL_COUNT,				// Unsupported number of channels
		ERR_UNSUPPORTED_SAMPLE_RATE,				// Unsupported sample rate
		ERR_UNSUPPORTED_DATA_TYPE,					// Unsupported data type
		ERR_UNSUPPORTED_SETTINGS,					// Unsupported settings
		ERR_CHANNEL_OUT_OF_RANGE,					// Channel index out of range
        ERR_SAMPLE_RATE_MUST_DIFFER,                // Differen sample rates are required
        ERR_UNSUPPORTED_STEP_SIZE,
        ERR_OFFSET_OUT_OF_RANGE,
        ERR_LENGTH_OUT_OF_RANGE,
        ERR_REGION_OUT_OF_RANGE
	};

protected:
	i32_t mChannelCount = 0;			// The number of channels
	i32_t mSampleRate = 0;				// Sample rate as samples per second
	GrDataType mDataType = GrDataType::Undefined;	// Sample data type
	i32_t mSampleCount = 0;				// Number of samples (per channel)
	void *_mData = nullptr;				// Pointer to sample data

	i32_t _mLastSampleIndex = 0;		// The index of the last sample, useful for loops etc.
	i32_t _mBitsPerSample = 0;			// Number of bits in a single sample
	i32_t _mBytesPerSample = 0;			// Number of bytes in a single sample
	size_t _mDataSize = 0;				// Size of all samples in bytes

	bool mWeightsMode = false;			// If set to true samples can be weighted, useful for for interpolations and other computations
	i32_t _mWeightedStart = 0;			// Index of the first weighted sample
	i32_t _mWeightedEnd = 0;				// Index of the last weighted sample
	size_t _mWeightsSize = 0;			// Size of the weights buffer
	r32_t *_mWeights = nullptr;			// Pointer to the weights

	i32_t _mRegionCount = 0;				// Number of regions
	GrSignalRegion *_mFirstRegion = nullptr;	// Pointer to the first region or nullptr, if no regions exist
	bool _mRegionsMustSort = false;		// If set to true, regions have to be sorted before usage

	GrSignalFileWriteSettings mFileWriteSettings;	// Settings for writing to file
	
	gr_err_t _mErrCode = Gr::ERR_NONE;
	
	GrFFT *_mFFT = nullptr;


public:
	GrSignal(i32_t channelCount, i32_t sampleRate, GrDataType dataType, i32_t sampleCount, bool weightsMode = false) noexcept;
	GrSignal(i32_t channelCount, i32_t sampleRate, i32_t sampleCount) noexcept;
    GrSignal(i32_t sampleRate, i32_t sampleCount) noexcept;
	GrSignal(const GrSignal *signal) noexcept;
	~GrSignal() noexcept;

	virtual const char *className() const noexcept override { return "GrSignal"; }

    virtual void print(FILE *stream = stdout) const override;

    
	gr_err_t setUp(i32_t channelCount, i32_t sampleRate, GrDataType dataType, i32_t sampleCount, bool weightsMode = false) noexcept;
	static GrSignal *checkSetup(GrSignal *signal, i32_t channelCount, i32_t sampleRate, GrDataType dataType, i32_t sampleCount, bool weightsMode = false) noexcept;
	
	void freeMem() noexcept;

	gr_err_t growIfNeeded(i32_t sampleCount) noexcept;
	GrSignal *copy(i32_t offset, i32_t sampleCount, bool weightsMode = false) noexcept;
	

	// Get

	i32_t channelCount() const noexcept { return mChannelCount; }
	i32_t sampleRate() const noexcept { return mSampleRate; }
	GrDataType dataType() const noexcept { return mDataType; }
	i32_t length() const noexcept { return mSampleCount; }
	i32_t lastSampleIndex() const noexcept { return _mLastSampleIndex; }
	i32_t allChannelSampleCount() const noexcept { return mSampleCount * mChannelCount; }
	i32_t bitsPerSample() const noexcept { return _mBitsPerSample; }
	i32_t bytesPerSample() const noexcept { return _mBytesPerSample; }
	size_t dataSize() const noexcept { return _mDataSize; }
	i32_t sampleStep() const noexcept { return mChannelCount; }
	r32_t duration() const noexcept;
	void *dataPtr() const noexcept { return _mData; }
	i8_t *dataPtrInt8() const noexcept { return (i8_t *)_mData; }
	i16_t *dataPtrInt16() const noexcept { return (i16_t *)_mData; }
	i32_t *dataPtrInt32() const noexcept { return (i32_t *)_mData; }
	i64_t *dataPtrInt64() const noexcept { return (i64_t *)_mData; }
	r32_t *dataPtrReal32() const noexcept { return (r32_t *)_mData; }
	r64_t *dataPtrReal64() const noexcept { return (r64_t *)_mData; }
	void *dataPtr(i32_t channel, i32_t index = 0) const noexcept;
	i8_t *dataPtrInt8(i32_t channel, i32_t index = 0) const noexcept;
	i16_t *dataPtrInt16(i32_t channel, i32_t index = 0) const noexcept;
	i32_t *dataPtrInt32(i32_t channel, i32_t index = 0) const noexcept;
	i64_t *dataPtrInt64(i32_t channel, i32_t index = 0) const noexcept;
	r32_t *dataPtrReal32(i32_t channel, i32_t index = 0) const noexcept;
	r64_t *dataPtrReal64(i32_t channel, i32_t index = 0) const noexcept;

	gr_err_t errCode() const noexcept { return _mErrCode; }

	GrSignalFileWriteSettings fileWriteSettings() const noexcept { return mFileWriteSettings; }


	// Set

	void setSampleRate(i32_t sampleRate) noexcept { mSampleRate = sampleRate; }
	void setFileWriteSettings(GrSignalFileType fileType, i32_t bitsPerSample, bool floatingPoint) noexcept;


	// Information about the signal

	bool hasData() const noexcept { return _mDataSize > 0 && _mData; }
    bool hasChannel(i32_t channel) const noexcept { return channel >= 0 && channel < mChannelCount; }
	bool hasChannelAndData(i32_t channel) const noexcept { return channel >= 0 && channel < mChannelCount && hasData(); }
	bool isMono() const noexcept { return mChannelCount == 1; }
	bool isStereo() const noexcept { return mChannelCount == 2; }
	bool isQuadra() const noexcept { return mChannelCount == 4; }
	
	bool canAccessReal32Mono() const noexcept { return canAccessReal32InChannel(0); }
	bool canAccessReal32Stereo() const noexcept { return canAccessReal32InChannelByMask(0x3); }
	bool canAccessReal32Quadra() const noexcept { return canAccessReal32InChannelByMask(0xF); }
	bool canAccessReal32InChannel(i32_t channel) const noexcept;
	bool canAccessReal32InChannelByMask(u32_t channelMask) const noexcept;

	bool dataTypeIsInteger() const noexcept { return Gr::dataTypeIsInteger(mDataType); }
	bool dataTypeIsReal() const noexcept { return Gr::dataTypeIsReal(mDataType); }
	bool dataTypeIsInt8() const noexcept { return mDataType == GrDataType::Int8; }
	bool dataTypeIsInt16() const noexcept { return mDataType == GrDataType::Int16; }
	bool dataTypeIsInt32() const noexcept { return mDataType == GrDataType::Int32; }
	bool dataTypeIsReal32() const noexcept { return mDataType == GrDataType::Real32; }

	bool sameSettings(const GrSignal *signal) const noexcept;
    bool sameSampleRate(const GrSignal *signal) const noexcept { return signal && signal->mSampleRate == mSampleRate; }
	
	r32_t absMax() const noexcept;
	r32_t absMax(i32_t offset, i32_t length) const noexcept;
	r32_t absMaxOfChannel(i32_t channel) const noexcept;
	r32_t absMaxOfChannel(i32_t channel, i32_t offset, i32_t length) const noexcept;

	r32_t average() const noexcept;
	r32_t average(i32_t offset, i32_t length) const noexcept;
	r32_t averageOfChannel(i32_t channel) const noexcept;
	r32_t averageOfChannel(i32_t channel, i32_t offset, i32_t length) const noexcept;

	r32_t absAverage() const noexcept;
	r32_t absAverage(i32_t offset, i32_t length) const noexcept;
	r32_t absAverageOfChannel(i32_t channel) const noexcept;
	r32_t absAverageOfChannel(i32_t channel, i32_t offset, i32_t length) const noexcept;


	// Utilities

	i32_t samplesNeededForMilliseconds(i64_t millisecond) const noexcept;
	i32_t samplesNeededForSeconds(r32_t seconds) const noexcept;
	i32_t samplesNeededForNote(r32_t bpm, r32_t length) const noexcept;
	
	i32_t clampOffsetAndLength(i32_t &offset, i32_t &length) const noexcept;
	i32_t clampStartEndIndex(i32_t &startIndex, i32_t &endIndex) const noexcept;

	i32_t ringBufferIndex(i32_t index) const noexcept;

    i32_t silentTo(r32_t threshold = 0.0001f) noexcept;
    i32_t silentFrom(r32_t threshold = 0.0001f) noexcept;
    

	// Samples access
	
	i8_t sampleInt8(i32_t channel, i32_t index) const noexcept;
	i16_t sampleInt16(i32_t channel, i32_t index) const noexcept;
	i32_t sampleInt32(i32_t channel, i32_t index) const noexcept;
	r32_t sampleReal32(i32_t channel, i32_t index) const noexcept;

	void setSampleInt8(i32_t channel, i32_t index, i8_t value) noexcept;
	void setSampleInt16(i32_t channel, i32_t index, i16_t value) noexcept;
	void setSampleInt32(i32_t channel, i32_t index, i32_t value) noexcept;
	void setSampleReal32(i32_t channel, i32_t index, r32_t value) noexcept;

	r32_t ringBufferSample(i32_t channel, i32_t index) const noexcept;

	void setSample(i32_t channel, i32_t index, r32_t value) noexcept;
	void addSample(i32_t channel, i32_t index, r32_t value) noexcept;
	void addSample(i32_t channel, const GrPos &samplePos, r32_t value) noexcept;
	void addSampleAtTime(i32_t channel, r64_t time, r32_t value) noexcept;
	void setRingBufferSample(i32_t channel, i32_t index, r32_t value) noexcept;

	r32_t sampleInterpolated(i32_t channel, const GrPos &samplePos) const noexcept;
	r32_t setRingBufferSampleInterpolated(i32_t channel, const GrPos &samplePos) const noexcept;

	
	// Weights

	void clearWeights() noexcept;
	void clearWeights(i32_t n) noexcept;

	i32_t weightedStart() const noexcept { return _mWeightedStart; }
	i32_t weightedEnd() const noexcept { return _mWeightedEnd; }

	bool addWeightedSample(i32_t channel, const GrPos &samplePos, r32_t value) noexcept;
	bool finishWeightedSamples(i32_t channel) noexcept;


	// Copy, read, write, combine

	i32_t copyAll(const GrSignal *src, i32_t srcChannel, i32_t desOffset, u32_t desChannelMask = 0xFFFF) noexcept;
	i32_t copySamples(const GrSignal *src) noexcept;
	i32_t copySamples(const GrSignal *src, i32_t length, i32_t srcOffset = 0, i32_t desOffset = 0) noexcept;
	i32_t copySamples(const GrSignal *src, i32_t length, i32_t srcChannel, i32_t srcOffset, i32_t desChannel, i32_t desOffset) noexcept;

	i32_t copyChannel(i32_t srcChannel, i32_t desChannel) noexcept;
	i32_t copyChannel(i32_t srcChannel, i32_t desChannel, i32_t offset, i32_t length) noexcept;

	i32_t readSamples(i32_t channel, i32_t offset, i32_t length, r32_t *outSamples) const noexcept;
	i32_t readSamples(i32_t channel, i32_t offset, i32_t length, GrDataType dataType, void *outSamples) noexcept;

	i32_t writeSamples(i32_t channel, i32_t offset, i32_t length, const r32_t *samples, GrSignalCombineMode combineMode = GrSignalCombineMode::Replace) noexcept;

	i32_t combineSamples(const GrSignal *src, i32_t length, i32_t srcChannel, i32_t srcOffset, i32_t desChannel, i32_t desOffset, GrSignalCombineMode combineMode, r32_t amount) noexcept;
	i32_t combineSamples(const GrSignal *src, i32_t length, i32_t srcOffset, i32_t desOffset, GrSignalCombineMode combineMode, r32_t amount) noexcept;

		
	// Mix

	i32_t mixByAudioPos(const GrSignal *src, i32_t length, i32_t srcOffset, i32_t desOffset, const GrVec3d &audioPos) noexcept;


	// Clear
	
	void clear() noexcept;
	void clear(i32_t length) noexcept;
	void clear(i32_t offset, i32_t length) noexcept;
	void clearChannel(i32_t channel) noexcept;
	void clearChannel(i32_t channel, i32_t offset, i32_t length) noexcept;
	void clearChannel(i32_t channel, i32_t offset, i32_t length, r32_t value) noexcept;
	void clearMaskedChannels(u32_t channelMask, i32_t offset, i32_t length) noexcept;
	void clearAll() noexcept;
	void clearAll(i32_t n) noexcept;
	

	// Modify
	
	void normalize(r32_t maxLevel = 1) noexcept;
	void normalize(i32_t offset, i32_t length, r32_t maxLevel = 1) noexcept;
	void normalizeChannel(i32_t channel, r32_t maxLevel = 1) noexcept;
	void normalizeChannel(i32_t channel, i32_t offset, i32_t length, r32_t maxLevel = 1) noexcept;
	
	void scale(r32_t scale) noexcept;
	void scale(i32_t offset, i32_t length, r32_t scale) noexcept;
	void scaleChannel(i32_t channel, r32_t scale) noexcept;
	void scaleChannel(i32_t channel, i32_t offset, i32_t length, r32_t scale) noexcept;
	void scaleChannel(i32_t channel, i32_t length, GrSignal *scaleSignal, i32_t scaleChannel) noexcept;

	void centerPowerOfChannel(i32_t channel, i32_t offset, i32_t length) const noexcept;

	void fadeIn(i32_t offset, i32_t length) noexcept;
	void fadeInChannel(i32_t channel, i32_t offset, i32_t length) noexcept;
	void fadeOut(i32_t offset, i32_t length) noexcept;
	void fadeOutChannel(i32_t channel, i32_t offset, i32_t length) noexcept;
	void fadeChannel(i32_t channel, i32_t offset, i32_t length, bool fadeOutMode) noexcept;

	void envelope(i32_t offset, i32_t length, r32_t startAmplitude, r32_t endAmplitude) noexcept;
	r32_t envelope(i32_t channel, i32_t offset, i32_t length, r32_t startAmplitude, r32_t endAmplitude) noexcept;
	r32_t envelope(i32_t channel, i32_t offset, i32_t length, i32_t keyReleaseOffset, r32_t startAmplitude, r32_t endAmplitude) noexcept;
	void applyEnvelopeLUT(i32_t channel, i32_t offset, const GrLUT1 *lut) noexcept;
	
	
	// Diverse
	
	void reverse() noexcept;
	void reverse(i32_t offset, i32_t length) noexcept;
	void reverseChannel(i32_t channel, i32_t offset, i32_t length) noexcept;
	
	gr_err_t resample(i32_t channel, i32_t sampleRate, i32_t offset, i32_t length, r32_t *ptr, i32_t step = 1) noexcept;

	gr_err_t changeSampleRate(i32_t sampleRate) noexcept;


	// Filter and Effects

	void distortChannel(i32_t channel, i32_t offset, i32_t length, r32_t coef) noexcept;

	gr_err_t applyFilter(GrFilter *filter) noexcept;
	gr_err_t applyFilter(GrFilter *filter, i32_t offset, i32_t length) noexcept;
	gr_err_t applyFilterToChannel(GrFilter *filter, i32_t channel) noexcept;
	gr_err_t applyFilterToChannel(GrFilter *filter, i32_t channel, i32_t offset, i32_t length) noexcept;

	gr_err_t applyFilterFFT(const GrPartials *filterPartials) noexcept;
	gr_err_t applyFilterFFT(const GrPartials *filterPartials, i32_t length) noexcept;
	gr_err_t applyFilterFFTToChannel(const GrPartials *filterPartials, i32_t channel) noexcept;
	gr_err_t applyFilterFFTToChannel(const GrPartials *filterPartials, i32_t channel, i32_t length) noexcept;

	gr_err_t convolveChannel(i32_t aChannel, i32_t aOffset, i32_t aLength, const GrSignal *bSignal, i32_t bChannel, i32_t bOffset, i32_t bLength, GrSignal *resultSignal, i32_t resultChannel) const noexcept;

	gr_err_t convolve(i32_t aLength, const GrSignal *bSignal, GrSignal *resultSignal) const noexcept {
		return convolveChannel(0, 0, aLength, bSignal, 0, 0, -1, resultSignal, 0);
	}


    // Analysis
    
    void derivate() noexcept;
    void derivate(i32_t channel) noexcept;
    void derivate(i32_t channel, i32_t offset, i32_t length) noexcept;

		
	// Generate
	
	void addWhiteNoise(i32_t offset, i32_t length, r32_t amount = 1, r32_t threshold = 1) noexcept;
	void addWhiteNoiseToChannel(i32_t channel, i32_t offset, i32_t length, r32_t amount = 1, r32_t threshold = 1) noexcept;

	void generateSine(i32_t channel, i32_t offset, i32_t length, r32_t freq) noexcept;
	void generateSineSweep(i32_t channel, r32_t start, r32_t duration, r32_t freqStart, r32_t freqEnd, r32_t dbStart, r32_t dbEnd, r32_t fadeInDuration, r32_t fadeOutDuration) noexcept;
	

	// File

	gr_err_t saveFile(const GrString &filePath, bool canOverwrite) const noexcept;
	gr_err_t saveFile(const GrString &filePath, bool canOverwrite, i32_t offset, i32_t length) const noexcept;
    gr_err_t saveRegionToFile(const GrString &filePath, bool canOverwrite, i32_t regionIndex) const noexcept;

	static GrSignal *createFromFile(const GrString &filePath, GrDataType dataType = GrDataType::Real32) noexcept;


	// Bundle
	
	static GrSignal *createFromFrameworkBundle(GrString &fileName, const char *type) noexcept;
	static GrSignal *createFromMainBundle(GrString &fileName, const char *type) noexcept;
	static GrSignal *createFromBundle(NSBundle *bundle, GrString &fileName, const char *type) noexcept;


	// ???
	
	bool waveformValues(i32_t channel, i32_t offset, i32_t length, i32_t valueslength, r32_t *outValues) const noexcept;
	bool waveformValues(i32_t offset, i32_t length, i32_t valueslength, r32_t *outValues) const noexcept;

	
	// Regions
	
	i32_t regionCount() const noexcept { return _mRegionCount; }
	GrSignalRegion *firstRegionPtr() const noexcept { return _mFirstRegion; }
	GrSignalRegion *regionPtrAtIndex(i32_t index) const noexcept;
	GrSignalRegion *addRegion(const GrString &name, i32_t channel, i32_t left, i32_t right) noexcept;
	bool removeRegion(GrSignalRegion *region) noexcept;
	static int _compareRegion(const void *regionPtr0, const void *regionPtr1);
	void sortRegions() noexcept;
	void setMustSortRegions() noexcept { _mRegionsMustSort = true; }

		
	// Utilities

    i64_t sampleBySec(r64_t sec) { return (i64_t)std::round((r64_t)sec * mSampleRate); }

    
	static r64_t releaseCoef(r64_t startLevel, r64_t endLevel, r64_t minLevel, i32_t sampleRate, r64_t durationSeconds) noexcept;
	static r64_t releaseCoef(r64_t startLevel, r64_t endLevel, r64_t minLevel, i32_t sampleCount) noexcept;
	static r64_t releaseLength(r64_t startLevel, r64_t endLevel, r64_t minLevel, r64_t coef) noexcept;
	static r64_t releaseValue(r64_t startLevel, r64_t coef, i32_t t) noexcept;


	inline static r32_t drive1(r32_t value, r32_t f, r32_t amount) {
		r32_t d = std::tanh(value * (amount * f + 0.01));
		return value + (d - value) * amount;
	}
	
	inline static r32_t drive2(r32_t value, r32_t amount) {
		r32_t a = sinf(((amount + 0.01f) / 1.02f) * M_PI_2);
		r32_t k = (a + a) / (1.0f - a);
		return (k + 1) * value / (1.0f + k * std::fabs(value));
	}
};



#endif  /* __GrSignal_h__ */
