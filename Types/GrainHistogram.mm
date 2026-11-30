//
//  GrainHistogram.mm
//  Grain
//
//  Created by Roald Christesen on 25.01.13.
//  Copyright 2012 Roald Christesen. All rights reserved.
//


#include "GrainHistogram.h"
#include "GrainUtils.h"


GrainHistogram::GrainHistogram(int16_t mode, int32_t resolution)
{
	this->mode = mode;
	this->resolution = resolution;
	values = nullptr;
	
	componentCount = 1;
	switch (mode)
	{
		case MODE_GREY: componentCount = 1; break;
		case MODE_RGB:  componentCount = 3; break;
	}

	if (resolution > 0)
	{
		values = (real32_t *)malloc((size_t)resolution * sizeof(real32_t) * (size_t)componentCount);
		for (int32_t i = 0; i < resolution * componentCount; i++)
			values[i] = 0.0f;
	}
}


GrainHistogram::~GrainHistogram()
{
	free(values);
}


void GrainHistogram::setByImage(GrainImage *image)
{
	if (image->getType() == image->TYPE_GREY && mode != MODE_GREY)
		return;
	if (image->getType() == image->TYPE_RGB && mode != MODE_RGB)
		return;

	image->getRGBHistogram(resolution, values);
}


