//
//  GrainTabs.h
//  Grain
//
//  Created by Roald Christesen on 29.04.14.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//


#ifndef GrainTabs_h
#define GrainTabs_h


#include "GrainVec2.h"
#include "GrainControl.h"



class GrainBezierPath;



class GrainTab
{
public:
	int32_t tag;
	NSString *title;
	NSBezierPath *_iconBezierPath;
	bool enabled;
	bool hidden;
	bool selected;
	GrainRect rect;
	GrainRect titleRect;
	GrainRect iconRect;
	GrainTab *next;

public:
	GrainTab(const char *text, int32_t tag, GrainBezierPath *icon);
	~GrainTab();
	
};



class GrainTabsConstants
{
public:
	enum
	{
		ORIENTATION_BOTTOM = 0,
		ORIENTATION_TOP,
		ORIENTATION_RIGHT,
		ORIENTATION_LEFT
	};
};



@interface GrainTabs : GrainControl
{
@protected
	
	int16_t _orientation;	// One of GrainTabsConstants::ORIENTATION_...
	bool _iconOnly;
	bool _displayLines;

	NSFont *_font;

	int32_t _hPadding;
	int32_t _vPadding;
	int32_t _titleYOffset;
	int32_t _iconWidth;
	int32_t _iconHeight;
	int32_t _iconSpacing;
	
	int32_t _selectedTag;
	bool _hasIcons;
	bool _horizontal;
	bool _mustUpdateDimensions;
	bool _hovered;

	GrainTab *_firstTab;
	GrainTab *_hoverTab;
	GrainTab *_hitTab;
}


- (void)addTabWithTitle:(const char *)title icon:(GrainBezierPath *)icon tag:(int32_t)tag;
- (void)removeTab:(GrainTab *)tab;
- (GrainTab *)hitTab:(GrainVec2 *)pos;
- (bool)selectTag:(int32_t)tag;
- (int32_t)getSelectedTag;
- (void)deselectAll;

- (int16_t)getOrientation;
- (void)setOrientation:(int16_t)orientation;
- (void)setDisplayLines:(bool)flag;

- (GrainRGB)getLineColor;
- (GrainRGB)getTitleColor:(GrainTab *)tab;


@end


#endif
