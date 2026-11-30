//
//  GrArray.h
//  GrLib
//
//  Created by Roald Christesen on 27.03.16.
//

/**
 *  @brief Class for handling dynamic sized arrays of data.
 *
 *  Data can be any type, struct or object.
 */

#ifndef __GrArray_h__
#define __GrArray_h__

#include "Gr.h"
#include "GrRefOb.h"
#include "GrVec2.h"
#include "GrVec3.h"
#include "GrString.h"



template <class T>
class GrArray : public GrRefOb {
    
public:
	
protected:
    i32_t mCapacity = 0;
	i32_t mLength = 0;
	i32_t mGrowStep = 0;
	T *mData = nullptr;
	
	GrSortCompareFunction mSortCompareFunction = nullptr;
    GrArrayMemAction mMemFunc = nullptr;
	
public:
    GrArray(i32_t capacity, GrArrayMemAction memFunc) noexcept {
        _init(capacity, memFunc);
    }
    
    ~GrArray() noexcept {
        free(mData);
    }

    
	virtual const char *className() const noexcept { return "GrArray"; }

    void _init(i32_t capacity, GrArrayMemAction memFunc) {
        mCapacity = GR_MAX(capacity, 1);
        mGrowStep = mCapacity;
        if (mCapacity > 0) {
            mData = (T *)calloc(mCapacity, sizeof(T));
            if (!mData)
                mCapacity = 0;
        }
        mMemFunc = memFunc;
    }

    size_t elementSize() const noexcept { return sizeof(T); }
    size_t memSize() const noexcept { return sizeof(T) * mCapacity; }

    bool hasElementAtIndex(i32_t index) const noexcept { return index >= 0 && index < mLength && mData; }

    i32_t length() const noexcept { return mLength; }
	i32_t lastIndex() const noexcept { return mLength - 1; }
    
    i32_t capacity() const noexcept { return mCapacity; }
	i32_t growStep() const noexcept { return mGrowStep; }
	T *data() const noexcept { return mData; }

    T elementAtIndex(i32_t index) const noexcept { return hasElementAtIndex(index) ? mData[index] : T{}; }
    T *elementPtrAtIndex(i32_t index) const noexcept { return hasElementAtIndex(index) ? &mData[index] : nullptr; }
    T *elementPtrFromLast(i32_t offs) const noexcept { return elementPtrAtIndex(mLength - 1 - offs); }
    T *firstElementPtr() const noexcept { return elementPtrAtIndex(0); }
    T *lastElementPtr() const noexcept { return mLength > 0 ? elementPtrAtIndex(mLength - 1) : nullptr; }



    // Stack

    void push(T value) noexcept {
        addElement();
        if (auto d = lastElementPtr()) {
            *d = value;
        }
    }

    T pop() noexcept {
        T value = static_cast<T>(0);
        if (auto d = lastElementPtr()) {
            value = *d;
            removeLastElement();
        }
        return value;
    }

    T top() noexcept {
        T value = static_cast<T>(0);
        if (auto d = lastElementPtr()) {
            value = *d;
        }
        return value;
    }

    bool compareTop(T v) noexcept { return top() == v; }

    
    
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

        if (mMemFunc) {
            mMemFunc(elementPtrAtIndex(mLength - 1), GrMemAllocMode::Init);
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
 *  @brief Iterator for stepping through array of type GrArray.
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
		

/* TODO:!!!!
GrArray<i32_t>::GrArray(i32_t capacity, GrArrayMemAction memFunc) noexcept { _init(capacity, nullptr); }
GrArray<i64_t>::GrArray(i32_t capacity, GrArrayMemAction memFunc) noexcept { _init(capacity, nullptr); }
GrArray<r32_t>::GrArray(i32_t capacity, GrArrayMemAction memFunc) noexcept { _init(capacity, nullptr); }
GrArray<r64_t>::GrArray(i32_t capacity, GrArrayMemAction memFunc) noexcept { _init(capacity, nullptr); }
*/


#endif  /* __GrArray_h__ */
