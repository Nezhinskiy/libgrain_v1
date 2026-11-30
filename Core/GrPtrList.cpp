//
//  GrPtrList.cpp
//  libgrain
//
//  Created by Roald Christesen on 14.01.16.
//

#include "GrPtrList.h"
#include <stdlib.h>



GrPtrList::GrPtrList(i32_t capacity) noexcept : GrRefOb(){
	
	mCapacity = GR_MAX(capacity, 1);
	mGrowStep = mCapacity;
	
	if (mCapacity > 0) {
		mData = (void **)malloc(sizeof(void *) * mCapacity);
		if (!mData)
			mCapacity = 0;
	}
}



GrPtrList::~GrPtrList() noexcept {

	free(mData);
}



bool GrPtrList::addPtr(void *ptr) noexcept {

	if (ptr) {
		if (mLength + 1 > mCapacity) {
			i32_t newCapacity = mCapacity + mGrowStep;
			void **newData = (void **)realloc(mData, sizeof(void *) * newCapacity);
			if (!newData)
				return false;
			
			mCapacity = newCapacity;
			mData = newData;
		}
		
		mData[mLength] = ptr;
		mLength++;
	}
	
	return true;
}



bool GrPtrList::removePtr(void *ptr) noexcept {

	if (mData) {
		for (i32_t i = 0; i < mLength; i++) {
			if (mData[i] == ptr) {
				for (i32_t j = i; j < mLength - 1; j++) {
					mData[j] = mData[j + 1];
				}
				mLength--;
				return true;
			}
		}
	}
	
	return false;
}



void *GrPtrList::getPtr(i32_t index) {
	return (!mData || index < 0 || index >= mLength) ?  nullptr : mData[index];
}



void GrPtrList::sort() noexcept {

	if (_mSortCompareFunction)
		qsort(mData, mLength, sizeof(void *), _mSortCompareFunction);
}



