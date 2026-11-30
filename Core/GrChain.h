//
//  GrChain.h
//  GrLib
//
//  Created by Roald Christesen on 06.06.14.
//

#ifndef __GrChain_h__
#define __GrChain_h__

#include "Gr.h"
#include <iostream>



class GrChain;



class GrChainElement {
	
	friend class GrChain;

private:
	i32_t mUid = -1;
	GrChainElement *mPrev = nullptr;
	GrChainElement *mNext = nullptr;
	
public:
	GrChainElement() noexcept {}
	
	i32_t getUid() const noexcept { return mUid; }
	GrChainElement *getPrev() const noexcept { return mPrev; }
	GrChainElement *getNext() const noexcept { return mNext; }
};



class GrChain {

private:
	i32_t mCount = 0;
	i32_t mNextUID = 1;
	GrChainElement *mFirst = nullptr;
	GrChainElement *mLast = nullptr;

public:
	GrChain() noexcept {}

	i32_t getElementCount() const noexcept { return mCount; }
	GrChainElement *getFirstElement() const noexcept { return mFirst; }
	GrChainElement *getLastElement() const noexcept { return mLast; }
	GrChainElement *getElementAtIndex(i32_t index) const noexcept;

	bool addElement(GrChainElement *element) noexcept;
	bool removeElement(GrChainElement *element) noexcept;
};



#endif  /* __GrChain_h__ */
