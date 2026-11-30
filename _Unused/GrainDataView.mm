//
//  GrainDataView.mm
//  Grain
//
//  Created by Roald Christesen on 20.04.15.
//  Copyright 2012 Roald Christesen. All rights reserved.
//


#include "GrainDataView.h"
#include "Grain.h"
#include "GrainVec2.h"
#include "GrainApp.h"

#include <Python/Python.h>



@implementation GrainDataView



- (id)initForUI:(GrainRect)rect
{
	_selectedIndex = 3;	// No color selected

	_sampleWidth = 20.0f;
	_sampleHeight = 20.0f;
	_sampleBorderSize = 4.0f;
	
	_font = GrainApp::getDefaultUIFont();
	_stringAttributes = nil;

	
	[self setTextColor:GrainRGB(0.8f)];
	
	Py_SetProgramName((char *)"Grain");		// Optional but recommended
	Py_Initialize();
	PyRun_SimpleString("print 'Let us talk about scripts.'");
	Py_Finalize();

	
	return [super initForUI:rect];
}



- (void)dealloc
{
	[_stringAttributes release];
	[_font release];
	
	[super dealloc];
}



- (void)drawRect:(NSRect)dirtyRect
{
	NSGraphicsContext *gc = [NSGraphicsContext currentContext];
	[gc saveGraphicsState];

	[self getColor:Grain::UI_COLOR_VIEW_BG].nsColorSet();
	NSRectFill(dirtyRect);
	
	
	GrainRect rect(0, 0, _sampleWidth, _sampleHeight);

	for (int32_t i = 0; i < Grain::UI_COLOR_COUNT; i++)
	{
		if (i == _selectedIndex)
		{
			[self nsColorSet:Grain::UI_COLOR_FG];
			[self fillRect:&rect];
			[self nsColorSet:Grain::UI_COLOR_VIEW_BG];
			[self fillRect:&rect inset:2];
		}

		[self nsColorSet:i];
		[self fillRect:&rect inset:_sampleBorderSize];

		rect.x += rect.width;
		if (rect.getSecondX() > _bounds.size.width)
		{
			rect.x = 0;
			rect.y += rect.height;
		}
	}
	
	[gc restoreGraphicsState];
}



- (void)handleMouseDown:(NSEvent *)event
{
	GrainRect rect(0, 0, _sampleWidth, _sampleHeight);
	for (int32_t i = 0; i < Grain::UI_COLOR_COUNT; i++)
	{
		if (rect.hit(&_mouseDownPos))
		{
			_selectedIndex = i;
			[self setNeedsDisplay:YES];
			break;
		}

		rect.x += rect.width;
		if (rect.getSecondX() > _bounds.size.width)
		{
			rect.x = 0;
			rect.y += rect.height;
		}
	}
}




- (void)setTextColor:(GrainRGB)color
{
	if (_stringAttributes != nil)
		[_stringAttributes release];

	_stringAttributes =
		[[NSDictionary alloc] initWithObjectsAndKeys:
		 	_font, NSFontAttributeName,
			color.getNSColor(), NSForegroundColorAttributeName,
			nil];
}



- (int32_t)getSelectedIndex { return _selectedIndex; }



@end
