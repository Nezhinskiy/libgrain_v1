//
//  GrainHSVCurveControl.mm
//  Grain
//
//  Created by Roald Christesen on 21.06.12.
//  Copyright 2012 Roald Christesen. All rights reserved.
//


#include "GrainHSVCurveControl.h"

#include "Grain.h"
#include "GrainVec2.h"
#include "GrainHSV.h"
#include "GrainColor.h"
#include "GrainUtils.h"



@implementation GrainHSVCurveControl



- (id)initWithFrame:(NSRect)frame
{
    self = [super initWithFrame:frame];
    if (self)
	{
		_hsvCurve = nullptr;
		_image = new GrainPixelImage(GrainColorModel::RGB, 500, 250, GrainDataType::Uint8);
		_bmrep = _image->getNSBitmapImageRep();
		[_bmrep retain];

		_amountSlider = nil;
		_amountTextField = nil;
		_colorModeControl = nil;
		_hueButton = nil;
		_satButton = nil;
		_valButton = nil;
		
		_mode = GrainHSVCurve::MODE_HUE;
		_pointIndex = -1;
	}

	return self;
}



- (GrainUIType)getUIType { return GrainUIType::HSVCurve; }



- (void)dealloc
{
	delete _image;
	[_bmrep release];

	[super dealloc];
}




- (void)setEnabled:(bool)flag
{
	[super setEnabled:flag];

	if (_amountSlider != nil)
		[_amountSlider setEnabled:flag];
	if (_amountTextField != nil)
		[_amountTextField setEnabled:flag];
	
	if (_colorModeControl != nil)
		[_colorModeControl setEnabled:flag];
	
	if (_hueButton != nil)
		[_hueButton setEnabled:flag];
	if (_satButton != nil)
		[_satButton setEnabled:flag];
	if (_valButton != nil)
		[_valButton setEnabled:flag];
}



- (void)setContinuousUpdateMode:(bool)mode
{
	[super setContinuousUpdateMode:mode];
	
	if (_amountSlider != nil)
		[_amountSlider setContinuousUpdateMode:mode];
}




- (void)pointToView:(GrainVec2 *)inPoint :(GrainVec2 *)outPoint
{
	if (inPoint != nullptr && outPoint != nullptr)
	{
		outPoint->x = inPoint->x * _bounds.size.width;
		outPoint->y = (0.5f * inPoint->y + 0.5f) * self.bounds.size.height;
	}
}



- (bool)_activateCurve:(int16_t)mode
{
	_curve = [self getSegmentedCurve:mode];
	if (_curve == nullptr)
		return false;
	
	_curveValues = [self getValuePtr:mode];
	if (_curveValues == nullptr)
		return false;
	
	_curveResolution = _curve->getResolution();
	
	_curvePoints = _curve->getBezierPoints();
	if (_curvePoints == nullptr)
		return false;

	return true;
}



- (void)drawCurve:(int16_t)mode
{
	if (![self _activateCurve:mode])
		return;


	float alpha = _enabled ? ((mode == _mode) ? 0.6f : 0.1f) : 0.8f;
	

	// Draw curve
	
	NSBezierPath *bp = [NSBezierPath bezierPath];
	
	
	GrainRGB color;
	if (_enabled)
		color.white();
	else
		color = [self getColor:Grain::UI_COLOR_EDITOR_FG_DISABLED];
	
	color.nsColorSetStroke(alpha);
	
	GrainVec2 *p = _curve->getBezierPoints();
	GrainVec2 p0, p1, p2;

	[self pointToView:&p[2] :&p0];
	[bp moveToPoint:p0.getNSPoint()];

	for (int i = 0; i <= _curveResolution; i++)
	{
		int index = 2 + i * 4;

		[self pointToView:&p[index + 4] :&p0];
		[self pointToView:&p[index + 1] :&p1];
		[self pointToView:&p[index + 3] :&p2];

		[bp curveToPoint:p0.getNSPoint()
		   controlPoint1:p1.getNSPoint()
		   controlPoint2:p2.getNSPoint()];
	}

	[bp setLineWidth:2.0f];
	[bp stroke];
	

	if (mode == _mode && _enabled)
	{
		// Draw curve handles
		
		for (int i = 0; i <= _curveResolution; i++)
		{
			GrainHSV color((real32_t)i / _curveResolution, 1.0f, 0.9f);
			color.nsColorSet(0.8f);
			
			bool highlight = i == _curveResolution ? (_pointIndex == 0) : (_pointIndex == i);
			
			GrainVec2 p(1.0f / _curveResolution * i, _curve->getValue(i));
			[self pointToView:&p :&p];
			[self fillCircle:&p radius:highlight ? 6 : 3];
		}
	}


/*	// 	Draw the samples as circles for debugging

	_curve->_updateSamples();
	[[NSColor colorWithCalibratedRed:1.0f green:0.0f blue:0.0f alpha:1.0f] setFill];

	int w = self.bounds.size.width;
	int h = self.bounds.size.height * 0.5f;
	for (int i = 0; i < w; i++)
	{
		GrainVec2 v;
		real32_t t = (real32_t)i / (w - 1);
		v.x = i;
		v.y = _curve->lookUp(t) * h + h;
		[self fillCircle:&v radius:2];
	}
*/
}



