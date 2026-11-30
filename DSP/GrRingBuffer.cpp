//
//  GrRingBuffer.cpp
//  GrLib
//
//  Created by Roald Christesen on 03.03.16.
//

#include "GrRingBuffer.h"



GrRingBuffer::GrRingBuffer(i32_t length) noexcept {

	mLength = length;
	mData = (r32_t *)malloc(length * sizeof(r32_t));
	mUseExternalMem = false;
}



GrRingBuffer::GrRingBuffer(i32_t length, r32_t *mem) noexcept {

	mData = nullptr;
	mUseExternalMem = false;
	setUpExternalMem(length, mem);
}



GrRingBuffer::~GrRingBuffer() noexcept {

	if (!mUseExternalMem)
		free(mData);
}



void GrRingBuffer::setUpExternalMem(i32_t length, r32_t *mem) noexcept {

	if (mData && !mUseExternalMem) {
		free(mData);
	}
	
	mLength = length;
	mReadPos = 0;
	mWritePos = 0;
	mData = mem;
	mUseExternalMem = true;
}



i32_t GrRingBuffer::setReadPos(i32_t pos) noexcept {

	if (pos >= mLength)
		pos -= (pos / mLength) * mLength;
	else if (pos < 0)
		pos += (-pos / mLength + 1) * mLength;
	
	mReadPos = pos;
	return mReadPos;
}



i32_t GrRingBuffer::setWritePos(i32_t pos) noexcept {
	
	if (pos >= mLength)
		pos -= (pos / mLength) * mLength;
	else if (pos < 0)
		pos += (-pos / mLength + 1) * mLength;
	
	mWritePos = pos;
	return mWritePos;
}



void GrRingBuffer::setValue(i32_t index, r32_t value) noexcept {
	
	if (mData)
		mData[writePosFromIndex(index)] = value;
}



r32_t GrRingBuffer::read() noexcept {

	if (!mData)
		return 0;

	i32_t pos = mReadPos;
	
	mReadPos++;
	if (mReadPos >= mLength)
		mReadPos = 0;

	return mData[pos];
}



void GrRingBuffer::read(i32_t length, i32_t step, r32_t *outValues) noexcept {
	
	if (mData && outValues) {
		
		r32_t *d = outValues;
		for (i32_t i = 0; i < length; i++) {
			*d = mData[mReadPos];
			mReadPos++;
			if (mReadPos >= mLength)
				mReadPos = 0;
			d += step;
		}
	}
}



void GrRingBuffer::write(r32_t value) noexcept {

	if (mData) {
		mData[mWritePos] = value;
		mWritePos++;
		if (mWritePos >= mLength)
			mWritePos = 0;
	}
}



void GrRingBuffer::write(const r32_t *values, i32_t length) noexcept {
	
	if (mData && values) {
		
		for (i32_t i = 0; i < length; i++) {
			mData[mWritePos] = values[i];
			mWritePos++;
			if (mWritePos >= mLength)
				mWritePos = 0;
		}
	}
}



void GrRingBuffer::add(r32_t value) noexcept {
	
	if (mData) {
		mData[mWritePos] += value;
		mWritePos++;
		if (mWritePos >= mLength)
			mWritePos = 0;
	}
}



void GrRingBuffer::add(const r32_t *values, i32_t length) noexcept {
	
	if (mData && values) {
		
		for (i32_t i = 0; i < length; i++) {
			mData[mWritePos] += values[i];
			mWritePos++;
			if (mWritePos >= mLength)
				mWritePos = 0;
		}
	}
}



void GrRingBuffer::clear() noexcept {

	Gr::clear(mData, mLength);
}



void GrRingBuffer::clear(i32_t length) noexcept {
	
	if (mData) {
		i32_t pos = mWritePos;
		for (i32_t i = 0; i < length; i++) {
			mData[pos] = 0;
			pos++;
			if (pos >= mLength)
				pos = 0;
		}
	}
}



i32_t GrRingBuffer::readPosFromIndex(i32_t index) const noexcept {

	index += mReadPos;
	if (index < 0) {
		index += ((-index / mLength + 1) * mLength);
	}
	else if (index >= mLength) {
		index -= (index / mLength) * mLength;
	}
	
	return index;
}



i32_t GrRingBuffer::writePosFromIndex(i32_t index) const noexcept {
	
	index += mWritePos;
	if (index < 0) {
		index += ((-index / mLength + 1) * mLength);
	}
	else if (index >= mLength) {
		index -= (index / mLength) * mLength;
	}
	
	return index;
}



void GrRingBuffer::skipRead() noexcept {
	
	mReadPos++;
	if (mReadPos >= mLength)
		mReadPos = 0;
}



void GrRingBuffer::shiftReadPos(i32_t n) noexcept {
	
	setReadPos(mReadPos + n);
}



void GrRingBuffer::shiftWritePos(i32_t n) noexcept {

	setWritePos(mWritePos + n);
}



r32_t GrRingBuffer::getWindowedSum(i32_t index, r32_t *windowData, i32_t windowWidth) noexcept {
	
	r32_t sum = 0;
	
	if (windowData && windowWidth > 0) {
		i32_t j = index - windowWidth / 2;
		for (i32_t i = 0; i < windowWidth; i++, j++) {
			sum += getValue(j) * windowData[i];
		}
	}
	
	return sum;
}







