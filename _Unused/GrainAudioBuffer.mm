//
//  GrainAudioBuffer.mm
//  GrainLib
//
//  Created by Roald Christesen on 20.03.14.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//

#include "GrainAudioBuffer.h"
#include "GrainAudio.h"
#include "GrainPartials.h"
#include "GrainAudioFile.h"
#include "GrainLUT1.h"
#include "GrainFFT.h"
#include "GrainFilter.h"
#include "GrainRingBuffer.h"

#include "Grain.h"
#include "GrainTimeStamp.h"
#include "GrainLog.h"
#include "GrainOSXUtils.h"
#include "GrainApp.h"



//	TODO: implement ...
//	support INT8, INT16, INT32 bit and REAL32
//	mixdown - stereo to mono, multitrack to stereo ...
//	Goertzel algorithm



/*
 *	GrainAudioBuffer
 *
 ********************************************************************************/

#pragma mark -
#pragma mark GrainAudioBuffer



/*!	\brief Create a new audio buffer.
 *
 *	Samples and (optional) weights will all be initialzed with zeros.
 *	If an error has occured during setup, the internal error code will be set.
 *	Call \ref getErrCode to check the error code before using the audio buffer.
 *
 *	\param[in] channelCount Number of channels, possible values are 1 to 32
 *	\param[in] sampleRate Sample rate in samples per second, must be > 0
 *	\param[in] dataType Data type of the samples, possible values Int8, Int16, Int32 and Real32
 *	\param[in] sampleCount Number of samples per channel
 *	\param[in] weightsMode If set to true, the new buffer has weights
 *	\return A pointer to the new audio buffer or nullptr
 */

GrainAudioBuffer::GrainAudioBuffer(int16_t channelCount, int32_t sampleRate, GrainDataType dataType, int32_t sampleCount, bool weightsMode) noexcept : GrainRefOb() {
	
	ivWeightsMode = weightsMode;
	ivErrCode = _setUp(channelCount, sampleRate, dataType, sampleCount);
	if (ivErrCode == Grain::SUCCESS)
		clearAll();
}



/*!	\brief Create a new audio buffer with the settings of an exsiting audio buffer.
 *
 *	Samples and (optional) weights will all be initialzed with zeros.
 *	If an error has occured during setup, the internal error code will be set.
 *	Call \ref getErrCode to check the error code before using the audio buffer.
 *
 *	\param[in] audioBuffer A pointer to an audio buffer
 *	\return A pointer to the new audio buffer or nullptr
 */

GrainAudioBuffer::GrainAudioBuffer(GrainAudioBuffer *audioBuffer) noexcept : GrainRefOb() {
	
	if (audioBuffer) {
		ivWeightsMode = audioBuffer->ivWeightsMode;
		ivErrCode = _setUp(audioBuffer->ivChannelCount, audioBuffer->ivSampleRate, audioBuffer->ivDataType, audioBuffer->ivSampleCount);
		if (ivErrCode == Grain::SUCCESS)
			clearAll();
	}
	else
		ivErrCode = Grain::ERR_NULL_DATA;
}



/*!	\brief Delete the audio buffer.
 *
 *	This will also delete all resources, such as sample data, weights, regions etc.
 */

GrainAudioBuffer::~GrainAudioBuffer() noexcept {
	
	GrainAudioRegion *region = ivFirstRegion;

	while (region) {
		GrainAudioRegion *next = region->getNext();
		delete region;
		region = next;
	}

	free(ivData);
	free(ivWeights);
	
	delete ivFFT;
}



void GrainAudioBuffer::writeLog(const char *name, int16_t indent, FILE *stream) const noexcept {
	
	GrainRefOb::writeLog(name ? name : "GrainAudioBuffer", indent, stream);

	GrainLog log(stream, indent + 1);
	
	log.int32("ivChannelCount", ivChannelCount);
	log.int32("ivSampleRate", ivSampleRate);
	log.dataType("ivDataType", ivDataType);
	log.int32("ivSampleCount", ivSampleCount);
	log.int32("sample step", getSampleStep());
	log.size("data size", getDataSize());
	log.boolean("ivWeightsMode", ivWeightsMode);
	log.int32("region count", getRegionCount());
}



/*!	\brief Utility method for setting up the audio buffer.
 *
 *	Do not call directly.
 */

grain_err_t GrainAudioBuffer::_setUp(int16_t channelCount, int32_t sampleRate, GrainDataType dataType, int32_t sampleCount) noexcept {

	grain_err_t errCode = Grain::ERR_NONE;

	try {
		if (channelCount <= 0 || channelCount > MAX_CHANNEL_COUNT)
			GRAIN_THROW(ERR_UNSUPPORTED_CHANNEL_COUNT);

		if (sampleRate < 1)
			GRAIN_THROW(ERR_UNSUPPORTED_SAMPLE_RATE);

		switch (dataType) {
			case GrainDataType::Int8:
				ivBitsPerSample = 8;
				ivBytesPerSample = 1;
				break;
					
			case GrainDataType::Int16:
				ivBitsPerSample = 16;
				ivBytesPerSample = 2;
				break;
					
			case GrainDataType::Int32:
				ivBitsPerSample = 32;
				ivBytesPerSample = 4;
				break;
					
			case GrainDataType::Real32:
				ivBitsPerSample = 32;
				ivBytesPerSample = 4;
				break;
					
			default:
				GRAIN_THROW(ERR_UNSUPPORTED_DATA_TYPE);
		}
		
		
		// Set new parameters
		
		ivChannelCount = channelCount;
		ivSampleRate = sampleRate;
		ivDataType = dataType;
		ivSampleCount = sampleCount;
		ivLastSampleIndex = sampleCount - 1;
		
		
		// (Re-)allocate memory
		
		if (sampleCount > 0) {
			size_t newDataSize = (size_t)(sampleCount * channelCount * Grain::dataTypeSize(dataType));
			void *newData = (void *)realloc(ivData, newDataSize);
			if (!newData)
				GRAIN_THROW(Grain::ERR_MEM_CANT_ALLOCATE);
			
			ivData = newData;
			ivDataSize = newDataSize;
			
			if (ivWeightsMode) {
				size_t newWeightsSize = (size_t)(sampleCount * sizeof(real32_t));
				real32_t *newWeights = (real32_t *)realloc(ivWeights, newWeightsSize);
				if (!newWeights)
					GRAIN_THROW(Grain::ERR_MEM_CANT_ALLOCATE);
				
				ivWeights = newWeights;
				ivWeightsSize = newWeightsSize;
			}
		}
		
//		_updateGetFunctionPtr();
	}
	catch (grain_err_t excValue) {
		errCode = excValue;
	}
	
	return errCode;
}



/*!	\brief Grow the buffer if needed.
 *
 *	\param[in] sampleCount Requested number of samples
 *	\return	Grain::SUCCESS on success or an error code.
 */

grain_err_t GrainAudioBuffer::growIfNeeded(int32_t sampleCount) noexcept {

	if (sampleCount > ivSampleCount)
		return _setUp(ivChannelCount, ivSampleRate, ivDataType, sampleCount);
	
	return Grain::SUCCESS;
}



/*!	\brief Create a new buffer filled with a section of samples.
 *
 *	\param[in] offset The index of the first sample to be copied to the new buffer
 *	\param[in] length The number of samples in the new buffer
 *	\param[in] weightsMode If set to true, the new buffer has weights
 *	\return A pointer to the newly created buffer or nullptr
 */

GrainAudioBuffer *GrainAudioBuffer::createSubBuffer(int32_t offset, int32_t length, bool weightsMode) noexcept {

	if (clampOffsetAndLength(offset, length) < 1)
		return nullptr;
	
	// Create a buffer with same sample rate, data type ...
	
	GrainAudioBuffer *subBuffer = new GrainAudioBuffer(ivChannelCount, ivSampleRate, ivDataType, weightsMode, length);
	if (subBuffer) {
		subBuffer->copySamples(this, length, offset, 0);
	}

	return subBuffer;
}



/*
 *	Get
 *
 ********************************************************************************/



/*!	\brief Get duration in seconds.
 *
 *	\attention Should only be used as information about the audio buffer.
 *
 *	\return Duration in seconds.
 */

real32_t GrainAudioBuffer::getDuration() const noexcept {

	if (ivSampleRate > 0)
		return (real32_t)ivSampleCount / ivSampleRate;

	return -1.0f;
}



void *GrainAudioBuffer::getDataPtr(int16_t channel, int32_t index) const noexcept {

	if (!ivData || channel < 0 || channel >= ivChannelCount || index < 0 || index > ivLastSampleIndex)
		return nullptr;
	
	int64_t dataIndex = ((int64_t)index * ivChannelCount + channel) * ivBytesPerSample;
	return &((int8_t *)ivData)[dataIndex];
}



int8_t *GrainAudioBuffer::getDataPtrInt8(int16_t channel, int32_t index) const noexcept {

	return (int8_t *)getDataPtr(channel, index);
}



int16_t *GrainAudioBuffer::getDataPtrInt16(int16_t channel, int32_t index) const noexcept {

	return (int16_t *)getDataPtr(channel, index);
}



int32_t *GrainAudioBuffer::getDataPtrInt32(int16_t channel, int32_t index) const noexcept {
	
	return (int32_t *)getDataPtr(channel, index);
}



real32_t *GrainAudioBuffer::getDataPtrReal32(int16_t channel, int32_t index) const noexcept {
	
	return (real32_t *)getDataPtr(channel, index);
}



void GrainAudioBuffer::setFileWriteSettings(GrainAudioFileType fileType, int32_t bitsPerSample, bool floatingPoint) noexcept {

	ivFileWriteSettings.ivFileType = fileType;
	ivFileWriteSettings.ivBitsPerSample = bitsPerSample;
	ivFileWriteSettings.ivFloatingPoint = floatingPoint;
}



/*
 *	Information about the audio buffer
 *
 ********************************************************************************/



bool GrainAudioBuffer::canAccessReal32InChannel(int16_t channel) const noexcept {
	
	return ivData && ivDataType == GrainDataType::Real32 && hasChannel(channel);
}



bool GrainAudioBuffer::canAccessReal32InChannelByMask(uint32_t channelMask) const noexcept {
	
	if (!hasData() || ivDataType != GrainDataType::Real32)
		return false;
	
	for (int16_t channel = 0; channel < MAX_CHANNEL_COUNT; channel++) {
		if (channelMask & (0x1 << channel)) {
			if (!hasChannel(channel))
				return false;
		}
	}
	
	return true;
}



bool GrainAudioBuffer::sameSettings(const GrainAudioBuffer *audioBuffer) const noexcept {

	//	Returns true is 'audioBuffer' and 'this' have the same settings, which means
	//	same number of channels, same sample rate and same data type for the sample data.

	return
		audioBuffer &&
		audioBuffer->ivChannelCount == ivChannelCount &&
		audioBuffer->ivSampleRate == ivSampleRate &&
		audioBuffer->ivDataType == ivDataType;
}



real32_t GrainAudioBuffer::getAbsMax() const noexcept {

	//	Returns the absolute maximum value of all samples in all channels.
	
	if (!hasData())
		return 0.0f;
	
	int64_t n = getAllChannelSampleCount();
	if (n < 1)
		return 0.0f;

	real32_t max = 0.0f;
	int64_t i = n;	// Counter for while loop

	if (dataTypeIsInt8()) {
		int8_t m = 0;
		int8_t *s = getDataPtrInt8();
		while (i--) {
			int8_t v = *s < 0 ? -*s : *s;
			if (v > m)
				m = v;
			s++;
		}
		
		max = (real32_t)m / INT8_MAX;
	}
	else if (dataTypeIsInt16()) {
		int16_t m = 0;
		int16_t *s = getDataPtrInt16();
		while (i--) {
			int16_t v = *s < 0 ? -*s : *s;
			if (v > m)
				m = v;
			s++;
		}
		
		max = (real32_t)m / INT16_MAX;
	}
	else if (dataTypeIsInt32()) {
		int32_t m = 0;
		int32_t *s = getDataPtrInt32();
		while (i--) {
			int32_t v = *s < 0 ? -*s : *s;
			if (v > m)
				m = v;
			s++;
		}
		
		max = (real32_t)m / INT32_MAX;
	}
	else if (dataTypeIsReal32()) {
		real32_t *s = getDataPtrReal32();
		while (i--) {
			real32_t v = fabsf(*s);
			if (v > max)
				max = v;
			s++;
		}
	}
	
	return max;
}



real32_t GrainAudioBuffer::getAbsMax(int32_t offset, int32_t length) const noexcept {
	
	real32_t max = 0.0f;
	for (int16_t channel = 0; channel < ivChannelCount; channel++) {
		real32_t channelMax = getAbsMaxOfChannel(channel, offset, length);
		if (channelMax > max)
			max = channelMax;
	}
	
	return max;
}



real32_t GrainAudioBuffer::getAbsMaxOfChannel(int16_t channel) const noexcept {

	//	Returns the absolute maximum value of all samples in 'channel'
	//	or 0.0f, if 'channel' does not exist.

	return GrainAudioBuffer::getAbsMaxOfChannel(channel, 0, ivLastSampleIndex);
}



