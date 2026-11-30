//
//  GrainColorWheel.m
//  Grain
//
//  Created by Roald Christesen on 01.03.13.
//  Copyright 2012 Roald Christesen. All rights reserved.
//


#include "GrainColorWheel.h"

#include "GrainUtils.h"
#include "GrainControl.h"
#include "GrainSlider.h"
#include "GrainTextField.h"
#include "GrainNSView.h"
#include "GrainLine.h"
#include "NSView+GrainNSViewExtension.h"



@implementation GrainColorWheel



- (id)initForUI:(GrainRect)rect
{
 	[self initWithFrame:rect.getNSRect()];
	return self;
}



- (id)initWithFrame:(NSRect)frame
{
    self = [super initWithFrame:frame];
    if (self)
	{
		_valueSize = 4;
		_spacerSize = 8;
		_hueSize = 8;
		
		_hsvColor.set(0, 0, 0);
		_defaultHSVColor.set(0, 0, 0);

		_bgImageWidth = 250;
		_bgImageHeight = 250;
		_bgImageRep = [[NSBitmapImageRep alloc] initWithBitmapDataPlanes:nullptr
															  pixelsWide:_bgImageWidth
															  pixelsHigh:_bgImageHeight
														   bitsPerSample:8
														 samplesPerPixel:3
																hasAlpha:NO
																isPlanar:NO
														  colorSpaceName:NSCalibratedRGBColorSpace
															 bytesPerRow:_bgImageWidth * 3
															bitsPerPixel:8 * 3];
		[self updateBackgroundImage];

		_hueSlider = nil;
		_saturationSlider = nil;
		_valueSlider = nil;
		_hueTextField = nil;
		_saturationTextField = nil;
		_valueTextField = nil;
		_colorWell = nil;

		
		_mouseMode = GrainColorWheelConstants::MOUSE_MODE_NONE;

		_colorVariablePtr = nullptr;

		[self updateDimensions];
	}

    return self;
}



- (GrainUIType)getUIType { return GrainUIType::ColorWheel; }



- (void)dealloc
{
	[_bgImageRep release];
	[super dealloc];
}



- (void)setEnabled:(bool)flag
{
	[self setNeedsDisplay:YES];

	if (_hueTextField != nil)
		[_hueTextField setEnabled:flag];
	if (_saturationTextField != nil)
		[_saturationTextField setEnabled:flag];
	if (_valueTextField != nil)
		[_valueTextField setEnabled:flag];

	if (_hueSlider != nil)
		[_hueSlider setEnabled:flag];
	if (_saturationSlider != nil)
		[_saturationSlider setEnabled:flag];
	if (_valueSlider != nil)
		[_valueSlider setEnabled:flag];
	
	if (_colorWell != nil)
		[_colorWell setEnabled:flag];
	
	[super setEnabled:flag];
}



- (void)setContinuousUpdateMode:(bool)mode
{
	[super setContinuousUpdateMode:mode];

	if (_hueSlider != nil)
		[_hueSlider setContinuousUpdateMode:mode];
	if (_saturationSlider != nil)
		[_saturationSlider setContinuousUpdateMode:mode];
	if (_valueSlider != nil)
		[_valueSlider setContinuousUpdateMode:mode];
}



- (void)setHueTextField:(GrainNSTextField *)textField
{
	_hueTextField = textField;
	if (textField != nil)
	{
		[textField setFloatMin:0.0f max:360.0f];
		[textField setStepSizeSmall:1.0f big:10.0f];
		[textField setRightAligned:true];
		[textField setStepFlipMode:true];
		[textField setReceiverControl:self];
		[self updateRepresentations];
	}
}



- (void)setSaturationTextField:(GrainNSTextField *)textField
{
	_saturationTextField = textField;
	if (textField != nil)
	{
		[textField setFloatMin:0.0f max:1.0f];
		[textField setStepSizeSmall:0.01f big:0.1f];
		[textField setRightAligned:true];
		[textField setReceiverControl:self];
		[self updateRepresentations];
	}
}



