//
//  GrainTextDisplay.h
//  Grain
//
//  Created by Roald Christesen on 03.05.15.
//
//


#ifndef GrainTextDisplay_h
#define GrainTextDisplay_h


#include "GrainNSView.h"

#import "NSView+GrainNSViewExtension.h"




@interface GrainTextDisplay : NSView
{
@protected
	NSMutableString *_textStr;
	NSFont *_textFont;
	NSDictionary *_textFontAttributes;

	NSMutableString *_labelStr;
	NSFont *_labelFont;
	NSDictionary *_labelFontAttributes;

	int32_t _tag;
	bool _enabled;
	bool _selected;

	real32_t _cornerRadius;
	real32_t _borderSize;
	GrainPlacement _labelPlacement;
	real32_t _spacing;			// Distance between label and text
	
	GrainRGB _viewColor;
	GrainRGB _bgColor;
	GrainRGB _textColor;
	GrainRGB _borderColor;
}


- (id)initForUI:(GrainRect)rect;
- (id)initForUI:(GrainRect)rect text:(const char *)text;
- (id)initForUI:(GrainRect)rect text:(const char *)text label:(const char *)label;

- (void)clear;
- (void)setText:(const char *)text;
- (void)setLabel:(const char *)label;

- (void)setInt32:(int32_t)value preText:(const char *)preText postText:(const char *)postText;


- (void)setTextFontWithName:(NSString *)name size:(real32_t)size;
- (void)setLabelFontWithName:(NSString *)name size:(real32_t)size;


- (void)setTag:(int32_t)tag;
- (int32_t)tag;

- (void)setEnabled:(bool)enabled;
- (void)enable;
- (void)disable;
- (bool)isEnabled;

- (void)setSelected:(bool)selected;
- (void)select;
- (void)deselect;
- (bool)isSelected;


- (void)setBorderSize:(real32_t)borderSize;
- (real32_t)getBorderSize;

- (void)setCornerRadius:(real32_t)radius;
- (real32_t)getCornerRadius;

- (void)setSpacing:(real32_t)spacing;
- (real32_t)getSpacing;



@end



#endif