real32_t GrainAudioBuffer::getAbsMaxOfChannel(int16_t channel, int32_t offset, int32_t length) const noexcept {

	if (!hasChannel(channel))
		return 0.0f;

	if (clampOffsetAndLength(offset, length) < 1)
		return 0.0f;
	
	real32_t max = 0.0f;
	int32_t i = length;		// Counter for while loop
	
	int32_t sStep = getSampleStep();
	if (dataTypeIsInt8()) {
		int8_t m = 0;
		int8_t *s = getDataPtrInt8(channel, offset);
		while (i--) {
			int8_t v = *s < 0 ? -*s : *s;
			if (v > m)
				m = v;
			s += sStep;
		}
		
		max = (real32_t)m / INT8_MAX;
	}
	else if (dataTypeIsInt16()) {
		int16_t m = 0;
		int16_t *s = getDataPtrInt16(channel, offset);
		while (i--) {
			int16_t v = *s < 0 ? -*s : *s;
			if (v > m)
				m = v;
			s += sStep;
		}
		
		max = (real32_t)m / INT16_MAX;
	}
	else if (dataTypeIsInt32()) {
		int32_t m = 0;
		int32_t *s = getDataPtrInt32(channel, offset);
		while (i--) {
			int32_t v = *s < 0 ? -*s : *s;
			if (v > m)
				m = v;
			s += sStep;
		}
		
		max = (real32_t)m / INT32_MAX;
	}
	else if (dataTypeIsReal32()) {
		real32_t m = 0;
		real32_t *s = getDataPtrReal32(channel, offset);
		while (i--) {
			real32_t v = *s < 0.0f ? -*s : *s;
			if (v > m)
				m = v;
			s += sStep;
		}
		
		max = m;
	}
	
	return max;
}



real32_t GrainAudioBuffer::getAverage() const noexcept {

	real64_t sum = 0.0;
	for (int16_t channel = 0; channel < ivChannelCount; channel++) {
		sum += getAverageOfChannel(channel);
	}
	
	if (ivChannelCount > 0)
		sum /= ivChannelCount;
	
	return sum;
}



real32_t GrainAudioBuffer::getAverage(int32_t offset, int32_t length) const noexcept {

	real64_t sum = 0.0;
	for (int16_t channel = 0; channel < ivChannelCount; channel++) {
		sum += getAverageOfChannel(channel, offset, length);
	}
	
	if (ivChannelCount > 0)
		sum /= ivChannelCount;
	
	return sum;
}



real32_t GrainAudioBuffer::getAverageOfChannel(int16_t channel) const noexcept {
	return getAverageOfChannel(channel, 0, ivSampleCount);
}



real32_t GrainAudioBuffer::getAverageOfChannel(int16_t channel, int32_t offset, int32_t length) const noexcept {

	if (!hasChannel(channel))
		return 0.0f;

	if (clampOffsetAndLength(offset, length) < 1)
		return 0.0f;
	
	real64_t sum = 0.0;
	int32_t i = length;	// Counter for while loop
	
	int32_t sStep = getSampleStep();
	if (dataTypeIsInt8()) {
		int8_t *s = getDataPtrInt8(channel, offset);
		while (i--) {
			sum += (real64_t)(*s) / INT8_MAX;
			s += sStep;
		}
	}
	else if (dataTypeIsInt16()) {
		int16_t *s = getDataPtrInt16(channel, offset);
		while (i--) {
			sum += (real64_t)(*s) / INT16_MAX;
			s += sStep;
		}
	}
	else if (dataTypeIsInt32()) {
		int32_t *s = getDataPtrInt32(channel, offset);
		while (i--) {
			sum += (real64_t)(*s) / INT32_MAX;
			s += sStep;
		}
	}
	else if (dataTypeIsReal32()) {
		real32_t *s = getDataPtrReal32(channel, offset);
		while (i--) {
			sum += *s;
			s += sStep;
		}
	}
	
	return sum / length;
}



real32_t GrainAudioBuffer::getAbsAverage() const noexcept {
	
	real64_t sum = 0.0;
	for (int16_t channel = 0; channel < ivChannelCount; channel++) {
		sum += getAbsAverageOfChannel(channel);
	}
	
	if (ivChannelCount > 0)
		sum /= ivChannelCount;
	
	return sum;
}



real32_t GrainAudioBuffer::getAbsAverage(int32_t offset, int32_t length) const noexcept {
	
	real64_t sum = 0.0;
	for (int16_t channel = 0; channel < ivChannelCount; channel++) {
		sum += getAbsAverageOfChannel(channel, offset, length);
	}
	
	if (ivChannelCount > 0)
		sum /= ivChannelCount;
	
	return sum;
}



real32_t GrainAudioBuffer::getAbsAverageOfChannel(int16_t channel) const noexcept {
	return getAbsAverageOfChannel(channel, 0, ivSampleCount);
}



real32_t GrainAudioBuffer::getAbsAverageOfChannel(int16_t channel, int32_t offset, int32_t length) const noexcept {
	
	if (!hasChannel(channel))
		return 0.0f;
	
	if (clampOffsetAndLength(offset, length) < 1)
		return 0.0f;
	
	
	real64_t sum = 0.0;
	int32_t i = length;	// Counter for while loop
	
	int32_t sStep = getSampleStep();
	if (dataTypeIsInt8()) {
		int8_t *s = getDataPtrInt8(channel, offset);
		while (i--) {
			int8_t v = *s < 0 ? -*s : *s;
			sum += (real64_t)v / INT8_MAX;
			s += sStep;
		}
	}
	else if (dataTypeIsInt16()) {
		int16_t *s = getDataPtrInt16(channel, offset);
		while (i--) {
			int16_t v = *s < 0 ? -*s : *s;
			sum += (real64_t)v / INT16_MAX;
			s += sStep;
		}
	}
	else if (dataTypeIsInt32()) {
		int32_t *s = getDataPtrInt32(channel, offset);
		while (i--) {
			int32_t v = *s < 0 ? -*s : *s;
			sum += (real64_t)v / INT32_MAX;
			s += sStep;
		}
	}
	else if (dataTypeIsReal32()) {
		real32_t *s = getDataPtrReal32(channel, offset);
		while (i--) {
			real32_t v = *s < 0.0f ? -*s : *s;
			sum += v;
			s += sStep;
		}
	}
	
	return sum / length;
}



/*
 *	Utilities
 *
 ********************************************************************************/



/*!	\brief Calculates the number of samples needed for a specific duration.
 *
 *	\param[in] millisecond The duration in milliseconds
 *	\return Number of needed samples
 */

int32_t GrainAudioBuffer::samplesNeededForMilliseconds(int64_t millisecond) const noexcept {
	
	return millisecond < 0 ? 0 : (int32_t)((int64_t)ivSampleRate * millisecond / 1000);
}



/*!	\brief Calculates the number of samples needed for a specific duration.
 *
 *	\param[in] seconds The duration in seconds
 *	\return Number of needed samples
 */

int32_t GrainAudioBuffer::samplesNeededForSeconds(real32_t seconds) const noexcept {
	
	return seconds <= 0.0f ? 0 : (int32_t)round((real64_t)ivSampleRate * seconds);
}



/*!	\brief Calculates the number of samples needed for a music note.
 *
 *	\param[in] bpm Beats per minute
 *	\param[in] length 1 = whole note, 0.5 = half note etc.
 *	\return Number of samples needed for the note
 */
	
int32_t GrainAudioBuffer::samplesNeededForNote(real32_t bpm, real32_t length) const noexcept {
	
	return samplesNeededForSeconds(60.0f / bpm * length);
}

	
	
/*!	\brief Clamps offset and length, so that they always defines a valid range of samples.
 *
 *	\param[in,out] offset Index of first sample
 *	\param[in,out] length Number of samples
 *	\return Number of samples in the clamped range
 */
	
int32_t GrainAudioBuffer::clampOffsetAndLength(int32_t &offset, int32_t &length) const noexcept {
		
	int32_t endIndex = offset + length - 1;
	int32_t n = clampStartEndIndex(offset, endIndex);
	if (n < 1)
		n = 0;
	length = n;
	return n;
}


	
/*!	\brief Clamps start and end indices, so that they always defines a valid range of samples.
 *
 *	\param[in,out] startIndex The start index
 *	\param[in,out] endIndex The end index
 *	\return Number of samples in the clamped range
 */

int32_t GrainAudioBuffer::clampStartEndIndex(int32_t &startIndex, int32_t &endIndex) const noexcept {
		
	int32_t n = 0;
		
	if (startIndex <= endIndex && startIndex <= ivLastSampleIndex && endIndex >= 0) {
		GRAIN_CLAMP(startIndex, 0, ivLastSampleIndex);
		GRAIN_CLAMP(endIndex, startIndex, ivLastSampleIndex);
		n = endIndex - startIndex + 1;
	}
	
	return n;
}

	

/*!	\brief Converts an index to a valid ring buffer index.
 *
 *	Takes an index and converts it, so that it always points into the audio buffer data.
 *	\param[in] index The index to be converted
 *	\return The converted index, which always is >= 0 and < number of samples in audio buffer
 */

int32_t GrainAudioBuffer::ringBufferIndex(int32_t index) const noexcept {

	return index >= 0 ? index % ivSampleCount : (ivSampleCount - 1) + ((index + 1) % ivSampleCount);
}

	
	
/*
 *	Sample access
 *
 ********************************************************************************/



int8_t GrainAudioBuffer::getInt8(int16_t channel, int32_t index) const noexcept {

	if (ivData && index >= 0 && index <= ivLastSampleIndex && channel >= 0 && channel < ivChannelCount) {
		int64_t i = (int64_t)index * ivChannelCount + channel;
		switch (ivDataType) {
			case GrainDataType::Int8: return (int8_t)((int8_t *)ivData)[i];
			case GrainDataType::Int16: return (int8_t)(((int16_t *)ivData)[i] / 256);
			case GrainDataType::Int32: return (int8_t)(((int32_t *)ivData)[i] / 16777216);
			case GrainDataType::Real32: return (int8_t)(((real32_t *)ivData)[i] * 127.0f);
			default: break;
		}
	}
	
	return 0;
}

	
	
int16_t GrainAudioBuffer::getInt16(int16_t channel, int32_t index) const noexcept {
		
	if (ivData && index >= 0 && index <= ivLastSampleIndex && channel >= 0 && channel < ivChannelCount) {
		int64_t i = (int64_t)index * ivChannelCount + channel;
		switch (ivDataType) {
			case GrainDataType::Int8: return (int16_t)(((int8_t *)ivData)[i] * 256);
			case GrainDataType::Int16: return (int16_t)((int16_t *)ivData)[i];
			case GrainDataType::Int32: return (int16_t)(((int32_t *)ivData)[i] / 65536);
			case GrainDataType::Real32: return (int16_t)(((real32_t *)ivData)[i] * 32767.0f);
			default: break;
		}
	}

	return 0;
}
	
	
	
int32_t GrainAudioBuffer::getInt32(int16_t channel, int32_t index) const noexcept {
		
	if (ivData && index >= 0 && index <= ivLastSampleIndex && channel >= 0 && channel < ivChannelCount) {
		int64_t i = (int64_t)index * ivChannelCount + channel;
		switch (ivDataType) {
			case GrainDataType::Int8: return (int32_t)(((int8_t *)ivData)[i] * 16777216);
			case GrainDataType::Int16: return (int32_t)(((int16_t *)ivData)[i] * 65536);
			case GrainDataType::Int32: return (int32_t)((int32_t *)ivData)[i];
			case GrainDataType::Real32: return (int32_t)(((real32_t *)ivData)[i] * 2147483647.0f);
			default: break;
		}
	}

	return 0;
}



real32_t GrainAudioBuffer::getReal32(int16_t channel, int32_t index) const noexcept {
		
	if (ivData && index >= 0 && index <= ivLastSampleIndex && channel >= 0 && channel < ivChannelCount) {
		int64_t i = (int64_t)index * ivChannelCount + channel;
		switch (ivDataType) {
			case GrainDataType::Int8: return (real32_t)((int8_t *)ivData)[i] * 127.0f;
			case GrainDataType::Int16: return (real32_t)((int16_t *)ivData)[i] * 32767.0f;
			case GrainDataType::Int32: return (real32_t)((int32_t *)ivData)[i] * 2147483647.0f;
			case GrainDataType::Real32: return (real32_t)((real32_t *)ivData)[i];
			default: break;
		}
	}

	return 0;
}



void GrainAudioBuffer::setInt8(int16_t channel, int32_t index, int8_t value) noexcept {
		
	if (ivData && index >= 0 && index <= ivLastSampleIndex && channel >= 0 && channel < ivChannelCount) {
		int64_t i = (int64_t)index * ivChannelCount + channel;
		switch (ivDataType) {
			case GrainDataType::Int8: ((int8_t *)ivData)[i] = value; break;
			case GrainDataType::Int16: ((int16_t *)ivData)[i] = value * 256; break;
			case GrainDataType::Int32: ((int32_t *)ivData)[i] = value * 16777216; break;
			case GrainDataType::Real32: ((real32_t *)ivData)[i] = value / 127.0f; break;
			default: break;
		}
	}
}



void GrainAudioBuffer::setInt16(int16_t channel, int32_t index, int16_t value) noexcept {
		
	if (ivData && index >= 0 && index <= ivLastSampleIndex && channel >= 0 && channel < ivChannelCount) {
		int64_t i = (int64_t)index * ivChannelCount + channel;
		switch (ivDataType) {
			case GrainDataType::Int8: ((int8_t *)ivData)[i] = value / 256; break;
			case GrainDataType::Int16: ((int16_t *)ivData)[i] = value; break;
			case GrainDataType::Int32: ((int32_t *)ivData)[i] = value * 65536; break;
			case GrainDataType::Real32: ((real32_t *)ivData)[i] = value / 32767.0f; break;
			default: break;
		}
	}
}



