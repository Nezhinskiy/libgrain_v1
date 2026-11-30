//
//  GrChain.cpp
//  GrLib
//
//  Created by Roald Christesen on 06.06.14.
//

#include "GrChain.h"



GrChainElement *GrChain::getElementAtIndex(i32_t index) const noexcept {

	i32_t i = 0;
	GrChainElement *element = getFirstElement();
	while (element) {
		if (i == index)
			return element;
		i++;
		element = element->mNext;
	}
	
	return nullptr;
}



bool GrChain::addElement(GrChainElement *element) noexcept {

	if (!element)
		return false;

	if (!mLast) {
		mFirst = mLast = element;
		element->mPrev = element->mNext = nullptr;
	}
	else {
		element->mPrev = mLast;
		mLast->mNext = element;
		element->mNext = nullptr;
		mLast = element;
	}

	element->mUid = mNextUID++;
	mCount++;

	return true;
}



bool GrChain::removeElement(GrChainElement *element) noexcept {

	if (!element)
		return false;

	bool isFirstOrLast = false;

	if (mFirst == element) {
		mFirst = element->mNext;
		if (mFirst)
			mFirst->mPrev = nullptr;
		isFirstOrLast = true;
	}

	if (mLast == element) {
		mLast = element->mPrev;
		if (mLast)
			mLast->mNext = nullptr;
		isFirstOrLast = true;
	}

	if (!isFirstOrLast) {
		element->mPrev->mNext = element->mNext;
		element->mNext->mPrev = element->mPrev;
	}

	mCount--;

	return true;
}




