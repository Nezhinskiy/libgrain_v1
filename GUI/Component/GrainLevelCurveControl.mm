//
//  GrainLevelCurveControl.mm
//  Grain
//
//  Created by Roald Christesen on 29.12.12.
//  Copyright 2012 Roald Christesen. All rights reserved.
//


#include "GrainLevelCurveControl.h"
#include "GrainColor.h"
#include "GrainUtils.h"



@implementation GrainLevelCurveControl




- (id)initForUI:(GrainRect)rect
{
	return [self initWithFrame:rect.getNSRect()];
}



- (id)initWithFrame:(NSRect)frame 
{
    self = [super initWithFrame:frame];
    if (self)
	{
		_levelCurve.reset();

		_amountSlider = nil;
		_amountTextField = nil;
		
		_pointIndex = -1;
		
		_contextMenu = [self buildContextMenu];
	}

    return self;
}



- (GrainUIType)getUIType { return GrainUIType::LevelCurve; }



- (void)dealloc
{
	[_contextMenu release];
	[super dealloc];
}



- (void)setAmountSlider:(GrainNSSlider *)slider
{
/*	if (_amountSlider != nil)
		[_amountSlider setReceiverControl:nil];
	
	_amountSlider = slider;
	if (_amountSlider != nil)
	{
		[_amountSlider setEnabled:[self isEnabled]];
		[_amountSlider setMin:0 max:200 offset: 0 default:100 denumerator:100 step:1 bigStep:10];
		[_amountSlider setReceiverControl:self];
		if (_amountTextField != nil)
			[_amountTextField setReceiverControl:_amountSlider];
		[self updateRepresentations];
	}
 */
}


- (void)setAmountTextField:(GrainTextField *)textField
{/*
	if (_amountTextField != nil)
		[_amountTextField setReceiverControl:nil];
	
	_amountTextField = textField;
	if (_amountTextField != nil)
	{
		[_amountTextField setEnabled:[self isEnabled]];
		[_amountTextField setFloatMin:0.0f max:2.0f];
		[_amountTextField setReceiverControl:_amountSlider];
		[self updateRepresentations];
	}*/
}



- (void)setEnabled:(bool)flag
{
	[super setEnabled:flag];
	
	if (_amountSlider != nil)
		[_amountSlider setEnabled:flag];
	if (_amountTextField != nil)
		[_amountTextField setEnabled:flag];
}



- (void)setContinuousUpdateMode:(bool)mode
{
	[super setContinuousUpdateMode:mode];
	
	if (_amountSlider != nil)
		[_amountSlider setContinuousUpdateMode:mode];
}



- (void)drawCurve
{
	real32_t maxX = (real32_t)_bounds.size.width;
	real32_t maxY = (real32_t)_bounds.size.height;


	// Curve points

	GrainVec2 p[4];
	p[0].x = 0.0f;
	p[0].y = _levelCurve.y0 * maxY;
	p[1].x = _levelCurve.x1 * maxX;
	p[1].y = _levelCurve.y1 * maxY;
	p[2].x = _levelCurve.x2 * maxX;
	p[2].y = _levelCurve.y2 * maxY;
	p[3].x = maxX;
	p[3].y = _levelCurve.y3 * maxY;

	
	// Draw bezier control line

	if (_enabled)
	{
		[self nsColorSet:Grain::UI_COLOR_EDITOR_FG alpha:0.2f];
		[self drawLines:p pointCount:4 lineWidth:1.5f];
	}


	// Draw curve
	
	if (_enabled)
		[self nsColorSet:Grain::UI_COLOR_EDITOR_FG];
	else
		[self nsColorSet:Grain::UI_COLOR_EDITOR_FG_DISABLED];

	[self drawBezier:p lineWidth:2.0f];


	// Draw control point handles

	if (_enabled)
	{
		[self nsColorSet:Grain::UI_COLOR_EDITOR_FG];

		[self fillCircle:&p[0] radius:_pointIndex == 0 ? 6 : 3];
		[self fillCircle:&p[1] radius:_pointIndex == 1 ? 6 : 3];
		[self fillCircle:&p[2] radius:_pointIndex == 2 ? 6 : 3];
		[self fillCircle:&p[3] radius:_pointIndex == 3 ? 6 : 3];
	}
}



- (void)drawRect:(NSRect)dirtyRect
{
    NSGraphicsContext *gc = [NSGraphicsContext currentContext];
    [gc saveGraphicsState];


	[super drawRect:dirtyRect];
	
	
	GrainRect boundsRect(_bounds);
	

	// Draw background

	int32_t bgColorIndex = _enabled ? Grain::UI_COLOR_EDITOR_BG : Grain::UI_COLOR_EDITOR_BG_DISABLED;
	[self nsColorSet:bgColorIndex];
	NSRectFill(_bounds);


	if (_enabled)
	{
		// Draw grid
		
		GrainRGB subGridColor = [self getColor:Grain::UI_COLOR_SUBGRID];
		GrainRGB gridColor = [self getColor:Grain::UI_COLOR_GRID];

		[self drawGridHorizontal:&boundsRect horizontal:8 vertical:8 lineColor:&subGridColor centerColor:&gridColor];
	

		// Draw diagonal line

		NSBezierPath *path = [NSBezierPath bezierPath];
		[path moveToPoint:NSZeroPoint];
		[path lineToPoint:NSMakePoint(_bounds.size.width, _bounds.size.height)];
		[path setLineWidth:2];
		gridColor.nsColorSet();
		[path stroke];
	}

	
	// Draw curve with controls
	
	[self drawCurve];
	
    
	[gc restoreGraphicsState];
}