void GrainAudioBuffer::setInt32(int16_t channel, int32_t index, int32_t value) noexcept {
		
	if (ivData && index >= 0 && index <= ivLastSampleIndex && channel >= 0 && channel < ivChannelCount) {
		int64_t i = (int64_t)index * ivChannelCount + channel;
		switch (ivDataType) {
			case GrainDataType::Int8: ((int8_t *)ivData)[i] = value / 16777216; break;
			case GrainDataType::Int16: ((int16_t *)ivData)[i] = value / 65536; break;
			case GrainDataType::Int32: ((int32_t *)ivData)[i] = value; break;
			case GrainDataType::Real32: ((real32_t *)ivData)[i] = value / 2147483647.0f; break;
			default: break;
		}
	}
}



void GrainAudioBuffer::setReal32(int16_t channel, int32_t index, real32_t value) noexcept {
		
	if (ivData && index >= 0 && index <= ivLastSampleIndex && channel >= 0 && channel < ivChannelCount) {
		int64_t i = (int64_t)index * ivChannelCount + channel;
		switch (ivDataType) {
			case GrainDataType::Int8: ((int8_t *)ivData)[i] = value * 127.0f; break;
			case GrainDataType::Int16: ((int16_t *)ivData)[i] = value * 32767.0f; break;
			case GrainDataType::Int32: ((int32_t *)ivData)[i] = value * 2147483647.0f; break;
			case GrainDataType::Real32: ((real32_t *)ivData)[i] = value; break;
			default: break;
		}
	}
}



real32_t GrainAudioBuffer::getRingBufferSample(int16_t channel, int32_t index) const noexcept {
		
	return getReal32(channel, ringBufferIndex(index));
}



void GrainAudioBuffer::setSample(int16_t channel, int32_t index, real32_t value) noexcept {

	if (ivDataType == GrainDataType::Real32 && ivData &&
		channel >= 0 && channel < ivChannelCount &&
		index >= 0 && index <= ivLastSampleIndex)
		((real32_t *)ivData)[(int64_t)index * ivChannelCount + channel] = value;
}



void GrainAudioBuffer::addSample(int16_t channel, int32_t index, real32_t value) noexcept {

	if (ivDataType == GrainDataType::Real32 && ivData &&
		channel >= 0 && channel < ivChannelCount &&
		index >= 0 && index <= ivLastSampleIndex) {
		((real32_t *)ivData)[(int64_t)index * ivChannelCount + channel] += value;
	}
}
	
	
	
void GrainAudioBuffer::addSample(int16_t channel, const GrainPos &samplePos, real32_t value) noexcept {

	if (ivDataType == GrainDataType::Real32 && ivData &&
		channel >= 0 && channel < ivChannelCount) {
		int32_t index = samplePos.ivI;

		real32_t v2 = samplePos.ivF * value;
		real32_t v1 = value - value;
		real32_t *d = &((real32_t *)ivData)[(int64_t)index * ivChannelCount + channel];

		if (index >= 0 && index <= ivLastSampleIndex)
			*d++ += v1;
		index++;
		if (index >= 0 && index <= ivLastSampleIndex)
			*d += v2;
	}
}

	
	
void GrainAudioBuffer::addSampleAtTime(int16_t channel, real64_t time, real32_t value) noexcept {

	real64_t realIndex = time * ivSampleRate;
	int32_t index = (int32_t)realIndex;
	real64_t f = 1.0 - (realIndex - index);
	
	addSample(channel, index, f * value);
	addSample(channel, index + 1, (1.0 - f) * value);
}



void GrainAudioBuffer::setRingBufferSample(int16_t channel, int32_t index, real32_t value) noexcept {
	
	setSample(channel, ringBufferIndex(index), value);
}



real32_t GrainAudioBuffer::getInterpolatedValue(int16_t channel, const GrainPos &samplePos) const noexcept {
		
	int32_t si0 = samplePos.ivI;
	int32_t si1 = si0 + 1;
		
	real32_t f1 = samplePos.ivF;
	real32_t f0 = 1.0f - f1;
		
	real32_t v0 = getReal32(channel, si0);
	real32_t v1 = getReal32(channel, si1);
		
	return v0 * f0 + v1 * f1;
}



real32_t GrainAudioBuffer::getInterpolatedRingBufferValue(int16_t channel, const GrainPos &samplePos) const noexcept {
		
	int32_t si0 = samplePos.ivI;
	int32_t n = si0 / ivSampleCount;
	if (n != 0)
		si0 -= ivSampleCount * n;
	if (si0 < 0)
		si0 += ivSampleCount;
		
	int32_t si1 = si0 + 1;
	if (si1 >= ivSampleCount)
		si1 -= ivSampleCount;
		
	real32_t f1 = samplePos.ivF;
	real32_t f0 = 1.0f - f1;
	
	real32_t v0 = getReal32(channel, si0);
	real32_t v1 = getReal32(channel, si1);

	return v0 * f0 + v1 * f1;
}



/*
 *	Weights
 *
 ********************************************************************************/


void GrainAudioBuffer::clearWeights() noexcept {
	
	clearWeights(ivSampleCount);
}



void GrainAudioBuffer::clearWeights(int32_t n) noexcept {

	if (ivWeightsMode && ivWeights)
		Grain::clearReal32(ivWeights, MIN(n, ivSampleCount));
	
	ivWeightedStart = INT32_MAX;
	ivWeightedEnd = INT32_MIN;
}



bool GrainAudioBuffer::addWeightedSample(int16_t channel, const GrainPos &samplePos, real32_t value) noexcept {

	if (ivDataType != GrainDataType::Real32 || !ivWeights || !ivWeightsMode)
		return false;
	
	int32_t index0 = samplePos.ivI;
	int32_t index1 = index0 + 1;
	
	real32_t f1 = samplePos.ivF;
	real32_t f0 = 1.0f - f1;

	bool status = false;
	if (index0 >= 0 && index0 < ivSampleCount) {
		if (index0 < ivWeightedStart)
			ivWeightedStart = index0;
		if (index0 > ivWeightedEnd)
			ivWeightedEnd = index0;

		real32_t *d = getDataPtrReal32(channel, index0);
		*d += f0 * value;
		ivWeights[index0] += f0;
		status = true;
	}

	if (index1 >= 0 && index1 < ivSampleCount) {
		if (index1 < ivWeightedStart)
			ivWeightedStart = index1;
		if (index1 > ivWeightedEnd)
			ivWeightedEnd = index1;

		real32_t *d = getDataPtrReal32(channel, index1);
		*d += f1 * value;
		ivWeights[index1] += f1;
		status = true;
	}
	
	return status;
}



bool GrainAudioBuffer::finishWeightedSamples(int16_t channel) noexcept {

	if (ivWeightedStart >= ivSampleCount)
		return false;
	
	if (!canAccessReal32InChannel(channel))
		return false;

	int32_t dStep = getSampleStep();
	int32_t end = MIN(ivWeightedEnd, ivLastSampleIndex);


	//	Normalize values

	real32_t *d = getDataPtrReal32(channel, ivWeightedStart);
	for (int32_t i = ivWeightedStart; i < end; i++) {
		*d = ivWeights[i] > FLT_EPSILON ? *d /= ivWeights[i] : FLT_MAX;
		d += dStep;
	}


	// Fill missing values

	int32_t missing = 0;
	real32_t prevValue = 0.0f;
	real32_t startValue;
	int32_t missingIndex;
	
	d = getDataPtrReal32(channel, ivWeightedStart);
	for (int32_t i = ivWeightedStart; i < end; i++) {
		real32_t v = *d;
		if (v == FLT_MAX) {

			// Missing value
			if (missing == 0) {
				startValue = prevValue;
				missingIndex = i;
			}

			missing++;
		}
		else if (missing > 0) {
			real32_t valueDelta = (v - startValue);
			real32_t valueStep = valueDelta / (missing + 1);
			real32_t missingValue = startValue;

			real32_t *d2 = getDataPtrReal32(channel, missingIndex);
			for (int32_t j = 0; j < missing; j++) {
				missingValue += valueStep;
				*d2 = missingValue;
				d2 += dStep;
			}
			
			missing = 0;
		}
		
		prevValue = v;

		d += dStep;
	}
	

	return true;
}



/*
 *	Copy, combine
 *
 ********************************************************************************/


int64_t GrainAudioBuffer::copyAll(const GrainAudioBuffer *srcBuffer, int16_t srcChannel, int32_t desOffset, uint32_t desChannelMask) noexcept {

	//	Copy all samples from one channel to one or more channels
	//
	//	srcBuffer		- Where the samples come from
	//	srcChannel		- Which channel to take the samples from
	//	desOffset		- The start index to put the samples to
	//	desChannelMask	- A bit mask to define which channels to copy the samples to
	//
	//	Returns the number of copied samples
	//
	//
	//	Copy all samples from 'srcChannel' in 'srcBuffer'
	//	to the channels masked in 'desChannelMask'
	//	with first sample copied to 'desOffset'

	
	if (!srcBuffer)
		return 0;
	
	if (!srcBuffer->hasChannel(srcChannel))
		return 0;

	int64_t sn = 0;		// Number of copied samples
	for (int16_t channel = 0; channel < ivChannelCount; channel++) {
		if (desChannelMask & (0x1 << channel))
			sn += copySamples(srcBuffer,
							  srcBuffer->ivSampleCount,
							  srcChannel,
							  0,				// srcOffset
							  channel,			// desChannel
							  desOffset);
	}
	
	return sn;
}



int64_t GrainAudioBuffer::copySamples(const GrainAudioBuffer *srcBuffer) noexcept {
	return srcBuffer ? copySamples(srcBuffer, srcBuffer->getSampleCount(), 0, 0) : 0;
}



int64_t GrainAudioBuffer::copySamples(const GrainAudioBuffer *srcBuffer, int32_t length, int32_t srcOffset, int32_t desOffset) noexcept {

	//	Copy samples
	//
	//	srcBuffer	- Where the samples come from
	//	length		- How many samples to copy
	//	srcOffset	- The start index to take the samples from
	//	desOffset	- The start index to put the samples to
	//
	//	Returns the number of copied samples
	//
	//
	//	Copy 'length' samples from 'srcBuffer' to 'this'.
	//	Start to get samples from 'srcBuffer' at 'srcOffset' and put samples to 'this' at 'desOffset'.
	//
	//	If 'srcBuffer' and 'this' have the same number of channels, each channel will be copied seperately.
	//	If 'srcBuffer' is a multi channel buffer and 'this' is a mono buffer, the values from all channels are added to one channel.
	//	If 'srcBuffer' is a mono buffer and 'this' is a multi channel buffer, the mono channel is copied to all channels.
	//
	//	Fails, when both channels are multi channel buffers and have different number of channels.
	

	int64_t sn = 0;		// Number of copied samples
	int32_t cn = 0;		// Number of copied channels
	

	GrainAudioBuffer *desBuffer = this;
	if (srcBuffer->ivChannelCount == desBuffer->ivChannelCount) {
		for (int16_t channel = 0; channel < srcBuffer->ivChannelCount; cn++, channel++)
			sn += (size_t)copySamples(srcBuffer, length, channel, srcOffset, channel, desOffset);
	}
	else if (srcBuffer->ivChannelCount > 1 && desBuffer->isMono() && desBuffer->dataTypeIsReal32())	{
		desBuffer->clear(desOffset, desOffset + length - 1);

		real32_t channelAmount = 1.0f / srcBuffer->ivChannelCount;
		for (int16_t channel = 0; channel < srcBuffer->ivChannelCount; cn++, channel++)
			sn += (size_t)desBuffer->combineSamples(srcBuffer, length, channel, srcOffset, 0, desOffset, GrainAudioCombineMode::Add, channelAmount);
	}
	else if (srcBuffer->isMono() && desBuffer->ivChannelCount > 1) {
		for (int16_t channel = 0; channel < desBuffer->ivChannelCount; cn++, channel++)
			sn += (size_t)copySamples(srcBuffer, length, 0, srcOffset, channel, desOffset);
	}
	else
		return 0;

	return cn > 0 ? (int32_t)(sn / (size_t)cn) : 0;
}



