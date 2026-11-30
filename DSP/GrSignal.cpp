//
//  GrSignal.cpp
//  GrLib
//
//  Created by Roald Christesen on 20.03.14.
//

#include "GrString.h"
#include "GrSignal.h"
#include "GrAudio.h"
#include "GrPartials.h"
#include "GrSignalFile.h"
#include "GrLUT1.h"
#include "GrFFT.h"
#include "GrFilter.h"
#include "GrRingBuffer.h"

#include "GrTimeStamp.h"
#include "GrOSXUtils.h"
#include "GrApp.h"



//	TODO: implement ...
//	support INT8, INT16, INT32 bit and REAL32
//	mixdown - stereo to mono, multitrack to stereo ...
//	Goertzel algorithm



/*
 *	GrSignal
 *
 ********************************************************************************/


GrSignal::GrSignal(i32_t channelCount, i32_t sampleRate, GrDataType dataType, i32_t sampleCount, bool weightsMode) noexcept : GrRefOb() {
	
	_mErrCode = setUp(channelCount, sampleRate, dataType, sampleCount, weightsMode);
	if (_mErrCode == Gr::SUCCESS)
		clearAll();
}



GrSignal::GrSignal(i32_t channelCount, i32_t sampleRate, i32_t sampleCount) noexcept {
    
    _mErrCode = setUp(channelCount, sampleRate, GrDataType::Real32, sampleCount);
    if (_mErrCode == Gr::SUCCESS)
        clearAll();
}



GrSignal::GrSignal(i32_t sampleRate, i32_t sampleCount) noexcept {
	
	_mErrCode = setUp(1, sampleRate, GrDataType::Real32, sampleCount);
	if (_mErrCode == Gr::SUCCESS)
		clearAll();
}




GrSignal::GrSignal(const GrSignal *signal) noexcept : GrRefOb() {
	
	if (signal) {
		_mErrCode = setUp(signal->mChannelCount, signal->mSampleRate, signal->mDataType, signal->mSampleCount, signal->mWeightsMode);
		if (_mErrCode == Gr::SUCCESS) {
			copySamples(signal, signal->length(), 0, 0);
			if (mWeightsMode) {
				clearWeights();
			}
		}
	}
	else
		_mErrCode = Gr::ERR_NULL_DATA;
}



GrSignal::~GrSignal() noexcept {
	
	GrSignalRegion *region = _mFirstRegion;

	while (region) {
		GrSignalRegion *next = region->next();
		delete region;
		region = next;
	}

	free(_mData);
	free(_mWeights);
	
	delete _mFFT;
}



void GrSignal::print(FILE *stream) const {
    
    fprintf(stream, "GrSignal\n");

    fprintf(stream, "  mChannelCount: %d\n", mChannelCount);
    fprintf(stream, "  mSampleRate: %d\n", mSampleRate);
    fprintf(stream, "  mDataType: %s\n", Gr::dataTypeName(mDataType));
    fprintf(stream, "  mSampleCount: %d\n", mSampleCount);
    fprintf(stream, "  hasData: %s\n", Gr::toBoolStr(hasData()));
    fprintf(stream, "  mWeightsMode: %s\n", Gr::toBoolStr(mWeightsMode));
    fprintf(stream, "  _mRegionCount: %d\n", _mRegionCount);
    fprintf(stream, "  hasFFT: %s\n", Gr::toBoolStr(_mFFT != nullptr));

    fprintf(stream, "  _mErrCode: %d\n", _mErrCode);
}



gr_err_t GrSignal::setUp(i32_t channelCount, i32_t sampleRate, GrDataType dataType, i32_t sampleCount, bool weightsMode) noexcept {

	gr_err_t errCode = Gr::ERR_NONE;

	try {
        if (channelCount <= 0 || channelCount > MAX_CHANNEL_COUNT) {
            Gr::exc(ERR_UNSUPPORTED_CHANNEL_COUNT);
        }

        Gr::exc(sampleRate < 1, ERR_UNSUPPORTED_SAMPLE_RATE);

		switch (dataType) {
			case GrDataType::Int8: _mBitsPerSample = 8; break;
			case GrDataType::Int16: _mBitsPerSample = 16; break;
			case GrDataType::Int32: _mBitsPerSample = 32; break;
			case GrDataType::Real32: _mBitsPerSample = 32; break;

			default:
                Gr::exc(ERR_UNSUPPORTED_DATA_TYPE);
		}
		
		_mBytesPerSample = _mBitsPerSample / 8;
		
		
		// Set new parameters
		
		mChannelCount = channelCount;
		mSampleRate = sampleRate;
		mDataType = dataType;
		mSampleCount = sampleCount;
		_mLastSampleIndex = sampleCount - 1;
		mWeightsMode = weightsMode;
		
		
		// (Re-)allocate memory
		
		if (sampleCount > 0) {

            size_t newDataSize = (size_t)(sampleCount * channelCount * Gr::dataTypeSize(dataType));
			if (newDataSize != _mDataSize) {
				void *newData = (void *)realloc(_mData, newDataSize);
                Gr::exc(!newData, Gr::ERR_MEM_CANT_ALLOCATE);
				
				_mData = newData;
				_mDataSize = newDataSize;
			}

			
			if (mWeightsMode) {
				size_t newWeightsSize = (size_t)(sampleCount * sizeof(r32_t));
				if (newWeightsSize != _mWeightsSize) {
					r32_t *newWeights = (r32_t *)realloc(_mWeights, newWeightsSize);
                    Gr::exc(!newWeights, Gr::ERR_MEM_CANT_ALLOCATE);
						
					_mWeights = newWeights;
					_mWeightsSize = newWeightsSize;
				}
			}
		}
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}
	
	return errCode;
}



GrSignal *GrSignal::checkSetup(GrSignal *signal, i32_t channelCount, i32_t sampleRate, GrDataType dataType, i32_t sampleCount, bool weightsMode) noexcept {

	if (signal == nullptr) {
        signal = new GrSignal(channelCount, sampleRate, dataType, sampleCount, weightsMode);
	}
    else {
        signal->setUp(channelCount, sampleRate, dataType, sampleCount, weightsMode);
    }

    return signal;
}



void GrSignal::freeMem() noexcept {
	
	free(_mData);
	free(_mWeights);
	_mData = nullptr;
	_mWeights = nullptr;
}



gr_err_t GrSignal::growIfNeeded(i32_t sampleCount) noexcept {

	if (sampleCount > mSampleCount)
		return setUp(mChannelCount, mSampleRate, mDataType, sampleCount);
	
	return Gr::SUCCESS;
}



GrSignal *GrSignal::copy(i32_t offset, i32_t length, bool weightsMode) noexcept {

	if (clampOffsetAndLength(offset, length) < 1)
		return nullptr;
	
	// Create a signal with same sample rate, data type ...
	
	GrSignal *signal = new GrSignal(mChannelCount, mSampleRate, mDataType, weightsMode, length);
	if (signal) {
		signal->copySamples(this, length, offset, 0);
	}

	return signal;
}



/*
 *	Get
 *
 ********************************************************************************/


/**
 *  @brief Gets the duration in seconds.
 *
 *  @return The duration of the signal in seconds. If the sample rate is not positive, -1 is returned.
 */
r32_t GrSignal::duration() const noexcept {

	if (mSampleRate > 0)
		return (r32_t)mSampleCount / mSampleRate;

	return -1;
}



/**
 *  @brief Retrieves a pointer to the sample data.
 *
 *  This function returns a pointer to the data at the specified channel and index. It performs validation checks
 *  to ensure that the data pointer is valid, the channel and index are within valid ranges, and the index is not
 *  greater than the last sample index.
 *
 *  @param channel The channel index for which to retrieve the data pointer.
 *  @param index The index of the data sample for which to retrieve the data pointer.
 *  @return A pointer to the data at the specified channel and index. If any of the validation checks fail, nullptr is returned.
 */
void *GrSignal::dataPtr(i32_t channel, i32_t index) const noexcept {

	if (!_mData || channel < 0 || channel >= mChannelCount || index < 0 || index > _mLastSampleIndex)
		return nullptr;
	
	i32_t dataIndex = ((i32_t)index * mChannelCount + channel) * _mBytesPerSample;
	return &((i8_t *)_mData)[dataIndex];
}



/**
 *  @brief Retrieves a pointer to the sample data for accessing signed 8-bit integers.
 *
 *  @param channel The channel index for which to retrieve the data pointer.
 *  @param index The index of the data sample for which to retrieve the data pointer.
 *  @return A pointer to the data at the specified channel and index, interpreted as signed 8-bit integers. If any of the validation checks fail or the data pointer is nullptr, nullptr is returned.
 */
i8_t *GrSignal::dataPtrInt8(i32_t channel, i32_t index) const noexcept {

	return (i8_t *)dataPtr(channel, index);
}



/**
 *  @brief Retrieves a pointer to the sample data for accessing signed 16-bit integers.
 *
 *  @param channel The channel index for which to retrieve the data pointer.
 *  @param index The index of the data sample for which to retrieve the data pointer.
 *  @return A pointer to the data at the specified channel and index, interpreted as signed 16-bit integers. If any of the validation checks fail or the data pointer is nullptr, nullptr is returned.
 */
i16_t *GrSignal::dataPtrInt16(i32_t channel, i32_t index) const noexcept {

	return (i16_t *)dataPtr(channel, index);
}



/**
 *  @brief Retrieves a pointer to the sample data for accessing signed 32-bit integers.
 *
 *  @param channel The channel index for which to retrieve the data pointer.
 *  @param index The index of the data sample for which to retrieve the data pointer.
 *  @return A pointer to the data at the specified channel and index, interpreted as signed 32-bit integers. If any of the validation checks fail or the data pointer is nullptr, nullptr is returned.
 */
i32_t *GrSignal::dataPtrInt32(i32_t channel, i32_t index) const noexcept {
	
	return (i32_t *)dataPtr(channel, index);
}



/**
 *  @brief Retrieves a pointer to the sample data for accessing 32-bit floats.
 *
 *  @param channel The channel index for which to retrieve the data pointer.
 *  @param index The index of the data sample for which to retrieve the data pointer.
 *  @return A pointer to the data at the specified channel and index, interpreted as 32-bit floats. If any of the validation checks fail or the data pointer is nullptr, nullptr is returned.
 */
r32_t *GrSignal::dataPtrReal32(i32_t channel, i32_t index) const noexcept {
	
	return (r32_t *)dataPtr(channel, index);
}



void GrSignal::setFileWriteSettings(GrSignalFileType fileType, i32_t bitsPerSample, bool floatingPoint) noexcept {

	mFileWriteSettings.mFileType = fileType;
	mFileWriteSettings.mBitsPerSample = bitsPerSample;
	mFileWriteSettings.mFloatingPoint = floatingPoint;
}



/*
 *	Information about the signal
 *
 ********************************************************************************/


/**
 *  @brief Checks if the signal uses 32-bit floats and a specified channel exists.
 *
 *  @param channel The channel index to check.
 *  @return true if signal uses 32-bit floats and the specified channel exists; otherwise, false.
 */
bool GrSignal::canAccessReal32InChannel(i32_t channel) const noexcept {
	
	return _mData && mDataType == GrDataType::Real32 && hasChannelAndData(channel);
}



bool GrSignal::canAccessReal32InChannelByMask(u32_t channelMask) const noexcept {
	
	if (!hasData() || mDataType != GrDataType::Real32)
		return false;
	
	for (i32_t channel = 0; channel < MAX_CHANNEL_COUNT; channel++) {
		if (channelMask & (0x1 << channel)) {
			if (!hasChannelAndData(channel))
				return false;
		}
	}
	
	return true;
}



bool GrSignal::sameSettings(const GrSignal *signal) const noexcept {

	return
		signal &&
		signal->mChannelCount == mChannelCount &&
		signal->mSampleRate == mSampleRate &&
		signal->mDataType == mDataType;
}



r32_t GrSignal::absMax() const noexcept {

	//	Returns the absolute maximum value of all samples in all channels.
	
	if (!hasData())
		return 0;
	
	i32_t n = allChannelSampleCount();
	if (n < 1)
		return 0;

	r32_t max = 0;
	i32_t i = n;	// Counter for while loop

	if (dataTypeIsInt8()) {
		i8_t m = 0;
		i8_t *s = dataPtrInt8();
		while (i--) {
			i8_t v = *s < 0 ? -*s : *s;
			if (v > m)
				m = v;
			s++;
		}
		
		max = (r32_t)m / INT8_MAX;
	}
	else if (dataTypeIsInt16()) {
		i16_t m = 0;
		i16_t *s = dataPtrInt16();
		while (i--) {
			i16_t v = *s < 0 ? -*s : *s;
			if (v > m)
				m = v;
			s++;
		}
		
		max = (r32_t)m / INT16_MAX;
	}
	else if (dataTypeIsInt32()) {
		i32_t m = 0;
		i32_t *s = dataPtrInt32();
		while (i--) {
			i32_t v = *s < 0 ? -*s : *s;
			if (v > m)
				m = v;
			s++;
		}
		
		max = (r32_t)m / INT32_MAX;
	}
	else if (dataTypeIsReal32()) {
		r32_t *s = dataPtrReal32();
		while (i--) {
			r32_t v = std::fabsf(*s);
			if (v > max)
				max = v;
			s++;
		}
	}
	
	return max;
}



