//
//  GrainAlignControl.h
//  Grain
//
//  Created by Roald Christesen on 30.06.15.
//  Copyright 2015 Roald Christesen. All rights reserved.
//


#ifndef GrainAlignControl_h
#define GrainAlignControl_h


#include "GrainVec2.h"
#include "GrainNSView.h"



@interface GrainAlignControl : GrainNSView
{
	GrainAlignment _aligment;
	int32_t _highlightIndex;

	int32_t _buttonRadius;
	int32_t _buttonSize;
	int32_t _buttonSpacing;
}


- (id)initForUI:(GrainRect)rect;

- (GrainAlignment)getAlignment;
- (GrainRect)getButtonRect:(int16_t)value;



@end



#endif