- (void)setValueTextField:(GrainNSTextField *)textField
{
	_valueTextField = textField;
	if (textField != nil)
	{
		[textField setFloatMin:0.0f max:1.0f];
		[textField setStepSizeSmall:0.01f big:0.1f];
		[textField setRightAligned:true];
		[textField setReceiverControl:self];
		[self updateRepresentations];
	}
}



- (void)setHueSlider:(GrainSlider *)slider
{/*
	_hueSlider = slider;
	if (slider != nil)
	{
		[slider setHueSliderWithSaturation:1.0f value:0.7f];
		[slider setMin:0 max:3600 offset:0 default:0 denumerator:3600 step:1 bigStep:10];
		[slider setReceiverControl:self];
		[slider setContinuousUpdateMode:[self isContinuousUpdateMode]];
		[self updateRepresentations];
	}*/
}



- (void)setSaturationSlider:(GrainSlider *)slider
{/*
	_saturationSlider = slider;
	if (slider != nil)
	{
		[slider setMin:0 max:1000 offset:0 default:500 denumerator:1000 step:1 bigStep:10];
		[slider setReceiverControl:self];
		[slider setContinuousUpdateMode:[self isContinuousUpdateMode]];
		[self updateRepresentations];
	}*/
}



- (void)setValueSlider:(GrainSlider *)slider
{/*
	_valueSlider = slider;
	if (slider != nil)
	{
		[slider setMin:0 max:1000 offset:0 default:500 denumerator:1000 step:1 bigStep:10];
		[slider setReceiverControl:self];
		[slider setContinuousUpdateMode:[self isContinuousUpdateMode]];
		[self updateRepresentations];
	}*/
}



- (void)setColorWell:(GrainColorWell *)colorWell
{
	_colorWell = colorWell;
	if (colorWell != nil)
	{
		[colorWell setHSVColor:_hsvColor];
		[colorWell setReceiverControl:self];
	}
}



- (void)drawValueRing
{
	NSGraphicsContext *gc = [NSGraphicsContext currentContext];
    [gc saveGraphicsState];

	bool disabled = ![self isEnabled];

	real32_t width = _outerRadius - _spacerRadius + 1;
//	real32_t ringWidth = 1.5f;
//	real32_t ringRadius = outerRadius - width / 2 - ringWidth / 2;


	// Draw the track

	[self nsColorSet:Grain::UI_COLOR_TRACK + disabled];
	if (!disabled)
		[self drawRing:&_center radius:_outerRadius width:width startAngle:-45 lengthDegree:270 from:_hsvColor.v to:1];
	else
	{
//		[self nsColorSet:Grain::UI_COLOR_BG_DISABLED];
		[self drawRing:&_center radius:_outerRadius width:width startAngle:-45 lengthDegree:270 from:0 to:1];
	}

	// Draw the indicator

	if (!disabled)
	{
		[self nsColorSet:Grain::UI_COLOR_INDICATOR + disabled];
		[self drawRing:&_center radius:_outerRadius width:width startAngle:-45 lengthDegree:270 from:0 to:_hsvColor.v];
	}


	// Draw the handle

	[self nsColorSet:Grain::UI_COLOR_HANDLE + disabled];
	[self drawRingHandle:&_center radius:_outerRadius width:3 height:width startAngle:-45 lengthDegree:270 value:_hsvColor.v];

    [gc restoreGraphicsState];
}