int32_t GrainAudioBuffer::copySamples(const GrainAudioBuffer *srcBuffer, int32_t length, int16_t srcChannel, int32_t srcOffset, int16_t desChannel, int32_t desOffset) noexcept {

	//	Copy samples channel wise
	//
	//	srcBuffer	- Where the samples come from
	//	length		- How many samples to copy
	//	srcChannel	- Which channel to take the samples from
	//	srcOffset	- The start index to take the samples from
	//	desChannel	- Which channel to copy the samples to
	//	desOffset	- The start index to put the samples to
	//
	//	Returns the number of copied samples

	
	if (!srcBuffer || length < 1)
		return 0;
	
	if (!srcBuffer->hasChannel(srcChannel) || !hasChannel(desChannel))
		return 0;

	if (srcBuffer == this && srcChannel == desChannel)
		return 0;	// Source and destination are the same, this is not possible!

	
	// Check boundaries and get indices

	int32_t copySrcOffset, copyDesOffset;
	int32_t n = Grain::copyBounds(length, srcBuffer->ivSampleCount, srcOffset, ivSampleCount, desOffset, &copySrcOffset, &copyDesOffset);
	if (n < 1)
		return 0;

	int32_t sn = n;		// Number of copied samples
	int32_t sStep = srcBuffer->getSampleStep();
	int32_t dStep = getSampleStep();

	if (srcBuffer->dataTypeIsInt8()) {
		int8_t *s = srcBuffer->getDataPtrInt8(srcChannel, copySrcOffset);
		
		if (this->dataTypeIsInt8()) {
			int8_t *d = getDataPtrInt8(desChannel, copyDesOffset);
			while (n--) {
				*d = *s; d += dStep; s += sStep;
			}
		}
		else if (this->dataTypeIsInt16()) {
			int16_t *d = getDataPtrInt16(desChannel, copyDesOffset);
			while (n--) {
				*d = (int16_t)*s * 256; d += dStep; s += sStep;
			}
		}
		else if (this->dataTypeIsInt32()) {
			int32_t *d = getDataPtrInt32(desChannel, copyDesOffset);
			while (n--) {
				*d = *s * (256 * 256 * 256); d += dStep; s += sStep;
			}
		}
		else if (this->dataTypeIsReal32()) {
			real32_t *d = getDataPtrReal32(desChannel, copyDesOffset);
			while (n--) {
				*d = (real32_t)*s / INT8_MAX; d += dStep; s += sStep;
			}
		}
	}
	else if (srcBuffer->dataTypeIsInt16()) {
		int16_t *s = srcBuffer->getDataPtrInt16(srcChannel, copySrcOffset);

		if (this->dataTypeIsInt8())  {
			int8_t *d = getDataPtrInt8(desChannel, copyDesOffset);
			while (n--) {
				*d = *s / 256; d += dStep; s += sStep;
			}
		}
		else if (this->dataTypeIsInt16()) {
			int16_t *d = getDataPtrInt16(desChannel, copyDesOffset);
			while (n--) {
				*d = *s; d += dStep; s += sStep;
			}
		}
		else if (this->dataTypeIsInt32()) {
			int32_t *d = getDataPtrInt32(desChannel, copyDesOffset);
			while (n--) {
				*d = *s * (256 * 256); d += dStep; s += sStep;
			}
		}
		else if (this->dataTypeIsReal32()) {
			real32_t *d = getDataPtrReal32(desChannel, copyDesOffset);
			while (n--) {
				*d = (real32_t)*s / INT16_MAX; d += dStep; s += sStep;
			}
		}
	}
	else if (srcBuffer->dataTypeIsInt32()) {
		int32_t *s = srcBuffer->getDataPtrInt32(srcChannel, copySrcOffset);
		
		if (this->dataTypeIsInt8()) {
			int8_t *d = getDataPtrInt8(desChannel, copyDesOffset);
			while (n--) {
				*d = *s / (256 * 256 * 256); d += dStep; s += sStep;
			}
		}
		else if (this->dataTypeIsInt16()) {
			int16_t *d = getDataPtrInt16(desChannel, copyDesOffset);
			while (n--) {
				*d = *s / (256 * 256); d += dStep; s += sStep;
			}
		}
		else if (this->dataTypeIsInt32()) {
			int32_t *d = getDataPtrInt32(desChannel, copyDesOffset);
			while (n--) {
				*d = *s; d += dStep; s += sStep;
			}
		}
		else if (this->dataTypeIsReal32()) {
			real32_t *d = getDataPtrReal32(desChannel, copyDesOffset);
			while (n--) {
				*d = (real32_t)*s / INT32_MAX; d += dStep; s += sStep;
			}
		}
	}
	else if (srcBuffer->dataTypeIsReal32()) {
		real32_t *s = srcBuffer->getDataPtrReal32(srcChannel, copySrcOffset);
		
		if (this->dataTypeIsInt8()) {
			int8_t *d = getDataPtrInt8(desChannel, copyDesOffset);
			while (n--) {
				*d = (int8_t)(*s * INT8_MAX); d += dStep; s += sStep;
			}
		}
		else if (this->dataTypeIsInt16()) {
			int16_t *d = getDataPtrInt16(desChannel, copyDesOffset);
			while (n--) {
				*d = (int16_t)(*s * INT16_MAX); d += dStep; s += sStep;
			}
		}
		else if (this->dataTypeIsInt32()) {
			int32_t *d = getDataPtrInt32(desChannel, copyDesOffset);
			while (n--) {
				*d = (int32_t)(*s * INT32_MAX); d += dStep; s += sStep;
			}
		}
		else if (this->dataTypeIsReal32()) {
			real32_t *d = getDataPtrReal32(desChannel, copyDesOffset);
			while (n--) {
				*d = *s; d += dStep; s += sStep;
			}
		}
	}
	
	return sn;
}



int32_t GrainAudioBuffer::copyChannel(int16_t srcChannel, int16_t desChannel) noexcept {
	
	if (srcChannel != desChannel)
		return copySamples(this, ivSampleCount, srcChannel, 0, desChannel, 0);
	return 0;
}



int32_t GrainAudioBuffer::copyChannel(int16_t srcChannel, int16_t desChannel, int32_t offset, int32_t length) noexcept {

	if (srcChannel != desChannel)
		return copySamples(this, length, srcChannel, offset, desChannel, offset);
	return 0;
}



/*!	Read samples.
 *
 *	\param[in] channel The channel to read from
 *	\param[in] offset Start index for reading
 *	\param[in] length Number of samples to read
 *	\param[in] outSamples Pointer to the destination buffer
 *	\return Number of samples that could be read
 */

int32_t GrainAudioBuffer::readSamples(int16_t channel, int32_t offset, int32_t length, real32_t *outSamples) const noexcept {

	if (!outSamples || !hasChannel(channel))
		return 0;

	int32_t requestedOffset = offset;
	int32_t requestedLength = length;
	int32_t n = clampOffsetAndLength(offset, length);
	if (n < 1) {
		Grain::clearReal32(outSamples, length);		// Fill with zeros if neccessary
		return 0;
	}

	int32_t dIndex = offset - requestedOffset;
	if (dIndex >= requestedLength) {
		Grain::clearReal32(outSamples, length);		// Fill with zeros if neccessary
		return 0;
	}

	if (dIndex > 0) {
		Grain::clearReal32(outSamples, dIndex);		// Fill head with zeros if neccessary
	}

	int32_t sStep = getSampleStep();
	real32_t *d = &outSamples[dIndex];
	int32_t i = n;		// Counter for while loop

	if (ivDataType == GrainDataType::Real32) {
		real32_t *s = getDataPtrReal32(channel, offset);

		while (i--) {
			*d++ = *s;
			s += sStep;
		}
	}
	else if (ivDataType == GrainDataType::Int8) {
		int8_t *s = getDataPtrInt8(channel, offset);
		
		while (i--) {
			*d++ = (real32_t)*s / INT8_MAX;
			s += sStep;
		}
	}
	else if (ivDataType == GrainDataType::Int16) {
		int16_t *s = getDataPtrInt16(channel, offset);
		
		while (i--) {
			*d++ = (real32_t)*s / INT16_MAX;
			s += sStep;
		}
	}
	else if (ivDataType == GrainDataType::Int32) {
		int32_t *s = getDataPtrInt32(channel, offset);

		while (i--) {
			*d++ = (real32_t)*s / INT32_MAX;
			s += sStep;
		}
	}

	if (dIndex + n < requestedLength) {
		int32_t tailN = requestedLength - (dIndex + n);
		Grain::clearReal32(&outSamples[requestedLength - tailN], tailN);		// Fill tail with zeros if neccessary
	}
	
	return n;
}

	
	
int32_t GrainAudioBuffer::readSamples(int16_t channel, int32_t offset, int32_t length, GrainDataType dataType, void *outSamples) noexcept {
		
	int32_t n = 0;
		
	try {

		if (!hasChannel(channel))
			GRAIN_THROW(ERR_CHANNEL_OUT_OF_RANGE);
			
		if (!outSamples)
			GRAIN_THROW(Grain::ERR_NULL_DATA);

		clampOffsetAndLength(offset, length);
		if (length < 1)
			return Grain::SUCCESS;
		
		n = length;
			
		int32_t sStep = getSampleStep();
			
		if (ivDataType == GrainDataType::Real32) {
				
			real32_t *s = getDataPtrReal32(channel, offset);
			int32_t i = length;
				
			if (dataType == GrainDataType::Int8) {
				int8_t *d = (int8_t *)outSamples;
				while (i--) {
					*d++ = (int8_t)(*s * 0x7F);
					s += sStep;
				}
			}
			else if (dataType == GrainDataType::Int16) {
				int16_t *d = (int16_t *)outSamples;
				while (i--) {
					*d++ = (int16_t)(*s * 0x7FFF);
					s += sStep;
				}
			}
			else if (dataType == GrainDataType::Int32) {
				int32_t *d = (int32_t *)outSamples;
				while (i--) {
					*d++ = (int32_t)(*s * 0x7FFFFFFF);
					s += sStep;
				}
			}
			else
				GRAIN_THROW(Grain::ERR_UNSUPPORTED_DATA_TYPE);
		}
	}
	catch (grain_err_t excValue) {
		n = 0;
	}
		
	return n;
}



int32_t GrainAudioBuffer::writeSamples(int16_t channel, int32_t offset, int32_t length, const real32_t *samples, GrainAudioCombineMode combineMode) noexcept {

	//	Write samples from an array
	//
	//	channel		- The channel to write to
	//	offset		- Start index for writing
	//	length		- Number of samples to write
	//	samples		- Pointer to the source buffer
	//	combineMode - One of GrainAudioCombineMode::...
	//
	//	Returns the number of samples that could be written
	//
	//
	//	Read samples from 'channel', converts them to real32_t if necessary and puts them to 'outSamples'.
	//	Does not work with audio buffers with integer data types.


	if (!samples || !hasChannel(channel) || !dataTypeIsReal32())
		return 0;

	int32_t requestedOffset = offset;
	int32_t n = clampOffsetAndLength(offset, length);
	if (n < 1)
		return 0;
	
	int32_t sIndex = offset - requestedOffset;

	const real32_t *s = &samples[sIndex];
	int32_t dStep = getSampleStep();
	int32_t i = n;
	
	if (ivDataType == GrainDataType::Real32) {
		real32_t *d = getDataPtrReal32(channel, offset);
		
		if (combineMode == GrainAudioCombineMode::Replace) {
			while (i--) {
				*d = *s++;
				d += dStep;
			}
		}
		else if (combineMode == GrainAudioCombineMode::Add) {
			while (i--) {
				*d += *s++;
				d += dStep;
			}
		}
		else if (combineMode == GrainAudioCombineMode::Subtract) {
			while (i--) {
				*d -= *s++;
				d += dStep;
			}
		}
		else if (combineMode == GrainAudioCombineMode::Multiply) {
			while (i--) {
				*d *= *s++;
				d += dStep;
			}
		}
	}
	
	return n;
}