- (void)drawRect:(NSRect)dirtyRect
{
	NSGraphicsContext *gc = [NSGraphicsContext currentContext];
	[gc saveGraphicsState];

	
	[super drawRect:dirtyRect];


	// Background

	if (_enabled)
	{
		[self updateBackgroundImage];
		
		if (_image != nullptr)
			[_bmrep drawInRect:_bounds];
		else
		{
			[self nsColorSet:Grain::UI_COLOR_BG];
			NSRectFill(_bounds);
		}
	}
	else
	{
		[self nsColorSet:Grain::UI_COLOR_EDITOR_BG_DISABLED];
		NSRectFill(_bounds);
	}
	

	// Grid lines
	
	if (_enabled)
	{
		[gc setShouldAntialias:NO];

		for (int i = 1; i < 10; i++)
		{
			NSBezierPath *line = [NSBezierPath bezierPath];
			int y = (int)(_bounds.size.height / 10.0f * i);
			[line moveToPoint:NSMakePoint(0.0f, y)];
			[line lineToPoint:NSMakePoint(_bounds.size.width - 1, y)];
			[line setLineWidth:1.0];
		
			float alpha = i == 5 ? 0.15f : 0.08f;
			
			[[NSColor colorWithCalibratedRed:1.0f green:1.0f blue:1.0f alpha:alpha] setStroke];
			[line stroke];
		}

		[gc setShouldAntialias:YES];
	}

	
	// Draw curves with active curve on top

	if (_mode != GrainHSVCurve::MODE_HUE)
		[self drawCurve:GrainHSVCurve::MODE_HUE];

	if (_mode != GrainHSVCurve::MODE_SATURATION)
		[self drawCurve:GrainHSVCurve::MODE_SATURATION];
	
	if (_mode != GrainHSVCurve::MODE_VALUE)
		[self drawCurve:GrainHSVCurve::MODE_VALUE];

	[self drawCurve:_mode];
	
	
    [gc restoreGraphicsState];
}



- (void)handleMouseDown:(NSEvent *)event
{
}



- (void)handleMouseUp:(NSEvent *)event
{
	_pointIndex = -1;
	[self setNeedsDisplay:YES];
}



- (void)handleMouseDragged:(NSEvent *)event
{
	if (![self _activateCurve:_mode])
		return;

	if (_mouseAltPressed)
		return;

	if (_pointIndex < 0 || _pointIndex >= _curveResolution)
		return;

	_curveValues[_pointIndex] = _rememberedValue + (_mouseDragDelta.y / self.bounds.size.height) * 2;
	_curve->updateBezierPointsNeeded();

	_modifiedWhileMouseDrag = _rememberedValue != _curveValues[_pointIndex];
	_modifiedSinceMouseDown = _oldValue != _curveValues[_pointIndex];
}





