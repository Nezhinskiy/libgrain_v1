//
//  GrPolyString.h
//  GrLib
//
//  Created by Roald Christesen on 04.07.15.
//

#ifndef __GrPolyString_h__
#define __GrPolyString_h__

#include "Gr.h"



struct GrPolyStringItem {

	char *mPtr;
	i32_t mCapacity;
};



class GrPolyString {

private:
	i32_t mCount;
	GrPolyStringItem *mItems;

public:
	GrPolyString(i32_t stringCount);
	~GrPolyString();


	i32_t getCount() const noexcept { return mCount; }
	char *getStringPtr(i32_t index) const noexcept;
	i32_t getTotalLength() const noexcept;

	bool setStr(i32_t index, const char *str);
};



#endif  /* __GrPolyString_h__ */
