//
//  GrStateList.h
//  GrLib
//
//  Created by Roald Christesen on 16.10.23.
//

/**
 *  !brief  A stack for managing states.
 */

#ifndef __GrStateList_h__
#define __GrStateList_h__

#include "Gr.h"



class GrStateList {
	
protected:
    i32_t mCapacity = 0;
    i32_t mGrowStep = 0;
	i32_t mLength = 0;
    i32_t *mData = nullptr;

public:
    GrStateList(i32_t capacity = 16) noexcept {
        mCapacity = GR_MAX(capacity, 1);
        mGrowStep = mCapacity;
        if (mCapacity > 0) {
            mData = (i32_t *)calloc(mCapacity, sizeof(i32_t));
            if (!mData)
                mCapacity = 0;
        }
    }

    ~GrArray() noexcept {
        free(mData);
    }

    
	virtual const char *className() const noexcept { return "GrStateList"; }

    // Stack

    void push(i32_t value) noexcept {
        addElement();
        if (auto d = lastElementPtr()) {
            *d = value;
        }
    }

    T pop() noexcept {
        T value = 0;
        if (auto d = lastElementPtr()) {
            value = *d;
            removeLastElement();
        }

        return value;
    }

	void clear() noexcept { mLength = 0; }

    T* addElement() noexcept {
        
        if (mLength >= mCapacity) {
            
            // Array must grow
            
            i32_t newCapacity = mCapacity + mGrowStep;
            T *newData = (T *)realloc(mData, sizeof(T) * newCapacity);
            if (!newData) {
                return nullptr;
            }

            mData = newData;
            mCapacity = newCapacity;
        }


        mLength++;

        if (mInitFunction) {
            mInitFunction(elementPtrAtIndex(mLength - 1));
        }

        return elementPtrAtIndex(mLength - 1);
    }


    bool removeElementAtIndex(i32_t index) noexcept {
        
        if (hasElementAtIndex(index)) {

            if (index == mLength - 1) {        // Last element
                mLength--;
                return true;
            }
            else {
                size_t elementSize = sizeof(T);
                u8_t *s = (u8_t *)elementPtrAtIndex(index + 1);
                u8_t *d = (u8_t *)elementPtrAtIndex(index);
                for (i32_t i = index; i < mLength - 1; i++) {
                    memcpy(d, s, elementSize);
                    s += elementSize;
                    d += elementSize;
                }
                
                mLength--;
            }
        }

        return false;
    }

    
    
    bool removeLastElement() noexcept { return removeElementAtIndex(mLength - 1); }

	void setSortCompareFunction(GrSortCompareFunction function) noexcept { mSortCompareFunction = function; }

    void sort() noexcept {
        if (mSortCompareFunction && mLength > 1)
            qsort(mData, mLength, sizeof(T), mSortCompareFunction);
    }
};



/**
 *  !brief  Iterator for stepping through array of type GrArray.
 *
 *  Data can be any type, struct or object.
 */

template <class T>
class GrArrayIterator {

	friend class GrArray<T>;
	
protected:
	const GrArray<T> *mArray = nullptr;
	i32_t mIndex = 0;
	i32_t mFirstIndex = 0;
	i32_t mLastIndex = 0;
	i32_t mStep = 1;
	bool mReverseFlag = false;
			
public:
    GrArrayIterator(const GrArray<T> *array, bool reverseFlag = false) noexcept {
        mArray = array;
        mReverseFlag = reverseFlag;
        reset();
    }

    GrArrayIterator(const GrArray<T> &array, bool reverseFlag = false) noexcept {
        mArray = &array;
        mReverseFlag = reverseFlag;
        reset();
    }

	i32_t index() const noexcept { return mIndex - mStep; }
	i32_t lastIndex() const noexcept { return mLastIndex; }
	i32_t length() const noexcept { return mLastIndex + 1; }
	bool isFirstElement() const noexcept { return mIndex == mFirstIndex; }
	bool isLastElement() const noexcept { return mIndex == mLastIndex; }
	
    T *next() noexcept {
        if (mIndex < mFirstIndex || mIndex > mLastIndex) {
            reset();
            return nullptr;
        }
        T *element = mArray ? mArray->elementPtrAtIndex(mIndex) : nullptr;
        mIndex += mStep;
        return element;
    }

    void reset() noexcept {
        if (mArray) {
            mFirstIndex = 0;
            mLastIndex = mArray->length() - 1;
            mIndex = mReverseFlag ? mLastIndex : 0;
            mStep = mReverseFlag ? -1 : 1;
        }
    }
};
		


#endif  /* __GrArray_h__ */
