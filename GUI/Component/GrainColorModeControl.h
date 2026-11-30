//
//  GrainColorModeControl.h
//  Grain
//
//  Created by Roald Christesen on 09.04.15.
//  Copyright 2015 Roald Christesen. All rights reserved.
//


#ifndef GrainColorModeControl_h
#define GrainColorModeControl_h


#include "GrainControl.h"



@interface GrainColorModeControl : GrainControl
{
	int16_t _mode;

	int32_t _count;
	real32_t _radius;
	real32_t _spacing;
	
	int32_t _selectedIndex;
	int32_t _hitIndex;
}


- (id)initForUI:(GrainRect)rect mode:(int16_t)mode vertical:(bool)vertical;
-(GrainVec2)getCircleCenter:(int32_t)index;
-(void)_updateFrameSize;

- (int16_t)getMode;
- (void)setMode:(int16_t)mode;


@end



#endif