r32_t GrSignal::absMax(i32_t offset, i32_t length) const noexcept {
	
	r32_t max = 0;
	for (i32_t channel = 0; channel < mChannelCount; channel++) {
		r32_t channelMax = absMaxOfChannel(channel, offset, length);
		if (channelMax > max)
			max = channelMax;
	}
	
	return max;
}



r32_t GrSignal::absMaxOfChannel(i32_t channel) const noexcept {

	//	Returns the absolute maximum value of all samples in 'channel'
	//	or 0, if 'channel' does not exist.

	return GrSignal::absMaxOfChannel(channel, 0, _mLastSampleIndex);
}



r32_t GrSignal::absMaxOfChannel(i32_t channel, i32_t offset, i32_t length) const noexcept {

	if (!hasChannelAndData(channel))
		return 0;

	if (clampOffsetAndLength(offset, length) < 1)
		return 0;
	
	r32_t max = 0;
	i32_t i = length;		// Counter for while loop
	
	i32_t sStep = sampleStep();
	if (dataTypeIsInt8()) {
		i8_t m = 0;
		i8_t *s = dataPtrInt8(channel, offset);
		while (i--) {
			i8_t v = *s < 0 ? -*s : *s;
			if (v > m)
				m = v;
			s += sStep;
		}
		
		max = (r32_t)m / INT8_MAX;
	}
	else if (dataTypeIsInt16()) {
		i16_t m = 0;
		i16_t *s = dataPtrInt16(channel, offset);
		while (i--) {
			i16_t v = *s < 0 ? -*s : *s;
			if (v > m)
				m = v;
			s += sStep;
		}
		
		max = (r32_t)m / INT16_MAX;
	}
	else if (dataTypeIsInt32()) {
		i32_t m = 0;
		i32_t *s = dataPtrInt32(channel, offset);
		while (i--) {
			i32_t v = *s < 0 ? -*s : *s;
			if (v > m)
				m = v;
			s += sStep;
		}
		
		max = (r32_t)m / INT32_MAX;
	}
	else if (dataTypeIsReal32()) {
		r32_t m = 0;
		r32_t *s = dataPtrReal32(channel, offset);
		while (i--) {
			r32_t v = *s < 0 ? -*s : *s;
			if (v > m)
				m = v;
			s += sStep;
		}
		
		max = m;
	}
	
	return max;
}



r32_t GrSignal::average() const noexcept {

	r64_t sum = 0.0;
	for (i32_t channel = 0; channel < mChannelCount; channel++) {
		sum += averageOfChannel(channel);
	}
	
	if (mChannelCount > 0)
		sum /= mChannelCount;
	
	return sum;
}



r32_t GrSignal::average(i32_t offset, i32_t length) const noexcept {

	r64_t sum = 0.0;
	for (i32_t channel = 0; channel < mChannelCount; channel++) {
		sum += averageOfChannel(channel, offset, length);
	}
	
	if (mChannelCount > 0)
		sum /= mChannelCount;
	
	return sum;
}



r32_t GrSignal::averageOfChannel(i32_t channel) const noexcept {
	return averageOfChannel(channel, 0, mSampleCount);
}



r32_t GrSignal::averageOfChannel(i32_t channel, i32_t offset, i32_t length) const noexcept {

	if (!hasChannelAndData(channel))
		return 0;

	if (clampOffsetAndLength(offset, length) < 1)
		return 0;
	
	r64_t sum = 0.0;
	i32_t i = length;	// Counter for while loop
	
	i32_t sStep = sampleStep();
	if (dataTypeIsInt8()) {
		i8_t *s = dataPtrInt8(channel, offset);
		while (i--) {
			sum += (r64_t)(*s) / INT8_MAX;
			s += sStep;
		}
	}
	else if (dataTypeIsInt16()) {
		i16_t *s = dataPtrInt16(channel, offset);
		while (i--) {
			sum += (r64_t)(*s) / INT16_MAX;
			s += sStep;
		}
	}
	else if (dataTypeIsInt32()) {
		i32_t *s = dataPtrInt32(channel, offset);
		while (i--) {
			sum += (r64_t)(*s) / INT32_MAX;
			s += sStep;
		}
	}
	else if (dataTypeIsReal32()) {
		r32_t *s = dataPtrReal32(channel, offset);
		while (i--) {
			sum += *s;
			s += sStep;
		}
	}
	
	return sum / length;
}



r32_t GrSignal::absAverage() const noexcept {
	
	r64_t sum = 0.0;
	for (i32_t channel = 0; channel < mChannelCount; channel++) {
		sum += absAverageOfChannel(channel);
	}
	
	if (mChannelCount > 0)
		sum /= mChannelCount;
	
	return sum;
}



r32_t GrSignal::absAverage(i32_t offset, i32_t length) const noexcept {
	
	r64_t sum = 0.0;
	for (i32_t channel = 0; channel < mChannelCount; channel++) {
		sum += absAverageOfChannel(channel, offset, length);
	}
	
	if (mChannelCount > 0)
		sum /= mChannelCount;
	
	return sum;
}



r32_t GrSignal::absAverageOfChannel(i32_t channel) const noexcept {
	return absAverageOfChannel(channel, 0, mSampleCount);
}



