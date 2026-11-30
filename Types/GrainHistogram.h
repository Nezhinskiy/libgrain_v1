//
//  GrainHistogram.h
//  Grain
//
//  Created by Roald Christesen on 25.01.13.
//  Copyright 2012 Roald Christesen. All rights reserved.
//


#ifndef GrainHistogram_h
#define GrainHistogram_h


#include "Grain.h"
#include "GrainImage.h"


class GrainHistogram
{
public:
	enum
	{
		MODE_GREY = 0,
		MODE_RGB = 1
	};

	enum
	{
		COMPONENT_RED = 0,
		COMPONENT_GREEN = 1,
		COMPONENT_BLUE = 2
	};
	
public:
	int16_t mode;
	int32_t resolution;
	real32_t *values;
	int16_t componentCount;
	
	
public:
	GrainHistogram(int16_t mode, int32_t resolution);
	~GrainHistogram();
	
	void setByImage(GrainImage *image);	
};

#endif