- (bool)hit:(GrainVec2)pos
{
	if (![self _activateCurve:_mode])
		return false;
	

	_pointIndex = -1;

	if (!_mouseAltPressed)
	{
		for (int i = 0; i <= _curveResolution; i++)
		{
			int index = i == _curveResolution ? 0 : i;
			
			GrainVec2 p(1.0f / _curveResolution * i, _curve->getValue(index));
			[self pointToView:&p :&p];

			real32_t distance = pos.distance(&p);
			if (distance < 8.0f)
			{
				_pointIndex = index;
				_rememberedValue = _oldValue = _curveValues[index];
				[self setNeedsDisplay:YES];
				return true;
			}
		}
	}

	if (_mouseControlPressed)
		return false;
	
	_pointIndex = (int32_t)fabs(_mouseDownPos.x / self.bounds.size.width * _curveResolution + 0.5);
	if (_pointIndex == _curveResolution)
		_pointIndex = 0;
	else if (_pointIndex < 0)
		_pointIndex = 0;
	else if (_pointIndex > _curveResolution - 1)
		_pointIndex = _curveResolution - 1;
	
	if (_pointIndex < 0 || _pointIndex > _curveResolution - 1)
		return false;
	

	_oldValue = _curveValues[_pointIndex];

	if (_mouseAltPressed)
	{
		if (_curve->getValue(_pointIndex) != 0.0f)
		{
			_curve->setValue(_pointIndex, 0.0f);
			_modifiedSinceMouseDown = true;
			[self fireUpdate:Grain::UI_UPDATE_MODE_RELEASE];
		}
		
		return true;
	}

	_curve->setValue(_pointIndex, (_mouseDownPos.y / self.bounds.size.height - 0.5) * 2.0f);
	_rememberedValue = _curve->getValue(_pointIndex);
	_modifiedSinceMouseDown = _rememberedValue != _oldValue;
	[self fireUpdate:Grain::UI_UPDATE_MODE_RELEASE];

	return true;
}


/*
- (void)setImage:(GrainImage *)image
{
	if (image != nullptr)
	{
		delete _image;
		_image = image->copy();
	}
}
*/


- (void)setMode:(int16_t)mode
{
	_mode = mode;
	[self updateBackgroundImage];
	[self setNeedsDisplay:YES];
	
	if (_colorModeControl != nil)
		[_colorModeControl setIntValue:mode];
}



- (void)setAmountSlider:(GrainNSSlider *)slider
{/*
	if (_amountSlider != nil)
		[_amountSlider setReceiverControl:nil];
	
	_amountSlider = slider;
	if (_amountSlider != nil)
	{
		[_amountSlider setEnabled:[self isEnabled]];
		[_amountSlider setMin:0 max:100 offset: 0 default:100 denumerator:100 step:1 bigStep:10];
		[_amountSlider setReceiverControl:self];
		if (_amountTextField != nil)
			[_amountTextField setReceiverControl:_amountSlider];
		[self updateRepresentations];
	}*/
}



- (void)setAmountTextField:(GrainTextField *)textField
{/*
	if (_amountTextField != nil)
		[_amountTextField setReceiverControl:nil];
	
	_amountTextField = textField;
	if (_amountTextField != nil)
	{
		[_amountTextField setEnabled:[self isEnabled]];
		[_amountTextField setFloatMin:0.0f max:1.0f];
		[_amountTextField setReceiverControl:_amountSlider];
		[self updateRepresentations];
	}*/
}



- (void)setColorModeControl:(GrainColorModeControl *)control
{
	_colorModeControl = control;
	[control setMode:Grain::UI_COLOR_MODE_CONTROL_HSV];
	[control setAction:@selector(actionByColorModeControl:) target:self];
}



- (void)setHueButton:(GrainNSButton *)button
{
	_hueButton = button;
	if (button != nil)
	{
		[button setTag:GrainHSVCurve::MODE_HUE];
		[button setAction:@selector(actionByButton:) target:self];
	}
}



- (void)setSatButton:(GrainNSButton *)button
{
	_satButton = button;
	if (button != nil)
	{
		[button setTag:GrainHSVCurve::MODE_SATURATION];
		[button setAction:@selector(actionByButton:) target:self];
	}
}



- (void)setValButton:(GrainNSButton *)button
{
	_valButton = button;
	if (button != nil)
	{
		[button setTag:GrainHSVCurve::MODE_VALUE];
		[button setAction:@selector(actionByButton:) target:self];
	}
}



