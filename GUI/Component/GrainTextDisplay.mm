//
//  GrainTextDisplay.mm
//  Grain
//
//  Created by Roald Christesen on 03.05.15.
//
//


#include "GrainTextDisplay.h"
#include "GrainApp.h"



@implementation GrainTextDisplay




- (id)initForUI:(GrainRect)rect
{
	[self initWithFrame:rect.getNSRect()];
	return self;
}



- (id)initForUI:(GrainRect)rect text:(const char *)text
{
	[self initWithFrame:rect.getNSRect()];

	[self setText:text];
	
	return self;
}



- (id)initForUI:(GrainRect)rect text:(const char *)text label:(const char *)label
{
	[self initWithFrame:rect.getNSRect()];

	_labelPlacement = GrainPlacement::Bottom;

	[self setText:text];
	[self setLabel:label];
	
	return self;
}



- (id)initWithFrame:(NSRect)frame
{
    self = [super initWithFrame:frame];
    if (self)
	{
		_textStr = nil;
		_textFont = nil;
		_textFontAttributes = nil;

		_labelStr = nil;
		_labelFont = nil;
		_labelFontAttributes = nil;

		_tag = 0;
		_selected = false;
		_enabled = true;

		_cornerRadius = 2.0f;
		_borderSize = 0.0f;
		_labelPlacement = GrainPlacement::Default;
		_spacing = 8.0f;
		
		_viewColor.set(-1.0f);
		_bgColor.set(-1.0f);
		_textColor.set(-1.0f);
		_borderColor.set(-1.0f);
	}

	return self;
}



- (GrainUIType)getUIType { return GrainUIType::TextDisplay; }



- (void)dealloc
{
	if (_textStr != nil)				[_textStr release];
	if (_textFont != nil)				[_textFont release];
	if (_textFontAttributes != nil)		[_textFontAttributes release];

	if (_labelStr != nil)				[_labelStr release];
	if (_labelFont != nil)				[_labelFont release];
	if (_labelFontAttributes != nil)	[_labelFontAttributes release];

	
	[super dealloc];
}



- (void)drawRect:(NSRect)dirtyRect
{
	NSGraphicsContext *gc = [NSGraphicsContext currentContext];
	[gc saveGraphicsState];

	
	GrainRect boundsRect(_bounds);
	

	// Check fonts

	if (_textFont == nil)		// If no text font is present at drawin, then set the font here!
		[self setTextFontWithName:GrainApp::getDefaultUIFontName() size:18.0f];

	if (_labelFont == nil)		// If no label font is present at drawin, then set the font here!
		[self setLabelFontWithName:GrainApp::getDefaultUIFontName() size:GrainApp::getDefaultLabelFontSize()];

	
	GrainNSView *parentView = (GrainNSView *)[self superview];

	
	// Collect all colors

	GrainRGB viewColor = _viewColor;
	if (!viewColor.isValidUIColor())
		viewColor = [parentView getColor:Grain::UI_COLOR_VIEW_BG];

	GrainRGB bgColor = _bgColor;
	if (!bgColor.isValidUIColor())
		bgColor = [parentView getColor:Grain::UI_COLOR_DISPLAY_BG];

	GrainRGB borderColor = _borderColor;
	if (!borderColor.isValidUIColor())
		borderColor = [parentView getColor:Grain::UI_COLOR_DISPLAY_BORDER];

	GrainRGB textColor = _textColor;
	if (!textColor.isValidUIColor())
		textColor = [parentView getColor:Grain::UI_COLOR_DISPLAY_TEXT];
	

	if (_selected)
	{
		bgColor.scaleValue(1.5f);
		textColor.scaleValue(1.5f);
	}

	if (!_enabled)
	{
		bgColor.blend(&viewColor, 0.8f);
		borderColor.blend(&viewColor, 0.8f);
		textColor.blend(&viewColor, 0.5f);
	}
	
	
	
	
	// Fill the background

	[self drawBackground:&boundsRect color:&bgColor alpha:1.0f radius:_cornerRadius borderSize:_borderSize];

	if (_borderSize > 0.0f)
		[self drawBorder:&boundsRect color:&borderColor alpha:1.0f radius:_cornerRadius borderSize:_borderSize];

	
	
	
	if (_textStr != nil)
	{
		NSDictionary *attr = @{
			NSForegroundColorAttributeName : textColor.getNSColor(),
			NSFontAttributeName : _textFont };
		
		GrainRect textRect(_bounds);
//		textRect.y += _textYOffset;
		
		
		GrainDraw::drawTextInRect([_textStr UTF8String], &textRect, attr, GrainAlignment::Center);
	}
	

	[gc restoreGraphicsState];
}