- (void)drawRect:(NSRect)dirtyRect
{
    NSGraphicsContext *gc = [NSGraphicsContext currentContext];
    [gc saveGraphicsState];

	[super drawRect:dirtyRect];


	bool disabled = ![self isEnabled];
	

	[self drawValueRing];


	// Hue ring

    [gc saveGraphicsState];
	
	NSBezierPath *ringPath = [NSBezierPath bezierPathWithOvalInRect:_hueRect.getNSRect()];
	NSBezierPath *ringInnerPath = [NSBezierPath bezierPathWithOvalInRect:_innerRect.getNSRect()];
	ringInnerPath = [ringInnerPath bezierPathByReversingPath];
	[ringPath appendBezierPath:ringInnerPath];
	
	if (disabled)
	{
		[self nsColorSet:Grain::UI_COLOR_BG_DISABLED];
		[ringPath fill];
	}
	else
	{
		[ringPath addClip];
		[_bgImageRep drawInRect:_bounds];
	}

    [gc restoreGraphicsState];
	

	
	// Cross line

	[gc setShouldAntialias:NO];

	[self nsColorSet:Grain::UI_COLOR_LINE + disabled];

	GrainLine line(0.0f, -_innerRadius + 2, 0.0f, _innerRadius - 2);
	[self drawLine:&line offset:&_center lineWitdh:1.0f];
	line.rotate(90.0f);
	[self drawLine:&line offset:&_center lineWitdh:1.0f];

	[gc setShouldAntialias:YES];


	// Line at hue on the ring
	
	if (!disabled && _hsvColor.s > 0.01f)
	{
		GrainLine line(0.0f, _innerRadius, 0.0f, (real32_t)_innerRadius - 4);
		line.rotate(_hsvColor.h * 360.0f + GRAIN_VECTORSCOPE_RED_ANGLE);
		[self nsColorSet:Grain::UI_COLOR_HANDLE + disabled];
		[self drawLine:&line offset:&_center lineWitdh:1.0f];
	}

	
	// Hue/saturation point


	if (_mouseActive && _mouseMode == GrainColorWheelConstants::MOUSE_MODE_HUE_SATURATION)
	{
		// Old position while dragging

		[self nsColorSet:Grain::UI_COLOR_HANDLE];
		[self fillCircle:&_rememberedColorPoint radius:3];
	}

	GrainVec2 colorPoint = [self getColorPoint];
	
	[self nsColorSet:Grain::UI_COLOR_HANDLE + disabled];
	[self strokeCircle:&colorPoint radius:6 lineWidth:1.5f];

	
	[gc restoreGraphicsState];
}



- (BOOL)acceptsFirstResponder
{
	return YES;
}



- (void)handleMouseDown:(NSEvent *)event
{
	[self _mousePointerAction:true];
	[self checkModified];
}



- (void)handleMouseUp:(NSEvent *)event
{
	if (_mouseMode == GrainColorWheelConstants::MOUSE_MODE_NONE)
		return;

	_updateMode = Grain::UI_UPDATE_MODE_RELEASE;
	[self _mousePointerAction:false];

	_updateMode = Grain::UI_UPDATE_MODE_NONE;
	_mouseMode = GrainColorWheelConstants::MOUSE_MODE_NONE;
}



- (void)handleMouseDragged:(NSEvent *)event
{
	if (_mouseMode == GrainColorWheelConstants::MOUSE_MODE_NONE)
		return;
	
	[self _mousePointerAction:false];
	[self checkModified];
}



- (bool)hit:(GrainVec2)pos
{
	_mouseDownHSVColor = _hsvColor;
	_currentHSVColor = _hsvColor;
	
	
	// _mouseMode
	
	_mouseMode = GrainColorWheelConstants::MOUSE_MODE_NONE;

	GrainVec2 v(_mouseDownPos.x - _center.x, _mouseDownPos.y - _center.y);
	real32_t distance = v.length();
	if (distance < _innerRadius)
	{
		_mouseMode = GrainColorWheelConstants::MOUSE_MODE_HUE_SATURATION;
	}
	else if (distance < _outerRadius && distance > _hueRadius)
	{
		_mouseMode = GrainColorWheelConstants::MOUSE_MODE_VALUE;
	}
	else
		return false;
	

	_rememberedColorPoint = [self getColorPoint];
	
	return true;
}



- (void)checkModified
{
	if (!_mouseDownHSVColor.sameAs(&_hsvColor))
		_modifiedSinceMouseDown = true;

	if (!_currentHSVColor.sameAs(&_hsvColor))
		_modifiedWhileMouseDrag = true;

	_currentHSVColor = _hsvColor;
}



