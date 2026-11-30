//
//  GrMemFixedSizePool.cpp
//  GrLib
//
//  Created by Roald Christesen on 17.03.14.
//

#include "GrMemFixedSizePool.h"



GrMemFixedSizePool::~GrMemFixedSizePool() noexcept {
	
	destroyPool();
}



void GrMemFixedSizePool::createPool(size_t blockSize, u32_t capacity) noexcept {

	mCapacity = capacity;
	mBlockSize = blockSize + INDEX_MEM_SIZE;		// First u32_t is for index
    
	if (mBlockSize % 8 > 0)
		mBlockSize = ((mBlockSize >> 3) + 1) << 3;  // // 64 bit aligned

	mMemBase = (i8_t *)malloc((size_t)mBlockSize * mCapacity);
	mFreeBlockCount = mCapacity;
	mNextIndex = 0;
	_mAllocErrCount = 0;
	_mFreeErrCount = 0;


	// Initialize each block with index to next free block

	for (u32_t i = 0; i < mCapacity; i++)
		_writeNextIndex(i, i + 1);
	
	mLastBlockPtr = _blockPtrByIndex(mCapacity - 1);
}



void GrMemFixedSizePool::destroyPool() noexcept {

	free(mMemBase);

	mCapacity = 0;
	mBlockSize = 0;
	mFreeBlockCount = 0;
	mMemBase = nullptr;
	mNextIndex = 0;
	_mAllocErrCount = 0;
	_mFreeErrCount = 0;
}



void GrMemFixedSizePool::_writeNextIndex(u32_t index, u32_t nextIndex) noexcept {
	
	u32_t *ptr = (u32_t *)_blockPtrByIndex(index);
	*ptr = nextIndex;
}



u32_t GrMemFixedSizePool::_readNextIndex(u32_t index) noexcept {

	u32_t *ptr = (u32_t *)_blockPtrByIndex(index);
	return *ptr;
}



i8_t *GrMemFixedSizePool::_blockPtrByIndex(u32_t index) noexcept {
	
	return mMemBase + (mBlockSize * index);
}



i32_t GrMemFixedSizePool::_indexByBlockPtr(const i8_t *ptr) noexcept {
	
	return (u32_t)(((size_t)(ptr - mMemBase)) / mBlockSize);
}



bool GrMemFixedSizePool::_isBlockPtr(const void *ptr) const noexcept {
	
	if (ptr < mMemBase || ptr > mLastBlockPtr) {
		return false;
	}
	
	i64_t offset = (i64_t)ptr - (i64_t)mMemBase;
	if (offset % mBlockSize) {
		return false;
	}
	
	return true;
}



void *GrMemFixedSizePool::alloc() noexcept {

	void *ptr = nullptr;

	if (mFreeBlockCount > 0) {
		ptr = (void *)_blockPtrByIndex(mNextIndex);
		u32_t nextIndex = _readNextIndex(mNextIndex);
		if (_isBlockUsed(ptr)) {
			ptr = nullptr;
			_mAllocErrCount++;
		}
		else {
			_setBlockUsed(ptr);
			mNextIndex = nextIndex;
			--mFreeBlockCount;
		}
	}

	return (u8_t *)ptr + INDEX_MEM_SIZE;		// Returns a pointer to the object (not the index)
}
	


bool GrMemFixedSizePool::free(void *ptr) noexcept {

	bool result = false;

	if (ptr) {

		ptr = (u8_t *)ptr - INDEX_MEM_SIZE;	// Shift to block address

		if (_isBlockPtr(ptr)) {
			if (_isBlockUsed(ptr)) {	// Unused block can not be freed!
				*((u32_t *)ptr) = mNextIndex;
				mNextIndex = _indexByBlockPtr((i8_t *)ptr);
				++mFreeBlockCount;
				result = true;
			}
		}
	}

	if (!result)
		_mFreeErrCount++;

	return result;
}



void *GrMemFixedSizePool::getObject(u32_t index) noexcept {
	
	void *result = nullptr;

	if (index < mCapacity) {
		u32_t *ptr = (u32_t *)_blockPtrByIndex(index);
		if (*ptr == UINT32_MAX)
			result = (u8_t *)ptr + INDEX_MEM_SIZE;
	}
	
	return result;
}



