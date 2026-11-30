//
//  GrDynamicBuffer.h
//  GrLib
//
//  Created by Roald Christesen on 17.03.14.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//

#ifndef __GrDynamicBuffer_h__
#define __GrDynamicBuffer_h__



#include "GrRefOb.h"



class GrDynamicBuffer : public GrRefOb {

public:
	size_t mMemSize = 0;            // Current used size
	size_t mMemCapacity = 0;        // Current capacity
	void *mMemData = nullptr;
	size_t mMemMaxSize = 0;         // Maximum size used during progam run time
	bool mMemShrink = true;         // true = use shrink mechanism
	i32_t mMemShrinkDelay = 100;    // 0 = Shrinks at no time
	i32_t mMemShrinkTime = 100;		// Counter for non shrinking time
	size_t mMemShrinkCapacity = 0;  // Capacity after shrinking

	
public:
	GrDynamicBuffer(size_t size) noexcept;
	~GrDynamicBuffer() noexcept;

	virtual const char *className() const noexcept { return "GrDynamicBuffer"; }
	
	void useMemory(size_t size);

	i8_t *getDataPtrInt8() noexcept { return (i8_t *)mMemData; }
	u8_t *getDataPtrUInt8() noexcept { return (u8_t *)mMemData; }
	i16_t *getDataPtrInt16() noexcept { return (i16_t *)mMemData; }
	u16_t *getDataPtrUInt16() noexcept { return (u16_t *)mMemData; }
	i32_t *getDataPtrInt32() noexcept { return (i32_t *)mMemData; }
	u32_t *getDataPtrUInt32() noexcept { return (u32_t *)mMemData; }
	r32_t *getDataPtrReal32() noexcept { return (r32_t *)mMemData; }
	r64_t *getDataPtrReal64() noexcept { return (r64_t *)mMemData; }
	
};



#endif  /* __GrDynamicBuffer_h__ */