- (void)updateDimensions
{
	int32_t intWidth = (int32_t)_bounds.size.width;
	int32_t intHeight = (int32_t)_bounds.size.height;
	int32_t diameter = Grain_Odd(GRAIN_MIN(intWidth, intHeight));

	_center.x = 0.5f * intWidth;
	_center.y = 0.5f * intHeight;

	_outerRadius = diameter / 2;
	_spacerRadius = _outerRadius - _valueSize;
	_hueRadius = _spacerRadius - _spacerSize;
	_innerRadius = _hueRadius - _hueSize;

	_outerRect.set(&_center, _outerRadius);
	_spacerRect.set(&_center, _spacerRadius);
	_hueRect.set(&_center, _hueRadius);
	_innerRect.set(&_center, _innerRadius);
}



- (void)updateBackgroundImage
{
	uint8_t *bitmapPtr = (uint8_t *)[_bgImageRep bitmapData];

	GrainHSV hsvColor(0.0f, 1.0f, 0.7f);
	GrainRGB rgbColor;

	for (int32_t yi = 0; yi < _bgImageHeight; yi++)
	{
		for (int32_t xi = 0; xi < _bgImageWidth; xi++)
		{
			real32_t x = 0.5f - (real32_t)xi / (_bgImageWidth - 1);
			real32_t y = 0.5f - (real32_t)yi / (_bgImageHeight - 1);
			
			real32_t angle = (real32_t)(atan2(x, y) * 180.0f / M_PI - GRAIN_VECTORSCOPE_RED_ANGLE);

			hsvColor.setHue(angle / 360.0f);

			rgbColor.set(&hsvColor);
			rgbColor.writeToMemUInt8(bitmapPtr);

			bitmapPtr += 3;
		}
	}
}



- (GrainVec2)getColorPoint
{
	GrainVec2 point;
	point.add(0.0f, _hsvColor.s * (_innerRadius - 10));
	point.rotate(_hsvColor.h * 360.0f + GRAIN_VECTORSCOPE_RED_ANGLE);
	point.add(&_center);
	return point;
}



- (real32_t)getHueAngle:(GrainVec2 *)point
{
	return (real32_t)(atan2(point->x - _center.x, _center.y - point->y) * 180.0 / M_PI + 180.0);
}



- (real32_t)getValueAngle:(GrainVec2 *)point
{
	return (real32_t)(atan2(point->x - _center.x, point->y - _center.y) * 180.0 / M_PI + 180.0);
}



- (real32_t)getDistance:(GrainVec2 *)point
{
	GrainVec2 v(point->x - _center.x, point->y - _center.y);
	return (real32_t)(sqrt(v.x * v.x + v.y * v.y) / (_innerRadius - 10));
}



- (void)setHueSaturation:(GrainVec2 *)point
{
	real32_t angle = [self getHueAngle:point] - GRAIN_VECTORSCOPE_RED_ANGLE;
	_hsvColor.h = angle / 360.0f;
	if (_hsvColor.h < 0.0f)
		_hsvColor.h += 1.0f;
	else if (_hsvColor.h > 1.0f)
		_hsvColor.h -= 1.0f;

	_hsvColor.s = [self getDistance:point];
	if (_hsvColor.s > 1.0f)
		_hsvColor.s = 1.0f;
}



- (void)_mousePointerAction:(bool)buttonDownFlag
{
	if (_mouseMode == GrainColorWheelConstants::MOUSE_MODE_NONE)
		return;

	switch (_mouseMode)
	{
		case GrainColorWheelConstants::MOUSE_MODE_HUE_SATURATION:
			{
				GrainVec2 p;
				p.x = _rememberedColorPoint.x + _mouseDragDelta.x / 5.0f;
				p.y = _rememberedColorPoint.y + _mouseDragDelta.y / 5.0f;
				[self setHueSaturation:&p];
			}
			break;

		case GrainColorWheelConstants::MOUSE_MODE_VALUE:
			{
				real32_t newAngle = [self getValueAngle:&_mouseDragPos];
				_hsvColor.v = Grain::clampReal32((newAngle - 45.0f) / (360.0f - 90.0f));
			}
			break;
	}
}



