//
//  GrainAlignControl.mm
//  Grain
//
//  Created by Roald Christesen on 30.06.15.
//  Copyright 2015 Roald Christesen. All rights reserved.
//


#include "GrainAlignControl.h"
#include "GrainColor.h"
#include "Grain.h"
#include "GrainNSView.h"
#include "GrainApp.h"


@implementation GrainAlignControl



- (id)initForUI:(GrainRect)rect
{
    [self initWithFrame:rect.getNSRect()];
    return self;
}



- (id)initWithFrame:(NSRect)frame
{
	[super initWithFrame:frame];
    if (self)
	{
		_aligment = GrainAlignment::Center;
		_highlightIndex = -1;
		
		_buttonRadius = 4;
		_buttonSize = _buttonRadius * 2;
		_buttonSpacing = 3;
		
		[self setFrameSize:NSMakeSize(_buttonSize * 3 + _buttonSpacing * 2, _buttonSize * 3 + _buttonSpacing * 2)];
	}

	return self;
}



- (GrainUIType)getUIType { return GrainUIType::AlignControl; }


- (GrainAlignment)getAlignment { return _aligment; }


- (void)drawRect:(NSRect)dirtyRect
{/*
	NSGraphicsContext *gc = [NSGraphicsContext currentContext];
	[gc saveGraphicsState];

	
	int32_t alignmentIndex = Grain::aligmnentToIndex(_aligment);

	for (int32_t i = 0; i < 9; i++)
	{
		bool selected = i == alignmentIndex;
		bool highlighted = i == _highlightIndex;

		GrainRect rect = [self getButtonRect:i];
		GrainVec2 center = rect.getCenter();

		GrainRGB bgColor = [self getBGColorEnabled:_enabled selected:false highlighted:false];
		GrainRGB markColor = [self getColor:Grain::UI_COLOR_MARKER];
		GrainRGB statusColor = GrainRGB::getStatusColor(_enabled, selected, highlighted, bgColor, markColor);

		bgColor.nsColorSet();
		[self fillCircle:&center radius:_buttonRadius];

		statusColor.nsColorSet();
		[self fillCircle:&center radius:_buttonRadius - 1];
	}

	
	[gc restoreGraphicsState];*/
}



- (void)handleMouseDown:(NSEvent *)event
{/*
	_highlightIndex = -1;
	for (int32_t i = 0; i < 9; i++)
	{
		GrainRect rect = [self getButtonRect:i];
		if (rect.hit(&_mouseDownPos))
		{
			_highlightIndex = i;
			if (_continuousUpdateMode)
			{
				_modifiedSinceMouseDown = true;
				_modifiedWhileMouseDrag = true;
				_aligment = Grain::aligmnentByIndex(i);
			}
			break;
		}
	}


	[self setNeedsDisplay:YES];*/
}



- (void)handleMouseDragged:(NSEvent *)event
{/*
	_highlightIndex = -1;
	for (int32_t i = 0; i < 9; i++)
	{
		GrainRect rect = [self getButtonRect:i];
		if (rect.hit(&_mouseDragPos))
		{
			_highlightIndex = i;

			if (_continuousUpdateMode)
			{
				_modifiedSinceMouseDown = true;
				_modifiedWhileMouseDrag = true;
				_aligment = Grain::aligmnentByIndex(i);
			}
			break;
		}
	}

	[self setNeedsDisplay:YES];*/
}




- (void)handleMouseUp:(NSEvent *)event
{
	if (_highlightIndex >= 0 && _highlightIndex != Grain::aligmnentToIndex(_aligment))
		_aligment = Grain::aligmnentByIndex(_highlightIndex);
	
	_highlightIndex = -1;
	[self setNeedsDisplay:YES];
}




- (GrainRect)getButtonRect:(int16_t)value
{
	int32_t xIndex = value % 3;
	int32_t yIndex = value / 3;
	
	GrainRect rect(_buttonSize);
	rect.x = xIndex * (_buttonSize + _buttonSpacing);
	rect.y = yIndex * (_buttonSize + _buttonSpacing);
	
	return rect;
}



- (void)setAlignment:(GrainAlignment)alignment
{
	self->_aligment = _aligment;
	[self setNeedsDisplay:YES];
}



@end
