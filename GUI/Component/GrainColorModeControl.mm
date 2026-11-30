//
//  GrainColorModeControl.mm
//  Grain
//
//  Created by Roald Christesen on 09.04.15.
//  Copyright 2015 Roald Christesen. All rights reserved.
//


#include "GrainColorModeControl.h"



@implementation GrainColorModeControl



- (id)initForUI:(GrainRect)rect mode:(int16_t)mode vertical:(bool)vertical
{
	[self initWithFrame:rect.getNSRect()];
	
	_mode = mode;
	_vertical = vertical;
	
	return self;
}



- (id)initWithFrame:(NSRect)frame
{
    self = [super initWithFrame:frame];
    if (self)
	{
		_mode = Grain::UI_COLOR_MODE_CONTROL_LRGB;
		
		_vertical = false;
		_radius = 8.0f;
		_spacing = 4.0f;
		
		_selectedIndex = 0;
		_hitIndex = -1;
		_highlighted = false;
		
		
		[self _updateFrameSize];
	}

	return self;
}



- (GrainUIType)getUIType { return GrainUIType::ColorModeControl; }



- (void)dealloc
{
	[super dealloc];
}



- (BOOL)isFlipped { return YES; }


- (void)setIntegerValue:(NSInteger)integerValue { [self setIntValue:(int)integerValue]; }


- (void)setIntValue:(int)value
{
	GRAIN_CLAMP(value, 0, _count - 1);
	if (value != _selectedIndex)
	{
		_selectedIndex = value;
		[self setNeedsDisplay:YES];
	}
}


- (void)drawRect:(NSRect)dirtyRect
{
	NSGraphicsContext *gc = [NSGraphicsContext currentContext];
	[gc saveGraphicsState];


//	[self nsColorSet:Grain::UI_COLOR_VIEW_BG];	// TODO: ... überprüfen
//	NSRectFill(_bounds);
	
	
	real32_t alpha = [self isEnabled] ? 1.0f : 0.2f;

	for (int32_t i = 0; i < _count; i++)
	{
		if (i == _hitIndex && _highlighted)
			[self nsColorSet:Grain::UI_COLOR_HANDLE alpha:alpha];
		else if (i == _selectedIndex)
			[self nsColorSet:Grain::UI_COLOR_HANDLE alpha:alpha];
		else
			[self nsColorSet:Grain::UI_COLOR_BG alpha:alpha];

		GrainVec2 center = [self getCircleCenter:i];
		if ((i == _hitIndex && _highlighted) || i == _selectedIndex)
			[self drawRing:&center radius:_radius width:1.5f];
		
		GrainRGB color;
		if (_mode == Grain::UI_COLOR_MODE_CONTROL_LRGB)
		{
			switch (i)
			{
				case 0: color.set(0.4f); break;
				case 1: color.set(0.7f, 0.1f, 0.1f); break;
				case 2: color.set(0.1f, 0.7f, 0.1f); break;
				case 3: color.set(0.1f, 0.2f, 0.7f); break;
			}
			color.nsColorSet(alpha);
			[self fillCircle:&center radius:_radius - 3.0f];
		}
		else if (_mode == Grain::UI_COLOR_MODE_CONTROL_HSV)
		{
			[gc saveGraphicsState];

			[self addClipCircle:&center radius:_radius - 3.0f];
			
			GrainVec2 p0 = center;
			GrainVec2 p1 = center;
			
			p0.x -= _radius - 3.0f;
			p1.x += _radius - 3.0f;
			
			GrainGradient *gradient = new GrainGradient();
			if (i == 0)
				gradient->buildHSVGradient(0.0f, 0.9f, 0.7f, 0.15f, 1.0f, 0.8f);
			else if (i == 1)
				gradient->buildHSVGradient(0.0f, 1.0f, 0.7f, 0.0f, 0.0f, 0.4f);
			else if (i == 2)
				gradient->buildHSVGradient(0.0f, 0.0f, 0.7f, 0.0f, 0.0f, 0.1f);
			[self drawGradient:gradient startPoint:&p0 endPoint:&p1 alpha:alpha];

			[gc restoreGraphicsState];
		}
		else if (_mode == Grain::UI_COLOR_MODE_CONTROL_CMY || _mode == Grain::UI_COLOR_MODE_CONTROL_CMYK)
		{
			switch (i)
			{
				case 0: color.set(0.1f, 0.5f, 0.5f); break;
				case 1: color.set(0.6f, 0.1f, 0.5f); break;
				case 2: color.set(0.9f, 0.7f, 0.1f); break;
				case 3: color.set(0.0f, 0.0f, 0.0f); break;
			}
			color.nsColorSet(alpha);
			[self fillCircle:&center radius:_radius - 3.0f];
		}
	}


	[gc restoreGraphicsState];
}



- (void)handleMouseDown:(NSEvent *)event
{
	[self setNeedsDisplay:YES];
}



- (void)handleMouseDragged:(NSEvent *)event
{
	[self hit:_mouseDragPos];
	[self setNeedsDisplay:YES];
}



- (void)handleMouseUp:(NSEvent *)event
{
	[self hit:_mouseDragPos];

	if (_hitIndex >= 0 && _highlighted && _hitIndex != _selectedIndex)
	{
		_selectedIndex = _hitIndex;
		_highlighted = false;
	}

	_hitIndex = -1;
	[self setNeedsDisplay:YES];
}



- (bool)hit:(GrainVec2)pos
{
	_highlighted = false;

	if (_hitIndex >= 0)
	{
		GrainVec2 center = [self getCircleCenter:_hitIndex];
		if (pos.distance(&center) <= _radius)
		{
			_highlighted = true;
			return true;
		}
	}
	else
	{
		for (int32_t i = 0; i < 4; i++)
		{
			GrainVec2 center = [self getCircleCenter:i];
			if (pos.distance(&center) <= _radius)
			{
				_hitIndex = i;
				_highlighted = true;
				return true;
			}
		}
	}

	return false;
}



-(GrainVec2)getCircleCenter:(int32_t)index
{
	if (_vertical)
		return GrainVec2(_radius, _radius + (_radius * 2 + _spacing) * index);
	else
		return GrainVec2(_radius + (_radius * 2 + _spacing) * index, _radius);
}



-(void)_updateFrameSize
{
	switch (_mode)
	{
		case Grain::UI_COLOR_MODE_CONTROL_HSV:
		case Grain::UI_COLOR_MODE_CONTROL_CMY:
			_count = 3;
			break;

		case Grain::UI_COLOR_MODE_CONTROL_LRGB:
		case Grain::UI_COLOR_MODE_CONTROL_CMYK:
			_count = 4;
			break;

		default:
			_count = 1;
	}
	
	CGFloat a = _radius * 2;
	CGFloat b =  _radius * 2 * _count + _spacing * (_count - 1);
	
	if (_vertical)
	{
		_frame.size.width = a;
		_frame.size.height = b;
	}
	else
	{
		_frame.size.width = b;
		_frame.size.height = a;
	}
	
	_bounds.size = _frame.size;
}



- (int32_t)getIntValue
{
	return _selectedIndex;
}



- (int16_t)getMode { return _mode; }
- (void)setMode:(int16_t)mode { _mode = mode; [self setNeedsDisplay:YES]; }




@end
