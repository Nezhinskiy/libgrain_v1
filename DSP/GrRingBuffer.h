//
//  GrRingBuffer.h
//  GrLib
//
//  Created by Roald Christesen on 03.03.16.
//

#ifndef __GrRingBuffer_h__
#define __GrRingBuffer_h__

#include "GrRefOb.h"



class GrRingBuffer : public GrRefOb {

protected:
	i32_t mLength = 0;
	i32_t mReadPos = 0;
	i32_t mWritePos = 0;
	r32_t *mData = nullptr;
	bool mUseExternalMem = false;


public:
	GrRingBuffer() noexcept {}
	GrRingBuffer(i32_t length) noexcept;
	GrRingBuffer(i32_t length, r32_t *mem) noexcept;
	~GrRingBuffer() noexcept;
	
	virtual const char *className() const noexcept override { return "GrRingBuffer"; }
	

	i32_t getLength() const noexcept { return mLength; }
	i32_t getReadPos() const noexcept { return mReadPos; }
	i32_t getWritePos() const noexcept { return mWritePos; }
	r32_t *getDataPtr() const noexcept { return mData; }
	bool usesExternalMemory() const noexcept { return mUseExternalMem; }
	bool isUsable() const noexcept { return mData != nullptr && mLength > 0; }
	r32_t getValue(i32_t index) const noexcept { return mData ? mData[readPosFromIndex(index)] : 0; }


	void setUpExternalMem(i32_t length, r32_t *mem) noexcept;

	i32_t setReadPos(i32_t pos) noexcept;
	i32_t setWritePos(i32_t pos) noexcept;
	void setValue(i32_t index, r32_t value) noexcept;


	r32_t read() noexcept;
	void read(i32_t length, i32_t step, r32_t *outValues) noexcept;

	void write(r32_t value) noexcept;
	void write(const r32_t *values, i32_t length) noexcept;
	
	void add(r32_t value) noexcept;
	void add(const r32_t *values, i32_t length) noexcept;

	void clear() noexcept;
	void clear(i32_t length) noexcept;

	i32_t readPosFromIndex(i32_t index) const noexcept;
	i32_t writePosFromIndex(i32_t index) const noexcept;

	void skipRead() noexcept;
	void shiftReadPos(i32_t n) noexcept;
	void shiftWritePos(i32_t n) noexcept;
	
	r32_t getWindowedSum(i32_t index, r32_t *windowData, i32_t windowWidth) noexcept;
};



#endif  /* __GrRingBuffer_h__ */
