//
//  GrainAudioBuffer.h
//  GrainLib
//
//  Created by Roald Christesen on 20.03.14.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//

#ifndef __GrainAudioBuffer_h__
#define __GrainAudioBuffer_h__



#include "GrainRefOb.h"
#include "GrainObject.h"
#include "GrainTypes.h"
#include "GrainPos.h"
#include "GrainVec2.h"
#include "GrainRect.h"
#include "GrainFFT.h"
#include "Grain.h"

#import <AudioToolbox/AudioToolbox.h>



// Forward declarations

class GrainAudioBuffer;
class GrainPartials;
class GrainFilter;



class GrainAudioRegion : public GrainRefOb {

public:
	enum {
		COLOR_INDEX_NORMAL = 0,
		COLOR_INDEX_SELECTED,
		COLOR_INDEX_LOCKED,
		COLOR_INDEX_LOCKED_SELECTED,
		COLOR_COUNT
	};

private:
	GrainAudioBuffer *ivAudioBuffer = nullptr;
	char *ivName = nullptr;					// Optional name or nullptr
	int16_t ivChannel = 0;					// -1 for all channels or a specific channel index
	int32_t ivLeft = 0;						// Left samplePosition
	int32_t ivRight = 0;					// Right samplePosition
	bool ivLocked = false;
	GrainAudioRegion *ivNext = nullptr;		// Pointer to next region or nullptr
	
public:
	GrainAudioRegion(GrainAudioBuffer *audioBuffer, const char *name, int16_t channel, int32_t left, int32_t right) noexcept;
	~GrainAudioRegion() noexcept;

	virtual const char *getClassName() const noexcept { return "GrainAudioRegion"; }
	virtual GrainClassID getClassID() const noexcept { return GrainClassID::GrainAudioRegion; }
	virtual void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout) const noexcept;

	int32_t getSampleCount() const noexcept { return ivRight - ivLeft + 1; }
	const GrainAudioBuffer *getAudioBuffer() const noexcept { return ivAudioBuffer; }
	const char *getName() const noexcept { return ivName; }
	int16_t getChannel() const noexcept { return ivChannel; }
	int32_t getLeft() const noexcept { return ivLeft; }
	int32_t getRight() const noexcept { return ivRight; }
	int32_t getCenter() const noexcept { return ivLeft - (ivLeft - ivRight) / 2; }
	bool isLocked() const noexcept { return ivLocked; }
	GrainAudioRegion *getNext() const noexcept { return ivNext; }

	int32_t getHandleColorIndex(bool selected) const noexcept;

	int32_t getDataSize() const noexcept;
	int32_t getMonoDataSize() const noexcept;
	const void *getDataPtr() const noexcept;
	real32_t getFreq() const noexcept;

	void setName(const char *name) noexcept { free(ivName); ivName = strdup(name); }
	void setChannel(int16_t channel) noexcept { ivChannel = channel; }
	void setLeftAndRight(int32_t left, int32_t right) noexcept;
	void setLeft(int32_t left) noexcept;
	void setRight(int32_t right) noexcept;
	void setLocked(bool locked) noexcept { ivLocked = locked; }
	void toggleLocked() noexcept { ivLocked = !ivLocked; }
	void lock() noexcept { ivLocked = true; }
	void unlock() noexcept { ivLocked = false; }

	void setNext(GrainAudioRegion *next) noexcept { ivNext = next; }

	void slipLeft() noexcept;
	void slipRight() noexcept;

	GrainAudioBuffer *extractAudioBuffer() noexcept;
	GrainAudioBuffer *extractAudioBuffer(bool mono, GrainDataType dataType) noexcept;
};



class GrainAudioRegionRect : public GrainRect {

public:
	GrainAudioRegion *ivRegion = nullptr;
};



class GrainAudioBuffer : public GrainRefOb {

public:
	enum {
		MAX_CHANNEL_COUNT = 4096	//!< Maximum number of audio channels in an audio buffer
	};

	enum {
		ERR_COMPUTATION_FAILED = Grain::ERR_SPECIFIC,	//!< Computation failed
		ERR_UNSUPPORTED_CHANNEL_COUNT,					//!< Unsupported number of audio channels
		ERR_UNSUPPORTED_SAMPLE_RATE,					//!< Unsupported sample rate
		ERR_UNSUPPORTED_DATA_TYPE,						//!< Unsupported data type
		ERR_UNSUPPORTED_SETTINGS,						//!< Unsupported settings
		ERR_CHANNEL_OUT_OF_RANGE						//!< Channel index out of range
	};

private:
	int16_t ivChannelCount = 0;			//!< The number of audio channels
	int32_t ivSampleRate = 0;			//!< Sample rate as samples per second
	GrainDataType ivDataType = GrainDataType::Undefined;	//!< Sample data type
	int32_t ivSampleCount = 0;			//!< Number of samples (per channel)
	int32_t ivLastSampleIndex = 0;		//!< The index of the last sample, useful for loops etc.