- (void)handleMouseDown:(NSEvent *)event
{
}



- (void)handleMouseUp:(NSEvent *)event
{
	_pointIndex = -1;
}



- (void)handleMouseDragged:(NSEvent *)event
{
	if (!_mouseAltPressed)
	{
		[self dragPoint:_pointIndex pos:_mouseDragPos];
	}
}



- (void)handleRightMouseDown:(NSEvent *)event
{
	if ([self isEnabled])
		[self contextMenuWithEvent:event forView:self];
}



- (bool)hit:(GrainVec2)pos
{
	real32_t maxX = (real32_t)_bounds.size.width - 1;
	real32_t maxY = (real32_t)_bounds.size.height - 1;

	_pointIndex = -1;	// None

	GrainVec2 p[4];
	p[0].x = 0;
	p[0].y = _levelCurve.y0 * maxY;
	p[1].x = _levelCurve.x1 * maxX;
	p[1].y = _levelCurve.y1 * maxY;
	p[2].x = _levelCurve.x2 * maxX;
	p[2].y = _levelCurve.y2 * maxY;
	p[3].x = maxX;
	p[3].y = _levelCurve.y3 * maxY;

	for (int i = 0; i < 4; i++)
	{
		if (pos.distance(&p[i]) < 6.0f)
		{
			_pointIndex = i;
			_rememberedPointPos = _levelCurve.getPoint(i);

			if (_mouseAltPressed)
			{
				_levelCurve.resetPoint(_pointIndex);
				[self fireUpdate:Grain::UI_UPDATE_MODE_RELEASE];
			}

			[self setNeedsDisplay:YES];
			return true;
		}
	}
	
	return false;
}



- (void)dragPoint:(int32_t)pointIndex pos:(GrainVec2)pos
{
	if (pointIndex < 0 || pointIndex > 3)
		return;


	real32_t x = _rememberedPointPos.x + (_mouseDragDelta.x / (real32_t)(_bounds.size.width - 1));
	real32_t y = _rememberedPointPos.y + (_mouseDragDelta.y / (real32_t)(_bounds.size.height - 1));

	Grain::clampReal32(&x);
	Grain::clampReal32(&y);
	
	switch (pointIndex)
	{
		case 0:
			_modifiedWhileMouseDrag = _levelCurve.y0 != y;
			_levelCurve.y0 = y;
			break;
			
		case 1:
			_modifiedWhileMouseDrag = _levelCurve.x1 != x || _levelCurve.y1 != y;
			_levelCurve.x1 = x;
			_levelCurve.y1 = y;
			break;

		case 2:
			_modifiedWhileMouseDrag = _levelCurve.x2 != x || _levelCurve.y2 != y;
			_levelCurve.x2 = x;
			_levelCurve.y2 = y;
			break;

		case 3:
			_modifiedWhileMouseDrag = _levelCurve.y3 != y;
			_levelCurve.y3 = y;
			break;
	}
	
	if (pointIndex == 1 || pointIndex == 2)
		_modifiedSinceMouseDown = (_rememberedPointPos.x != x) || (_rememberedPointPos.y != y);
	else
		_modifiedSinceMouseDown = _rememberedPointPos.y != y;
}



- (void)getLevelCurveValues:(GrainLevelCurve *)levelCurve
{
	if (levelCurve != nullptr)
		*levelCurve = _levelCurve;
}



- (void)setLevelCurveValues:(GrainLevelCurve *)levelCurve
{
	if (levelCurve != nullptr)
	{
		_levelCurve = *levelCurve;
		[self fireUpdate:Grain::UI_UPDATE_MODE_RELEASE];
	}
}



- (void)updateRepresentations
{
	if (_amountSlider != nil)
		[_amountSlider setFloatValue:_levelCurve.amount];
	
	if (_amountTextField != nil)
		[_amountTextField setFloatValue:_levelCurve.amount];
}



- (void)setByControl:(GrainControl *)control
{
	if (control == _amountSlider)
	{
		_levelCurve.amount = [_amountSlider getFloatValue];
		if (_amountTextField != nil)
			[_amountTextField setFloatValue:_levelCurve.amount];
		[self fireUpdate:[control getUpdateMode]];
	}
}



- (void)setByTextField:(GrainTextField *)textField
{
	if (textField == _amountTextField)
	{
		_levelCurve.amount = [_amountTextField getFloatValue];
		[self display];
		if (_amountSlider != nil)
			[_amountSlider setFloatValue:_levelCurve.amount];
		[self fireUpdate:Grain::UI_UPDATE_MODE_RELEASE];
	}
}




/*
 *	Context menu
 *
 ********************************************************************************/



- (GrainContextMenu *)buildContextMenu
{
	GrainContextMenu *menu = [[GrainContextMenu alloc] init];
		
	[menu addItemWithTitle:"Reset" action:NSSelectorFromString(@"contextMenuAction:") target:self tag:0];
	[menu addItemWithTitle:"Copy" action:NSSelectorFromString(@"contextMenuAction:") target:self tag:1];
	[menu addItemWithTitle:"Paste" action:NSSelectorFromString(@"contextMenuAction:") target:self tag:2];
	
	return menu;
}



- (void)contextMenuWithEvent:(NSEvent *)event forView:(NSView *)view
{
	[NSMenu popUpContextMenu:_contextMenu withEvent:event forView:view];
}



- (IBAction)contextMenuAction:(id)sender
{
	switch ([sender tag])
	{
		case 0:
			_levelCurve.reset();
			[self setNeedsDisplay:YES];
			break;
	}
}


@end