int32_t GrainAudioBuffer::combineSamples(const GrainAudioBuffer *srcBuffer, int32_t length, int16_t srcChannel, int32_t srcOffset, int16_t desChannel, int32_t desOffset, GrainAudioCombineMode combineMode, real32_t amount) noexcept {

	//	Utility method for combining samples from 'srcBuffer' to 'this'
	//	'this->dataType' must be 'Grain::REAL32'
	//
	//	Returns number of copied samples

	
	if (!srcBuffer || length <= 0)
		return 0;
	
	if (!dataTypeIsReal32())
		return 0;

	if (!srcBuffer->hasChannel(srcChannel) || !hasChannel(desChannel))
		return 0;
	

	// Check boundaries and get indices

	int32_t copySrcOffset, copyDesOffset;
	int32_t n = Grain::copyBounds(length, srcBuffer->ivSampleCount, srcOffset, ivSampleCount, desOffset, &copySrcOffset, &copyDesOffset);
	
//	printf("desOffset: %d, copyDesOffset: %d\n", desOffset, copyDesOffset);	TODO:!!!!
	
	if (n < 1)
		return 0;


	real32_t *d = this->getDataPtrReal32(desChannel, copyDesOffset);
	int32_t dStep = this->getSampleStep();
	int32_t i = n;		// Counter for while loop

	if (srcBuffer->dataTypeIsInt8()) {
		int8_t *s = srcBuffer->getDataPtrInt8(srcChannel, copySrcOffset);
		int32_t sStep = srcBuffer->getSampleStep();
		amount = amount / INT8_MAX;

		if (combineMode == GrainAudioCombineMode::Replace) {
			while (i--) {
				*d = (real32_t)*s * amount;
				d += dStep;
				s += sStep;
			}
		}
		else if (combineMode == GrainAudioCombineMode::Add) {
			while (i--) {
				*d += (real32_t)*s * amount;
				d += dStep;
				s += sStep;
			}
		}
		else if (combineMode == GrainAudioCombineMode::Subtract) {
			while (i--) {
				*d -= (real32_t)*s * amount;
				d += dStep;
				s += sStep;
			}
		}
		else if (combineMode == GrainAudioCombineMode::Multiply) {
			while (i--) {
				*d *= (real32_t)*s * amount;
				d += dStep;
				s += sStep;
			}
		}
	}
	else if (srcBuffer->dataTypeIsInt16()) {
		int16_t *s = srcBuffer->getDataPtrInt16(srcChannel, copySrcOffset);
		int32_t sStep = srcBuffer->getSampleStep();
		amount = amount / INT16_MAX;

		if (combineMode == GrainAudioCombineMode::Replace) {
			while (i--) {
				*d = (real32_t)*s * amount;
				d += dStep;
				s += sStep;
			}
		}
		else if (combineMode == GrainAudioCombineMode::Add) {
			while (i--) {
				*d += (real32_t)*s * amount;
				d += dStep;
				s += sStep;
			}
		}
		else if (combineMode == GrainAudioCombineMode::Subtract) {
			while (i--) {
				*d -= (real32_t)*s * amount;
				d += dStep;
				s += sStep;
			}
		}
		else if (combineMode == GrainAudioCombineMode::Multiply) {
			while (i--) {
				*d *= (real32_t)*s * amount;
				d += dStep;
				s += sStep;
			}
		}
	}
	else if (srcBuffer->dataTypeIsInt32()) {
		int32_t *s = srcBuffer->getDataPtrInt32(srcChannel, copySrcOffset);
		int32_t sStep = srcBuffer->getSampleStep();
		amount = amount / INT32_MAX;
		
		if (combineMode == GrainAudioCombineMode::Replace) {
			while (i--) {
				*d = (real32_t)*s * amount;
				d += dStep;
				s += sStep;
			}
		}
		else if (combineMode == GrainAudioCombineMode::Add) {
			while (i--) {
				*d += (real32_t)*s * amount;
				d += dStep;
				s += sStep;
			}
		}
		else if (combineMode == GrainAudioCombineMode::Subtract) {
			while (i--) {
				*d -= (real32_t)*s * amount;
				d += dStep;
				s += sStep;
			}
		}
		else if (combineMode == GrainAudioCombineMode::Multiply) {
			while (i--) {
				*d *= (real32_t)*s * amount;
				d += dStep;
				s += sStep;
			}
		}
	}
	else if (srcBuffer->dataTypeIsReal32()) {
		real32_t *s = srcBuffer->getDataPtrReal32(srcChannel, copySrcOffset);
		int32_t sStep = srcBuffer->getSampleStep();
		
		if (combineMode == GrainAudioCombineMode::Replace) {
			while (i--) {
				*d = *s * amount;
				d += dStep;
				s += sStep;
			}
		}
		else if (combineMode == GrainAudioCombineMode::Add) {
			while (i--) {
				*d += *s * amount;
				d += dStep;
				s += sStep;
			}
		}
		else if (combineMode == GrainAudioCombineMode::Subtract) {
			while (i--) {
				*d -= *s * amount;
				d += dStep;
				s += sStep;
			}
		}
		else if (combineMode == GrainAudioCombineMode::Multiply) {
			while (i--) {
				*d *= *s * amount;
				d += dStep;
				s += sStep;
			}
		}
	}
	
	return n;
}

	
	
int32_t GrainAudioBuffer::combineSamples(const GrainAudioBuffer *srcBuffer, int32_t length, int32_t srcOffset, int32_t desOffset, GrainAudioCombineMode combineMode, real32_t amount) noexcept {
	
	int32_t n = 0;
	
	
	if (!srcBuffer)
		return 0;
	
	if (srcBuffer->ivChannelCount == 1) {
		for (int32_t channel = 0; channel < ivChannelCount; channel++) {
			n += combineSamples(srcBuffer, length, 0, srcOffset, channel, desOffset, combineMode, amount);
			if (channel == 0 && n < 1)
				return 0;
		}
	}
	else {

		if (ivChannelCount != srcBuffer->ivChannelCount)
			return 0;
	
		for (int32_t channel = 0; channel < ivChannelCount; channel++) {
			n += combineSamples(srcBuffer, length, channel, srcOffset, channel, desOffset, combineMode, amount);
			if (channel == 0 && n < 1)
				return 0;
		}
	}
	
	return n;
}

	

/*
 *	Mix
 *
 ********************************************************************************/


int32_t GrainAudioBuffer::mixSpatial(const GrainAudioBuffer *srcBuffer, int32_t length, int32_t srcOffset, int32_t desOffset, GrainVec2 spatialPos) noexcept {

	//	Utility method for mixing samples from 'srcBuffer' with a fixed spatial position.
	//	'ivDataType' must be 'Grain::REAL32'.
	//	Always uses channel 0 from srcBuffer, which normally is a mono audio buffer.
	//
	//	srcBuffer	- the source audio buffer
	//	length		- number of samples to be mixed
	//	srcOffset	- offset of the first sample from srcBuffer
	//	desOffset	- offset of the first sample in the destination buffer (this)
	//	spatialPos	- the spatial position
	//
	//	Returns the number of mixed samples

		
	if (!srcBuffer)
		return 0;

	
	// Check boundaries

	if (!Grain::checkBounds(length, srcBuffer->ivSampleCount, srcOffset, ivSampleCount, desOffset))
		return 0;


	// Destination (this) must be 1, 2 or 4 channel
	
	GrainAudioPositionSystem aps;
	switch (ivChannelCount) {
		case 1: aps.setMono(); break;
		case 2: aps.setStereo(); break;
		case 4: aps.setQuadra(); break;
		default:
			return 0;
	}
	
	aps.setSpatialPos(spatialPos);

	
	if (srcBuffer->isMono()) {

		// Destination (this) must be 1, 2 or 4 channel

		int32_t n = 0;
		for (int16_t channel = 0; channel < ivChannelCount; channel++) {

			real32_t level = ivChannelCount == 1 ? 1.0f : aps.getLevel(channel);
			int32_t srcChannel = 0;	// Use allways channel 0 from source
		
			if (level >= 0.00001f) {

				// TODO: ???
				// int32_t effectiveDesOffset = desOffset + (int32_t)GrainAudio::interauralSampleDelay(ivSampleRate, level);

				n = combineSamples(srcBuffer, length, srcChannel, srcOffset, channel, desOffset, GrainAudioCombineMode::Add, level);
			}
		}

		return n;
	}

	
	return 0;
}



/*
 *	Clear
 *
 ********************************************************************************/


void GrainAudioBuffer::clear() noexcept {
	
	if (!hasData())
		return;
	
	size_t n = (size_t)getAllChannelSampleCount();
	
	switch (ivDataType) {
		case GrainDataType::Int8:
			Grain::clearInt8((int8_t *)ivData, n);
			break;
			
		case GrainDataType::Int16:
			Grain::clearInt16((int16_t *)ivData, n);
			break;
			
		case GrainDataType::Int32:
			Grain::clearInt32((int32_t *)ivData, n);
			break;
			
		case GrainDataType::Real32:
			Grain::clearReal32((real32_t *)ivData, n);
			break;
			
		default:
			break;
	}
}



void GrainAudioBuffer::clear(int32_t length) noexcept {
	
	for (int16_t channel = 0; channel < ivChannelCount; channel++)
		clearChannel(channel, 0, length);
}



void GrainAudioBuffer::clear(int32_t offset, int32_t length) noexcept {
	
	for (int16_t channel = 0; channel < ivChannelCount; channel++)
		clearChannel(channel, offset, length);
}



void GrainAudioBuffer::clearChannel(int16_t channel) noexcept {
	
	clearChannel(channel, 0, ivLastSampleIndex);
}



void GrainAudioBuffer::clearChannel(int16_t channel, int32_t offset, int32_t length) noexcept {
	
	if (!hasChannel(channel))
		return;
	
	if (clampOffsetAndLength(offset, length) < 1)
		return;
	
	int32_t dStep = getSampleStep();
	
	if (dataTypeIsInt8())
		Grain::clearInt8(getDataPtrInt8(channel, offset), length, dStep);
	else if (dataTypeIsInt16())
		Grain::clearInt16(getDataPtrInt16(channel, offset), length, dStep);
	else if (dataTypeIsInt32())
		Grain::clearInt32(getDataPtrInt32(channel, offset), length, dStep);
	if (dataTypeIsReal32())
		Grain::clearReal32(getDataPtrReal32(channel, offset), length, dStep);
}



void GrainAudioBuffer::clearChannel(int16_t channel, int32_t offset, int32_t length, real32_t value) noexcept {
	
	if (!hasChannel(channel))
		return;
	
	if (clampOffsetAndLength(offset, length) < 1)
		return;
	
	if (ivDataType == GrainDataType::Real32) {
		
		real32_t *d = getDataPtrReal32(channel, offset);
		int32_t dStep = getSampleStep();
		
		for (int32_t i = 0; i < length; i++) {
			*d = value;
			d += dStep;
		}
	}
}



void GrainAudioBuffer::clearMaskedChannels(uint32_t channelMask, int32_t offset, int32_t length) noexcept {
	
	for (int16_t channel = 0; channel < ivChannelCount; channel++) {
		if (channelMask & ((uint32_t)0x1 << channel))
			clearChannel(channel, offset, length);
	}
}



void GrainAudioBuffer::clearAll() noexcept {
	
	clear();
	clearWeights();
}



void GrainAudioBuffer::clearAll(int32_t n) noexcept {
	
	clear(n);
	clearWeights(n);
}



/*
 *	Modify sample data
 *
 ********************************************************************************/



void GrainAudioBuffer::normalize(real32_t maxLevel) noexcept {

	if (hasData()) {
		if (ivDataType == GrainDataType::Real32) {
			real32_t max = getAbsMax();
			if (max > FLT_MIN) {
				real32_t scale = maxLevel / max;
				int64_t n = getAllChannelSampleCount();
				real32_t *s = getDataPtrReal32();
				for (int64_t i = 0; i < n; i++)
					*s++ *= scale;
			}
		}
	}
}



void GrainAudioBuffer::normalize(int32_t offset, int32_t length, real32_t maxLevel) noexcept {

	if (hasData()) {
		if (ivDataType == GrainDataType::Real32) {
			real32_t max = getAbsMax(offset, length);
			if (max > FLT_MIN) {
				scale(offset, length, maxLevel / max);
			}
		}
	}
}



void GrainAudioBuffer::normalizeChannel(int16_t channel, real32_t maxLevel) noexcept {

	normalizeChannel(channel, 0, ivSampleCount, maxLevel);
}



void GrainAudioBuffer::normalizeChannel(int16_t channel, int32_t offset, int32_t length, real32_t maxLevel) noexcept {
	
	if (hasChannel(channel) && clampOffsetAndLength(offset, length) > 0) {
		if (ivDataType == GrainDataType::Real32) {
			real32_t max = getAbsMaxOfChannel(channel, offset, length);
			if (max > FLT_MIN) {
				scaleChannel(channel, offset, length, maxLevel / max);
			}
		}
	}
}



void GrainAudioBuffer::scale(real32_t scale) noexcept {
	
	if (hasData()) {
		if (ivDataType == GrainDataType::Real32) {
			int64_t n = getAllChannelSampleCount();
			real32_t *s = getDataPtrReal32();
			while (n--) {
				*s *= scale;
				s++;
			}
		}
	}
}



void GrainAudioBuffer::scale(int32_t offset, int32_t length, real32_t scale) noexcept {
	
	for (int16_t channel = 0; channel < ivChannelCount; channel++) {
		scaleChannel(channel, offset, length, scale);
	}
}



void GrainAudioBuffer::scaleChannel(int16_t channel, real32_t scale) noexcept {
	scaleChannel(channel, 0, ivSampleCount, scale);
}



void GrainAudioBuffer::scaleChannel(int16_t channel, int32_t offset, int32_t length, real32_t scale) noexcept {
	
	if (hasChannel(channel) && clampOffsetAndLength(offset, length) > 0) {
		int32_t sStep = getSampleStep();
		if (ivDataType == GrainDataType::Real32) {
			real32_t *s = getDataPtrReal32(channel, offset);
			int32_t n = length;
			while (n--) {
				*s *= scale;
				s += sStep;
			}
		}
	}
}



void GrainAudioBuffer::centerPowerOfChannel(int16_t channel, int32_t offset, int32_t length) const noexcept {
	
	if (hasChannel(channel) && clampOffsetAndLength(offset, length) > 0) {
		real32_t average = getAverageOfChannel(channel, offset, length);
		int32_t sStep = getSampleStep();
		if (ivDataType == GrainDataType::Real32) {
			real32_t *s = getDataPtrReal32(channel, offset);
			int32_t n = length;
			while (n--) {
				*s -= average;
				s += sStep;
			}
		}
	}
}



void GrainAudioBuffer::fadeIn(int32_t offset, int32_t length) noexcept {
	
	for (int16_t channel = 0; channel < ivChannelCount; channel++)
		fadeInChannel(channel, offset, length);
}



void GrainAudioBuffer::fadeInChannel(int16_t channel, int32_t offset, int32_t length) noexcept {
	
	fadeChannel(channel, offset, length, false);
}



void GrainAudioBuffer::fadeOut(int32_t offset, int32_t length) noexcept {
	
	for (int16_t channel = 0; channel < ivChannelCount; channel++)
		fadeOutChannel(channel, offset, length);
}



void GrainAudioBuffer::fadeOutChannel(int16_t channel, int32_t offset, int32_t length) noexcept {
	
	fadeChannel(channel, offset, length, true);
}