	int32_t ivBitsPerSample = 0;		//!< Number of bits in a single sample
	int32_t ivBytesPerSample = 0;		//!< Number of bytes in a single sample
	size_t ivDataSize = 0;				//!< Size of all samples in bytes
	void *ivData = nullptr;				//!< Pointer to sample data

	bool ivWeightsMode = false;			//!< If set to true samples can be weighted, useful for for interpolations and other computations
	int32_t ivWeightedStart = 0;		//!< Index of the first weighted sample
	int32_t ivWeightedEnd = 0;			//!< Index of the last weighted sample
	size_t ivWeightsSize = 0;			//!< Size of the weights buffer
	real32_t *ivWeights = nullptr;		//!< Pointer to the weights

	int32_t ivRegionCount = 0;			//!< Number of regions
	GrainAudioRegion *ivFirstRegion = nullptr;	//!< Pointer to the first region or nullptr, if no regions exist
	bool ivRegionsMustSort = false;		//!< If set to true, regions have to be sorted before usage

	GrainAudioFileWriteSettings ivFileWriteSettings;	//!< Settings for writing to file
	
	grain_err_t ivErrCode = Grain::ERR_NONE;
	
	GrainFFT *ivFFT = nullptr;


public:
	GrainAudioBuffer(int16_t channelCount, int32_t sampleRate, GrainDataType dataType, int32_t sampleCount, bool weightsMode = false) noexcept;
	GrainAudioBuffer(GrainAudioBuffer *audioBuffer) noexcept;
	~GrainAudioBuffer() noexcept;

