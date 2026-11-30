//
//  GrRefList.cpp
//  GrLib
//
//  Created by Roald Christesen on 19.07.15.
//

#include "GrRefList.h"



/*
 *  GrBaseRefList implementation.
 *
 ********************************************************************************/


/**
 *  @brief Set a new capacity for the array.
 *
 *  @param capacity New value for the capacity.
 *  @return Gr::SUCCESS if successful, or an error code if an error occurred.
 */
gr_err_t GrRefList::setCapacity(i64_t capacity) noexcept {

    if (capacity < 0) {
        return Gr::ERR_BAD_ARGS;
    }

    if (capacity == mCapacity) {
        // No change, which is a success.
        return Gr::SUCCESS;
    }
    
    if (capacity < mLength) {
        // Guarantee that capacity can hold the existing items.
        capacity = mLength;
    }


    if (capacity == 0 && mRefData != nullptr) {
        // Release memory when capcity becomes 0.
        free(mRefData);
        mRefData = nullptr;
        mCapacity = 0;
        return Gr::SUCCESS;
    }
        
    if (mCapacity == 0) {

        // Allocate new memory.

        mRefData = (void **)malloc(sizeof(void *) * capacity);
        if (mRefData == nullptr) {
            return Gr::ERR_MEM_CANT_ALLOCATE;
        }
        
        mCapacity = capacity;
    }
    else {
        
        // Reallocate memory.
        
        void **newRefList = (void **)realloc(mRefData, sizeof(void *) * capacity);
        if (newRefList == nullptr) {
            return Gr::ERR_MEM_CANT_ALLOCATE;
        }
        
        mRefData = newRefList;
        mCapacity = capacity;
    }

    return Gr::SUCCESS;
}


/**
 *  @brief Shrink memory to a minimum needed size.
 *
 *  @param reserve Extra capacity for future needs.
 *  @return Gr::SUCCESS if successful, or an error code if an error occurred.
 */
gr_err_t GrRefList::shrink(i64_t reserve) noexcept {
    
    return setCapacity(mLength + reserve);
}



/**
 *  @brief Sort the array by using a preconfigured callback function.
 *
 *  @see setSortCompareFunction
 */
void GrRefList::sort() noexcept {

    sort(mSortCompareFunction);
}



/**
 *  @brief Sort the array by callback function.
 *
 *  @param function Sort function to use.
 *  @see setSortCompareFunction
 */
void GrRefList::sort(GrSortCompareFunction function) noexcept {

    if (function != nullptr && mRefData != nullptr && mLength >= 2) {
        qsort(mRefData, mLength, sizeof(void *), function);
    }
}



/**
 *  @brief Remove references based on the result of a given callback function.
 *
 *  The callback function will be called for every item in the array, and it should return true
 *  if the item should be removed.
 *
 *  @param callback The callback function that decides whether a reference should be removed.
 *  @param refCon Reference Constant for passing user-specific data to the callback function.
 *  @return The number of items that could be removed.
 */
i64_t GrRefList::removeItems(GrRefListRemoveCallback callback, void *refCon) noexcept {
    
    // Todo: Test!

    i64_t n = 0;
    
    if (callback != nullptr) {
        
        i64_t destinationIndex = 0;

        for (i64_t i = 0; i < mLength; i++) {
            if (callback(mRefData[i], refCon)) {
                n++;
            }
            else {
                if (i != destinationIndex) {
                    mRefData[destinationIndex] = mRefData[i];
                }
                destinationIndex++;
            }
        }
        
        mLength = destinationIndex;
    }

    return n;
}



/**
 *  @brief Remove all references wich are marked as unused (nullptr).
 */
i64_t GrRefList::removeUnused() noexcept {
    
    return removeItems(_removeUnusedCallback, nullptr);
}



bool GrRefList::_removeUnusedCallback(void *ref, void *refCon) {

    return ref == nullptr;
}



void *GrRefList::refAtIndex(i64_t index) const noexcept {

    return hasIndex(index) ? mRefData[index] : nullptr;
}



void GrRefList::setRefAtIndex(i64_t index, void *ref) const noexcept {

    if (hasIndex(index)) {
        mRefData[index] = ref;
    }
}



/**
 *  @brief Get the index of a reference in the array.
 *
 *  @param ref The reference to be found.
 *  @return Index of the reference in the array, or -1 if the reference is not contained.
 */
i64_t GrRefList::indexOfRef(const void *ref) const noexcept {

    if (mRefData != nullptr && mLength > 0) {
        for (i64_t index = 0; index < mLength; index++) {
            if (mRefData[index] == ref)
                return index;
        }
    }

    return -1;
}



