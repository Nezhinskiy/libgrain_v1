//
//  GrainUIColorSet.h
//  GrainLib
//
//  Created by Roald Christesen on 06.05.14.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//

#ifndef __GrainUIColorSet_h__
#define __GrainUIColorSet_h__



#include "GrainColor.h"



class GrainUIColorSet {
	
public:
	enum class ColorIndex {
		Normal = 0,
		Selected,
		Highlighted,
		SelectedHighlighted,
		Disabled,
		SelectedDisabled,
	};

	enum {
		ColorsCount = 6
	};



private:
	GrainRGB ivColors[ColorsCount];

public:
	static bool isIndex(int32_t index) { return index >= 0 && index < ColorsCount; }
	void setUndefined(int32_t index);
	void setUndefined();
	void setColor(int32_t index, GrainRGB color);
	GrainRGB getColor(int32_t index);
	GrainRGB *getColorPtr(int32_t index);
};



#endif