	virtual const char *getClassName() const noexcept { return "GrainAudioBuffer"; }
	virtual GrainClassID getClassID() const noexcept { return GrainClassID::GrainAudioBuffer; }
	virtual void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout) const noexcept;


	grain_err_t _setUp(int16_t channelCount, int32_t sampleRate, GrainDataType dataType, int32_t sampleCount) noexcept;
	
	grain_err_t growIfNeeded(int32_t sampleCount) noexcept;
	GrainAudioBuffer *createSubBuffer(int32_t offset, int32_t length, bool weightsMode = false) noexcept;


	// Get

	int16_t getChannelCount() const noexcept { return ivChannelCount; }
	int32_t getSampleRate() const noexcept { return ivSampleRate; }
	GrainDataType getDataType() const noexcept { return ivDataType; }
	int32_t getSampleCount() const noexcept { return ivSampleCount; }
	int32_t getLastSampleIndex() const noexcept { return ivLastSampleIndex; }
	int64_t getAllChannelSampleCount() const noexcept { return (int64_t)ivSampleCount * ivChannelCount; }
	int32_t getBitsPerSample() const noexcept { return ivBitsPerSample; }
	int32_t getBytesPerSample() const noexcept { return ivBytesPerSample; }
	size_t getDataSize() const noexcept { return ivDataSize; }
	int32_t getSampleStep() const noexcept { return ivChannelCount; }
	real32_t getDuration() const noexcept;
	void *getDataPtr() const noexcept { return ivData; }
	int8_t *getDataPtrInt8() const noexcept { return (int8_t *)ivData; }
	int16_t *getDataPtrInt16() const noexcept { return (int16_t *)ivData; }
	int32_t *getDataPtrInt32() const noexcept { return (int32_t *)ivData; }
	real32_t *getDataPtrReal32() const noexcept { return (real32_t *)ivData; }
	void *getDataPtr(int16_t channel, int32_t index) const noexcept;
	int8_t *getDataPtrInt8(int16_t channel, int32_t index) const noexcept;
	int16_t *getDataPtrInt16(int16_t channel, int32_t index) const noexcept;
	int32_t *getDataPtrInt32(int16_t channel, int32_t index) const noexcept;
	real32_t *getDataPtrReal32(int16_t channel, int32_t index) const noexcept;

	grain_err_t getErrCode() const noexcept { return ivErrCode; }

	GrainAudioFileWriteSettings getFileWriteSettings() const noexcept { return ivFileWriteSettings; }


	// Set

	void setSampleRate(int32_t sampleRate) noexcept { ivSampleRate = sampleRate; }
	void setFileWriteSettings(GrainAudioFileType fileType, int32_t bitsPerSample, bool floatingPoint) noexcept;


	// Information about the audio buffer

	bool hasData() const noexcept { return ivDataSize > 0 && ivData; }
	bool hasChannel(int16_t channel) const noexcept { return channel >= 0 && channel < ivChannelCount && hasData(); }
	bool isMono() const noexcept { return ivChannelCount == 1; }
	bool isStereo() const noexcept { return ivChannelCount == 2; }
	bool isQuadra() const noexcept { return ivChannelCount == 4; }
	
	bool canAccessReal32Mono() const noexcept { return canAccessReal32InChannel(0); }
	bool canAccessReal32Stereo() const noexcept { return canAccessReal32InChannelByMask(0x3); }
	bool canAccessReal32Quadra() const noexcept { return canAccessReal32InChannelByMask(0xF); }
	bool canAccessReal32InChannel(int16_t channel) const noexcept;
	bool canAccessReal32InChannelByMask(uint32_t channelMask) const noexcept;

	bool dataTypeIsInteger() const noexcept { return Grain::dataTypeIsInteger(ivDataType); }
	bool dataTypeIsReal() const noexcept { return Grain::dataTypeIsReal(ivDataType); }
	bool dataTypeIsInt8() const noexcept { return ivDataType == GrainDataType::Int8; }
	bool dataTypeIsInt16() const noexcept { return ivDataType == GrainDataType::Int16; }
	bool dataTypeIsInt32() const noexcept { return ivDataType == GrainDataType::Int32; }
	bool dataTypeIsReal32() const noexcept { return ivDataType == GrainDataType::Real32; }

	bool sameSettings(const GrainAudioBuffer *audioBuffer) const noexcept;
	
	real32_t getAbsMax() const noexcept;
	real32_t getAbsMax(int32_t offset, int32_t length) const noexcept;
	real32_t getAbsMaxOfChannel(int16_t channel) const noexcept;
	real32_t getAbsMaxOfChannel(int16_t channel, int32_t offset, int32_t length) const noexcept;

	real32_t getAverage() const noexcept;
	real32_t getAverage(int32_t offset, int32_t length) const noexcept;
	real32_t getAverageOfChannel(int16_t channel) const noexcept;
	real32_t getAverageOfChannel(int16_t channel, int32_t offset, int32_t length) const noexcept;

	real32_t getAbsAverage() const noexcept;
	real32_t getAbsAverage(int32_t offset, int32_t length) const noexcept;
	real32_t getAbsAverageOfChannel(int16_t channel) const noexcept;
	real32_t getAbsAverageOfChannel(int16_t channel, int32_t offset, int32_t length) const noexcept;


	// Utilities

	int32_t samplesNeededForMilliseconds(int64_t millisecond) const noexcept;
	int32_t samplesNeededForSeconds(real32_t seconds) const noexcept;
	int32_t samplesNeededForNote(real32_t bpm, real32_t length) const noexcept;
	
	int32_t clampOffsetAndLength(int32_t &offset, int32_t &length) const noexcept;
	int32_t clampStartEndIndex(int32_t &startIndex, int32_t &endIndex) const noexcept;

	int32_t ringBufferIndex(int32_t index) const noexcept;


	// Samples access
	

	int8_t getInt8(int16_t channel, int32_t index) const noexcept;
	int16_t getInt16(int16_t channel, int32_t index) const noexcept;
	int32_t getInt32(int16_t channel, int32_t index) const noexcept;
	real32_t getReal32(int16_t channel, int32_t index) const noexcept;

	void setInt8(int16_t channel, int32_t index, int8_t value) noexcept;
	void setInt16(int16_t channel, int32_t index, int16_t value) noexcept;
	void setInt32(int16_t channel, int32_t index, int32_t value) noexcept;
	void setReal32(int16_t channel, int32_t index, real32_t value) noexcept;

	real32_t getRingBufferSample(int16_t channel, int32_t index) const noexcept;

	void setSample(int16_t channel, int32_t index, real32_t value) noexcept;
	void addSample(int16_t channel, int32_t index, real32_t value) noexcept;
	void addSample(int16_t channel, const GrainPos &samplePos, real32_t value) noexcept;
	void addSampleAtTime(int16_t channel, real64_t time, real32_t value) noexcept;
	void setRingBufferSample(int16_t channel, int32_t index, real32_t value) noexcept;

	real32_t getInterpolatedValue(int16_t channel, const GrainPos &samplePos) const noexcept;
	real32_t getInterpolatedRingBufferValue(int16_t channel, const GrainPos &samplePos) const noexcept;

	
	// Weights

	void clearWeights() noexcept;
	void clearWeights(int32_t n) noexcept;

	int32_t getWeightedStart() const noexcept { return ivWeightedStart; }
	int32_t getWeightedEnd() const noexcept { return ivWeightedEnd; }

	bool addWeightedSample(int16_t channel, const GrainPos &samplePos, real32_t value) noexcept;
	bool finishWeightedSamples(int16_t channel) noexcept;


	// Copy, read, write, combine

	int64_t copyAll(const GrainAudioBuffer *srcBuffer, int16_t srcChannel, int32_t desOffset, uint32_t desChannelMask = 0xFFFF) noexcept;
	int64_t copySamples(const GrainAudioBuffer *srcBuffer) noexcept;
	int64_t copySamples(const GrainAudioBuffer *srcBuffer, int32_t length, int32_t srcOffset = 0, int32_t desOffset = 0) noexcept;
	int32_t copySamples(const GrainAudioBuffer *srcBuffer, int32_t length, int16_t srcChannel, int32_t srcOffset, int16_t desChannel, int32_t desOffset) noexcept;

	int32_t copyChannel(int16_t srcChannel, int16_t desChannel) noexcept;
	int32_t copyChannel(int16_t srcChannel, int16_t desChannel, int32_t offset, int32_t length) noexcept;

	int32_t readSamples(int16_t channel, int32_t offset, int32_t length, real32_t *outSamples) const noexcept;
	int32_t readSamples(int16_t channel, int32_t offset, int32_t length, GrainDataType dataType, void *outSamples) noexcept;

	int32_t writeSamples(int16_t channel, int32_t offset, int32_t length, const real32_t *samples, GrainAudioCombineMode combineMode = GrainAudioCombineMode::Replace) noexcept;

	int32_t combineSamples(const GrainAudioBuffer *srcBuffer, int32_t length, int16_t srcChannel, int32_t srcOffset, int16_t desChannel, int32_t desOffset, GrainAudioCombineMode combineMode, real32_t amount) noexcept;
	int32_t combineSamples(const GrainAudioBuffer *srcBuffer, int32_t length, int32_t srcOffset, int32_t desOffset, GrainAudioCombineMode combineMode, real32_t amount) noexcept;

		
	// Mix

	int32_t mixSpatial(const GrainAudioBuffer *srcBuffer, int32_t length, int32_t srcOffset, int32_t desOffset, GrainVec2 spatialPos) noexcept;


	// Clear
	
	void clear() noexcept;
	void clear(int32_t length) noexcept;
	void clear(int32_t offset, int32_t length) noexcept;
	void clearChannel(int16_t channel) noexcept;
	void clearChannel(int16_t channel, int32_t offset, int32_t length) noexcept;
	void clearChannel(int16_t channel, int32_t offset, int32_t length, real32_t value) noexcept;
	void clearMaskedChannels(uint32_t channelMask, int32_t offset, int32_t length) noexcept;
	void clearAll() noexcept;
	void clearAll(int32_t n) noexcept;
	

	// Modify
	
	void normalize(real32_t maxLevel = 1.0f) noexcept;
	void normalize(int32_t offset, int32_t length, real32_t maxLevel = 1.0f) noexcept;
	void normalizeChannel(int16_t channel, real32_t maxLevel = 1.0f) noexcept;
	void normalizeChannel(int16_t channel, int32_t offset, int32_t length, real32_t maxLevel = 1.0f) noexcept;
	
	void scale(real32_t scale) noexcept;
	void scale(int32_t offset, int32_t length, real32_t scale) noexcept;
	void scaleChannel(int16_t channel, real32_t scale) noexcept;
	void scaleChannel(int16_t channel, int32_t offset, int32_t length, real32_t scale) noexcept;

	void centerPowerOfChannel(int16_t channel, int32_t offset, int32_t length) const noexcept;

	void fadeIn(int32_t offset, int32_t length) noexcept;
	void fadeInChannel(int16_t channel, int32_t offset, int32_t length) noexcept;
	void fadeOut(int32_t offset, int32_t length) noexcept;
	void fadeOutChannel(int16_t channel, int32_t offset, int32_t length) noexcept;
	void fadeChannel(int16_t channel, int32_t offset, int32_t length, bool fadeOutMode) noexcept;

	void envelope(int32_t offset, int32_t length, real32_t startAmplitude, real32_t endAmplitude) noexcept;
	real32_t envelope(int16_t channel, int32_t offset, int32_t length, real32_t startAmplitude, real32_t endAmplitude) noexcept;
	real32_t envelope(int16_t channel, int32_t offset, int32_t length, int32_t keyReleaseOffset, real32_t startAmplitude, real32_t endAmplitude) noexcept;
	void applyEnvelopeLUT(int16_t channel, int32_t offset, const GrainLUT1 *lut) noexcept;
	
	
	// Diverse
	
	void reverse() noexcept;
	void reverse(int32_t offset, int32_t length) noexcept;
	void reverseChannel(int16_t channel, int32_t offset, int32_t length) noexcept;
	
	void resample(int16_t channel, int32_t offset, int32_t length, real32_t bitDepth, int32_t sampleRate) noexcept;

	grain_err_t changeSampleRate(int32_t sampleRate) noexcept;


	// Filter and Effects

	void distortChannel(int16_t channel, int32_t offset, int32_t length, real32_t coef) noexcept;

	grain_err_t applyFilter(GrainFilter *filter) noexcept;
	grain_err_t applyFilter(GrainFilter *filter, int32_t offset, int32_t length) noexcept;
	grain_err_t applyFilterToChannel(GrainFilter *filter, int16_t channel) noexcept;
	grain_err_t applyFilterToChannel(GrainFilter *filter, int16_t channel, int32_t offset, int32_t length) noexcept;

	grain_err_t applyFilterFFT(const GrainPartials *filterPartials) noexcept;
	grain_err_t applyFilterFFT(const GrainPartials *filterPartials, int32_t length) noexcept;
	grain_err_t applyFilterFFTToChannel(const GrainPartials *filterPartials, int16_t channel) noexcept;
	grain_err_t applyFilterFFTToChannel(const GrainPartials *filterPartials, int16_t channel, int32_t length) noexcept;

	grain_err_t convolveChannel(int16_t srcChannel, const GrainAudioBuffer *impulse, int16_t impulseChannel, GrainAudioBuffer *desBuffer, int16_t desChannel, int32_t inLength) const noexcept;

		
	// Gererate
	
	void addWhiteNoise(int32_t offset, int32_t length, real32_t amount = 1.0f, real32_t threshold = 1.0f) noexcept;
	void addWhiteNoiseToChannel(int16_t channel, int32_t offset, int32_t length, real32_t amount = 1.0f, real32_t threshold = 1.0f) noexcept;

	void generateSine(int16_t channel, int32_t offset, int32_t length, real32_t freq) noexcept;
	void generateSweep(int16_t channel, int32_t offset, int32_t length, real32_t startFreq, real32_t endFreq) noexcept;
	

	// File

	grain_err_t writeFile(const char *filePath) const noexcept;
	grain_err_t writeFile(const char *filePath, int32_t offset, int32_t length) const noexcept;
	
	grain_err_t readFromFile(const char *filePath) noexcept;
	static GrainAudioBuffer *createFromFile(const char *filePath, GrainDataType dataType = GrainDataType::Real32) noexcept;


	// Bundle
	
	static GrainAudioBuffer *createFromFrameworkBundle(const char *fileName, const char *type) noexcept;
	static GrainAudioBuffer *createFromMainBundle(const char *fileName, const char *type) noexcept;
	static GrainAudioBuffer *createFromBundle(NSBundle *bundle, const char *fileName, const char *type) noexcept;


	// ???
	
	bool getWaveformValues(int16_t channel, int32_t offset, int32_t length, int32_t valueslength, real32_t *outValues) const noexcept;
	bool getWaveformValues(int32_t offset, int32_t length, int32_t valueslength, real32_t *outValues) const noexcept;

	
	// Regions
	
	int32_t getRegionCount() const noexcept { return ivRegionCount; }
	GrainAudioRegion *getFirstRegion() const noexcept { return ivFirstRegion; }
	GrainAudioRegion *getRegionAtIndex(int32_t index) const noexcept;
	GrainAudioRegion *addRegion(const char *name, int16_t channel, int32_t left, int32_t right) noexcept;
	bool removeRegion(GrainAudioRegion *region) noexcept;
	static int _compareRegion(const void *regionPtr0, const void *regionPtr1);
	void sortRegions() noexcept;
	void mustSortRegions() noexcept;
};



#endif
