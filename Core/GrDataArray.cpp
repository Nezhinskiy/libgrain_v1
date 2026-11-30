//
//  GrDataArray.cpp
//  GrLib
//
//  Created by Roald Christesen on 01.08.23.
//

#include "GrDataArray.h"
#include "Gr.h"



/*
 *  GrDataArray
 *
 ********************************************************************************/


GrDataArray::GrDataArray(size_t elementSize, i32_t capacity) noexcept {

	mElementSize = GR_MAX(elementSize, 1);
    mCapacity = GR_MAX(capacity, 0);
	mGrowStep = mCapacity;
    
	if (mCapacity > 0) {
		mData = (void *)malloc((size_t)mElementSize * mCapacity);
		if (!mData)
			mCapacity = 0;
	}
}



GrDataArray::~GrDataArray() noexcept {
	
	free(mData);
}



void *GrDataArray::elementPtrAtIndex(i32_t index) const noexcept {
	
	return hasElementAtIndex(index) ? ((i8_t *)mData) + (index * mElementSize) : nullptr;
}



void *GrDataArray::addElement() noexcept {
	
	if (mLength >= mCapacity) {
		
		// Array must grow
		
		i32_t newCapacity = mCapacity + mGrowStep;
		void *newData = (void *)realloc(mData, (size_t)mElementSize * newCapacity);
        if (!newData) {
            return nullptr;
        }

        mData = newData;
		mCapacity = newCapacity;
	}
	
	mLength++;
	return elementPtrAtIndex(mLength - 1);
}



bool GrDataArray::removeElementAtIndex(i32_t index) noexcept {
	
	if (hasElementAtIndex(index)) {

		if (index == mLength - 1) {		// Last element
			mLength--;
			return true;
		}
		else {
			u8_t *s = (u8_t *)elementPtrAtIndex(index + 1);
			u8_t *d = (u8_t *)elementPtrAtIndex(index);
			for (i32_t i = index; i < mLength - 1; i++) {
				memcpy(d, s, mElementSize);
				s += mElementSize;
				d += mElementSize;
			}
			
			mLength--;
		}
	}

	return false;
}



void GrDataArray::sort() noexcept {

	if (mSortCompareFunction && mLength > 1)
		qsort(mData, mLength, mElementSize, mSortCompareFunction);
}



/*
 *	GrDataArrayIterator
 *
 ********************************************************************************/


GrDataArrayIterator::GrDataArrayIterator(const GrDataArray *array, bool reverseFlag) noexcept {
	
	mArray = array;
	mReverseFlag = reverseFlag;
	reset();
}



void *GrDataArrayIterator::next() noexcept {
	
	if (mIndex < mFirstIndex || mIndex > mLastIndex) {
		reset();
		return nullptr;
	}
	
	void *element = mArray ? mArray->elementPtrAtIndex(mIndex) : nullptr;
	mIndex += mStep;
	return element;
}



void GrDataArrayIterator::reset() noexcept {
	
	if (mArray) {
		mFirstIndex = 0;
		mLastIndex = mArray->length() - 1;
		mIndex = mReverseFlag ? mLastIndex : 0;
		mStep = mReverseFlag ? -1 : 1;
	}
}