/**
 *  @brief Add a reference to the end.
 *
 *  @param ref The reference to add.
 *  @return Gr::SUCCESS if successful, or an error code if an error occurred.
 */
gr_err_t GrRefList::addRef(void *ref) noexcept {
    
    if (ref == nullptr) {
        return Gr::ERR_BAD_ARGS;
    }
    
    if (mLength >= mCapacity) {
        gr_err_t errCode = setCapacity(mCapacity + mGrowStep);
        if (errCode != Gr::SUCCESS) {
            return errCode;
        }
    }

    mRefData[mLength] = ref;
    mLength++;

    return Gr::SUCCESS;
}



/**
 *  @brief Insert a reference at a specific index.
 *
 *  @param ref The reference to add.
 *  @param index The index where to insert the reference.
 *  @return Gr::SUCCESS if successful, or an error code if an error occurred.
 */
gr_err_t GrRefList::insertRef(void *ref, i64_t index) noexcept {
    
    if (ref == nullptr) {
        return Gr::ERR_BAD_ARGS;
    }

    if (index < 0 || index > mLength) {
        return Gr::ERR_BAD_ARGS;
    }
    
    if (mLength >= mCapacity) {
        gr_err_t errCode = setCapacity(mCapacity + mGrowStep);
        if (errCode != Gr::SUCCESS) {
            return errCode;
        }
    }

    // Move all references behind index position to the right.
    for (i64_t i = mLength; i > index; i--) {
        mRefData[i] = mRefData[i - 1];
    }
    
    // Insert the new reference.
    mRefData[index] = ref;
    mLength++;
    
    return Gr::SUCCESS;
}



/**
 *  @brief Remove a given reference.
 *
 *  @param ref The reference to remove.
 *  @return true on success, else false.
 */
bool GrRefList::removeRef(void *ref) noexcept {

    for (i64_t i = 0; i < mLength; i++) {
        if (mRefData[i] == ref) {
            removeRefAtIndex(i);
            return true;
        }
    }
    
    return false;
}



/**
 *  @brief Remove reference at a given index.
 *
 *  @param index The index where to remove the reference.
 *  @return Gr::SUCCESS if successful, or an error code if an error occurred.
 */
gr_err_t GrRefList::removeRefAtIndex(i64_t index) noexcept {

    if (hasIndex(index) == false) {
        return Gr::ERR_BAD_ARGS;
    }

    mLength--;

    // Reorganize data if necessary.
    if (index < mLength) {
        for (i64_t i = index; i < mLength; i++) {
            mRefData[i] = mRefData[i + 1];
        }
    }

    return Gr::SUCCESS;
}



/*
 *  GrRefList implementation.
 *
 ********************************************************************************/


/**
 *  @brief Push to stack.
 */
gr_err_t GrRefList::push(void *ref) noexcept {
    
    return addRef(ref);
}



/**
 *  @brief Pop from stack.
 */
void *GrRefList::pop() noexcept {
    
    auto d = lastRef();
    if (d != nullptr) {
        removeLastRef();
        return d;
    }
    else {
        return nullptr;
    }
}



/**
 *  @brief Get top reference on stack.
 *
 *  This is the last one pushed onto stack.
 */
void *GrRefList::top() noexcept {
    
    return lastRef();
}




/*
 *  GrRefObList implementation.
 *
 ********************************************************************************/



GrRefObList::~GrRefObList() noexcept {

    clear();
}



void GrRefObList::clear() noexcept {

    // Release all objects.

    GrRefObListIterator iterator(this);
    while (auto ob = iterator.next()) {
        GR_RELEASE(ob);
    }

    mLength = 0;
}



gr_err_t GrRefObList::addRefOb(GrRefOb *ref) noexcept {
  
    gr_err_t errCode = GrRefList::addRef(ref);
    if (errCode == Gr::SUCCESS) {
        GR_RETAIN(ref);
    }
    
    return errCode;
}



gr_err_t GrRefObList::insertRefOb(GrRefOb *ref, i64_t index) noexcept {
    
    gr_err_t errCode = GrRefList::insertRef(ref, index);
    if (errCode == Gr::SUCCESS) {
        GR_RETAIN(ref);
    }

    return errCode;
}



gr_err_t GrRefObList::removeRefObAtIndex(i64_t index) noexcept {

    if (hasIndex(index) == false) {
        return Gr::ERR_BAD_ARGS;
    }

    auto ob = (GrRefOb *)GrRefList::mRefData[index];
    GR_RELEASE(ob);

    mLength--;
    if (index < mLength) {

        // Reorganize if necessary.

        for (i64_t i = index; i < mLength; i++) {
            mRefData[i] = mRefData[i + 1];
        }
    }

    return Gr::SUCCESS;
}



