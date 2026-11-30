//
//  GrainTransformation.mm
//  GrainLib
//
//  Created by Roald Christesen on 23.11.15.
//  Copyright (c) 2015 Roald Christesen. All rights reserved.
//

#include "GrainTransformation.h"
#include "Grain.h"
#include "GrainLog.h"



GrainTransformation::GrainTransformation() {
	transform = [[NSAffineTransform alloc] init];
}



GrainTransformation::~GrainTransformation() {
	[transform release];
}



void GrainTransformation::scale(real32_t s) {
	[transform scaleBy:s];
}



void GrainTransformation::scale(real32_t sx, real32_t sy) {
	[transform scaleXBy:sx yBy:sy];
}



void GrainTransformation::translate(real32_t tx, real32_t ty) {
	[transform translateXBy:tx yBy:ty];
}



void GrainTransformation::translate(GrainVec2 *t) {
	if (t)
		[transform translateXBy:t->ivX yBy:t->ivY];
}



void GrainTransformation::rotate(real32_t angle) {
	[transform rotateByDegrees:angle];
}



void GrainTransformation::apply() {
	[transform concat];
}

