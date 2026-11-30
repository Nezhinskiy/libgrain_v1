//
//  GrMemFixedSizePool.h
//  GrLib
//
//  Created by Roald Christesen on 17.03.14.
//

#ifndef __GrMemFixedSizePool_h__
#define __GrMemFixedSizePool_h__

#include "Gr.h"



class GrMemFixedSizePool {

public:
	enum {
		INDEX_MEM_SIZE = 8		        // sizeof(u32_t), but must be 8 byte aligned! 4 bytes will be unused
	};
	
protected:
	u32_t mCapacity = 0;				// Max number of blocks
	size_t mBlockSize = 0;				// Size of each block
	u32_t mFreeBlockCount = 0;			// Number of remaining blocks
	i8_t *mMemBase = nullptr;			// Beginning of memory pool
	i8_t *mLastBlockPtr = nullptr;		// Pointer to last block
	u32_t mNextIndex = 0;				// Index of next free block

	u32_t _mAllocErrCount = 0;			// Counter for errors in calls of alloc(...)
	u32_t _mFreeErrCount = 0;			// Counter for errors in calls of free(...)

	
public:
	GrMemFixedSizePool() noexcept {}
	virtual ~GrMemFixedSizePool() noexcept;


	size_t getMemSize() const noexcept { return mBlockSize * mCapacity; }
	u32_t getFreeBlockCount() const noexcept { return mFreeBlockCount; }

	
	void createPool(size_t blockSize, u32_t capacity) noexcept;
	void destroyPool() noexcept;
	
	void _writeNextIndex(u32_t index, u32_t nextIndex) noexcept;
	u32_t _readNextIndex(u32_t index) noexcept;
	i8_t *_blockPtrByIndex(u32_t index) noexcept;
	i32_t _indexByBlockPtr(const i8_t *ptr) noexcept;
	bool _isBlockPtr(const void *ptr) const noexcept;
	bool _isBlockUsed(const void *ptr) const noexcept { return (*((u32_t *)ptr) == UINT32_MAX); }
	void _setBlockUsed(const void *ptr) const noexcept { *((u32_t *)ptr) = UINT32_MAX; }

	void *alloc() noexcept;
	bool free(void *ptr) noexcept;
	void *getObject(u32_t index) noexcept;
	
};



#endif  /* __GrMemFixedSizePool_h__ */