r32_t GrSignal::absAverageOfChannel(i32_t channel, i32_t offset, i32_t length) const noexcept {
	
	if (!hasChannelAndData(channel))
		return 0;
	
	if (clampOffsetAndLength(offset, length) < 1)
		return 0;
	
	
	r64_t sum = 0.0;
	i32_t i = length;	// Counter for while loop
	
	i32_t sStep = sampleStep();
	if (dataTypeIsInt8()) {
		i8_t *s = dataPtrInt8(channel, offset);
		while (i--) {
			i8_t v = *s < 0 ? -*s : *s;
			sum += (r64_t)v / INT8_MAX;
			s += sStep;
		}
	}
	else if (dataTypeIsInt16()) {
		i16_t *s = dataPtrInt16(channel, offset);
		while (i--) {
			i16_t v = *s < 0 ? -*s : *s;
			sum += (r64_t)v / INT16_MAX;
			s += sStep;
		}
	}
	else if (dataTypeIsInt32()) {
		i32_t *s = dataPtrInt32(channel, offset);
		while (i--) {
			i32_t v = *s < 0 ? -*s : *s;
			sum += (r64_t)v / INT32_MAX;
			s += sStep;
		}
	}
	else if (dataTypeIsReal32()) {
		r32_t *s = dataPtrReal32(channel, offset);
		while (i--) {
			r32_t v = *s < 0 ? -*s : *s;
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


/**
 *  @brief Calculates the number of samples needed for a specific duration.
 *
 *  This function calculates the number of samples required to achieve a given duration in milliseconds.
 *
 *  @param[in] millisecond The duration in milliseconds.
 *  @return The number of samples needed to achieve the specified duration.
 */
i32_t GrSignal::samplesNeededForMilliseconds(i64_t millisecond) const noexcept {
	
	return millisecond < 0 ? 0 : (i32_t)((i64_t)mSampleRate * millisecond / 1000);
}



/**
 *  @brief Calculates the number of samples needed for a specific duration.
 *
 *  This function calculates the number of samples required to achieve a given duration in seconds.
 *
 *  @param[in] seconds The duration in seconds.
 *  @return The number of samples needed to achieve the specified duration.
 */
i32_t GrSignal::samplesNeededForSeconds(r32_t seconds) const noexcept {
	
	return seconds <= 0 ? 0 : (i32_t)std::round((r64_t)mSampleRate * seconds);
}



/**
 *  @brief Calculates the number of samples needed for a music note.
 *
 *  This function calculates the number of samples required to represent a music note based on the beats per minute (bpm) and note length.
 *
 *  @param[in] bpm The beats per minute.
 *  @param[in] length The length of the note. A value of 1 represents a whole note, 0.5 represents a half note, and so on.
 *  @return The number of samples needed to represent the given music note.
 */
i32_t GrSignal::samplesNeededForNote(r32_t bpm, r32_t length) const noexcept {
	
	return samplesNeededForSeconds(60.0f / bpm * length);
}


	
/**
 *  @brief Clamps the offset and length to define a valid range of samples.
 *
 *  This function ensures that the offset and length parameters define a valid range of samples. If necessary, it adjusts the values to fit within the valid range.
 *
 *  @param[in,out] offset The index of the first sample in the range. It may be modified to fit within the valid range.
 *  @param[in,out] length The number of samples in the range. It may be adjusted to fit within the valid range.
 *  @return The number of samples in the clamped range after any necessary adjustments.
 */
i32_t GrSignal::clampOffsetAndLength(i32_t &offset, i32_t &length) const noexcept {

	i32_t endIndex = offset + length - 1;
	i32_t n = clampStartEndIndex(offset, endIndex);
	if (n < 1)
		n = 0;
	length = n;
	return n;
}


	
/**
 *  @brief Clamps the start and end indices to define a valid range of samples.
 *
 *  This function ensures that the start and end indices define a valid range of samples. If necessary, it adjusts the values to fit within the valid range.
 *
 *  @param[in,out] startIndex The start index of the range. It may be modified to fit within the valid range.
 *  @param[in,out] endIndex The end index of the range. It may be adjusted to fit within the valid range.
 *  @return The number of samples in the clamped range after any necessary adjustments.
 */
i32_t GrSignal::clampStartEndIndex(i32_t &startIndex, i32_t &endIndex) const noexcept {
		
	i32_t n = 0;
	if (startIndex <= endIndex && startIndex <= _mLastSampleIndex && endIndex >= 0) {
		GR_CLAMP(startIndex, 0, _mLastSampleIndex);
		GR_CLAMP(endIndex, startIndex, _mLastSampleIndex);
		n = endIndex - startIndex + 1;
	}
	
	return n;
}

	

/**
 *  @brief Converts an index to a valid ring buffer index.
 *
 *  This function takes an index and converts it to ensure that it always points to valid data within the audio buffer.
 *
 *  @param[in] index The index to be converted.
 *  @return The converted index, which is always greater than or equal to 0 and less than the number of samples in the audio buffer.
 */
i32_t GrSignal::ringBufferIndex(i32_t index) const noexcept {

	return index >= 0 ? index % mSampleCount : (mSampleCount - 1) + ((index + 1) % mSampleCount);
}



i32_t GrSignal::silentFrom(r32_t threshold) noexcept {

    i32_t index = lastSampleIndex();
    
    if (mDataType == GrDataType::Real32) {

        i32_t sampleStep = this->sampleStep();
        for (i32_t channelIndex = 0; channelIndex < mChannelCount; channelIndex++) {
            r32_t *s = dataPtrReal32(channelIndex, lastSampleIndex());
            for (i32_t i = lastSampleIndex(); i > 0; i--) {
                if (*s > threshold) {
                    if (i < index)
                        index = i;
                    break;
                }

                s -= sampleStep;
            }
        }
    }

    // TODO: Implement other data types
    
    return index;
}



i32_t GrSignal::silentTo(r32_t threshold) noexcept {

    i32_t index = 0;
    
    if (mDataType == GrDataType::Real32) {

        i32_t sampleStep = this->sampleStep();
        for (i32_t channelIndex = 0; channelIndex < mChannelCount; channelIndex++) {
            r32_t *s = dataPtrReal32(channelIndex);
            for (i32_t i = lastSampleIndex(); i > 0; i--) {
                if (*s > threshold) {
                    if (i > index)
                        index = i;
                    break;
                }

                s += sampleStep;
            }
        }
    }

    // TODO: Implement other data types

    return index;
}

	
	
/*
 *	Sample access
 *
 ********************************************************************************/


i8_t GrSignal::sampleInt8(i32_t channel, i32_t index) const noexcept {

	if (_mData && index >= 0 && index <= _mLastSampleIndex && channel >= 0 && channel < mChannelCount) {
		i32_t i = index * mChannelCount + channel;
		switch (mDataType) {
			case GrDataType::Int8: return (i8_t)((i8_t *)_mData)[i];
			case GrDataType::Int16: return (i8_t)(((i16_t *)_mData)[i] / 256);
			case GrDataType::Int32: return (i8_t)(((i32_t *)_mData)[i] / 16777216);
			case GrDataType::Real32: return (i8_t)(((r32_t *)_mData)[i] * 127);
			default: break;
		}
	}
	
	return 0;
}

	
	
i16_t GrSignal::sampleInt16(i32_t channel, i32_t index) const noexcept {
		
	if (_mData && index >= 0 && index <= _mLastSampleIndex && channel >= 0 && channel < mChannelCount) {
		i32_t i = index * mChannelCount + channel;
		switch (mDataType) {
			case GrDataType::Int8: return (i16_t)(((i8_t *)_mData)[i] * 256);
			case GrDataType::Int16: return (i16_t)((i16_t *)_mData)[i];
			case GrDataType::Int32: return (i16_t)(((i32_t *)_mData)[i] / 65536);
			case GrDataType::Real32: return (i16_t)(((r32_t *)_mData)[i] * GR_MAX_I16);
			default: break;
		}
	}

	return 0;
}
	
	
	
i32_t GrSignal::sampleInt32(i32_t channel, i32_t index) const noexcept {
		
	if (_mData && index >= 0 && index <= _mLastSampleIndex && channel >= 0 && channel < mChannelCount) {
		i32_t i = index * mChannelCount + channel;
		switch (mDataType) {
			case GrDataType::Int8: return (i32_t)(((i8_t *)_mData)[i] * 16777216);
			case GrDataType::Int16: return (i32_t)(((i16_t *)_mData)[i] * 65536);
			case GrDataType::Int32: return (i32_t)((i32_t *)_mData)[i];
			case GrDataType::Real32: return (i32_t)(((r32_t *)_mData)[i] * GR_MAX_I32);
			default: break;
		}
	}

	return 0;
}



r32_t GrSignal::sampleReal32(i32_t channel, i32_t index) const noexcept {
		
	if (_mData && index >= 0 && index <= _mLastSampleIndex && channel >= 0 && channel < mChannelCount) {
		i32_t i = index * mChannelCount + channel;
		switch (mDataType) {
			case GrDataType::Int8: return (r32_t)((i8_t *)_mData)[i] * 127;
			case GrDataType::Int16: return (r32_t)((i16_t *)_mData)[i] * GR_MAX_I16;
			case GrDataType::Int32: return (r32_t)((i32_t *)_mData)[i] * GR_MAX_I32;
			case GrDataType::Real32: return (r32_t)((r32_t *)_mData)[i];
			default: break;
		}
	}

	return 0;
}



void GrSignal::setSampleInt8(i32_t channel, i32_t index, i8_t value) noexcept {
		
	if (_mData && index >= 0 && index <= _mLastSampleIndex && channel >= 0 && channel < mChannelCount) {
		i32_t i = index * mChannelCount + channel;
		switch (mDataType) {
			case GrDataType::Int8: ((i8_t *)_mData)[i] = value; break;
			case GrDataType::Int16: ((i16_t *)_mData)[i] = value * 256; break;
			case GrDataType::Int32: ((i32_t *)_mData)[i] = value * 16777216; break;
			case GrDataType::Real32: ((r32_t *)_mData)[i] = value / 127; break;
			default: break;
		}
	}
}



void GrSignal::setSampleInt16(i32_t channel, i32_t index, i16_t value) noexcept {
		
	if (_mData && index >= 0 && index <= _mLastSampleIndex && channel >= 0 && channel < mChannelCount) {
		i32_t i = index * mChannelCount + channel;
		switch (mDataType) {
			case GrDataType::Int8: ((i8_t *)_mData)[i] = value / 256; break;
			case GrDataType::Int16: ((i16_t *)_mData)[i] = value; break;
			case GrDataType::Int32: ((i32_t *)_mData)[i] = value * 65536; break;
			case GrDataType::Real32: ((r32_t *)_mData)[i] = value / GR_MAX_I16; break;
			default: break;
		}
	}
}



void GrSignal::setSampleInt32(i32_t channel, i32_t index, i32_t value) noexcept {
		
	if (_mData && index >= 0 && index <= _mLastSampleIndex && channel >= 0 && channel < mChannelCount) {
		i32_t i = index * mChannelCount + channel;
		switch (mDataType) {
			case GrDataType::Int8: ((i8_t *)_mData)[i] = value / 16777216; break;
			case GrDataType::Int16: ((i16_t *)_mData)[i] = value / 65536; break;
			case GrDataType::Int32: ((i32_t *)_mData)[i] = value; break;
			case GrDataType::Real32: ((r32_t *)_mData)[i] = value / GR_MAX_I32; break;
			default: break;
		}
	}
}



void GrSignal::setSampleReal32(i32_t channel, i32_t index, r32_t value) noexcept {
		
	if (_mData && index >= 0 && index <= _mLastSampleIndex && channel >= 0 && channel < mChannelCount) {
		i32_t i = index * mChannelCount + channel;
		switch (mDataType) {
			case GrDataType::Int8: ((i8_t *)_mData)[i] = value * 127; break;
			case GrDataType::Int16: ((i16_t *)_mData)[i] = value * GR_MAX_I16; break;
			case GrDataType::Int32: ((i32_t *)_mData)[i] = value * GR_MAX_I32; break;
			case GrDataType::Real32: ((r32_t *)_mData)[i] = value; break;
			default: break;
		}
	}
}



r32_t GrSignal::ringBufferSample(i32_t channel, i32_t index) const noexcept {
		
	return sampleReal32(channel, ringBufferIndex(index));
}



void GrSignal::setSample(i32_t channel, i32_t index, r32_t value) noexcept {

	if (mDataType == GrDataType::Real32 && _mData &&
		channel >= 0 && channel < mChannelCount &&
		index >= 0 && index <= _mLastSampleIndex)
		((r32_t *)_mData)[index * mChannelCount + channel] = value;
}



void GrSignal::addSample(i32_t channel, i32_t index, r32_t value) noexcept {

	if (mDataType == GrDataType::Real32 && _mData &&
		channel >= 0 && channel < mChannelCount &&
		index >= 0 && index <= _mLastSampleIndex) {
		((r32_t *)_mData)[index * mChannelCount + channel] += value;
	}
}
	
	
	
void GrSignal::addSample(i32_t channel, const GrPos &samplePos, r32_t value) noexcept {

	if (mDataType == GrDataType::Real32 && _mData &&
		channel >= 0 && channel < mChannelCount) {
		i32_t index = samplePos.mI;

		r32_t v2 = samplePos.mF * value;
		r32_t v1 = value - value;
		r32_t *d = &((r32_t *)_mData)[index * mChannelCount + channel];

		if (index >= 0 && index <= _mLastSampleIndex)
			*d++ += v1;
		index++;
		if (index >= 0 && index <= _mLastSampleIndex)
			*d += v2;
	}
}

	
	
void GrSignal::addSampleAtTime(i32_t channel, r64_t time, r32_t value) noexcept {

	r64_t realIndex = time * mSampleRate;
	i32_t index = (i32_t)realIndex;
	r64_t f = 1.0 - (realIndex - index);
	
	addSample(channel, index, f * value);
	addSample(channel, index + 1, (1.0 - f) * value);
}



void GrSignal::setRingBufferSample(i32_t channel, i32_t index, r32_t value) noexcept {
	
	setSample(channel, ringBufferIndex(index), value);
}



r32_t GrSignal::sampleInterpolated(i32_t channel, const GrPos &samplePos) const noexcept {
		
	i32_t si0 = samplePos.mI;
	i32_t si1 = si0 + 1;
		
	r32_t f1 = samplePos.mF;
	r32_t f0 = 1.0f - f1;
		
	r32_t v0 = sampleReal32(channel, si0);
	r32_t v1 = sampleReal32(channel, si1);
		
	return v0 * f0 + v1 * f1;
}



r32_t GrSignal::setRingBufferSampleInterpolated(i32_t channel, const GrPos &samplePos) const noexcept {
		
	i32_t si0 = samplePos.mI;
	i32_t n = si0 / mSampleCount;
	if (n != 0)
		si0 -= mSampleCount * n;
	if (si0 < 0)
		si0 += mSampleCount;
		
	i32_t si1 = si0 + 1;
	if (si1 >= mSampleCount)
		si1 -= mSampleCount;
		
	r32_t f1 = samplePos.mF;
	r32_t f0 = 1.0f - f1;
	
	r32_t v0 = sampleReal32(channel, si0);
	r32_t v1 = sampleReal32(channel, si1);

	return v0 * f0 + v1 * f1;
}



/*
 *	Weights
 *
 ********************************************************************************/


void GrSignal::clearWeights() noexcept {
	
	clearWeights(mSampleCount);
}



void GrSignal::clearWeights(i32_t n) noexcept {

	if (mWeightsMode && _mWeights)
		Gr::clear(_mWeights, GR_MIN(n, mSampleCount));
	
	_mWeightedStart = INT32_MAX;
	_mWeightedEnd = INT32_MIN;
}



bool GrSignal::addWeightedSample(i32_t channel, const GrPos &samplePos, r32_t value) noexcept {

	if (mDataType != GrDataType::Real32 || !_mWeights || !mWeightsMode)
		return false;
	
	i32_t index0 = samplePos.mI;
	i32_t index1 = index0 + 1;
	
	r32_t f1 = samplePos.mF;
	r32_t f0 = 1.0f - f1;

	bool status = false;
	if (index0 >= 0 && index0 < mSampleCount) {
		if (index0 < _mWeightedStart)
			_mWeightedStart = index0;
		if (index0 > _mWeightedEnd)
			_mWeightedEnd = index0;

		r32_t *d = dataPtrReal32(channel, index0);
		*d += f0 * value;
		_mWeights[index0] += f0;
		status = true;
	}

	if (index1 >= 0 && index1 < mSampleCount) {
		if (index1 < _mWeightedStart)
			_mWeightedStart = index1;
		if (index1 > _mWeightedEnd)
			_mWeightedEnd = index1;

		r32_t *d = dataPtrReal32(channel, index1);
		*d += f1 * value;
		_mWeights[index1] += f1;
		status = true;
	}
	
	return status;
}



bool GrSignal::finishWeightedSamples(i32_t channel) noexcept {

	if (_mWeightedStart >= mSampleCount)
		return false;
	
	if (!canAccessReal32InChannel(channel))
		return false;

	i32_t dStep = sampleStep();
	i32_t end = GR_MIN(_mWeightedEnd, _mLastSampleIndex);


	//	Normalize values

	r32_t *d = dataPtrReal32(channel, _mWeightedStart);
	for (i32_t i = _mWeightedStart; i < end; i++) {
		*d = _mWeights[i] > FLT_EPSILON ? *d /= _mWeights[i] : FLT_MAX;
		d += dStep;
	}


	// Fill missing values

	i32_t missing = 0;
	r32_t prevValue = 0;
	r32_t startValue;
	i32_t missingIndex;
	
	d = dataPtrReal32(channel, _mWeightedStart);
	for (i32_t i = _mWeightedStart; i < end; i++) {
		r32_t v = *d;
		if (v == FLT_MAX) {

			// Missing value
			if (missing == 0) {
				startValue = prevValue;
				missingIndex = i;
			}

			missing++;
		}
		else if (missing > 0) {
			r32_t valueDelta = (v - startValue);
			r32_t valueStep = valueDelta / (missing + 1);
			r32_t missingValue = startValue;

			r32_t *d2 = dataPtrReal32(channel, missingIndex);
			for (i32_t j = 0; j < missing; j++) {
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


i32_t GrSignal::copyAll(const GrSignal *src, i32_t srcChannel, i32_t desOffset, u32_t desChannelMask) noexcept {
	
	if (!src)
		return 0;
	
	if (!src->hasChannelAndData(srcChannel))
		return 0;

	i32_t sn = 0;		// Number of copied samples
	for (i32_t channel = 0; channel < mChannelCount; channel++) {
		if (desChannelMask & (0x1 << channel))
			sn += copySamples(src,
							  src->mSampleCount,
							  srcChannel,
							  0,				// srcOffset
							  channel,			// desChannel
							  desOffset);
	}
	
	return sn;
}



i32_t GrSignal::copySamples(const GrSignal *src) noexcept {

	return src ? copySamples(src, src->length(), 0, 0) : 0;
}



i32_t GrSignal::copySamples(const GrSignal *src, i32_t length, i32_t srcOffset, i32_t desOffset) noexcept {
	
	i32_t sn = 0;		// Number of copied samples
	i32_t cn = 0;		// Number of copied channels
	

	GrSignal *desSignal = this;
	if (src->mChannelCount == desSignal->mChannelCount) {
		for (i32_t channel = 0; channel < src->mChannelCount; cn++, channel++)
			sn += copySamples(src, length, channel, srcOffset, channel, desOffset);
	}
	else if (src->mChannelCount > 1 && desSignal->isMono() && desSignal->dataTypeIsReal32())	{
		desSignal->clear(desOffset, desOffset + length - 1);

		r32_t channelAmount = 1.0f / src->mChannelCount;
		for (i32_t channel = 0; channel < src->mChannelCount; cn++, channel++)
			sn +=desSignal->combineSamples(src, length, channel, srcOffset, 0, desOffset, GrSignalCombineMode::Add, channelAmount);
	}
	else if (src->isMono() && desSignal->mChannelCount > 1) {
		for (i32_t channel = 0; channel < desSignal->mChannelCount; cn++, channel++)
			sn += copySamples(src, length, 0, srcOffset, channel, desOffset);
	}
	else
		return 0;

	return cn > 0 ? sn / cn : 0;
}



i32_t GrSignal::copySamples(const GrSignal *src, i32_t length, i32_t srcChannel, i32_t srcOffset, i32_t desChannel, i32_t desOffset) noexcept {

	if (!src || length < 1)
		return 0;
	
	if (!src->hasChannelAndData(srcChannel) || !hasChannelAndData(desChannel))
		return 0;

	if (src == this && srcChannel == desChannel)
		return 0;	// Source and destination are the same, this is not possible!

	
	// Check boundaries and get indices

	i32_t copySrcOffset, copyDesOffset;
	i32_t n = Gr::copyBoundsInt32(length, src->mSampleCount, srcOffset, mSampleCount, desOffset, copySrcOffset, copyDesOffset);
	if (n < 1)
		return 0;

	i32_t sn = n;		// Number of copied samples
	i32_t sStep = src->sampleStep();
	i32_t dStep = sampleStep();

	if (src->dataTypeIsInt8()) {
		i8_t *s = src->dataPtrInt8(srcChannel, copySrcOffset);
		
		if (this->dataTypeIsInt8()) {
			i8_t *d = dataPtrInt8(desChannel, copyDesOffset);
			while (n--) {
				*d = *s; d += dStep; s += sStep;
			}
		}
		else if (this->dataTypeIsInt16()) {
			i16_t *d = dataPtrInt16(desChannel, copyDesOffset);
			while (n--) {
				*d = (i16_t)*s * 256; d += dStep; s += sStep;
			}
		}
		else if (this->dataTypeIsInt32()) {
			i32_t *d = dataPtrInt32(desChannel, copyDesOffset);
			while (n--) {
				*d = *s * (256 * 256 * 256); d += dStep; s += sStep;
			}
		}
		else if (this->dataTypeIsReal32()) {
			r32_t *d = dataPtrReal32(desChannel, copyDesOffset);
			while (n--) {
				*d = (r32_t)*s / INT8_MAX; d += dStep; s += sStep;
			}
		}
	}
	else if (src->dataTypeIsInt16()) {
		i16_t *s = src->dataPtrInt16(srcChannel, copySrcOffset);

		if (this->dataTypeIsInt8())  {
			i8_t *d = dataPtrInt8(desChannel, copyDesOffset);
			while (n--) {
				*d = *s / 256; d += dStep; s += sStep;
			}
		}
		else if (this->dataTypeIsInt16()) {
			i16_t *d = dataPtrInt16(desChannel, copyDesOffset);
			while (n--) {
				*d = *s; d += dStep; s += sStep;
			}
		}
		else if (this->dataTypeIsInt32()) {
			i32_t *d = dataPtrInt32(desChannel, copyDesOffset);
			while (n--) {
				*d = *s * (256 * 256); d += dStep; s += sStep;
			}
		}
		else if (this->dataTypeIsReal32()) {
			r32_t *d = dataPtrReal32(desChannel, copyDesOffset);
			while (n--) {
				*d = (r32_t)*s / INT16_MAX; d += dStep; s += sStep;
			}
		}
	}
	else if (src->dataTypeIsInt32()) {
		i32_t *s = src->dataPtrInt32(srcChannel, copySrcOffset);
		
		if (this->dataTypeIsInt8()) {
			i8_t *d = dataPtrInt8(desChannel, copyDesOffset);
			while (n--) {
				*d = *s / (256 * 256 * 256); d += dStep; s += sStep;
			}
		}
		else if (this->dataTypeIsInt16()) {
			i16_t *d = dataPtrInt16(desChannel, copyDesOffset);
			while (n--) {
				*d = *s / (256 * 256); d += dStep; s += sStep;
			}
		}
		else if (this->dataTypeIsInt32()) {
			i32_t *d = dataPtrInt32(desChannel, copyDesOffset);
			while (n--) {
				*d = *s; d += dStep; s += sStep;
			}
		}
		else if (this->dataTypeIsReal32()) {
			r32_t *d = dataPtrReal32(desChannel, copyDesOffset);
			while (n--) {
				*d = (r32_t)*s / INT32_MAX; d += dStep; s += sStep;
			}
		}
	}
	else if (src->dataTypeIsReal32()) {
		r32_t *s = src->dataPtrReal32(srcChannel, copySrcOffset);
		
		if (this->dataTypeIsInt8()) {
			i8_t *d = dataPtrInt8(desChannel, copyDesOffset);
			while (n--) {
				*d = (i8_t)(*s * INT8_MAX); d += dStep; s += sStep;
			}
		}
		else if (this->dataTypeIsInt16()) {
			i16_t *d = dataPtrInt16(desChannel, copyDesOffset);
			while (n--) {
				*d = (i16_t)(*s * INT16_MAX); d += dStep; s += sStep;
			}
		}
		else if (this->dataTypeIsInt32()) {
			i32_t *d = dataPtrInt32(desChannel, copyDesOffset);
			while (n--) {
				*d = (i32_t)(*s * INT32_MAX); d += dStep; s += sStep;
			}
		}
		else if (this->dataTypeIsReal32()) {
			r32_t *d = dataPtrReal32(desChannel, copyDesOffset);
			while (n--) {
				*d = *s; d += dStep; s += sStep;
			}
		}
	}
	
	return sn;
}



i32_t GrSignal::copyChannel(i32_t srcChannel, i32_t desChannel) noexcept {
	
	if (srcChannel != desChannel)
		return copySamples(this, mSampleCount, srcChannel, 0, desChannel, 0);
	return 0;
}



i32_t GrSignal::copyChannel(i32_t srcChannel, i32_t desChannel, i32_t offset, i32_t length) noexcept {

	if (srcChannel != desChannel)
		return copySamples(this, length, srcChannel, offset, desChannel, offset);
	return 0;
}



i32_t GrSignal::readSamples(i32_t channel, i32_t offset, i32_t length, r32_t *outSamples) const noexcept {

	if (!outSamples || !hasChannelAndData(channel))
		return 0;

	i32_t requestedOffset = offset;
	i32_t requestedLength = length;
	i32_t n = clampOffsetAndLength(offset, length);
	if (n < 1) {
		Gr::clear(outSamples, length);		// Fill with zeros if neccessary
		return 0;
	}

	i32_t dIndex = offset - requestedOffset;
	if (dIndex >= requestedLength) {
		Gr::clear(outSamples, length);		// Fill with zeros if neccessary
		return 0;
	}

	if (dIndex > 0) {
		Gr::clear(outSamples, dIndex);		// Fill head with zeros if neccessary
	}

	i32_t sStep = sampleStep();
	r32_t *d = &outSamples[dIndex];
	i32_t i = n;		// Counter for while loop

	if (mDataType == GrDataType::Real32) {
		r32_t *s = dataPtrReal32(channel, offset);

		while (i--) {
			*d++ = *s;
			s += sStep;
		}
	}
	else if (mDataType == GrDataType::Int8) {
		i8_t *s = dataPtrInt8(channel, offset);
		
		while (i--) {
			*d++ = (r32_t)*s / INT8_MAX;
			s += sStep;
		}
	}
	else if (mDataType == GrDataType::Int16) {
		i16_t *s = dataPtrInt16(channel, offset);
		
		while (i--) {
			*d++ = (r32_t)*s / INT16_MAX;
			s += sStep;
		}
	}
	else if (mDataType == GrDataType::Int32) {
		i32_t *s = dataPtrInt32(channel, offset);

		while (i--) {
			*d++ = (r32_t)*s / INT32_MAX;
			s += sStep;
		}
	}

	if (dIndex + n < requestedLength) {
		i32_t tailN = requestedLength - (dIndex + n);
		Gr::clear(&outSamples[requestedLength - tailN], tailN);		// Fill tail with zeros if neccessary
	}
	
	return n;
}

	
	
i32_t GrSignal::readSamples(i32_t channel, i32_t offset, i32_t length, GrDataType dataType, void *outSamples) noexcept {
		
	i32_t n = 0;
		
	try {

        Gr::exc(!hasChannelAndData(channel), ERR_CHANNEL_OUT_OF_RANGE);
        Gr::exc(!outSamples, Gr::ERR_NULL_DATA);

		clampOffsetAndLength(offset, length);
		if (length < 1)
			return Gr::SUCCESS;
		
		n = length;
			
		i32_t sStep = sampleStep();
			
		if (mDataType == GrDataType::Real32) {
				
			r32_t *s = dataPtrReal32(channel, offset);
			i32_t i = length;
				
			if (dataType == GrDataType::Int8) {
				i8_t *d = (i8_t *)outSamples;
				while (i--) {
					*d++ = (i8_t)(*s * 0x7F);
					s += sStep;
				}
			}
			else if (dataType == GrDataType::Int16) {
				i16_t *d = (i16_t *)outSamples;
				while (i--) {
					*d++ = (i16_t)(*s * 0x7FFF);
					s += sStep;
				}
			}
			else if (dataType == GrDataType::Int32) {
				i32_t *d = (i32_t *)outSamples;
				while (i--) {
					*d++ = (i32_t)(*s * 0x7FFFFFFF);
					s += sStep;
				}
			}
            else if (dataType == GrDataType::Real32) {
                r32_t *d = (r32_t *)outSamples;
                while (i--) {
                    *d++ = *s;
                    s += sStep;
                }
            }
			else
                Gr::exc(Gr::ERR_UNSUPPORTED_DATA_TYPE);
		}
	}
	catch (gr_err_t excValue) {
		n = 0;
	}
		
	return n;
}



i32_t GrSignal::writeSamples(i32_t channel, i32_t offset, i32_t length, const r32_t *samples, GrSignalCombineMode combineMode) noexcept {

	if (!samples || !hasChannelAndData(channel) || !dataTypeIsReal32())
		return 0;

	i32_t requestedOffset = offset;
	i32_t n = clampOffsetAndLength(offset, length);
	if (n < 1)
		return 0;
	
	i32_t sIndex = offset - requestedOffset;

	const r32_t *s = &samples[sIndex];
	i32_t dStep = sampleStep();
	i32_t i = n;
	
	if (mDataType == GrDataType::Real32) {
		r32_t *d = dataPtrReal32(channel, offset);
		
		if (combineMode == GrSignalCombineMode::Replace) {
			while (i--) {
				*d = *s++;
				d += dStep;
			}
		}
		else if (combineMode == GrSignalCombineMode::Add) {
			while (i--) {
				*d += *s++;
				d += dStep;
			}
		}
		else if (combineMode == GrSignalCombineMode::Subtract) {
			while (i--) {
				*d -= *s++;
				d += dStep;
			}
		}
		else if (combineMode == GrSignalCombineMode::Multiply) {
			while (i--) {
				*d *= *s++;
				d += dStep;
			}
		}
	}
	
	return n;
}



i32_t GrSignal::combineSamples(const GrSignal *src, i32_t length, i32_t srcChannel, i32_t srcOffset, i32_t desChannel, i32_t desOffset, GrSignalCombineMode combineMode, r32_t amount) noexcept {

	if (!src || length < 1)
		return 0;

	if (!dataTypeIsReal32())
		return 0;

	if (!src->hasChannelAndData(srcChannel) || !hasChannelAndData(desChannel))
		return 0;
	

	// Check boundaries and get offsets and number of samples to copy

	i32_t copySrcOffset, copyDesOffset;
	i32_t n = Gr::copyBoundsInt32(length, src->mSampleCount, srcOffset, mSampleCount, desOffset, copySrcOffset, copyDesOffset);
	
	if (n < 1)
		return 0;
		
	if ((copySrcOffset + n) > src->mSampleCount || (copyDesOffset + n) > mSampleCount) {
		printf("FATAL ERROR in GrSignal::combineSamples\n");	// TODO:!
		printf("   n = %d, copySrcOffset = %d, copyDesOffset = %d\n", n, copySrcOffset, copyDesOffset);
		printf("   src = %d + %d > %d\n", copySrcOffset, n, src->mSampleCount);
		printf("   des = %d + %d > %d\n", copyDesOffset, n, mSampleCount);
		return 0;
	}


	r32_t *d = dataPtrReal32(desChannel, copyDesOffset);
	i32_t dStep = sampleStep();
	i32_t i = n;		// Counter for while loop

	if (src->dataTypeIsInt8()) {
		i8_t *s = src->dataPtrInt8(srcChannel, copySrcOffset);
		i32_t sStep = src->sampleStep();
		amount = amount / INT8_MAX;

		if (combineMode == GrSignalCombineMode::Replace) {
			while (i--) {
				*d = (r32_t)*s * amount;
				d += dStep;
				s += sStep;
			}
		}
		else if (combineMode == GrSignalCombineMode::Add) {
			while (i--) {
				*d += (r32_t)*s * amount;
				d += dStep;
				s += sStep;
			}
		}
		else if (combineMode == GrSignalCombineMode::Subtract) {
			while (i--) {
				*d -= (r32_t)*s * amount;
				d += dStep;
				s += sStep;
			}
		}
		else if (combineMode == GrSignalCombineMode::Multiply) {
			while (i--) {
				*d *= (r32_t)*s * amount;
				d += dStep;
				s += sStep;
			}
		}
	}
	else if (src->dataTypeIsInt16()) {
		i16_t *s = src->dataPtrInt16(srcChannel, copySrcOffset);
		i32_t sStep = src->sampleStep();
		amount = amount / INT16_MAX;

		if (combineMode == GrSignalCombineMode::Replace) {
			while (i--) {
				*d = (r32_t)*s * amount;
				d += dStep;
				s += sStep;
			}
		}
		else if (combineMode == GrSignalCombineMode::Add) {
			while (i--) {
				*d += (r32_t)*s * amount;
				d += dStep;
				s += sStep;
			}
		}
		else if (combineMode == GrSignalCombineMode::Subtract) {
			while (i--) {
				*d -= (r32_t)*s * amount;
				d += dStep;
				s += sStep;
			}
		}
		else if (combineMode == GrSignalCombineMode::Multiply) {
			while (i--) {
				*d *= (r32_t)*s * amount;
				d += dStep;
				s += sStep;
			}
		}
	}
	else if (src->dataTypeIsInt32()) {
		i32_t *s = src->dataPtrInt32(srcChannel, copySrcOffset);
		i32_t sStep = src->sampleStep();
		amount = amount / INT32_MAX;
		
		if (combineMode == GrSignalCombineMode::Replace) {
			while (i--) {
				*d = (r32_t)*s * amount;
				d += dStep;
				s += sStep;
			}
		}
		else if (combineMode == GrSignalCombineMode::Add) {
			while (i--) {
				*d += (r32_t)*s * amount;
				d += dStep;
				s += sStep;
			}
		}
		else if (combineMode == GrSignalCombineMode::Subtract) {
			while (i--) {
				*d -= (r32_t)*s * amount;
				d += dStep;
				s += sStep;
			}
		}
		else if (combineMode == GrSignalCombineMode::Multiply) {
			while (i--) {
				*d *= (r32_t)*s * amount;
				d += dStep;
				s += sStep;
			}
		}
	}
	else if (src->dataTypeIsReal32()) {
		r32_t *s = src->dataPtrReal32(srcChannel, copySrcOffset);
		i32_t sStep = src->sampleStep();
		
		if (combineMode == GrSignalCombineMode::Replace) {
			while (i--) {
				*d = *s * amount;
				d += dStep;
				s += sStep;
			}
		}
		else if (combineMode == GrSignalCombineMode::Add) {
			while (i--) {
				*d += *s * amount;
				d += dStep;
				s += sStep;
			}
		}
		else if (combineMode == GrSignalCombineMode::Subtract) {
			while (i--) {
				*d -= *s * amount;
				d += dStep;
				s += sStep;
			}
		}
		else if (combineMode == GrSignalCombineMode::Multiply) {
			while (i--) {
				*d *= *s * amount;
				d += dStep;
				s += sStep;
			}
		}
	}
	
	return n;
}

	
	
i32_t GrSignal::combineSamples(const GrSignal *src, i32_t length, i32_t srcOffset, i32_t desOffset, GrSignalCombineMode combineMode, r32_t amount) noexcept {
	
	i32_t n = 0;
	
	if (!src)
		return 0;
	
	if (src->mChannelCount == 1) {

		// Source signal has one channel.
		// Combine it with all channels in destination.
	
		for (i32_t channel = 0; channel < mChannelCount; channel++) {
			n += combineSamples(src, length, 0, srcOffset, channel, desOffset, combineMode, amount);
			if (channel == 0 && n < 1)
				return 0;
		}
	}
	else {
		i32_t channelN = GR_MIN(src->mChannelCount, mChannelCount);
		for (i32_t channel = 0; channel < channelN; channel++) {
			n += combineSamples(src, length, channel, srcOffset, channel, desOffset, combineMode, amount);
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

// TODO: location instead of audioPos
i32_t GrSignal::mixByAudioPos(const GrSignal *src, i32_t length, i32_t srcOffset, i32_t desOffset, const GrVec3d &audioPos) noexcept {

	if (!src)
		return 0;

	
	// Check boundaries

	if (!Gr::checkBoundsInt32(length, src->mSampleCount, srcOffset, mSampleCount, desOffset))
		return 0;


	// Destination (this) must be 1, 2 or 4 channel
	
	GrAudioLocationSystem aps;
	switch (mChannelCount) {
		case 1: aps.setMono(); break;
		case 2: aps.setStereo(); break;
		case 4: aps.setQuadra(); break;
		default:
			return 0;
	}
	
	aps.setAudioPos(audioPos);

	
	if (src->isMono()) {

		// Destination (this) must be 1, 2 or 4 channel

		i32_t n = 0;
		for (i32_t channel = 0; channel < mChannelCount; channel++) {

			r32_t level = mChannelCount == 1 ? 1 : aps.getLevel(channel);
			i32_t srcChannel = 0;	// Use allways channel 0 from source
            printf("mixByAudioPos level: %f\n", level);
            level = 1.0f;
		
			if (level >= 0.00001f) {

				// TODO: ???
				// i32_t effectmeDesOffset = desOffset + (i32_t)GrAudio::interauralSampleDelay(mSampleRate, level);

				n = combineSamples(src, length, srcChannel, srcOffset, channel, desOffset, GrSignalCombineMode::Add, level);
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


void GrSignal::clear() noexcept {
	
	if (hasData())
		memset(_mData, 0, dataSize());
}



void GrSignal::clear(i32_t length) noexcept {
	
	if (hasData()) {
		if (length > mSampleCount)
			length = mSampleCount;
		memset(_mData, 0, length * bytesPerSample() * channelCount());
	}
}



void GrSignal::clear(i32_t offset, i32_t length) noexcept {
	
	if (hasData()) {
		if (offset < 0) {
			length += offset;
			offset = 0;
		}
		if (length > 0) {
			if (length + offset > mSampleCount)
				length = mSampleCount - offset;
			memset(_mData, 0, length * bytesPerSample() * channelCount());
		}
	}
}



void GrSignal::clearChannel(i32_t channel) noexcept {
	
	clearChannel(channel, 0, mSampleCount);
}



void GrSignal::clearChannel(i32_t channel, i32_t offset, i32_t length) noexcept {
	
	if (!hasChannelAndData(channel))
		return;
	
	if (clampOffsetAndLength(offset, length) < 1)
		return;
	
	i32_t dStep = sampleStep();
	
	if (dataTypeIsInt8())
		Gr::setInt8(dataPtrInt8(channel, offset), length, dStep, 0);
	else if (dataTypeIsInt16())
		Gr::setInt16(dataPtrInt16(channel, offset), length, dStep, 0);
	else if (dataTypeIsInt32())
		Gr::setInt32(dataPtrInt32(channel, offset), length, dStep, 0);
	if (dataTypeIsReal32())
		Gr::setReal32(dataPtrReal32(channel, offset), length, dStep, 0);
}



void GrSignal::clearChannel(i32_t channel, i32_t offset, i32_t length, r32_t value) noexcept {
	
	if (!hasChannelAndData(channel))
		return;
	
	if (clampOffsetAndLength(offset, length) < 1)
		return;
	
	if (mDataType == GrDataType::Real32) {
		
		r32_t *d = dataPtrReal32(channel, offset);
		i32_t dStep = sampleStep();
		
		for (i32_t i = 0; i < length; i++) {
			*d = value;
			d += dStep;
		}
	}
}



void GrSignal::clearMaskedChannels(u32_t channelMask, i32_t offset, i32_t length) noexcept {
	
	for (i32_t channel = 0; channel < mChannelCount; channel++) {
		if (channelMask & ((u32_t)0x1 << channel))
			clearChannel(channel, offset, length);
	}
}



void GrSignal::clearAll() noexcept {
	
	clear();
	clearWeights();
}



void GrSignal::clearAll(i32_t n) noexcept {
	
	clear(n);
	clearWeights(n);
}



/*
 *	Modify sample data
 *
 ********************************************************************************/



void GrSignal::normalize(r32_t maxLevel) noexcept {

	if (hasData()) {
		if (mDataType == GrDataType::Real32) {
			r32_t max = absMax();
			if (max > FLT_MIN) {
				r32_t scale = maxLevel / max;
				i32_t n = allChannelSampleCount();
				r32_t *s = dataPtrReal32();
				for (i32_t i = 0; i < n; i++)
					*s++ *= scale;
			}
		}
	}
}



void GrSignal::normalize(i32_t offset, i32_t length, r32_t maxLevel) noexcept {

	if (hasData()) {
		if (mDataType == GrDataType::Real32) {
			r32_t max = absMax(offset, length);
			if (max > FLT_MIN) {
				scale(offset, length, maxLevel / max);
			}
		}
	}
}



void GrSignal::normalizeChannel(i32_t channel, r32_t maxLevel) noexcept {

	normalizeChannel(channel, 0, mSampleCount, maxLevel);
}



void GrSignal::normalizeChannel(i32_t channel, i32_t offset, i32_t length, r32_t maxLevel) noexcept {
	
	if (hasChannelAndData(channel) && clampOffsetAndLength(offset, length) > 0) {
		if (mDataType == GrDataType::Real32) {
			r32_t max = absMaxOfChannel(channel, offset, length);
			if (max > FLT_MIN) {
				scaleChannel(channel, offset, length, maxLevel / max);
			}
		}
	}
}



void GrSignal::scale(r32_t scale) noexcept {
	
	if (hasData()) {
		if (mDataType == GrDataType::Real32) {
			i32_t n = allChannelSampleCount();
			r32_t *s = dataPtrReal32();
			while (n--) {
				*s *= scale;
				s++;
			}
		}
	}
}



void GrSignal::scale(i32_t offset, i32_t length, r32_t scale) noexcept {
	
	for (i32_t channel = 0; channel < mChannelCount; channel++) {
		scaleChannel(channel, offset, length, scale);
	}
}



void GrSignal::scaleChannel(i32_t channel, r32_t scale) noexcept {
	scaleChannel(channel, 0, mSampleCount, scale);
}



void GrSignal::scaleChannel(i32_t channel, i32_t offset, i32_t length, r32_t scale) noexcept {
	
	if (hasChannelAndData(channel) && clampOffsetAndLength(offset, length) > 0) {
		i32_t sStep = sampleStep();
		if (mDataType == GrDataType::Real32) {
			r32_t *s = dataPtrReal32(channel, offset);
			i32_t n = length;
			while (n--) {
				*s *= scale;
				s += sStep;
			}
		}
		
		// TODO: Implement other data types
	}
}



void GrSignal::scaleChannel(i32_t channel, i32_t length, GrSignal *scaleSignal, i32_t scaleChannel) noexcept {

	if (scaleSignal != nullptr) {
		if (scaleSignal->hasChannelAndData(scaleChannel)) {
			if (dataTypeIsReal32() && scaleSignal->dataTypeIsReal32()) {
				r32_t *s = scaleSignal->dataPtrReal32(scaleChannel);
				i32_t sStep = scaleSignal->sampleStep();
				r32_t *d = dataPtrReal32(channel);
				i32_t dStep = sampleStep();
				i32_t n = GR_MIN3(length, this->length(), scaleSignal->length());
				while (n--) {
					*d *= *s;
					s += sStep;
					d += dStep;
				}
			}

			// TODO: Implement other data types
		}
	}
}



void GrSignal::centerPowerOfChannel(i32_t channel, i32_t offset, i32_t length) const noexcept {
	
	if (hasChannelAndData(channel) && clampOffsetAndLength(offset, length) > 0) {
		r32_t average = averageOfChannel(channel, offset, length);
		i32_t sStep = sampleStep();
		if (mDataType == GrDataType::Real32) {
			r32_t *s = dataPtrReal32(channel, offset);
			i32_t n = length;
			while (n--) {
				*s -= average;
				s += sStep;
			}
		}
	}
}



void GrSignal::fadeIn(i32_t offset, i32_t length) noexcept {
	
	for (i32_t channel = 0; channel < mChannelCount; channel++)
		fadeInChannel(channel, offset, length);
}



void GrSignal::fadeInChannel(i32_t channel, i32_t offset, i32_t length) noexcept {
	
	fadeChannel(channel, offset, length, false);
}



void GrSignal::fadeOut(i32_t offset, i32_t length) noexcept {
	
	for (i32_t channel = 0; channel < mChannelCount; channel++)
		fadeOutChannel(channel, offset, length);
}



void GrSignal::fadeOutChannel(i32_t channel, i32_t offset, i32_t length) noexcept {
	
	fadeChannel(channel, offset, length, true);
}



void GrSignal::fadeChannel(i32_t channel, i32_t offset, i32_t length, bool fadeOutMode) noexcept {
	

	if (hasChannelAndData(channel)) {
	
		i32_t requestedOffset = offset;
	
		if (clampOffsetAndLength(offset, length) > 0) {
	
			if (mDataType == GrDataType::Real32) {
                
                r32_t *d = dataPtrReal32(channel, offset);
                i32_t dStep = sampleStep();

                r64_t phaseStep = 1.0 / length * M_PI;
				r64_t phase = phaseStep * (offset - requestedOffset);
                
				if (fadeOutMode) {
					for (i32_t i = 0; i < length; i++, phase += phaseStep) {
                        if ((i % 100) == 0)
						*d *= GrAudio::amplitudeFromLevelLUT(0.5 * (std::cos(phase) + 1.0));
						d += dStep;
					}
				}
				else {
					for (i32_t i = 0; i < length; i++, phase += phaseStep) {
						*d *= GrAudio::amplitudeFromLevelLUT(1.0 - 0.5 * (std::cos(phase) + 1.0));
						d += dStep;
					}
				}
			}

            // TODO: Support other data types
        }
	}
}



void GrSignal::envelope(i32_t offset, i32_t length, r32_t startAmplitude, r32_t endAmplitude) noexcept {

	for (i32_t channel = 0; channel < mChannelCount; channel++)
		envelope(channel, offset, length, startAmplitude, endAmplitude);
}



r32_t GrSignal::envelope(i32_t channel, i32_t offset, i32_t length, r32_t startAmplitude, r32_t endAmplitude) noexcept {
	return envelope(channel, offset, length, length, startAmplitude, endAmplitude);
}



r32_t GrSignal::envelope(i32_t channel, i32_t offset, i32_t length, i32_t keyReleaseOffset, r32_t startAmplitude, r32_t endAmplitude) noexcept {
	
	if (!hasChannelAndData(channel))
		return 0;
	
	i32_t startIndex = offset;
	i32_t endIndex = offset + length - 1;
	i32_t keyReleaseIndex = offset + keyReleaseOffset;
	if (endIndex > keyReleaseIndex)
		endIndex = keyReleaseIndex;
	
	i32_t n = endIndex - startIndex + 1;
	if (n < 1 || endIndex < 0 || startIndex > _mLastSampleIndex)
		return 0;
	
    startAmplitude = Gr::clampReal32(startAmplitude);
    endAmplitude = Gr::clampReal32(endAmplitude);
	
	bool decayMode = startAmplitude >= endAmplitude;
	
	r64_t f, envMultiplier;
	if (decayMode) {
		envMultiplier = GrSignal::releaseCoef(startAmplitude, endAmplitude, (startAmplitude - endAmplitude) / 100000.0, n);
		f = startAmplitude;
	}
	else {
		envMultiplier = GrSignal::releaseCoef(endAmplitude, startAmplitude, (endAmplitude - startAmplitude) / 100000.0, n);
		f = endAmplitude;
	}
	
	
	i32_t iStart = GR_MAX(startIndex, 0);
	i32_t iEnd = GR_MIN(endIndex, _mLastSampleIndex);
	if ((iEnd - iStart + 1) < 1)
		return endAmplitude;
	
	i32_t sStep = sampleStep();
	
	if (mDataType == GrDataType::Real32) {
		if (decayMode) {
			for (i32_t i = startIndex; i < 0; i++)
				f *= envMultiplier;
			
			r32_t *s = dataPtrReal32(channel, iStart);
			for (i32_t i = iStart; i <= iEnd; i++) {
				*s *= f;
				s += sStep;
				f *= envMultiplier;
			}
		}
		else {
			for (i32_t i = endIndex; i > _mLastSampleIndex; i--)
				f *= envMultiplier;
			
			r32_t *s = dataPtrReal32(channel, iEnd);
			for (i32_t i = iEnd; i >= iStart; i--) {
				*s *= f;
				s -= sStep;
				f *= envMultiplier;
			}
		}
	}
	
	return (r32_t)f;
}



void GrSignal::applyEnvelopeLUT(i32_t channel, i32_t offset, const GrLUT1 *lut) noexcept {

	if (!hasChannelAndData(channel) || !lut)
		return;
	
	i32_t length = lut->getResolution();
	if (offset > _mLastSampleIndex || offset + length < 0)
		return;
	
	
	i32_t sIndex = 0;
	i32_t dIndex = offset;
	
	if (offset < 0) {
		sIndex = -offset;
		length += offset;
		dIndex = 0;
	}
	
	if (length > (mSampleCount - offset))
		length = mSampleCount - offset;
	
	r32_t *s = lut->getSamplesPtrAt(sIndex);
	r32_t *d = dataPtrReal32(channel, dIndex);
	i32_t dStep = sampleStep();
	for (i32_t i = 0; i < length; i++) {
		*d *= *s++;
		d += dStep;
	}
}



/*
 *	Diverse
 *
 ********************************************************************************/


void GrSignal::reverse() noexcept {
	
	reverse(0, _mLastSampleIndex);
}



void GrSignal::reverse(i32_t offset, i32_t length) noexcept {
	
	for (i32_t channel = 0; channel < mChannelCount; channel++)
		reverseChannel(channel, offset, length);
}



void GrSignal::reverseChannel(i32_t channel, i32_t offset, i32_t length) noexcept {
	
	if (!hasChannelAndData(channel))
		return;

	if (clampOffsetAndLength(offset, length) < 1)
		return;
	
	i32_t step = sampleStep();
	i32_t endIndex = offset + length - 1;
	
	if (dataTypeIsReal32()) {
		r32_t *l = dataPtrReal32(channel, offset);	// Left
		r32_t *r = dataPtrReal32(channel, endIndex);	// Right
		i32_t n = length / 2;
		while (n--) {
			r32_t temp = *l; *l = *r; *r = temp;
			l += step; r -= step;
		}
	}
	else if (dataTypeIsInt8()) {
		i8_t *l = dataPtrInt8(channel, offset);	// Left
		i8_t *r = dataPtrInt8(channel, endIndex);	// Right
		i32_t n = length / 2;
		while (n--) {
			i8_t temp = *l; *l = *r; *r = temp;
			l += step; r -= step;
		}
	}
	else if (dataTypeIsInt16()) {
		i16_t *l = dataPtrInt16(channel, offset);		// Left
		i16_t *r = dataPtrInt16(channel, endIndex);	// Right
		i32_t n = length / 2;
		while (n--) {
			i16_t temp = *l; *l = *r; *r = temp;
			l += step; r -= step;
		}
	}
	else if (dataTypeIsInt32()) {
		i32_t *l = dataPtrInt32(channel, offset);		// Left
		i32_t *r = dataPtrInt32(channel, endIndex);	// Right
		i32_t n = length / 2;
		while (n--) {
			i32_t temp = *l; *l = *r; *r = temp;
			l += step; r -= step;
		}
	}
}



gr_err_t GrSignal::resample(i32_t channel, i32_t sampleRate, i32_t offset, i32_t length, r32_t *ptr, i32_t step) noexcept {

    if (!hasChannel(channel))
        return ERR_CHANNEL_OUT_OF_RANGE;

    if (sampleRate < 1)
        return Gr::ERR_BAD_ARGS;

    if (sampleRate == mSampleRate)
        return ERR_SAMPLE_RATE_MUST_DIFFER;

    if (!dataTypeIsReal32())
		return ERR_UNSUPPORTED_DATA_TYPE;
    
    if (offset < 0 || offset > lastSampleIndex())
        return ERR_OFFSET_OUT_OF_RANGE;

    if (length < 0 || offset + length - 1 > lastSampleIndex())
        return ERR_LENGTH_OUT_OF_RANGE;

    if (!ptr)
        return Gr::ERR_NULL_DATA;

    if (step < 1)
        return ERR_UNSUPPORTED_STEP_SIZE;

    r64_t posStep = (r64_t)this->sampleRate() / sampleRate;
    GrPos pos = step * offset;
    pos.setStep(posStep);

    while(pos.real64Value() < lastSampleIndex()) {
        *ptr = sampleInterpolated(channel, pos);
        ptr += step;
        pos.stepForward();
    }

    return Gr::SUCCESS;
}
	
	

/**
 *  @brief Changes the sample rate of the audio processing.
 *
 *  This function is used to modify the sample rate of the signal. It involves resampling of the sample data.
 *
 *  @return Returns Gr::SUCCESS if the sample rate change is successful, or an appropriate error code if any error occurs during the process.
 */
gr_err_t GrSignal::changeSampleRate(i32_t sampleRate) noexcept {
	
	gr_err_t errCode = Gr::SUCCESS;


	try {
		
        Gr::exc(!hasData(), Gr::ERR_NO_DATA);
        Gr::exc(mDataType != GrDataType::Real32, Gr::ERR_UNSUPPORTED_DATA_TYPE);
        Gr::exc(sampleRate < 1, Gr::ERR_BAD_ARGS);

		if (mSampleRate != sampleRate) {

			i32_t sampleCount = (r64_t)mSampleCount / mSampleRate * sampleRate;
			if (sampleCount > 1) {
				
				GrSignal *signal = new GrSignal(mChannelCount, sampleRate, GrDataType::Real32, sampleCount, sampleRate < mSampleRate);
                Gr::exc(!signal, Gr::ERR_MEM_CANT_ALLOCATE);
			
				for (i32_t channel = 0; channel < mChannelCount; channel++) {

					GrPos pos;
					
					if (sampleRate > mSampleRate) {

						pos.setStep((r64_t)mSampleRate / sampleRate);
						
						for (i32_t i = 0; i < sampleCount; i++) {
							r32_t value = sampleInterpolated(channel, pos);
							signal->setSample(channel, i, value);
							pos.stepForward();
						}
					}
					else {
						
						signal->clearWeights();
						pos.setStep((r64_t)sampleRate / mSampleRate);
						
						for (i32_t i = 0; i < mSampleCount; i++) {
							r32_t value = sampleReal32(channel, i);
							signal->addWeightedSample(channel, pos, value);
							pos.stepForward();
						}

						signal->finishWeightedSamples(channel);
					}
				}


				free(_mData);
				_mData = signal->_mData;
				signal->_mData = nullptr;

				if (mWeightsMode) {
					free(_mWeights);
					_mWeights = signal->_mWeights;
					signal->_mWeights = nullptr;
				}

				mSampleRate = sampleRate;
				mSampleCount = signal->mSampleCount;
				_mLastSampleIndex = signal->_mLastSampleIndex;
				_mDataSize = signal->_mDataSize;

				delete signal;
			}
			
		}
		
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}

	
	return errCode;
}



/*
 *	Filter and Effects
 *
 ********************************************************************************/


void GrSignal::distortChannel(i32_t channel, i32_t offset, i32_t length, r32_t coef) noexcept {
	
	if (hasChannelAndData(channel) && clampOffsetAndLength(offset, length) > 0) {

		if (mDataType == GrDataType::Real32) {
			r32_t *s = dataPtrReal32(channel, offset);
			i32_t sStep = sampleStep();
			i32_t n = length;
			while (n--) {
				*s = std::tanhf(*s * coef) / coef;
				s += sStep;
			}
		}
	}
}



gr_err_t GrSignal::applyFilter(GrFilter *filter) noexcept {
	
	gr_err_t errCode = Gr::ERR_NONE;
	
	for (i32_t channel = 0; channel < mChannelCount; channel++) {
		errCode = applyFilterToChannel(filter, channel);
		if (errCode)
			break;
	}
	
	return errCode;
}



gr_err_t GrSignal::applyFilter(GrFilter *filter, i32_t offset, i32_t length) noexcept {
	
	gr_err_t errCode = Gr::ERR_NONE;
	
	for (i32_t channel = 0; channel < mChannelCount; channel++) {
		errCode = applyFilterToChannel(filter, channel, offset, length);
		if (errCode)
			break;
	}
	
	return errCode;
}



gr_err_t GrSignal::applyFilterToChannel(GrFilter *filter, i32_t channel) noexcept {
	return applyFilterToChannel(filter, channel, 0, mSampleCount);
}



gr_err_t GrSignal::applyFilterToChannel(GrFilter *filter, i32_t channel, i32_t offset, i32_t length) noexcept {
	
	if (!filter)
		return Gr::ERR_NULL_DATA;
	
	if (!hasChannelAndData(channel))
		return Gr::ERR_SIGNAL_CHANNEL_OUT_OF_RANGE;
	
	if (!dataTypeIsReal32())
		return Gr::ERR_UNSUPPORTED_DATA_TYPE;

	if (!filter->isValid())
		return Gr::ERR_SIGNAL_INVALID_FILTER;
	
	if (filter->getSampleRate() != mSampleRate)
		return Gr::ERR_SIGNAL_SAMPLE_RATE_MISMATCH;
	
	clampOffsetAndLength(offset, length);
	
	if (length > 0) {

		filter->reset();
		
		r32_t *s = dataPtrReal32(channel, offset);
		i32_t sStep = sampleStep();
		
		for (i32_t i = 0; i < length; i++) {
			*s = filter->process(*s);
			s += sStep;
		}
	}
	
	return Gr::SUCCESS;
}



gr_err_t GrSignal::applyFilterFFT(const GrPartials *filterPartials) noexcept {
	
	return applyFilterFFT(filterPartials, mSampleCount);
}



gr_err_t GrSignal::applyFilterFFT(const GrPartials *filterPartials, i32_t length) noexcept {
	
	gr_err_t errCode = Gr::ERR_NONE;
	for (i32_t channel = 0; channel < channelCount(); channel++) {
		errCode = applyFilterFFTToChannel(filterPartials, channel, length);
		if (errCode)
			break;
	}
	
	return errCode;
}



gr_err_t GrSignal::applyFilterFFTToChannel(const GrPartials *filterPartials, i32_t channel) noexcept {
	
	return applyFilterFFTToChannel(filterPartials, channel, mSampleCount);
}



gr_err_t GrSignal::applyFilterFFTToChannel(const GrPartials *filterPartials, i32_t channel, i32_t length) noexcept {
	
	gr_err_t errCode = Gr::ERR_NONE;
	
	try {
		GR_CLAMP(length, 0, mSampleCount);
		if (length < 1)
			return Gr::SUCCESS;
		
		i32_t lastSampleIndex = length - 1;
		
        Gr::exc(!filterPartials, Gr::ERR_BAD_ARGS);
        Gr::exc(!hasData(), Gr::ERR_NO_DATA);
        Gr::exc(!hasChannelAndData(channel), Gr::ERR_BAD_ARGS);
        Gr::exc(mDataType != GrDataType::Real32, Gr::ERR_UNSUPPORTED_DATA_TYPE);

		
		i32_t fftHalfResolution = filterPartials->resolution();
		i32_t fftResolution = fftHalfResolution * 2;
		i32_t fftLogN = GrFFT::logNFromResolution(fftResolution);
        
        Gr::exc(fftLogN < 1, Gr::ERR_BAD_ARGS);
		
		if (_mFFT) {
			if (_mFFT->getLogN() != fftLogN) {
				delete _mFFT;
				_mFFT = nullptr;
			}
		}
		
		if (!_mFFT) {
			_mFFT = new GrFFT(fftLogN);
            Gr::exc(!_mFFT, Gr::ERR_FATAL);
		}
			

		i32_t sampleStep = this->sampleStep();
		i32_t startIndex = 0;
		i32_t endIndex = fftResolution - 1;
		i32_t writeIndex = 0;
		i32_t loopIndex = 0;
		
		
		r32_t blockData[fftResolution];
		r32_t windowData[fftResolution];
		Gr::hanningWindow(fftResolution, windowData);
		
		r32_t partialsMem[GrPartials::dataSize(filterPartials->resolution())];
		GrPartials partialsBuffer(filterPartials->resolution(), partialsMem);
		
		r32_t resultData[fftResolution * 2];
		GrRingBuffer resultBuffer(fftResolution * 2, resultData);
		resultBuffer.clear();
		
		
		while (startIndex <= lastSampleIndex) {
			
			if (loopIndex >= 2) {
				i32_t endWriteIndex = Gr::clampInt32(writeIndex + fftHalfResolution - 1, writeIndex, lastSampleIndex);
				i32_t readLength = endWriteIndex - writeIndex + 1;
				resultBuffer.read(readLength, sampleStep, dataPtrReal32(channel, writeIndex));
				writeIndex += fftHalfResolution;
			}
			
			
			i32_t n = endIndex > lastSampleIndex ? fftResolution - (endIndex - lastSampleIndex) : fftResolution;
			GR_CLAMP(n, 0, fftResolution);
			
			
			Gr::copy(blockData, dataPtrReal32(channel, startIndex), 1, sampleStep, n);
			if (n < fftResolution)
				Gr::clear(&blockData[n], fftResolution - n);
			

			if (_mFFT->fft(blockData, &partialsBuffer))
                Gr::exc(ERR_COMPUTATION_FAILED);
			
			partialsBuffer.mul(filterPartials);
			
			if (_mFFT->ifft(&partialsBuffer, blockData))
                Gr::exc(ERR_COMPUTATION_FAILED);
			
			r32_t *d = blockData;
			r32_t *w = windowData;
			for (i32_t i = 0; i < fftResolution; i++)
				*d++ *= *w++;

			n = endIndex > lastSampleIndex ? fftResolution - (endIndex - lastSampleIndex) : fftResolution;
			resultBuffer.add(blockData, fftResolution);
			resultBuffer.clear(fftHalfResolution);
			resultBuffer.shiftWritePos(-fftHalfResolution);
			
			startIndex += fftHalfResolution;
			endIndex += fftHalfResolution;
			
			loopIndex++;
		}
		
		i32_t readLength = lastSampleIndex - writeIndex + 1;
		resultBuffer.read(readLength, sampleStep, dataPtrReal32(channel, writeIndex));
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}
	catch (...) {
		errCode = Gr::ERR_UNKNOWN;
	}
	
	
	return errCode;
}



gr_err_t GrSignal::convolveChannel(i32_t aChannel, i32_t aOffset, i32_t aLength, const GrSignal *bSignal, i32_t bChannel, i32_t bOffset, i32_t bLength, GrSignal *resultSignal, i32_t resultChannel) const noexcept {
	
	//	FIR convolution, can be used for reverb, speaker/microphone simulation etc.
	//	Overlap save method
	//
	//	TODO: GrFFT_FIR as argument to avoid new/delete in every call!

	//	TODO: possible optimization
	//		vDSP_conv(Signal, SignalStride, Filter, FilterStride, Result, ResultStride, ResultLength, FilterLength);


	if (!bSignal || !resultSignal)
		return Gr::ERR_NULL_DATA;
    
	if (bSignal == this)
		return Gr::ERR_SIGNAL_SAME_BUFFER_NOT_ALLOWED;


    // Check channels
    
	if (!hasChannelAndData(aChannel) || !bSignal->hasChannelAndData(bChannel) || !resultSignal->hasChannel(resultChannel))
		return Gr::ERR_SIGNAL_CHANNEL_OUT_OF_RANGE;

    if (aLength < 0)
        aLength = length();
    clampOffsetAndLength(aOffset, aLength);

    if (bLength < 0)
        bLength = bSignal->length();
    bSignal->clampOffsetAndLength(bOffset, bLength);

    i32_t resultLength = aLength + bLength - 1;

	gr_err_t errCode = resultSignal->growIfNeeded(resultLength);
	if (errCode)
		return Gr::ERR_MEM_CANT_GROW;

    resultSignal->clearChannel(resultChannel, 0, resultLength);


	i32_t fOffs = 0;
	i32_t fRest = bLength;


	GrFFT_FIR *fftFIR = new GrFFT_FIR(GrFFT::LOG_N_RES_16384);
	if (!fftFIR) {
		return Gr::ERR_FATAL;
	}
    if (!fftFIR->isValid()) {
		return Gr::ERR_FATAL;
	}
	
	
	i32_t filterWidth = fftFIR->getFilterLength();
	i32_t overlapWidth = fftFIR->getOverlapLength();
	i32_t signalWidth = fftFIR->getSignalLength();

	r32_t *filterSamples = fftFIR->getFilterSamplesPtr();
	r32_t *signalSamples = fftFIR->getSignalSamplesPtr();
	r32_t *convolvedSamples = fftFIR->getConvolvedSamplesPtr();

	
	i32_t loopIndex = 0;
	while (fRest > 0) {

        bSignal->readSamples(bChannel, fOffs, filterWidth, filterSamples);

		fftFIR->setFilter();

		i32_t oOffs = -overlapWidth;
		i32_t oRest = aLength + overlapWidth;

		while (oRest > 0) {

			i32_t n = aLength - oOffs;
			GR_CLAMP_MAX(n, signalWidth);
			readSamples(aChannel, oOffs, n, signalSamples);
			if (n < signalWidth) {
				Gr::clear(&signalSamples[n], signalWidth - n);
			}
			
			fftFIR->filter();

            resultSignal->writeSamples(resultChannel, oOffs + overlapWidth + fOffs, filterWidth, &convolvedSamples[overlapWidth], GrSignalCombineMode::Add);

			oOffs += filterWidth;
			oRest -= filterWidth;
		}

		fOffs += filterWidth;
		fRest -= filterWidth;
		
		loopIndex++;
		if (loopIndex > 100000)  // TODO: For Safety
			break;
	}

    // printf("loopIndex = %d\n", loopIndex);


	delete fftFIR;
	
	return Gr::SUCCESS;
}



/*
 *  Analysis
 *
 ********************************************************************************/

void GrSignal::derivate() noexcept {

    for (i32_t channel = 0; channel < mChannelCount; channel++)
        derivate(channel, 0, mSampleCount);
}



void GrSignal::derivate(i32_t channel) noexcept {

    derivate(channel, 0, mSampleCount);
}



void GrSignal::derivate(i32_t channel, i32_t offset, i32_t length) noexcept {

    clampOffsetAndLength(offset, length);

    i32_t start = offset;
    i32_t end = offset + length - 1;

    r32_t *d = dataPtrReal32(channel, start + 1);
    r32_t temp = d[-1];
    for (i32_t i = start + 1; i < end; i++) {
        r32_t temp2 = *d;
        *d = d[1] - temp;
        temp = temp2;
        d++;
    }
    setSampleReal32(channel, offset, 0.0f);
    setSampleReal32(channel, offset + length - 1, 0.0f);
}



/*
 *	Generate
 *
 ********************************************************************************/

	
void GrSignal::addWhiteNoise(i32_t offset, i32_t length, r32_t amount, r32_t threshold) noexcept {

	for (i32_t channel = 0; channel < mChannelCount; channel++)
		addWhiteNoiseToChannel(channel, offset, length, amount, threshold);
}



void GrSignal::addWhiteNoiseToChannel(i32_t channel, i32_t offset, i32_t length, r32_t amount, r32_t threshold) noexcept {

	if (!dataTypeIsReal32())	// TODO: Support other data types
		return;

	if (!hasChannelAndData(channel))
		return;
	
	if (clampOffsetAndLength(offset, length) < 1)
		return;
	
	i32_t n = length;
	r32_t *s = dataPtrReal32(channel, offset);
	i32_t sStep = sampleStep();

	if (threshold < 1) {
		while (n--) {
			if (Gr::random() > threshold)
				*s += Gr::randomBipolar() * amount;
			s += sStep;
		}
	}
	else {
		while (n--) {
			*s += Gr::randomBipolar() * amount;
			s += sStep;
		}
	}
}



void GrSignal::generateSine(i32_t channel, i32_t offset, i32_t length, r32_t freq) noexcept {
	
	if (clampOffsetAndLength(offset, length) > 0 && freq > FLT_EPSILON) {

		r64_t t = 0.0;
		r64_t tStep = M_TAU / mSampleRate * freq;

		i32_t lastIndex = offset + length - 1;
		for (i32_t i = offset; i <= lastIndex; i++) {
			setSample(channel, i, std::sin(t));
			t += tStep;
		}
	}
}



void GrSignal::generateSineSweep(i32_t channel, r32_t start, r32_t duration, r32_t freqStart, r32_t freqEnd, r32_t dbStart, r32_t dbEnd, r32_t fadeInDuration, r32_t fadeOutDuration) noexcept {

    i32_t offset = (i32_t)sampleBySec(start);
    i32_t length = (i32_t)sampleBySec(duration);
    if (length < 1)
		return;

    i32_t requestedOffset = offset;
    if (clampOffsetAndLength(offset, length) < 1)
        return;


    freqStart = Gr::clampReal32(freqStart, 1, 20000);
    freqEnd = Gr::clampReal32(freqEnd, freqStart, 20000);

	r64_t startPitch = GrAudio::pitchFromFreq(freqStart);
	r64_t endPitch = GrAudio::pitchFromFreq(freqEnd);
	r64_t pitch = startPitch;
	r64_t pitchStep = (r64_t)(endPitch - startPitch) / length;
	
	r64_t db = dbStart;
	r64_t dbStep = (dbEnd - dbStart) / length;

	r64_t a = M_TAU / mSampleRate;
	r64_t t = 0.0;

	if (requestedOffset < 0) {
		pitch += pitchStep * -requestedOffset;
		db += dbStep * -requestedOffset;
	}

	i32_t lastIndex = offset + length - 1;
	for (i32_t i = offset; i <= lastIndex; i++) {

		r32_t f = GrAudio::amplitudeFromDezibel(db);
		setSample(channel, i, std::sin(t) * f);

		r32_t freq = GrAudio::freqFromPitch(pitch);
		pitch += pitchStep;
		db += dbStep;
		t += a * freq;		
	}

    if (fadeInDuration > 0.0f) {
        i32_t n = (i32_t)sampleBySec(fadeInDuration);
        fadeIn(offset, n);
    }

    if (fadeOutDuration > 0.0f) {
        i32_t n = (i32_t)sampleBySec(fadeOutDuration);
        fadeOut(offset + length - n, n);
    }
}

	
	
/*
 *	File
 *
 ********************************************************************************/


gr_err_t GrSignal::saveFile(const GrString &filePath, bool canOverwrite) const noexcept {

    return saveFile(filePath, canOverwrite, 0, -1);
}



gr_err_t GrSignal::saveFile(const GrString &path, bool canOverwrite, i32_t offset, i32_t length) const noexcept {

	if (mSampleCount < 1)
		return Gr::ERR_NO_DATA;
	
	if (length < 1)
		length = this->length();

    std::cout << "GrSignal::saveFile() offset: " << offset << ", length: " << length << std::endl;
    
    if (mFileWriteSettings.mFloatingPoint) {
        if (mFileWriteSettings.mBitsPerSample != 32)
            return ERR_UNSUPPORTED_SETTINGS;
    }
    else {
        if (mFileWriteSettings.mBitsPerSample != 8 &&
            mFileWriteSettings.mBitsPerSample != 16 &&
            mFileWriteSettings.mBitsPerSample != 24 &&
            mFileWriteSettings.mBitsPerSample != 32)
            return ERR_UNSUPPORTED_SETTINGS;
    }

	gr_err_t errCode = Gr::ERR_NONE;
	GrSignalFile *file = nullptr;
	
	try {
        file = new GrSignalFile(path);
        Gr::exc(file == nullptr, Gr::ERR_MEM_CANT_ALLOCATE);
        if (canOverwrite == true) {
            file->startWriteOverwrite();
        }
        else {
            file->startWrite();
        }

		file->setSignalToWrite(this);
		file->write(this, offset, length);
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}
	catch (...) {
		errCode = Gr::ERR_UNKNOWN;
	}

	
	if (file) {
		file->close();
		delete file;
	}
	
	return errCode;
}



gr_err_t GrSignal::saveRegionToFile(const GrString &filePath, bool canOverwrite, i32_t regionIndex) const noexcept {
    
    gr_err_t errCode = Gr::ERR_NONE;

    if (auto region = regionPtrAtIndex(regionIndex)) {
        errCode = saveFile(filePath, canOverwrite, region->left(), region->length());
    }
    else {
        errCode = ERR_REGION_OUT_OF_RANGE;
    }
    
    return errCode;
}



GrSignal *GrSignal::createFromFile(const GrString &filePath, GrDataType dataType) noexcept {

    GrSignalFile *file = nullptr;
	GrSignal *signal = nullptr;

	try {
		file = new GrSignalFile(filePath);
        Gr::exc(file == nullptr, Gr::ERR_MEM_CANT_ALLOCATE);

        file->startRead();
        file->scan();

		if (file->signalSampleCount() > 0) {

			signal = new GrSignal(file->signalChannelCount(), file->signalSampleRate(), dataType, file->signalSampleCount());
            if (!signal)
                throw Gr::ERR_MEM_CANT_ALLOCATE;
			
			file->read(signal, 0, file->signalSampleCount());
			file->close();
		}
	}
	catch (gr_err_t excValue) {
        printf("GrSignal::createFromFile error %d\n", excValue);    // TODO:!!!!
	}
	catch (...) {
	}


    if (file != nullptr) {
        delete file;
    }

	return signal;
}



/*
 *	Bundle
 *
 ********************************************************************************/


GrSignal *GrSignal::createFromFrameworkBundle(GrString &fileName, const char *type) noexcept {
	
	return GrSignal::createFromBundle(GrApp::nsFrameworkBundle(), fileName, type);
}



GrSignal *GrSignal::createFromMainBundle(GrString &fileName, const char *type) noexcept {
	
	return GrSignal::createFromBundle([NSBundle mainBundle], fileName, type);
}



GrSignal *GrSignal::createFromBundle(NSBundle *bundle, GrString &fileName, const char *type) noexcept {

    if (bundle == nil || !type)
		return nullptr;
	
	NSString *nsFilePath = [bundle pathForResource:[NSString stringWithUTF8String:fileName.utf8()]
										  ofType:[NSString stringWithUTF8String:type]];
    GrString filePath([nsFilePath UTF8String]);
	return GrSignal::createFromFile(filePath, GrDataType::Real32);
}

	
	
/*
 *	???
 *
 ********************************************************************************/


bool GrSignal::waveformValues(i32_t channel, i32_t offset, i32_t length, i32_t valueslength, r32_t *outValues) const noexcept {

	if (!outValues)
		return false;

	Gr::clear(outValues, valueslength);

	if (clampOffsetAndLength(offset, length) < 1)
		return false;
	
	r64_t realSamplesPerValue = (r64_t)length / valueslength;
	r64_t offs = 0.0;

	for (i32_t i = 0; i < valueslength; i++) {
		i32_t index0 = (i32_t)offs;

		offs += realSamplesPerValue;
		i32_t index1 = (i32_t)offs - 1;

		GR_CLAMP(index0, 0, _mLastSampleIndex);
		GR_CLAMP(index1, index0, _mLastSampleIndex);

		outValues[i] = absAverageOfChannel(channel, index0, index1 - index0 + 1);
	}


	// Normalize

	Gr::normalizeReal32(outValues, valueslength);
	
	return true;
}



bool GrSignal::waveformValues(i32_t offset, i32_t length, i32_t valueslength, r32_t *outValues) const noexcept {

	if (!outValues)
		return false;
	

	Gr::clear(outValues, valueslength);

	if (clampOffsetAndLength(offset, length) < 1)
		return false;
	
	r64_t realSamplesPerValue = (r64_t)length / valueslength;
	
	for (i32_t channel = 0; channel < channelCount(); channel++) {
		r64_t offs = 0.0;
		
		for (i32_t i = 0; i < valueslength; i++) {
			i32_t index0 = (i32_t)offs;
			
			offs += realSamplesPerValue;
			i32_t index1 = (i32_t)offs - 1;

			GR_CLAMP(index0, 0, _mLastSampleIndex);
			GR_CLAMP(index1, index0, _mLastSampleIndex);
			
			outValues[i] += absAverageOfChannel(channel, index0, index1 - index0 + 1);
		}
	}


	// Normalize

	Gr::normalizeReal32(outValues, valueslength);
	
	return true;
}



/*
 *	Region
 *
 ********************************************************************************/


GrSignalRegion *GrSignal::regionPtrAtIndex(i32_t index) const noexcept {

	if (index < 0 || index >= _mRegionCount)
		return nullptr;

	i32_t i = 0;
	GrSignalRegion *region = _mFirstRegion;
	while (region) {
		if (i == index)
			return region;
		i++;
		region = region->next();
	}

	return nullptr;
}



GrSignalRegion *GrSignal::addRegion(const GrString &name, i32_t channel, i32_t left, i32_t right) noexcept {

	GrSignalRegion *region = new GrSignalRegion(this, name, channel, left, right);
	if (!region)
		return nullptr;
	
	// Put the new region into the chain
	
	region->setNext(_mFirstRegion);
	_mFirstRegion = region;
	_mRegionCount++;
	_mRegionsMustSort = true;
	
	return region;
}



bool GrSignal::removeRegion(GrSignalRegion *region) noexcept {

	if (!region)
		return false;


	// Scan through the chain

	if (region == _mFirstRegion) {
		_mFirstRegion = region->next();
		_mRegionCount--;
		delete region;
		return true;
	}
	else {
		GrSignalRegion *r = _mFirstRegion;
		while (r) {
			if (region == r->next()) {
				r->setNext(region->next());
				_mRegionCount--;
				delete region;
				return true;
			}
		}
	}

	return false;
}



int GrSignal::_compareRegion(const void *regionPtr0, const void *regionPtr1) {
	GrSignalRegion *region0 = *(GrSignalRegion **)regionPtr0;
	GrSignalRegion *region1 = *(GrSignalRegion **)regionPtr1;
	
	i32_t pos0 = region0->left();
	i32_t pos1 = region1->left();
	
	if (pos0 > pos1) return 1;
	if (pos0 < pos1) return -1;

	return 0;
}




void GrSignal::sortRegions() noexcept {
	if (!_mRegionsMustSort)
		return;

	i32_t n =  regionCount();
	if (n < 2)
		return;	// Nothing to sort
	
	GrSignalRegion *regionPtrArray[n];

	i32_t index = 0;
	GrSignalRegion *region = firstRegionPtr();
	while (region) {
		regionPtrArray[index] = region;
		index++;
		region = region->next();
	}
	
	qsort((void *)regionPtrArray, n, sizeof(GrSignalRegion *), GrSignal::_compareRegion);
	
	_mFirstRegion = regionPtrArray[0];
	for (i32_t i = 1; i < n; i++)
		regionPtrArray[i - 1]->setNext(regionPtrArray[i]);
	regionPtrArray[n - 1]->setNext(nullptr);
	
	_mRegionsMustSort = false;
}



/*
 *	GrSignalRegion
 *
 ********************************************************************************/


GrSignalRegion::GrSignalRegion(GrSignal *signal, const GrString &name, i32_t channel, i32_t left, i32_t right) noexcept {
	
	mSignal = signal;
    mName = name;
	mChannel = channel;
	setLeftAndRight(left, right);
	mLocked = false;
	mNext = nullptr;
}



GrSignalRegion::~GrSignalRegion() noexcept {
}



i32_t GrSignalRegion::handleColorIndex(bool selected) const noexcept {
	
	return COLOR_INDEX_NORMAL + selected + (i32_t)mLocked * 2;
}



size_t GrSignalRegion::dataSize() const noexcept {

	if (mSignal)
		return length() * mSignal->bytesPerSample() * mSignal->channelCount();
	
	return 0;
}



size_t GrSignalRegion::monoDataSize() const noexcept {
	
	if (mSignal)
		return length() * mSignal->bytesPerSample();
	
	return 0;
}



const void *GrSignalRegion::dataPtr() const noexcept {

	if (mSignal) {
		if (mChannel < 0)
			return mSignal->dataPtr(0, mLeft);
		else if (mSignal->hasChannelAndData(mChannel))
			return mSignal->dataPtr(mChannel, mLeft);
	}
	
	return nullptr;
}



r32_t GrSignalRegion::freq() const noexcept {

	if (!mSignal)
		return 0;
	
	i32_t sampleCount = length();
	if (sampleCount > 0)
		return (r32_t)mSignal->sampleRate() / sampleCount;
	
	return 0;
}



void GrSignalRegion::setLeftAndRight(i32_t left, i32_t right) noexcept {

	if (mSignal) {
        left = Gr::clampInt32(left, 0, mSignal->lastSampleIndex());
		right = Gr::clampInt32(right, 0, mSignal->lastSampleIndex());
	}
	
	mLeft = GR_MIN(left, right);
	mRight = GR_MAX(left, right);
	
	mSignal->setMustSortRegions();
}



void GrSignalRegion::setLeft(i32_t left) noexcept {
	
	if (mSignal)
		left = Gr::clampInt32(left, 0, mSignal->lastSampleIndex());
	
	mLeft = left;
	if (mLeft > mRight)
		Gr::swapInt32(mLeft, mRight);
	
	if (mSignal)
		mSignal->setMustSortRegions();
}



void GrSignalRegion::setRight(i32_t right) noexcept {
	
	if (mSignal)
		right = Gr::clampInt32(right, 0, mSignal->lastSampleIndex());
	
	mRight = right;
	if (mRight < mLeft)
		Gr::swapInt32(mLeft, mRight);
	
	mSignal->setMustSortRegions();
}



void GrSignalRegion::slipLeft() noexcept {

	i32_t n = length();
	if (mLeft - n < 0) {
		mLeft = 0;
		mRight = mLeft + n - 1;
	}
	else {
		mLeft -= n;
		mRight -= n;
	}
	
	mSignal->setMustSortRegions();
}



void GrSignalRegion::slipRight() noexcept {

	i32_t n = length();
	if (mRight + n > mSignal->lastSampleIndex()) {
		mRight = mSignal->lastSampleIndex();
		mLeft = mRight - n + 1;
	}
	else {
		mLeft += n;
		mRight += n;
	}
	
	mSignal->setMustSortRegions();
}



GrSignal *GrSignalRegion::extractSignal() noexcept {
	
	return extractSignal(false, mSignal->dataType());
}



GrSignal *GrSignalRegion::extractSignal(bool mono, GrDataType dataType) noexcept {

	if (!mSignal)
		return nullptr;
	
	i32_t channelCount = mono ? 1 : mSignal->channelCount();
	GrSignal *extractedSignal = new GrSignal(channelCount, mSignal->sampleRate(), dataType, false, length());
	
	if (!extractedSignal)
		return nullptr;
	
	extractedSignal->copySamples(mSignal, this->length(), this->left(), 0);
	return extractedSignal;
}

	
	
/*
 *	Utilities
 *
 ********************************************************************************/
	
	
r64_t GrSignal::releaseCoef(r64_t startLevel, r64_t endLevel, r64_t minLevel, i32_t sampleRate, r64_t durationSeconds) noexcept {
		
	return releaseCoef(startLevel, endLevel, minLevel, (i32_t)(durationSeconds * sampleRate));
}
	
	
	
r64_t GrSignal::releaseCoef(r64_t startLevel, r64_t endLevel, r64_t minLevel, i32_t sampleCount) noexcept {
		
	if (sampleCount < 1)
		return 0.0;
		
	if (startLevel < minLevel)
		startLevel = minLevel;
	if (endLevel < minLevel)
		endLevel = minLevel;
		
	return Gr::clampReal64(1.0 + (std::log(endLevel) - std::log(startLevel)) / sampleCount, 0, 1);
}
	
	
	
r64_t GrSignal::releaseLength(r64_t startLevel, r64_t endLevel, r64_t minLevel, r64_t coef) noexcept {
		
	if (startLevel < minLevel)
		startLevel = minLevel;
	if (endLevel < minLevel)
		endLevel = minLevel;
		
	r64_t length = std::log10(endLevel / startLevel) / std::log10(coef);
	return length < 0.0 ? 0.0 : length;
}
	

	
r64_t GrSignal::releaseValue(r64_t startLevel, r64_t coef, i32_t t) noexcept {
		
	return startLevel * std::pow(coef, t);
}