- (void)updateBackgroundImage
{
	int width = (int)[_bmrep pixelsWide];
	int height = (int)[_bmrep pixelsHigh];
	uint8_t *bitmapPtr = (uint8_t *)[_bmrep bitmapData];
	
	GrainRGB rgbColor;
	
	if (_mode == GrainHSVCurve::MODE_HUE)
	{
		for (int yi = 0; yi < height; yi++)
		{
			real32_t f = 1.0f - (real32_t)pow(fabs(sin((double)yi / (height - 1) * M_PI)), 0.5f);
			real32_t fInv = 1.0f - f;
			
			GrainRGB bgColor(0.05f);
			
			for (int xi = 0; xi < width; xi++)
			{
				real32_t hue = (real32_t)xi / width;
				real32_t hueShift = (real32_t)(yi - (height / 2)) / (height / 2) / 8.0f;
				rgbColor.setHSV(hue - hueShift, 1.0f, 0.3f);
				rgbColor.blend(&bgColor, fInv);
				rgbColor.writeToMemUInt8(bitmapPtr);
				bitmapPtr += 3;
			}
		}
	}
	else if (_mode == GrainHSVCurve::MODE_SATURATION)
	{
		for (int yi = 0; yi < height; yi++)
		{
			for (int xi = 0; xi < width; xi++)
			{
				rgbColor.setHSV((real32_t)xi / width, 1.0f - (real32_t)yi / (height - 1), 0.2f);
				rgbColor.writeToMemUInt8(bitmapPtr);
				bitmapPtr += 3;
			}
		}
	}
	else
	{
		for (int yi = 0; yi < height; yi++)
		{
			for (int xi = 0; xi < width; xi++)
			{
				rgbColor.setHSV((real32_t)xi / width, 0.8f, 0.3f * (1.0f - (real32_t)yi / (height - 1)));
				rgbColor.writeToMemUInt8(bitmapPtr);
				bitmapPtr += 3;
			}
		}
	}
}



- (real32_t *)getValuePtr:(int16_t)mode
{
	if (_hsvCurve == nullptr)
		return nullptr;

	return _hsvCurve->getValuePtr(mode);
}



- (GrainHSVCurve *)getHSVCurve
{
	return _hsvCurve;
}



- (GrainSegmentedCurve *)getSegmentedCurve:(int16_t)mode
{
	return _hsvCurve != nullptr ? _hsvCurve->getSegmentedCurve(mode) : nullptr;
}



- (void)setHSVCurve:(GrainHSVCurve *)hsvCurve
{
	if (_hsvCurve != hsvCurve)
	{
		_hsvCurve = hsvCurve;
		[self setNeedsDisplay:YES];

		if (_hsvCurve != nullptr)
		{
			if (_amountSlider != nil)
				[_amountSlider setFloatValue:_hsvCurve->amount];
			if (_amountTextField != nil)
				[_amountTextField setFloatValue:_hsvCurve->amount];
		}
	}
}



- (void)actionByColorModeControl:(GrainColorModeControl *)control
{
	[self setMode:(int)[control getIntValue]];
}



- (void)actionByButton:(GrainNSButton *)button
{
	[self setMode:(int32_t)[button tag]];
}



- (void)setByControl:(GrainControl *)control
{
	if (control == _amountSlider)
	{
		if (_hsvCurve != nullptr)
		{
			_hsvCurve->amount = [_amountSlider getFloatValue];
			if (_amountTextField != nil)
				[_amountTextField setFloatValue:_hsvCurve->amount];
		}
		
		[self fireUpdate:[control getUpdateMode]];
	}
}



- (void)setByTextField:(GrainTextField *)textField
{
	if (textField == _amountTextField)
	{
		if (_hsvCurve != nullptr)
		{
			_hsvCurve->amount = [_amountTextField getFloatValue];
			[self display];
			if (_amountSlider != nil)
				[_amountSlider setFloatValue:_hsvCurve->amount];

			[self fireUpdate:Grain::UI_UPDATE_MODE_RELEASE];
		}
	}
}



@end