void GrainAudioBuffer::fadeChannel(int16_t channel, int32_t offset, int32_t length, bool fadeOutMode) noexcept {
	
	// TODO: Support for other data types


	if (hasChannel(channel)) {
	
		int32_t requestedOffset = offset;
	
		if (clampOffsetAndLength(offset, length) > 0) {
	
			real32_t *d = getDataPtrReal32(channel, offset);
			int32_t dStep = getSampleStep();
	
			if (ivDataType == GrainDataType::Real32) {

				real64_t phaseStep = 1.0 / length * M_PI;
				real64_t phase = phaseStep * (offset - requestedOffset);

				if (fadeOutMode) {
					for (int32_t i = 0; i < length; i++, phase += phaseStep) {
						*d *= GrainAudio::amplitudeFromLevelLUT(0.5 * (cos(phase) + 1.0));
						d += dStep;
					}
				}
				else {
					for (int32_t i = 0; i < length; i++, phase += phaseStep) {
						*d *= GrainAudio::amplitudeFromLevelLUT(1.0 - 0.5 * (cos(phase) + 1.0));
						d += dStep;
					}
				}
			}
		}
	}
}



void GrainAudioBuffer::envelope(int32_t offset, int32_t length, real32_t startAmplitude, real32_t endAmplitude) noexcept {

	for (int16_t channel = 0; channel < ivChannelCount; channel++)
		envelope(channel, offset, length, startAmplitude, endAmplitude);
}



real32_t GrainAudioBuffer::envelope(int16_t channel, int32_t offset, int32_t length, real32_t startAmplitude, real32_t endAmplitude) noexcept {
	return envelope(channel, offset, length, length, startAmplitude, endAmplitude);
}



real32_t GrainAudioBuffer::envelope(int16_t channel, int32_t offset, int32_t length, int32_t keyReleaseOffset, real32_t startAmplitude, real32_t endAmplitude) noexcept {
	
	if (!hasChannel(channel))
		return 0.0f;
	
	int32_t startIndex = offset;
	int32_t endIndex = offset + length - 1;
	int32_t keyReleaseIndex = offset + keyReleaseOffset;
	if (endIndex > keyReleaseIndex)
		endIndex = keyReleaseIndex;
	
	int32_t n = endIndex - startIndex + 1;
	if (n < 1 || endIndex < 0 || startIndex > ivLastSampleIndex)
		return 0.0f;
	
	Grain::clampReal32(startAmplitude);
	Grain::clampReal32(endAmplitude);
	
	bool decayMode = startAmplitude >= endAmplitude;
	
	real64_t f, envMultiplier;
	if (decayMode) {
		envMultiplier = GrainAudio::envelopeCoef(startAmplitude, endAmplitude, n);
		f = startAmplitude;
	}
	else {
		envMultiplier = GrainAudio::envelopeCoef(endAmplitude, startAmplitude, n);
		f = endAmplitude;
	}
	
	
	int32_t iStart = MAX(startIndex, 0);
	int32_t iEnd = MIN(endIndex, ivLastSampleIndex);
	if ((iEnd - iStart + 1) < 1)
		return endAmplitude;
	
	int32_t sStep = getSampleStep();
	
	if (ivDataType == GrainDataType::Real32) {
		if (decayMode) {
			for (int32_t i = startIndex; i < 0; i++)
				f *= envMultiplier;
			
			real32_t *s = getDataPtrReal32(channel, iStart);
			for (int32_t i = iStart; i <= iEnd; i++) {
				*s *= f;
				s += sStep;
				f *= envMultiplier;
			}
		}
		else {
			for (int32_t i = endIndex; i > ivLastSampleIndex; i--)
				f *= envMultiplier;
			
			real32_t *s = getDataPtrReal32(channel, iEnd);
			for (int32_t i = iEnd; i >= iStart; i--) {
				*s *= f;
				s -= sStep;
				f *= envMultiplier;
			}
		}
	}
	
	return (real32_t)f;
}



void GrainAudioBuffer::applyEnvelopeLUT(int16_t channel, int32_t offset, const GrainLUT1 *lut) noexcept {

	if (!hasChannel(channel) || !lut)
		return;
	
	int32_t length = lut->getResolution();
	if (offset > ivLastSampleIndex || offset + length < 0)
		return;
	
	
	int32_t sIndex = 0;
	int32_t dIndex = offset;
	
	if (offset < 0) {
		sIndex = -offset;
		length += offset;
		dIndex = 0;
	}
	
	if (length > (ivSampleCount - offset))
		length = ivSampleCount - offset;
	
	real32_t *s = lut->getSamplesPtrAt(sIndex);
	real32_t *d = getDataPtrReal32(channel, dIndex);
	int32_t dStep = getSampleStep();
	for (int32_t i = 0; i < length; i++) {
		*d *= *s++;
		d += dStep;
	}
}



/*
 *	Diverse
 *
 ********************************************************************************/



void GrainAudioBuffer::reverse() noexcept {
	
	reverse(0, ivLastSampleIndex);
}



void GrainAudioBuffer::reverse(int32_t offset, int32_t length) noexcept {
	
	for (int16_t channel = 0; channel < ivChannelCount; channel++)
		reverseChannel(channel, offset, length);
}



void GrainAudioBuffer::reverseChannel(int16_t channel, int32_t offset, int32_t length) noexcept {
	
	if (!hasChannel(channel))
		return;

	if (clampOffsetAndLength(offset, length) < 1)
		return;
	
	int32_t step = getSampleStep();
	int32_t endIndex = offset + length - 1;
	
	if (dataTypeIsReal32()) {
		real32_t *l = getDataPtrReal32(channel, offset);	// Left
		real32_t *r = getDataPtrReal32(channel, endIndex);	// Right
		int32_t n = length / 2;
		while (n--) {
			real32_t temp = *l; *l = *r; *r = temp;
			l += step; r -= step;
		}
	}
	else if (dataTypeIsInt8()) {
		int8_t *l = getDataPtrInt8(channel, offset);	// Left
		int8_t *r = getDataPtrInt8(channel, endIndex);	// Right
		int32_t n = length / 2;
		while (n--) {
			int8_t temp = *l; *l = *r; *r = temp;
			l += step; r -= step;
		}
	}
	else if (dataTypeIsInt16()) {
		int16_t *l = getDataPtrInt16(channel, offset);		// Left
		int16_t *r = getDataPtrInt16(channel, endIndex);	// Right
		int32_t n = length / 2;
		while (n--) {
			int16_t temp = *l; *l = *r; *r = temp;
			l += step; r -= step;
		}
	}
	else if (dataTypeIsInt32()) {
		int32_t *l = getDataPtrInt32(channel, offset);		// Left
		int32_t *r = getDataPtrInt32(channel, endIndex);	// Right
		int32_t n = length / 2;
		while (n--) {
			int32_t temp = *l; *l = *r; *r = temp;
			l += step; r -= step;
		}
	}
}

	
	
void GrainAudioBuffer::resample(int16_t channel, int32_t offset, int32_t length, real32_t bitDepth, int32_t sampleRate) noexcept {

	if (!hasChannel(channel))
		return;
	
	if (clampOffsetAndLength(offset, length) < 1)
		return;
	
	if (!dataTypeIsReal32())
		return;
	
	
	real32_t f = pow(2, bitDepth - 1);
	int32_t sampleStep = Grain::clampedInt32((int32_t)ceil(ivSampleRate / sampleRate), 1, 1000);
	
	real32_t *s = getDataPtrReal32(channel, offset);
	int32_t step = getSampleStep();
	int32_t n = length;

	
	if (sampleStep == 1) {

		while (n--) {

			real32_t v = *s;
			if (v >= 0.0f) {
				v = (real32_t)((int32_t)(v * f)) / f;
			}
			else {
				v = -(real32_t)((int32_t)(-v * f)) / f;
			}
			
			*s = v;
			s += step;
		}
	}
	else {

		int32_t index = 0;
		real32_t v = 0.0f;
		real32_t *d = s;

		while (n--) {
			
			v += *s;
			if (!(index % sampleStep)) {
				
				if (v >= 0.0f) {
					v = (real32_t)((int32_t)(v * f)) / f;
				}
				else {
					v = -(real32_t)((int32_t)(-v * f)) / f;
				}
				
				for (int32_t j = 0; j < sampleStep; j++) {
					*d = v / sampleStep;
					d += step;
				}
				v = 0.0f;
			}

			s += step;
			index++;
		}
	}
}
	
	

grain_err_t GrainAudioBuffer::changeSampleRate(int32_t sampleRate) noexcept {
	
	grain_err_t errCode = Grain::SUCCESS;


	try {
		
		if (!hasData())
			GRAIN_THROW(Grain::ERR_NO_DATA);

		if (ivDataType != GrainDataType::Real32)
			GRAIN_THROW(Grain::ERR_UNSUPPORTED_DATA_TYPE);

		if (sampleRate < 1)
			GRAIN_THROW(Grain::ERR_BAD_ARGS);

		if (ivSampleRate != sampleRate) {

			int32_t sampleCount = (real64_t)ivSampleCount / ivSampleRate * sampleRate;
			if (sampleCount > 1) {
				
				GrainAudioBuffer *buffer = new GrainAudioBuffer(ivChannelCount, sampleRate, GrainDataType::Real32, sampleCount, sampleRate < ivSampleRate);
				if (!buffer)
					GRAIN_THROW(Grain::ERR_MEM_CANT_ALLOCATE);
			
				for (int32_t channel = 0; channel < ivChannelCount; channel++) {

					GrainPos pos;
					
					if (sampleRate > ivSampleRate) {

						pos.setStep((real64_t)ivSampleRate / sampleRate);
						
						for (int32_t i = 0; i < sampleCount; i++) {
							real32_t value = getInterpolatedValue(channel, pos);
							buffer->setSample(channel, i, value);
							pos.stepForward();
						}
					}
					else {
						
						buffer->clearWeights();
						pos.setStep((real64_t)sampleRate / ivSampleRate);
						
						for (int32_t i = 0; i < ivSampleCount; i++) {
							real32_t value = getReal32(channel, i);
							buffer->addWeightedSample(channel, pos, value);
							pos.stepForward();
						}

						buffer->finishWeightedSamples(channel);
					}
				}


				free(ivData);
				ivData = buffer->ivData;
				buffer->ivData = nullptr;

				if (ivWeightsMode) {
					free(ivWeights);
					ivWeights = buffer->ivWeights;
					buffer->ivWeights = nullptr;
				}

				ivSampleRate = sampleRate;
				ivSampleCount = buffer->ivSampleCount;
				ivLastSampleIndex = buffer->ivLastSampleIndex;
				ivDataSize = buffer->ivDataSize;				

				delete buffer;
			}
			
		}
		
	}
	catch (grain_err_t excValue) {
		errCode = excValue;
	}

	
	return errCode;
}



/*
 *	Filter and Effects
 *
 ********************************************************************************/



void GrainAudioBuffer::distortChannel(int16_t channel, int32_t offset, int32_t length, real32_t coef) noexcept {
	
	if (hasChannel(channel) && clampOffsetAndLength(offset, length) > 0) {

		if (ivDataType == GrainDataType::Real32) {
			real32_t *s = getDataPtrReal32(channel, offset);
			int32_t sStep = getSampleStep();
			int32_t n = length;
			while (n--) {
				*s = tanhf(*s * coef) / coef;
				s += sStep;
			}
		}
	}
}



grain_err_t GrainAudioBuffer::applyFilter(GrainFilter *filter) noexcept {
	
	grain_err_t errCode = Grain::ERR_NONE;
	
	for (int16_t channel = 0; channel < ivChannelCount; channel++) {
		errCode = applyFilterToChannel(filter, channel);
		if (errCode)
			break;
	}
	
	return errCode;
}



grain_err_t GrainAudioBuffer::applyFilter(GrainFilter *filter, int32_t offset, int32_t length) noexcept {
	
	grain_err_t errCode = Grain::ERR_NONE;
	
	for (int16_t channel = 0; channel < ivChannelCount; channel++) {
		errCode = applyFilterToChannel(filter, channel, offset, length);
		if (errCode)
			break;
	}
	
	return errCode;
}



grain_err_t GrainAudioBuffer::applyFilterToChannel(GrainFilter *filter, int16_t channel) noexcept {
	return applyFilterToChannel(filter, channel, 0, ivSampleCount);
}



grain_err_t GrainAudioBuffer::applyFilterToChannel(GrainFilter *filter, int16_t channel, int32_t offset, int32_t length) noexcept {
	
	if (!filter)
		return Grain::ERR_NULL_DATA;
	
	if (!hasChannel(channel))
		return Grain::ERR_AUDIO_CHANNEL_OUT_OF_RANGE;
	
	if (!dataTypeIsReal32())
		return Grain::ERR_UNSUPPORTED_DATA_TYPE;

	if (!filter->isValid())
		return Grain::ERR_AUDIO_INVALID_FILTER;
	
	if (filter->getSampleRate() != ivSampleRate)
		return Grain::ERR_AUDIO_SAMPLE_RATE_MISMATCH;
	
	clampOffsetAndLength(offset, length);
	
	if (length > 0) {

		filter->reset();
		
		real32_t *s = getDataPtrReal32(channel, offset);
		int32_t sStep = getSampleStep();
		
		for (int32_t i = 0; i < length; i++) {
			*s = filter->processSample(*s);
			s += sStep;
		}
	}
	
	return Grain::SUCCESS;
}



grain_err_t GrainAudioBuffer::applyFilterFFT(const GrainPartials *filterPartials) noexcept {
	
	return applyFilterFFT(filterPartials, ivSampleCount);
}