- (void)updateRepresentations
{
	if (_hueSlider != nil)
		[_hueSlider setFloatValue:_hsvColor.h];
	
	if (_saturationSlider != nil)
		[_saturationSlider setFloatValue:_hsvColor.s];

	if (_valueSlider != nil)
		[_valueSlider setFloatValue:_hsvColor.v];

	
	if (_hueTextField != nil)
		[_hueTextField setFloatValue:_hsvColor.h * 360.0f];

	if (_saturationTextField != nil)
		[_saturationTextField setFloatValue:_hsvColor.s];
	
	if (_valueTextField != nil)
		[_valueTextField setFloatValue:_hsvColor.v];
	
	if (_colorWell != nil)
		[_colorWell setHSVColor:_hsvColor];
}



- (void)setHSVColor:(GrainHSV)color
{
 	_hsvColor = color;
	[self fireUpdate:Grain::UI_UPDATE_MODE_FORCED];
}



- (GrainHSV)getHSVColor
{
	return _hsvColor;
}



- (void)setRGBColor:(GrainRGB)color
{
	_hsvColor.set(color);
	[self fireUpdate:Grain::UI_UPDATE_MODE_FORCED];
}



- (GrainRGB)getRGBColor
{
	return GrainRGB(_hsvColor);
}



- (void)setDefaultHSVColor:(GrainHSV)color
{
	_defaultHSVColor = color;
	
	if (_hueSlider != nil)
		[_hueSlider setMin:0 max:3600 offset:0 default:int32_t(color.h * 3600.0f + 0.5f) denumerator:3600 step:1 bigStep:10];
	
	if (_saturationSlider != nil)
		[_saturationSlider setMin:0 max:1000 offset:0 default:int32_t(color.s * 1000.0 + 0.5f) denumerator:1000 step:1 bigStep:10];
	
	if (_valueSlider != nil)
		[_valueSlider setMin:0 max:1000 offset:0 default:int32_t(color.v * 1000.0 + 0.5f) denumerator:1000 step:1 bigStep:10];
}



- (void)setColorVariable:(GrainHSV *)variablePtr
{
	_colorVariablePtr = variablePtr;
}



- (void)disableColorVariable
{
	_colorVariablePtr = nullptr;
}



- (void)setByControl:(GrainControl *)control
{
	if (control == _hueSlider)
	{
		_hsvColor.h = [control getFloatValue];
		if (_hueTextField != nil)
			[_hueTextField setFloatValue:_hsvColor.h * 360.0f];
	}
	else if (control == _saturationSlider)
	{
		_hsvColor.s = [control getFloatValue];
		if (_saturationTextField != nil)
			[_saturationTextField setFloatValue:_hsvColor.s];
	}
	else if (control == _valueSlider)
	{
		_hsvColor.v = [control getFloatValue];
		if (_valueTextField != nil)
			[_valueTextField setFloatValue:_hsvColor.v];
	}
	else if (control == _colorWell)
	{
		_hsvColor = [_colorWell getHSVColor];
	}
	else
		return;

	if (_colorVariablePtr != nullptr)
		*_colorVariablePtr = _hsvColor;

	[self checkModified];
	[self fireUpdate:[control getUpdateMode]];
}



- (void)setByTextField:(GrainTextField *)textField
{
	if (textField == _hueTextField)
	{
		_hsvColor.h = [textField getFloatValue] / 360.0f;
		if (_hueSlider != nil)
			[_hueSlider setFloatValue:_hsvColor.h];
	}
	else if (textField == _saturationTextField)
	{
		_hsvColor.s = [textField getFloatValue];
		if (_saturationSlider != nil)
			[_saturationSlider setFloatValue:_hsvColor.s];
	}
	else if (textField == _valueTextField)
	{
		_hsvColor.v = [textField getFloatValue];
		if (_valueSlider != nil)
			[_valueSlider setFloatValue:_hsvColor.v];
	}
	else
		return;
	
	if (_colorVariablePtr != nullptr)
		*_colorVariablePtr = _hsvColor;

	[self checkModified];
	[self fireUpdate:Grain::UI_UPDATE_MODE_RELEASE];
}



@end