- (BOOL)isFlipped { return YES; }



- (void)mouseDown:(NSEvent *)event { NSBeep(); }
- (void)mouseDragged:(NSEvent *)event {}
- (void)mouseUp:(NSEvent *)event
{
//	if ([self isEnabled])
//		[self fireAction];
}



- (void)clear { [self setText:""]; }



- (void)setText:(const char *)text
{
	if (text == nullptr)
		text = "";

	if (_textStr == nil)
	{
		int32_t capacity = (int32_t)strlen(text) + 16;
		_textStr = [[NSMutableString alloc] initWithCapacity:capacity];
	}

	if (_textStr != nil)
		[_textStr setString:[NSString stringWithUTF8String:text]];
	
	[self setNeedsDisplay:YES];
}



- (void)setLabel:(const char *)label
{
	if (label == nullptr)
		label = "";
	
	if (_labelStr == nil)
	{
		int32_t capacity = (int32_t)strlen(label) + 16;
		_labelStr = [[NSMutableString alloc] initWithCapacity:capacity];
	}
	
	if (_labelStr != nil)
		[_labelStr setString:[NSString stringWithUTF8String:label]];
	
	[self setNeedsDisplay:YES];
}




- (void)setInt32:(int32_t)value preText:(const char *)preText postText:(const char *)postText
{
	int32_t mask = (preText != nullptr ? 0x1 : 0x0) | (postText != nullptr ? 0x2 : 0x0);
	size_t length = (preText != nullptr ? strlen(preText) : 0) + (postText != nullptr ? strlen(postText) : 0);
	
	char buffer[length + 256];	// Number can have up to 256 chars in string

	if (mask == 0x0)		// Without any extra text
		sprintf(buffer, "%d", value);
	else if (mask == 0x1)	// With preText only
		sprintf(buffer, "%s %d", preText, value);
	else if (mask == 0x2)	// With postText only
		sprintf(buffer, "%d %s", value, postText);
	else if (mask == 0x3)	// With preText and postText
		sprintf(buffer, "%s %d %s", preText, value, postText);
	
	[self setText:buffer];
}



- (void)setTextFontWithName:(NSString *)name size:(real32_t)size
{
	if (_textFont != nil)
		[_textFont release];
	
	_textFont = [NSFont fontWithName:name size:size];
	[_textFont retain];

}



- (void)setLabelFontWithName:(NSString *)name size:(real32_t)size
{
	if (_labelFont != nil)
		[_labelFont release];
	
	_labelFont = [NSFont fontWithName:name size:size];
	[_labelFont retain];
	
}



- (void)setTag:(int32_t)tag { _tag = tag; }
- (int32_t)tag { return _tag; }

- (void)setEnabled:(bool)enabled { _enabled = enabled; [self setNeedsDisplay:YES]; }
- (void)enable { if (!_enabled) { _enabled = true; [self setNeedsDisplay:YES]; } }
- (void)disable { if (_enabled) { _enabled = false; [self setNeedsDisplay:YES]; } }
- (bool)isEnabled { return _enabled; }

- (void)setSelected:(bool)selected { _selected = selected; [self setNeedsDisplay:YES]; }
- (void)select { if (!_enabled) { _selected = true; [self setNeedsDisplay:YES]; } }
- (void)deselect { if (_enabled) { _selected = false; [self setNeedsDisplay:YES]; } }
- (bool)isSelected { return _selected; }

- (void)setBorderSize:(real32_t)borderSize { _borderSize = borderSize; [self setNeedsDisplay:YES]; }
- (real32_t)getBorderSize { return _borderSize; }

- (void)setCornerRadius:(real32_t)radius { _cornerRadius = radius; [self setNeedsDisplay:YES]; }
- (real32_t)getCornerRadius { return _cornerRadius; }

- (void)setSpacing:(real32_t)spacing { _spacing = spacing; [self setNeedsDisplay:YES]; }
- (real32_t)getSpacing { return _spacing; }


@end






