//
//  GrainMem.h
//  GrainLib
//
//  Created by Roald Christesen on 17.03.14.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//

#ifndef GrainMem_h
#define GrainMem_h



#include "GrainTypes.h"



class GrainMemPool;



class GrainMem {

public:
	GrainMemPool *_memPool;
	fourcc_t _memLabel;
	size_t _memIndex;
	size_t _memSize;
	void *_memData;
	size_t _memRefCount;
	GrainMem *_memNext;
	GrainMem *_memPrev;
	grain_err_t _memErrCode;
	
	
public:
	GrainMem(GrainMemPool *memPool, size_t size, fourcc_t label, bool allocFlag = true);
	virtual ~GrainMem();
	

	grain_err_t getMemErrCode();
	
	GrainMem *retain();
	GrainMem *release();
	virtual void _delete();
	
	void *memAlloc(size_t size);
	void memFree(void **ptr);
	void memFree(void **ptr, size_t size);

	void addToMemSize(size_t amount);
	void subtractFromMemSize(size_t amount);

	virtual void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout);
};



class GrainMemPool {

public:
	fourcc_t _poolLabel;
	GrainMem *_firstMem;
	size_t _memCount;
	size_t _poolSize;
	size_t _nextMemIndex;

	size_t _statsMallocCount;
	size_t _statsObjectCount;
	size_t _statsObjectDeleteCount;

public:
	GrainMemPool(fourcc_t label);
	~GrainMemPool();
	
	size_t countMemByLabel(fourcc_t label);

	size_t removeAll();
	void removeMem(GrainMem *mem);
	size_t removeMemByLabel(fourcc_t label);

	virtual void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout);
};




#endif
