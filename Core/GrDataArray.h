//
//  GrDataArray.h
//  GrLib
//
//  Created by Roald Christesen on 01.08.23.
//

#ifndef __GrDataArray_h__
#define __GrDataArray_h__

#include "Gr.h"
#include "GrRefOb.h"



class GrDataArray : public GrRefOb {
	
protected:
    size_t mElementSize = 0;
	i32_t mCapacity = 0;
	i32_t mLength = 0;
	i32_t mGrowStep = 0;
	void *mData = nullptr;
	
	GrSortCompareFunction mSortCompareFunction = nullptr;

	
public:
    GrDataArray(size_t elementSize, i32_t capacity = 0) noexcept;
	~GrDataArray() noexcept;

	virtual const char *className() const noexcept { return "GrDataArray"; }

	bool hasElementAtIndex(i32_t index) const noexcept { return index >= 0 && index < mLength && mData; }

    size_t elementSize() const noexcept { return mElementSize; }
    i32_t length() const noexcept { return mLength; }
    static i32_t length(const GrDataArray *array) noexcept { return array ? array->length() : 0; }

    i32_t lastIndex() const noexcept { return mLength - 1; }
	i32_t capacity() const noexcept { return mCapacity; }
	i32_t growStep() const noexcept { return mGrowStep; }
	void *data() const noexcept { return mData; }

	void *elementPtrAtIndex(i32_t index) const noexcept;
	static void *elementPtrAtIndex(GrDataArray *array, i32_t index) noexcept {
		return array ? array->elementPtrAtIndex(index) : nullptr;
	}

	
	void *firstElementPtr() const noexcept { return elementPtrAtIndex(0); }
	void *lastElementPtr() const noexcept { return mLength > 0 ? elementPtrAtIndex(mLength - 1) : nullptr; }


	void clear() noexcept { mLength = 0; }
	void *addElement() noexcept;
	bool removeElementAtIndex(i32_t index) noexcept;
    bool removeLastElement() noexcept { return removeElementAtIndex(mLength - 1); }

	void setSortCompareFunction(GrSortCompareFunction function) noexcept { mSortCompareFunction = function; }
	void sort() noexcept;
};



class GrDataArrayIterator {

	friend class GrDataArray;
	
protected:
	const GrDataArray *mArray = nullptr;
	i32_t mIndex = 0;
	i32_t mFirstIndex = 0;
	i32_t mLastIndex = 0;
	i32_t mStep = 1;
	bool mReverseFlag = false;
			
public:
    GrDataArrayIterator(const GrDataArray *array, bool reverseFlag = false) noexcept;

	i32_t getIndex() const noexcept { return mIndex - mStep; }
	i32_t getLastIndex() const noexcept { return mLastIndex; }
	i32_t getLength() const noexcept { return mLastIndex + 1; }
	bool isFirstElement() const noexcept { return mIndex == mFirstIndex; }
	bool isLastElement() const noexcept { return mIndex == mLastIndex; }
	
	void *next() noexcept;
	void reset() noexcept;
};
		


#endif  /* __GrDataArray_h__ */
