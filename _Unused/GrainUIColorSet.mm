//
//  GrainUIColorSet.mm
//  Grain
//
//  Created by Roald Christesen on 06.05.14.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//


#include "GrainUIColorSet.h"



void GrainUIColorSet::setUndefined(int32_t index) {
	if (isIndex(index))
		ivColors[index].set(-1);
}



void GrainUIColorSet::setUndefined() {
	for (int32_t i = 0; i < ColorsCount; i++)
		setUndefined(i);
}



void GrainUIColorSet::setColor(int32_t index, GrainRGB color) {
	if (isIndex(index))
		ivColors[index] = color;
}



GrainRGB GrainUIColorSet::getColor(int32_t index) {
	if (!isIndex(index))
		index = (int32_t)ColorIndex::Normal;
	return ivColors[index];
}



GrainRGB *GrainUIColorSet::getColorPtr(int32_t index) {
	if (!isIndex(index))
		index = (int32_t)ColorIndex::Normal;
	return &ivColors[index];
}