grain_err_t GrainAudioBuffer::applyFilterFFT(const GrainPartials *filterPartials, int32_t length) noexcept {
	
	grain_err_t errCode = Grain::ERR_NONE;
	for (int16_t channel = 0; channel < getChannelCount(); channel++) {
		errCode = applyFilterFFTToChannel(filterPartials, channel, length);
		if (errCode)
			break;
	}
	
	return errCode;
}



grain_err_t GrainAudioBuffer::applyFilterFFTToChannel(const GrainPartials *filterPartials, int16_t channel) noexcept {
	
	return applyFilterFFTToChannel(filterPartials, channel, ivSampleCount);
}



grain_err_t GrainAudioBuffer::applyFilterFFTToChannel(const GrainPartials *filterPartials, int16_t channel, int32_t length) noexcept {
	
	grain_err_t errCode = Grain::ERR_NONE;
	
	try {
		GRAIN_CLAMP(length, 0, ivSampleCount);
		if (length < 1)
			return Grain::SUCCESS;
		
		int32_t lastSampleIndex = length - 1;
		
		if (!filterPartials)
			GRAIN_THROW(Grain::ERR_BAD_ARGS);
		
		if (!hasData())
			GRAIN_THROW(Grain::ERR_NO_DATA);
		
		if (!hasChannel(channel))
			GRAIN_THROW(Grain::ERR_BAD_ARGS);
		
		if (ivDataType != GrainDataType::Real32)
			GRAIN_THROW(Grain::ERR_UNSUPPORTED_DATA_TYPE);

		
		int32_t fftHalfResolution = filterPartials->getResolution();
		int32_t fftResolution = fftHalfResolution * 2;
		int32_t fftLogN = GrainFFT::logNFromResolution(fftResolution);
		
		if (fftLogN < 1)
			GRAIN_THROW(Grain::ERR_BAD_ARGS);

		
		if (!ivFFT) {
			if (ivFFT->getLogN() != fftLogN) {
				delete ivFFT;
			}
		}
		
		if (!ivFFT) {
			ivFFT = new GrainFFT(fftLogN);
			if (!ivFFT)
				GRAIN_THROW(Grain::ERR_FATAL);
		}
			

		int32_t sampleStep = getSampleStep();
		int32_t startIndex = 0;
		int32_t endIndex = fftResolution - 1;
		int32_t writeIndex = 0;
		int32_t loopIndex = 0;
		
		
		real32_t blockData[fftResolution];
		real32_t windowData[fftResolution];
		Grain::hanningWindow(fftResolution, windowData);
		
		real32_t partialsMem[GrainPartials::getMemLength(filterPartials->getResolution())];
		GrainPartials partialsBuffer(filterPartials->getResolution(), partialsMem);
		
		real32_t resultData[fftResolution * 2];
		GrainRingBuffer resultBuffer(fftResolution * 2, resultData);
		resultBuffer.clear();
		
		
		while (startIndex <= lastSampleIndex) {
			
			if (loopIndex >= 2) {
				int32_t endWriteIndex = Grain::clampedInt32(writeIndex + fftHalfResolution - 1, writeIndex, lastSampleIndex);
				int32_t readLength = endWriteIndex - writeIndex + 1;
				resultBuffer.read(readLength, sampleStep, getDataPtrReal32(channel, writeIndex));
				writeIndex += fftHalfResolution;
			}
			
			
			int32_t n = endIndex > lastSampleIndex ? fftResolution - (endIndex - lastSampleIndex) : fftResolution;
			GRAIN_CLAMP(n, 0, fftResolution);
			
			
			Grain::copyReal32(blockData, getDataPtrReal32(channel, startIndex), 1, sampleStep, n);
			if (n < fftResolution)
				Grain::clearReal32(&blockData[n], fftResolution - n);
			

			if (ivFFT->fft(blockData, &partialsBuffer))
				GRAIN_THROW(ERR_COMPUTATION_FAILED);
			
			partialsBuffer.mul(filterPartials);
			
			if (ivFFT->fftInv(&partialsBuffer, blockData))
				GRAIN_THROW(ERR_COMPUTATION_FAILED);
			
			real32_t *d = blockData;
			real32_t *w = windowData;
			for (int32_t i = 0; i < fftResolution; i++)
				*d++ *= *w++;

			n = endIndex > lastSampleIndex ? fftResolution - (endIndex - lastSampleIndex) : fftResolution;
			resultBuffer.add(blockData, fftResolution);
			resultBuffer.clear(fftHalfResolution);
			resultBuffer.shiftWritePos(-fftHalfResolution);
			
			startIndex += fftHalfResolution;
			endIndex += fftHalfResolution;
			
			loopIndex++;
		}
		
		int32_t readLength = lastSampleIndex - writeIndex + 1;
		resultBuffer.read(readLength, sampleStep, getDataPtrReal32(channel, writeIndex));
	}
	catch (grain_err_t excValue) {
		errCode = excValue;
	}
	catch (...) {
		errCode = Grain::ERR_UNKOWN;
	}
	
	
	return errCode;
}



grain_err_t GrainAudioBuffer::convolveChannel(int16_t srcChannel, const GrainAudioBuffer *impulse, int16_t impulseChannel, GrainAudioBuffer *desBuffer, int16_t desChannel, int32_t inLength) const noexcept {
	
	//	FIR convolution, can be used for reverb, speaker/microphone simulation etc.
	//	Overlap save method
	//
	//	TODO: GrainFFT_FIR as argument to avoid new/delete in every call!

	//	TODO: possible optimization
	//		vDSP_conv(Signal, SignalStride, Filter, FilterStride, Result, ResultStride, ResultLength, FilterLength);


	if (!impulse || !desBuffer)
		return Grain::ERR_NULL_DATA;
	
	if (desBuffer == this)
		return Grain::ERR_AUDIO_SAME_BUFFERS_NOT_ALLOWED;

	if (!hasChannel(srcChannel))
		return Grain::ERR_AUDIO_CHANNEL_OUT_OF_RANGE;

	if (!impulse->hasChannel(impulseChannel))
		return Grain::ERR_AUDIO_CHANNEL_OUT_OF_RANGE;

	if (!desBuffer->hasChannel(desChannel))
		return Grain::ERR_AUDIO_CHANNEL_OUT_OF_RANGE;

	if (impulse->getDataType() != GrainDataType::Int16 &&
		impulse->getDataType() != GrainDataType::Int32 &&
		impulse->getDataType() != GrainDataType::Real32)
		return Grain::ERR_UNSUPPORTED_DATA_TYPE;

	if (desBuffer->getDataType() != GrainDataType::Real32)
		return Grain::ERR_UNSUPPORTED_DATA_TYPE;


	int32_t originalLength = getSampleCount();
	if (inLength > 0 && inLength < originalLength)
		originalLength = inLength;

	int32_t impulseLength = impulse->getSampleCount();
	int32_t desLength = originalLength + impulseLength - 1;	// * 2;	// TODO: * 2 is for secure reasons, extra space

	grain_err_t errCode = desBuffer->growIfNeeded(desLength);
	if (errCode)
		return Grain::ERR_MEM_CANT_GROW;

	desBuffer->clearChannel(desChannel, 0, desLength);


	int32_t fOffs = 0;
	int32_t fRest = impulseLength;


	GrainFFT_FIR *fftFIR = new GrainFFT_FIR(GrainFFT::LOG_N_RES_16384);
	if (!fftFIR) {
		return Grain::ERR_FATAL;
	}
	if (!fftFIR->isValid()) {
		return Grain::ERR_FATAL;
	}
	
	
	int32_t filterWidth = fftFIR->getFilterLength();
	int32_t overlapWidth = fftFIR->getOverlapLength();
	int32_t signalWidth = fftFIR->getSignalLength();

	real32_t *filterSamples = fftFIR->getFilterSamplesPtr();
	real32_t *signalSamples = fftFIR->getSignalSamplesPtr();
	real32_t *convolvedSamples = fftFIR->getConvolvedSamplesPtr();

	
	int32_t loopIndex = 0;
	while (fRest > 0) {

		impulse->readSamples(impulseChannel, fOffs, filterWidth, filterSamples);

		fftFIR->setFilter();

		int32_t oOffs = -overlapWidth;
		int32_t oRest = originalLength + overlapWidth;

		while (oRest > 0) {

			int32_t n = originalLength - oOffs;
			GRAIN_CLAMP_MAX(n, signalWidth);
			readSamples(srcChannel, oOffs, n, signalSamples);
			if (n < signalWidth) {
				Grain::clearReal32(&signalSamples[n], signalWidth - n);
			}
			
			fftFIR->filter();

			desBuffer->writeSamples(desChannel, oOffs + overlapWidth + fOffs, filterWidth, &convolvedSamples[overlapWidth], GrainAudioCombineMode::Add);

			oOffs += filterWidth;
			oRest -= filterWidth;
		}

		fOffs += filterWidth;
		fRest -= filterWidth;
		
		loopIndex++;
		if (loopIndex > 1000)
			break;
	}
	

	delete fftFIR;
	
	return Grain::SUCCESS;
}



/*
 *	Generate
 *
 ********************************************************************************/


	
void GrainAudioBuffer::addWhiteNoise(int32_t offset, int32_t length, real32_t amount, real32_t threshold) noexcept {

	for (int16_t channel = 0; channel < ivChannelCount; channel++)
		addWhiteNoiseToChannel(channel, offset, length, amount, threshold);
}



void GrainAudioBuffer::addWhiteNoiseToChannel(int16_t channel, int32_t offset, int32_t length, real32_t amount, real32_t threshold) noexcept {

	if (!dataTypeIsReal32())	// TODO: Support other data types
		return;

	if (!hasChannel(channel))
		return;
	
	if (clampOffsetAndLength(offset, length) < 1)
		return;
	
	int32_t n = length;
	real32_t *s = getDataPtrReal32(channel, offset);
	int32_t sStep = getSampleStep();

	if (threshold < 1.0f) {
		while (n--) {
			if (Grain::random() > threshold)
				*s += Grain::randomBipolar() * amount;
			s += sStep;
		}
	}
	else {
		while (n--) {
			*s += Grain::randomBipolar() * amount;
			s += sStep;
		}
	}
}



void GrainAudioBuffer::generateSine(int16_t channel, int32_t offset, int32_t length, real32_t freq) noexcept {
	
	if (clampOffsetAndLength(offset, length) > 0 && freq > FLT_EPSILON) {

		real64_t t = 0.0;
		real64_t tStep = M_TAU / ivSampleRate * freq;

		int32_t lastIndex = offset + length - 1;
		for (int32_t i = offset; i <= lastIndex; i++) {
			setSample(channel, i, sin(t));
			t += tStep;
		}
	}
}



void GrainAudioBuffer::generateSweep(int16_t channel, int32_t offset, int32_t length, real32_t startFreq, real32_t endFreq) noexcept {

	if (length < 1)
		return;

	Grain::clampReal32(startFreq, 1.0f, 20000.0f - 1.0f);
	Grain::clampReal32(endFreq, startFreq + 1.0f, 20000.0f);

	real64_t startPitch = GrainAudio::pitchFromFreq(startFreq);
	real64_t endPitch = GrainAudio::pitchFromFreq(endFreq);

	int32_t requestedOffset = offset;
	int32_t requestedLength = length;
	if (clampOffsetAndLength(offset, length) < 1)
		return;
	
	real64_t pitch = startPitch;
	real64_t pitchStep = (real64_t)(endPitch - startPitch) / length;
	
	real64_t a = M_TAU / ivSampleRate;
	real64_t t = 0.0;

	if (requestedOffset < 0) {
		pitch += pitchStep * -requestedOffset;
	}

	real64_t lnRange = log(endFreq) - log(startFreq);

	int32_t lastIndex = offset + length - 1;
	for (int32_t i = offset; i <= lastIndex; i++) {

		real32_t f = exp(lnRange * 0.5 * (real64_t)(i - requestedOffset - requestedLength) / requestedLength);
		setSample(channel, i, sin(t) * f);

		real32_t freq = GrainAudio::freqFromPitch(pitch);
		pitch += pitchStep;
		t += a * freq;		
	}
}

	
	
/*
 *	File
 *
 ********************************************************************************/

#pragma mark -
#pragma mark AIFF file handling



grain_err_t GrainAudioBuffer::writeFile(const char *filePath) const noexcept {
	return writeFile(filePath, 0, -1);
}



grain_err_t GrainAudioBuffer::writeFile(const char *path, int32_t offset, int32_t length) const noexcept {

	if (ivSampleCount < 1)
		return Grain::ERR_NO_DATA;
	
	if (length < 1)
		length = getSampleCount();

	if (ivFileWriteSettings.ivFloatingPoint && ivFileWriteSettings.ivBitsPerSample != 32)
		return ERR_UNSUPPORTED_SETTINGS;

	grain_err_t errCode = Grain::ERR_NONE;
	GrainAudioFile *audioFile = nullptr;
	
	try {
   		audioFile = new GrainAudioFile(path, true);
		GRAIN_CHECK_MEM(audioFile);

		audioFile->openForWriting(this);
		audioFile->write(this, offset, length);
	}
	catch (grain_err_t excValue) {
		errCode = excValue;
	}
	catch (...) {
		errCode = Grain::ERR_UNKOWN;
	}

	
	if (audioFile) {
		audioFile->close();
		delete audioFile;
	}
	
	return errCode;
}



