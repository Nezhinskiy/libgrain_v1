//
//  GrainMem.mm
//  GrainLib
//
//  Created by Roald Christesen on 17.03.14.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//

#include "GrainMem.h"
#include "Grain.h"
#include "GrainLog.h"
#include "GrainApp.h"



#pragma mark -
#pragma mark GrainMem



GrainMem::GrainMem(GrainMemPool *memPool, size_t size, fourcc_t label, bool allocFlag) {

	_memErrCode = Grain::ERR_NONE;

	_memPool = memPool;
	
	_memLabel = label;	// TODO: Rename to '_memTag'?
	_memIndex = _memPool->_nextMemIndex;
	_memPool->_nextMemIndex++;

	_memData = nullptr;
	_memSize = size;
	
	if (allocFlag && size > 0) {
		_memData = malloc(size);
		_memPool->_statsMallocCount++;
	}

	_memPool->_memCount++;
	_memPool->_poolSize += size;

	if (_memPool->_firstMem)
		_memPool->_firstMem->_memPrev = this;
	_memNext = memPool->_firstMem;
	_memPrev = nullptr;
	_memPool->_firstMem = this;
	
	_memRefCount = 1;
	
	_memPool->_statsObjectCount++;
}



GrainMem::~GrainMem() {

	if (_memData) {
		free(_memData);
		_memPool->_statsMallocCount--;
	}
	
	_memPool->_statsObjectCount--;
}



grain_err_t GrainMem::getMemErrCode() { return _memErrCode; }



GrainMem *GrainMem::retain() {
	_memRefCount++;
	return this;
}



GrainMem *GrainMem::release() {

	_memRefCount--;

	if (_memRefCount <= 0) {
		_delete();
		return nullptr;
	}
	
	return this;
}



void GrainMem::_delete() {
	_memPool->removeMem(this);
	delete this;
}



void *GrainMem::memAlloc(size_t size) {
	void *ptr = malloc(size);
	if (ptr)
		addToMemSize(size);

	return ptr;
}



void GrainMem::memFree(void **ptr) {
	if (!ptr)
		return;

	free(*ptr);
	*ptr = nullptr;
}



void GrainMem::memFree(void **ptr, size_t size) {
	if (size < 1 || !ptr)
		return;

	if (*ptr) {
		subtractFromMemSize(size);
		free(*ptr);
		*ptr = nullptr;
	}
}



void GrainMem::addToMemSize(size_t amount) {
	_memSize += amount;
	_memPool->_poolSize += amount;
}



void GrainMem::subtractFromMemSize(size_t amount) {
	_memSize -= amount;
	_memPool->_poolSize -= amount;
}



void GrainMem::writeLog(const char *name, int16_t indent, FILE *stream) {

	GrainLogString(stream, indent, name ? name : "GrainMem");
	indent++;

	char fourCCString[GRAIN_FOURCC_STRING_LENGTH];
	
	if (_memPool)
		GrainLog(stream, indent, "_memPool->_poolLabel: %s\n", Grain::fourCCToStr(this->_memPool->_poolLabel, fourCCString));
	GrainLog(stream, indent, "_memLabel: %s\n", Grain::fourCCToStr(this->_memLabel, fourCCString));

	GrainLog(stream, indent, "_memIndex: %zu\n", this->_memIndex);
	GrainLog(stream, indent, "_memSize: %zu\n", this->_memSize);
	GrainLog(stream, indent, "_memData: %ld\n", (long)_memData);
	GrainLog(stream, indent, "_memRefCount: %zu\n", this->_memRefCount);
	
//	GrainMem *_memNext;
//	GrainMem *_memPrev;
}



#pragma mark -
#pragma mark GrainMemPool


GrainMemPool::GrainMemPool(fourcc_t label) {

	_poolLabel = label;
	_firstMem = nullptr;
	_memCount = 0;
	_poolSize = 0;
	_nextMemIndex = 0;
	
	_statsMallocCount = 0;
	_statsObjectCount = 0;
	_statsObjectDeleteCount = 0;
}



GrainMemPool::~GrainMemPool() {

	// TODO: Test
	
	GrainMem *m = _firstMem;
	while (m) {
		GrainMem *next = m->_memNext;
		m->_delete();
		m = next;
	}
}



size_t GrainMemPool::countMemByLabel(fourcc_t label) {

	size_t n = 0;
	
	GrainMem *m = _firstMem;
	while (m) {
		GrainMem *next = m->_memNext;
		if (m->_memLabel == label)
			n++;
		m = next;
	}

	return n;
}



size_t GrainMemPool::removeAll() {

	size_t n = 0;

	GrainMem *m = _firstMem;
	while (m) {
		GrainMem *next = m->_memNext;
		m->_delete();
		n++;
		m = next;
	}
	
	return n;
}



void GrainMemPool::removeMem(GrainMem *mem) {

	if (!mem)
		return;

	GrainMem *prev = mem->_memPrev;
	GrainMem *next = mem->_memNext;

	_memCount--;

	if (_firstMem == mem)
		_firstMem = next;

	if (prev)
		prev->_memNext = next;
	if (next)
		next->_memPrev = prev;
	
	_statsObjectDeleteCount++;
}



size_t GrainMemPool::removeMemByLabel(fourcc_t label) {

	size_t n = 0;

	GrainMem *m = _firstMem;
	while (m) {
		GrainMem *next = m->_memNext;
		if (m->_memLabel == label) {
			m->_delete();
			n++;
		}
		m = next;
	}

	return n;
}



void GrainMemPool::writeLog(const char *name, int16_t indent, FILE *stream) {

	GrainLogString(stream, indent, name ? name : "GrainMemPool");
	indent++;
	
	char fourCCString[GRAIN_FOURCC_STRING_LENGTH];
	
	GrainLog(stream, indent, "_poolLabel: %s\n", Grain::fourCCToStr(this->_poolLabel, fourCCString));
	
	GrainLog(stream, indent, "_memCount: %zu\n", this->_memCount);
	GrainLog(stream, indent, "_poolSize: %zu Bytes, %.1f MBytes\n", this->_poolSize, (real64_t)this->_poolSize / GRAIN_MBYTE_SIZE);
	
	GrainLog(stream, indent, "_statsMallocCount: %zu\n", this->_statsMallocCount);
	GrainLog(stream, indent, "_statsObjectCount: %zu\n", this->_statsObjectCount);
	GrainLog(stream, indent, "_statsObjectDeleteCount: %zu\n", this->_statsObjectDeleteCount);

	GrainLog(stream, indent, "Allocated memory (index, size, refCount, label):\n");
	indent++;

	
	GrainMem *mem = _firstMem;
	while (mem) {
		char fourCCString[GRAIN_FOURCC_STRING_LENGTH];
//		char fourCCDescription[Grain::FOURCC_DESCRIPTION_MAX_STRING_LENGTH];
		
		GrainLog(stream, indent, "%zu, %zu, %zu, %s\n",
				 mem->_memIndex,
				 mem->_memSize,
				 mem->_memRefCount,
				 Grain::fourCCToStr(mem->_memLabel, fourCCString));
		mem = mem->_memNext;

		// TODO: Only show the first 10 or so
	}
	
	indent--;
}

