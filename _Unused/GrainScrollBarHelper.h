//
//  GrainScrollBarHelper.h
//  GrainLib
//
//  Created by Roald Christesen on 06.07.15.
//  Copyright (c) 2015 Roald Christesen. All rights reserved.
//



#import <Cocoa/Cocoa.h>

#include "GrainTypes.h"
#include "GrainColor.h"
#include "GrainNSView.h"



@interface GrainScrollBarHelper : NSObject
{
	int16_t _type;	//
	real32_t _titleHeight;
	real32_t _trackSize;
	real32_t _borderSize;
	real32_t _handleSize;

	GrainRGB _trackColor;
	GrainRGB _handleColor;

	
	GrainRect _trackRect;
	GrainRect _handleRect;

	real32_t _handleOffs;
	real32_t _handleFraction;
	real32_t _handleAlpha;
	
	real32_t _handleWeight;
	real32_t _handleMaxWeight;

	real32_t _rememberedHandlePos;
	
	real32_t _mouseDownValue;
	real32_t _mouseDragValue;
	bool _mouseDragActive;
}


- (void)draw:(GrainNSView *)parentView;
- (void)setByNeededSize:(real32_t)neededSize disposalSize:(real32_t)disposalSize offset:(real32_t)offset;

- (bool)isDisplayed;
- (real32_t)getOffset;

- (bool)hit:(GrainVec2 *)pos;
- (bool)drag:(GrainVec2 *)pos;
- (void)dragEnd;



@end
