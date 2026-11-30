//
//  GrPtrList.h
//  libgrain
//
//  Created by Roald Christesen on 14.01.16.
//

#ifndef __GrPtrList_h__
#define __GrPtrList_h__

#include "GrRefOb.h"




class GrPtrList : public GrRefOb {
	
protected:
	i32_t mCapacity = 0;
	i32_t mLength = 0;
	i32_t mGrowStep = 32;
	void **mData = nullptr;
	
	GrSortCompareFunction _mSortCompareFunction = nullptr;
	

public:
	GrPtrList() noexcept {}
	GrPtrList(i32_t capacity) noexcept;
	~GrPtrList() noexcept;

	virtual const char *className() const noexcept { return "GrPtrList"; }
	
	i32_t getLength() { return mLength; }
	i32_t getCapacity() { return mCapacity; }
	void *getPtr(i32_t index);
	void **getData() { return mData; }
	
	void clear() noexcept { mLength = 0; }
	bool addPtr(void *ptr) noexcept;
	bool removePtr(void *ptr) noexcept;
	
	
	void setSortCompareFunction(GrSortCompareFunction function) noexcept { _mSortCompareFunction = function; }
	void sort() noexcept;
};



#endif  /* __GrPtrList_h__ */