/*
 *	GrRefListIterator implementation.
 *
 ********************************************************************************/


GrRefListIterator::GrRefListIterator(const GrRefList *refList, bool reverseFlag) noexcept {
	
    _init(refList, 0, -1, reverseFlag ? -1 : 1);
}



GrRefListIterator::GrRefListIterator(const GrRefList &refList, bool reverseFlag) noexcept {

    _init(&refList, 0, -1, reverseFlag ? -1 : 1);
}



GrRefListIterator::GrRefListIterator(const GrRefList *refList, i64_t firstIndex, i64_t lastIndex, i64_t step) noexcept {

    _init(refList, firstIndex, lastIndex, step);
}



GrRefListIterator::GrRefListIterator(const GrRefList &refList, i64_t firstIndex, i64_t lastIndex, i64_t step) noexcept {

    _init(&refList, firstIndex, lastIndex, step);
}



void *GrRefListIterator::next() noexcept {
	
	if (mIndex < mFirstIndex || mIndex > mLastIndex) {
		reset();
		return nullptr;
	}
	
	void *element = mRefList ? mRefList->refAtIndex(mIndex) : nullptr;
    mIndexOfLastNextCall = mIndex;
    mIndex += mStep;
    return element;
}



void GrRefListIterator::reset() noexcept {
    
    if (mValid == true) {
        mIndex = mReverseFlag ? mLastIndex : mFirstIndex;
    }
}



void GrRefListIterator::_init(const GrRefList *refList, i64_t firstIndex, i64_t lastIndex, i64_t step) noexcept {

    mValid = false;
    mRefList = refList;

    if (refList == nullptr || step == 0) {
        return;
    }

    mFirstIndex = firstIndex;
    mLastIndex = lastIndex < 0 ? refList->lastIndex() : lastIndex;
    mReverseFlag = step < 0;
    mStep = step;

    if (mFirstIndex > mLastIndex ||
        mFirstIndex < 0 ||
        mLastIndex > refList->lastIndex()) {
        return;
    }

    mIndexOfLastNextCall = -1;
    mIndex = mReverseFlag ? mLastIndex : mFirstIndex;
    mValid = true;
}



/*
 *    GrRefObListIterator implementation.
 *
 ********************************************************************************/


GrRefObListIterator::GrRefObListIterator(const GrRefObList *refList, bool reverseFlag) noexcept {
    
    _init(refList, 0, -1, reverseFlag ? -1 : 1);
}



GrRefObListIterator::GrRefObListIterator(const GrRefObList &refList, bool reverseFlag) noexcept {

    _init(&refList, 0, -1, reverseFlag ? -1 : 1);
}



GrRefObListIterator::GrRefObListIterator(const GrRefObList *refList, i64_t firstIndex, i64_t lastIndex, i64_t step) noexcept {

    _init(refList, firstIndex, lastIndex, step);
}



GrRefObListIterator::GrRefObListIterator(const GrRefObList &refList, i64_t firstIndex, i64_t lastIndex, i64_t step) noexcept {

    _init(&refList, firstIndex, lastIndex, step);
}



GrRefOb *GrRefObListIterator::next() noexcept {
    
    if (mIndex < mFirstIndex || mIndex > mLastIndex) {
        reset();
        return nullptr;
    }
    
    GrRefOb *element = mRefList ? (GrRefOb *)mRefList->refAtIndex(mIndex) : nullptr;
    mIndexOfLastNextCall = mIndex;
    mIndex += mStep;
    return element;
}



void GrRefObListIterator::reset() noexcept {
    
    if (mValid == true) {
        mIndex = mReverseFlag ? mLastIndex : mFirstIndex;
    }
}



void GrRefObListIterator::_init(const GrRefObList *refList, i64_t firstIndex, i64_t lastIndex, i64_t step) noexcept {

    mValid = false;
    mRefList = refList;

    if (refList == nullptr || step == 0) {
        return;
    }

    mFirstIndex = firstIndex;
    mLastIndex = lastIndex < 0 ? refList->lastIndex() : lastIndex;
    mReverseFlag = step < 0;
    mStep = step;

    if (mFirstIndex > mLastIndex ||
        mFirstIndex < 0 ||
        mLastIndex > refList->lastIndex()) {
        return;
    }

    mIndexOfLastNextCall = -1;
    mIndex = mReverseFlag ? mLastIndex : mFirstIndex;
    mValid = true;
}
