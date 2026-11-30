//
//  GrainScrollBarHelper.m
//  GrainLib
//
//  Created by Roald Christesen on 06.07.15.
//  Copyright (c) 2015 Roald Christesen. All rights reserved.
//



#import "GrainScrollBarHelper.h"
#import "NSView+GrainNSViewExtension.h"

#include "Grain.h"
#include "GrainVec2.h"
#include "GrainNSView.h"



@implementation GrainScrollBarHelper



- (id)init
{
	_type = 0;
	_titleHeight = 21.0f;
	_trackSize = 14;
	_borderSize = 2;
	_handleSize = _trackSize - 2 * _borderSize;

	_handleColor.set(0.5f);
	_trackColor.set(0.1f);

	_handleOffs = 0.0f;
	_handleFraction = 1.0f;
	_handleAlpha = 0.3f;
	
	_mouseDragActive = false;
	
	return self;
}



- (void)draw:(GrainNSView *)parentView
{
	if (parentView == nil || _handleFraction >= 1.0f)
		return;


	NSGraphicsContext *gc = [NSGraphicsContext currentContext];
	[gc saveGraphicsState];


	real32_t parentWidth = [parentView bounds].size.width;
	real32_t parentHeight = [parentView bounds].size.height;
	
	GrainRGB lineColor = [parentView getLineColorEnabled:[parentView isEnabled]];
	

	if (_type == 0)
	{
		_trackRect.set(parentWidth - _trackSize, _titleHeight, _trackSize, parentHeight - _titleHeight);

		_handleMaxWeight = (_trackRect.height - 2 * _borderSize);
		_handleWeight = _handleFraction * _handleMaxWeight;
		real32_t handleY = _trackRect.y + _borderSize + _handleOffs * (_handleMaxWeight - _handleWeight);

		_handleRect.set(_trackRect.x + _borderSize, handleY, _handleSize, _handleWeight);
	
		lineColor.nsColorSet();
		GrainRect lineRect(_trackRect.x - 1, _trackRect.y, 1, _trackRect.height);
		lineRect.nsFill();
	}


	_trackColor.nsColorSet();
	_trackRect.nsFill();

	_handleColor.nsColorSet(_handleAlpha);
	[parentView fillRoundedRect:&_handleRect radius:_handleSize / 2];
	
	
	[gc restoreGraphicsState];
}



- (void)setByNeededSize:(real32_t)neededSize
		   disposalSize:(real32_t)disposalSize
				 offset:(real32_t)offset
{
	_handleFraction = neededSize > 0.0 ? disposalSize / neededSize : 1.0f;
	if (_handleFraction >= 1.0f)
	{
		_handleFraction = 1.0f;
		_handleOffs = 0.0f;
	}
	else
	{
		real32_t maxOffset = (neededSize - disposalSize);
		if (maxOffset > 0.0f)
			_handleOffs = Grain::clampReal32(offset, 0.0f, maxOffset) / maxOffset;
		else
			_handleOffs = 0.0f;
	}
	
//	printf("neededSize: %f, disposalSize: %f, offset: %f\n", neededSize, disposalSize, offset);
//	printf("   _handleFraction: %f, _handleOffs: %f\n", _handleFraction, _handleOffs);
}



- (bool)isDisplayed { return _handleFraction < 1.0f; }
- (real32_t)getOffset { return Grain::clampReal32(_handleOffs); }




- (bool)hit:(GrainVec2 *)pos
{
	if (![self isDisplayed] || pos == nullptr)
		return false;
	
	if (_handleRect.hit(pos))
	{
		if (_type == 0)
			_mouseDownValue = _mouseDragValue = pos->y;
		_mouseDragActive = true;
		_rememberedHandlePos = _handleRect.y;
		
		return true;
	}

	if (_trackRect.hit(pos))
		return true;

	return false;
}



- (bool)drag:(GrainVec2 *)pos
{
	if (pos == nullptr || !_mouseDragActive)
		return false;

	if (_type == 0)
	{
		_mouseDragValue = pos->y;

		real32_t delta = _mouseDragValue - _mouseDownValue;
		real32_t y = _rememberedHandlePos + delta;

		real32_t minY = _trackRect.y + _borderSize;
		real32_t maxY = minY + (_handleMaxWeight - _handleWeight);

		_handleRect.y = Grain::clampReal32(y, minY, maxY);
		_handleOffs = (_handleRect.y - minY) / (maxY - minY);
		
//		(_handleMaxWeight - _handleWeight);

//		_handleDragOffs =
		
		
//		printf("minY: %f, maxY: %f, delta: %f\n", minY, maxY, delta);
//		real32_t handleY = _trackRect.y + _borderSize + _handleOffs * (_maxHandleHeight - _handleHeight);


//		_handleHeight
		
	}
	
	return true;
}



- (void)dragEnd
{
	_mouseDragActive = false;
}



@end
