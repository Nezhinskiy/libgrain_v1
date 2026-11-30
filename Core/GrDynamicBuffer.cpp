//
//  GrDynamicBuffer.cpp
//  GrLib
//
//  Created by Roald Christesen on 17.03.14.
//

#include "GrDynamicBuffer.h"



GrDynamicBuffer::GrDynamicBuffer(size_t size) noexcept : GrRefOb() {

	mMemCapacity = size;
	mMemSize = size;
	mMemData = size > 0 ? (void *)malloc(size) : nullptr;
	mMemMaxSize = mMemSize;
}



GrDynamicBuffer::~GrDynamicBuffer() noexcept {

	free(mMemData);
}



void GrDynamicBuffer::useMemory(size_t size) {

	if (size > mMemShrinkCapacity)
		mMemShrinkCapacity = size;
	
	if (size > mMemCapacity) {

		// Grow

		void *newMemData = realloc(mMemData, size);
		if (!newMemData)
            Gr::exc(Gr::ERR_MEM_CANT_GROW);
		
		mMemData = newMemData;
		mMemCapacity = size;
		mMemShrinkTime = mMemShrinkDelay;
		mMemShrinkCapacity = 0;
		
		if (size > mMemMaxSize)
			mMemMaxSize = size;
	}
	else {
		mMemShrinkTime--;
		if (mMemShrinkTime == 0) {

			// Shrink
			
			if (mMemShrinkCapacity < mMemCapacity) {
				void *newMemData = realloc(mMemData, mMemShrinkCapacity);
				if (!newMemData)
					return;

				mMemData = newMemData;
				mMemCapacity = mMemShrinkCapacity;
			}
			
			mMemShrinkTime = mMemShrinkDelay;
			mMemShrinkCapacity = 0;
		}
	}
	
	mMemSize = size;
}
