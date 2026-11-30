//
//  GrRefList.h
//  GrLib
//
//  Created by Roald Christesen on 19.07.15.
//

#ifndef __GrRefList_h__
#define __GrRefList_h__

#include "Gr.h"
#include "GrRefOb.h"



typedef bool (*GrRefListRemoveCallback)(void *ref, void *refCon);



/**
 *  @brief Basic Reference list.
 *
 *  The references are C-pointers.
 *  If a reference contains a nullptr, it means it is unused.
 *
 *  Dynamic list of references (pointers).
 */
class GrRefList : public GrRefOb {
    
protected:
    i64_t mCapacity = 0;        //!< Current capacity.
    i64_t mGrowStep = 16;       //!< Stepwidth for growing of the list capacity.
    i64_t mLength = 0;          //!< Current number of stored references.
    void **mRefData = nullptr;   //!< Pointer to storage.
    
    GrSortCompareFunction mSortCompareFunction = nullptr;   //!< Pointer to user defined sort function.
    
public:
    GrRefList() noexcept : GrRefOb(), mGrowStep(16) {}
    GrRefList(i64_t growStep) noexcept : GrRefOb(), mGrowStep(growStep) {}
    
    virtual ~GrRefList() noexcept {
        free(mRefData);
    }
    
    virtual const char *className() const noexcept { return "GrRefList"; }
    
    virtual void clear() noexcept { mLength = 0; }
    
    i64_t growStep() const noexcept { return mGrowStep; }
    i64_t capacity() const noexcept { return mCapacity; }
    i64_t length() const noexcept { return mLength; }
    
    bool hasIndex(i64_t index) const noexcept {
        return (index >= 0 && index < mLength && mRefData);
    }
    
    i64_t lastIndex() const noexcept { return mLength - 1; }
    
    /**
     *  @brief Set new grow step value.
     *
     *  @param growStep ew grow step value.
     */
    void setGrowStep(i64_t growStep) noexcept {
        mGrowStep = growStep < 16 ? 16 : growStep;
    }
    
    
    gr_err_t setCapacity(i64_t capacity) noexcept;
    gr_err_t shrink(i64_t reserve = 0) noexcept;
    
    
    void setSortCompareFunction(GrSortCompareFunction function) noexcept { mSortCompareFunction = function; }
    void sort() noexcept;
    void sort(GrSortCompareFunction function) noexcept;
    
    i64_t removeItems(GrRefListRemoveCallback callback, void *refCon) noexcept;
    i64_t removeUnused() noexcept;
    
    static bool _removeUnusedCallback(void *ref, void *refCon);
    
    void *refAtIndex(i64_t index) const noexcept;
    void *firstRef() noexcept { return refAtIndex(0); }
    void *lastRef() noexcept { return refAtIndex(mLength - 1); }
    
    i64_t indexOfRef(const void *ref) const noexcept;
    
    void setRefAtIndex(i64_t index, void *ref) const noexcept;
    
    virtual gr_err_t addRef(void *ref) noexcept;
    virtual gr_err_t insertRef(void *ref, i64_t index) noexcept;
    virtual bool removeRef(void *ref) noexcept;
    virtual gr_err_t removeRefAtIndex(i64_t index) noexcept;
    gr_err_t removeLastRef() noexcept { return removeRefAtIndex(mLength - 1); }
    
    
    // Stack methods.
    gr_err_t push(void *ref) noexcept;
    void *pop() noexcept;
    void *top() noexcept;
};



/**
 *  @brief Reference List for GrRefOb based objects with Automatic Retain-Release
 */
class GrRefObList : public GrRefList {
    
public:
    GrRefObList() noexcept : GrRefList() {}
    GrRefObList(i64_t growStep) noexcept : GrRefList(growStep) {}
    virtual ~GrRefObList() noexcept;
    
    virtual const char *className() const noexcept override { return "GrRefObList"; }
    
    // Overloading the << operator.
    friend std::ostream& operator << (std::ostream &os, const GrRefObList &r) {
        os << "GrRefObList capacity: " << r.mCapacity << ", growStep: " << r.mGrowStep << ", length: " << r.mLength;
        return os;
    }

    
    virtual void clear() noexcept override;
    
    gr_err_t addRefOb(GrRefOb *ref) noexcept;
    gr_err_t insertRefOb(GrRefOb *ref, i64_t index) noexcept;
    gr_err_t removeRefObAtIndex(i64_t index) noexcept;
    
    
    // Stack

    gr_err_t push(GrRefOb *refOb) noexcept {
        return addRefOb(refOb);
    }

    GrRefOb *pop() noexcept {
        auto d = GrRefList::lastRef();
        if (d != nullptr) {
            GrRefList::removeLastRef();
            return (GrRefOb *)d;
        }
        else {
            return nullptr;
        }
    }

    GrRefOb *top() noexcept {
        return (GrRefOb *)GrRefList::lastRef();
    }
};



/**
 *  Iterator for GrRefList objects.
 */
class GrRefListIterator {

protected:
	const GrRefList *mRefList = nullptr;
    i64_t mIndexOfLastNextCall = 0;
    i64_t mIndex = 0;
    i64_t mFirstIndex = 0;
    i64_t mLastIndex = 0;
    i64_t mStep = 1;
	bool mReverseFlag = false;
    bool mValid = false;
	
public:
    GrRefListIterator(const GrRefList *refList, bool reverseFlag = false) noexcept;
    GrRefListIterator(const GrRefList &refList, bool reverseFlag = false) noexcept;
    GrRefListIterator(const GrRefList *refList, i64_t firstIndex, i64_t lastIndex, i64_t step = 1) noexcept;
    GrRefListIterator(const GrRefList &refList, i64_t firstIndex, i64_t lastIndex, i64_t step = 1) noexcept;

    i64_t index() const noexcept { return mIndexOfLastNextCall; }
	bool isFirstElement() const noexcept { return mIndex == mFirstIndex; }
	bool isLastElement() const noexcept { return mIndex == mLastIndex; }
	
	void *next() noexcept;
    void reset() noexcept;

protected:
	void _init(const GrRefList *refList, i64_t firstIndex, i64_t lastIndex, i64_t step) noexcept;
};



/**
 *  Iterator for GrRefObList objects.
 */
class GrRefObListIterator {

protected:
    const GrRefObList *mRefList = nullptr;
    i64_t mIndexOfLastNextCall = 0;
    i64_t mIndex = 0;
    i64_t mFirstIndex = 0;
    i64_t mLastIndex = 0;
    i64_t mStep = 1;
    bool mReverseFlag = false;
    bool mValid = false;
    
public:
    GrRefObListIterator(const GrRefObList *refObList, bool reverseFlag = false) noexcept;
    GrRefObListIterator(const GrRefObList &refObList, bool reverseFlag = false) noexcept;
    GrRefObListIterator(const GrRefObList *refObList, i64_t firstIndex, i64_t lastIndex, i64_t step = 1) noexcept;
    GrRefObListIterator(const GrRefObList &refObList, i64_t firstIndex, i64_t lastIndex, i64_t step = 1) noexcept;

    i64_t index() const noexcept { return mIndexOfLastNextCall; }
    bool isFirstElement() const noexcept { return mIndex == mFirstIndex; }
    bool isLastElement() const noexcept { return mIndex == mLastIndex; }
    
    GrRefOb *next() noexcept;
    void reset() noexcept;

protected:
    void _init(const GrRefObList *refList, i64_t firstIndex, i64_t lastIndex, i64_t step) noexcept;
};



#endif  /* __GrRefList_h__ */
