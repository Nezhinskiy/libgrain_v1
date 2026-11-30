//
//  GrPolyString.cpp
//  GrLib
//
//  Created by Roald Christesen on 04.07.15.
//

#include "GrPolyString.h"



GrPolyString::GrPolyString(i32_t stringCount) {

	mCount = GR_MAX(stringCount, 1);
	mItems = (GrPolyStringItem *)malloc(sizeof(GrPolyStringItem) * mCount);
	
	if (!mItems)
		mCount = 0;

	for (i32_t i = 0; i < mCount; i++) {
		mItems[i].mPtr = nullptr;
		mItems[i].mCapacity = 0;
	}
}



GrPolyString::~GrPolyString() {

	for (i32_t i = 0; i < mCount; i++)
		free(mItems[i].mPtr);

	free(mItems);
}



bool GrPolyString::setStr(i32_t index, const char *str) {
	
	if (index < 0 || index >= mCount || !str)
		return false;

	
	GrPolyStringItem *item = &mItems[index];
	
	i32_t length = (i32_t)strlen(str);
	
	if (length >= item->mCapacity) {
		
		if (item->mPtr) {
			char *newPtr = (char *)realloc(item->mPtr, length + 1);
			if (!newPtr)
				return false;
			item->mPtr = newPtr;
			item->mCapacity = length;
		}
		else {
			item->mPtr = (char *)realloc(item->mPtr, length + 1);
			if (!item->mPtr)
				return false;
			item->mCapacity = length;
		}
		
		strcpy(item->mPtr, str);
	}
	
	return true;
}



char *GrPolyString::getStringPtr(i32_t index) const noexcept {

	return (index < 0 || index >= mCount) ? (char *)"" : mItems[index].mPtr ? mItems[index].mPtr : (char *)"";
}



i32_t GrPolyString::getTotalLength() const noexcept {

	i32_t size = 0;
	for (i32_t i = 0; i < mCount; i++) {
		if (mItems[i].mPtr)
			size += strlen(mItems[i].mPtr);
	}
	
	return size;
}