grain_err_t GrainAudioBuffer::readFromFile(const char *filePath) noexcept {

	GrainAudioFile *audioFile = nullptr;
	grain_err_t errCode = Grain::ERR_NONE;

	try {
		audioFile->openForReading();
		audioFile->scan();

		if (audioFile->getSampleCount() > 0) {

			grain_err_t errCode = _setUp(audioFile->getChannelCount(), audioFile->getSampleRate(), ivDataType, audioFile->getSampleCount());
			if (errCode)
				GRAIN_THROW(errCode);

			audioFile->read(this, 0, audioFile->getSampleCount());
			audioFile->close();
		}
	}
	catch (grain_err_t excValue) {
		errCode = excValue;
	}
	catch (...) {
		errCode = Grain::ERR_UNKOWN;
	}
	
	if (audioFile)
		delete audioFile;
	
	return errCode;
}



GrainAudioBuffer *GrainAudioBuffer::createFromFile(const char *filePath, GrainDataType dataType) noexcept {

	GrainAudioFile *audioFile = nullptr;
	GrainAudioBuffer *audioBuffer = nullptr;

	try {
		audioFile = new GrainAudioFile(filePath);
		GRAIN_CHECK_MEM(audioFile);
		
		audioFile->openForReading();
		audioFile->scan();

		if (audioFile->getSampleCount() > 0) {

			audioBuffer = new GrainAudioBuffer(audioFile->getChannelCount(), audioFile->getSampleRate(), dataType, audioFile->getSampleCount());
			GRAIN_CHECK_MEM(audioBuffer);
			
			audioFile->read(audioBuffer, 0, audioFile->getSampleCount());
			audioFile->close();
		}
	}
	catch (grain_err_t excValue) {
	}
	catch (...) {
	}


	if (audioFile)
		delete audioFile;

	return audioBuffer;
}



/*
 *	Bundle
 *
 ********************************************************************************/


GrainAudioBuffer *GrainAudioBuffer::createFromFrameworkBundle(const char *fileName, const char *type) noexcept {
	
	return GrainAudioBuffer::createFromBundle(GrainApp::getFrameworkBundle(), fileName, type);
}



GrainAudioBuffer *GrainAudioBuffer::createFromMainBundle(const char *fileName, const char *type) noexcept {
	
	return GrainAudioBuffer::createFromBundle([NSBundle mainBundle], fileName, type);
}



GrainAudioBuffer *GrainAudioBuffer::createFromBundle(NSBundle *bundle, const char *fileName, const char *type) noexcept {
	if (bundle == nil || !fileName || !type)
		return nullptr;
	
	NSString *filePath = [bundle pathForResource:[NSString stringWithUTF8String:fileName]
										  ofType:[NSString stringWithUTF8String:type]];
	return GrainAudioBuffer::createFromFile([filePath UTF8String], GrainDataType::Real32);
}

	
	
/*
 *	???
 *
 ********************************************************************************/


bool GrainAudioBuffer::getWaveformValues(int16_t channel, int32_t offset, int32_t length, int32_t valueslength, real32_t *outValues) const noexcept {

	if (!outValues)
		return false;

	Grain::clearReal32(outValues, valueslength);

	if (clampOffsetAndLength(offset, length) < 1)
		return false;
	
	real64_t realSamplesPerValue = (real64_t)length / valueslength;
	real64_t offs = 0.0;

	for (int32_t i = 0; i < valueslength; i++) {
		int32_t index0 = (int32_t)offs;

		offs += realSamplesPerValue;
		int32_t index1 = (int32_t)offs - 1;

		GRAIN_CLAMP(index0, 0, ivLastSampleIndex);
		GRAIN_CLAMP(index1, index0, ivLastSampleIndex);

		outValues[i] = getAbsAverageOfChannel(channel, index0, index1 - index0 + 1);
	}


	// Normalize

	Grain::normalizeReal32(outValues, valueslength);
	
	return true;
}



bool GrainAudioBuffer::getWaveformValues(int32_t offset, int32_t length, int32_t valueslength, real32_t *outValues) const noexcept {

	if (!outValues)
		return false;
	

	Grain::clearReal32(outValues, valueslength);

	if (clampOffsetAndLength(offset, length) < 1)
		return false;
	
	real64_t realSamplesPerValue = (real64_t)length / valueslength;
	
	for (int16_t channel = 0; channel < getChannelCount(); channel++) {
		real64_t offs = 0.0;
		
		for (int32_t i = 0; i < valueslength; i++) {
			int32_t index0 = (int32_t)offs;
			
			offs += realSamplesPerValue;
			int32_t index1 = (int32_t)offs - 1;

			GRAIN_CLAMP(index0, 0, ivLastSampleIndex);
			GRAIN_CLAMP(index1, index0, ivLastSampleIndex);
			
			outValues[i] += getAbsAverageOfChannel(channel, index0, index1 - index0 + 1);
		}
	}


	// Normalize

	Grain::normalizeReal32(outValues, valueslength);
	
	return true;
}



/*
 *	Region
 *
 ********************************************************************************/



GrainAudioRegion *GrainAudioBuffer::getRegionAtIndex(int32_t index) const noexcept {

	if (index < 0 || index >= ivRegionCount)
		return nullptr;

	int32_t i = 0;
	GrainAudioRegion *region = ivFirstRegion;
	while (region) {
		if (i == index)
			return region;
		i++;
		region = region->getNext();
	}

	return nullptr;
}



GrainAudioRegion *GrainAudioBuffer::addRegion(const char *name, int16_t channel, int32_t left, int32_t right) noexcept {

	GrainAudioRegion *region = new GrainAudioRegion(this, name, channel, left, right);
	if (!region)
		return nullptr;
	
	// Put the new region into the chain
	
	region->setNext(ivFirstRegion);
	ivFirstRegion = region;
	ivRegionCount++;
	ivRegionsMustSort = true;
	
	return region;
}



bool GrainAudioBuffer::removeRegion(GrainAudioRegion *region) noexcept {

	if (!region)
		return false;


	// Scan through the chain

	if (region == ivFirstRegion) {
		ivFirstRegion = region->getNext();
		ivRegionCount--;
		delete region;
		return true;
	}
	else {
		GrainAudioRegion *r = ivFirstRegion;
		while (r) {
			if (region == r->getNext()) {
				r->setNext(region->getNext());
				ivRegionCount--;
				delete region;
				return true;
			}
		}
	}

	return false;
}



int GrainAudioBuffer::_compareRegion(const void *regionPtr0, const void *regionPtr1) {
	GrainAudioRegion *region0 = *(GrainAudioRegion **)regionPtr0;
	GrainAudioRegion *region1 = *(GrainAudioRegion **)regionPtr1;
	
	int64_t pos0 = region0->getLeft();
	int64_t pos1 = region1->getLeft();
	
	if (pos0 > pos1) return 1;
	if (pos0 < pos1) return -1;

	return 0;
}




void GrainAudioBuffer::sortRegions() noexcept {
	if (!ivRegionsMustSort)
		return;

	int32_t n =  getRegionCount();
	if (n < 2)
		return;	// Nothing to sort
	
	GrainAudioRegion *regionPtrArray[n];

	int32_t index = 0;
	GrainAudioRegion *region = getFirstRegion();
	while (region) {
		regionPtrArray[index] = region;
		index++;
		region = region->getNext();
	}
	
	qsort((void *)regionPtrArray, n, sizeof(GrainAudioRegion *), GrainAudioBuffer::_compareRegion);
	
	ivFirstRegion = regionPtrArray[0];
	for (int32_t i = 1; i < n; i++)
		regionPtrArray[i - 1]->setNext(regionPtrArray[i]);
	regionPtrArray[n - 1]->setNext(nullptr);
	
	ivRegionsMustSort = false;
}



void GrainAudioBuffer::mustSortRegions() noexcept {
	ivRegionsMustSort = true;
}




/*
 *	GrainAudioRegion
 *
 ********************************************************************************/

#pragma mark -
#pragma mark GrainAudioRegion



GrainAudioRegion::GrainAudioRegion(GrainAudioBuffer *audioBuffer, const char *name, int16_t channel, int32_t left, int32_t right) noexcept {
	
	ivAudioBuffer = audioBuffer;
	ivName = name ? strdup(name) : nullptr;
	ivChannel = channel;
	setLeftAndRight(left, right);
	ivLocked = false;
	ivNext = nullptr;
}



GrainAudioRegion::~GrainAudioRegion() noexcept {
	
	free(ivName);
}

	
	
void GrainAudioRegion::writeLog(const char *name, int16_t indent, FILE *stream) const noexcept {
		
	GrainRefOb::writeLog(name ? name : "GrainAudioRegion", indent, stream);
		
	GrainLog log(stream, indent);
		
	log.str("ivName", ivName);
	log.int32("ivChannel", ivChannel);
	log.int32("ivLeft", ivLeft);
	log.int32("ivRight", ivRight);
	log.boolean("ivLocked", ivLocked);
	log.boolean("has next", ivNext);
}

	

int32_t GrainAudioRegion::getHandleColorIndex(bool selected) const noexcept {
	
	return COLOR_INDEX_NORMAL + selected + (int32_t)ivLocked * 2;
}



int32_t GrainAudioRegion::getDataSize() const noexcept {

	if (ivAudioBuffer)
		return getSampleCount() * ivAudioBuffer->getBytesPerSample() * ivAudioBuffer->getChannelCount();
	
	return 0;
}



int32_t GrainAudioRegion::getMonoDataSize() const noexcept {
	
	if (ivAudioBuffer)
		return getSampleCount() * ivAudioBuffer->getBytesPerSample();
	
	return 0;
}



const void *GrainAudioRegion::getDataPtr() const noexcept {

	if (ivAudioBuffer) {
		if (ivChannel < 0)
			return ivAudioBuffer->getDataPtr(0, ivLeft);
		else if (ivAudioBuffer->hasChannel(ivChannel))
			return ivAudioBuffer->getDataPtr(ivChannel, ivLeft);
	}
	
	return nullptr;
}



real32_t GrainAudioRegion::getFreq() const noexcept {
	if (!ivAudioBuffer)
		return 0.0f;
	
	int32_t sampleCount = getSampleCount();
	if (sampleCount > 0)
		return (real32_t)ivAudioBuffer->getSampleRate() / sampleCount;
	
	return 0.0f;
}



void GrainAudioRegion::setLeftAndRight(int32_t left, int32_t right) noexcept {

	if (ivAudioBuffer) {
		Grain::clampInt32(left, 0, ivAudioBuffer->getLastSampleIndex());
		Grain::clampInt32(right, 0, ivAudioBuffer->getLastSampleIndex());
	}
	
	ivLeft = GRAIN_MIN(left, right);
	ivRight = GRAIN_MAX(left, right);
	
	ivAudioBuffer->mustSortRegions();
}



void GrainAudioRegion::setLeft(int32_t left) noexcept {
	
	if (ivAudioBuffer)
		Grain::clampInt32(left, 0, ivAudioBuffer->getLastSampleIndex());
	
	ivLeft = left;
	if (ivLeft > ivRight)
		Grain::swapInt32(ivLeft, ivRight);
	
	ivAudioBuffer->mustSortRegions();
}



void GrainAudioRegion::setRight(int32_t right) noexcept {
	
	if (ivAudioBuffer)
		Grain::clampInt32(right, 0, ivAudioBuffer->getLastSampleIndex());
	
	ivRight = right;
	if (ivRight < ivLeft)
		Grain::swapInt32(ivLeft, ivRight);
	
	ivAudioBuffer->mustSortRegions();
}



void GrainAudioRegion::slipLeft() noexcept {

	int32_t n = getSampleCount();
	if (ivLeft - n < 0) {
		ivLeft = 0;
		ivRight = ivLeft + n - 1;
	}
	else {
		ivLeft -= n;
		ivRight -= n;
	}
	
	ivAudioBuffer->mustSortRegions();
}



void GrainAudioRegion::slipRight() noexcept {

	int32_t n = getSampleCount();
	if (ivRight + n > ivAudioBuffer->getLastSampleIndex()) {
		ivRight = ivAudioBuffer->getLastSampleIndex();
		ivLeft = ivRight - n + 1;
	}
	else {
		ivLeft += n;
		ivRight += n;
	}
	
	ivAudioBuffer->mustSortRegions();
}



GrainAudioBuffer *GrainAudioRegion::extractAudioBuffer() noexcept {
	
	return extractAudioBuffer(false, ivAudioBuffer->getDataType());
}



GrainAudioBuffer *GrainAudioRegion::extractAudioBuffer(bool mono, GrainDataType dataType) noexcept {

	//	Create an audio buffer based on the region
	//
	//	mono - If set to true, se result will be a mono buffer, else it will have the same number of channels as 'audioBuffer'
	//	dataType - The sample data type of resulting buffer
	//
	//	Returns a pointer to the extracted buffer or a nullptr, if an error occurred


	if (!ivAudioBuffer)
		return nullptr;
	
	int16_t channelCount = mono ? 1 : ivAudioBuffer->getChannelCount();
	GrainAudioBuffer *extractedAudioBuffer = new GrainAudioBuffer(channelCount, ivAudioBuffer->getSampleRate(), dataType, false, getSampleCount());
	
	if (!extractedAudioBuffer)
		return nullptr;
	
	extractedAudioBuffer->copySamples(ivAudioBuffer, this->getSampleCount(), this->getLeft(), 0);
	return extractedAudioBuffer;
}

