//
//  GrainTransformation.h
//  GrainLib
//
//  Created by Roald Christesen on 23.11.15.
//  Copyright (c) 2015 Roald Christesen. All rights reserved.
//

#ifndef __GrainTransformation_h__
#define __GrainTransformation_h__



#include "GrainTypes.h"
#include "GrainVec2.h"



class GrainTransformation {

public:
	NSAffineTransform *transform;

public:
	GrainTransformation();
	~GrainTransformation();
	
	void scale(real32_t s);
	void scale(real32_t sx, real32_t sy);
	void translate(real32_t tx, real32_t ty);
	void translate(GrainVec2 *t);
	void rotate(real32_t angle);
	
	void apply();
};


#endif
