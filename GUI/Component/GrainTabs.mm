//
//  GrainTabs.mm
//  Grain
//
//  Created by Roald Christesen on 29.04.14.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//


#include "Grain.h"
#include "GrainTabs.h"
#include "GrainApp.h"
#include "GrainBezierPath.h"



@implementation GrainTabs



GrainTab::GrainTab(const char *text, int32_t tag, GrainBezierPath *icon)
{
	this->tag = tag;
	this->title = [[NSString stringWithUTF8String:text] retain];

	_iconBezierPath = nil;
	if (icon != nullptr)
	{
		GrainBezierPath *tempPath = new GrainBezierPath(icon);
		tempPath->fit(1.0f, 1.0f, true, false, true);
		_iconBezierPath = tempPath->getNSBezierPath();
		[_iconBezierPath setWindingRule:NSEvenOddWindingRule];
		delete tempPath;
	}
	
	enabled = true;
	selected = false;
	next = nullptr;
}



GrainTab::~GrainTab()
{
	[title release];
	if (_iconBezierPath != nil)
		[_iconBezierPath release];
}



- (id)initWithFrame:(NSRect)frame
{
    self = [super initWithFrame:frame];
    if (self)
	{
		_orientation = GrainTabsConstants::ORIENTATION_TOP;
		_iconOnly = false;
		_displayLines = true;
		
		_font = [[NSFont fontWithName:GrainApp::getDefaultUIFontName() size:13.0f] retain];

		_hPadding = 8;
		_vPadding = 2;
		_titleYOffset = 2;
		_iconWidth = 22;
		_iconHeight = 22;
		_iconSpacing = 12;

		_selectedTag = -1;
		_mustUpdateDimensions = true;
		_hovered = false;

		_firstTab = nullptr;
		_hoverTab = nullptr;
		_hitTab = nullptr;
	}
    return self;
}



- (void)dealloc
{
	[_font release];
	[super dealloc];
}



- (GrainUIType)getUIType { return GrainUIType::Tabs; }



- (void)addTabWithTitle:(const char *)title icon:(GrainBezierPath *)icon tag:(int32_t)tag
{
	GrainTab *tab = new GrainTab(title, tag, icon);
	if (_firstTab == nullptr)
	{
		_firstTab = tab;
		_selectedTag = tag;
		tab->selected = true;
	}
	else
	{
		GrainTab *t = _firstTab;
		while (t->next != nullptr)
			t = t->next;
		t->next = tab;
	}

	_mustUpdateDimensions = true;
	[self setNeedsDisplay:YES];
}



- (void)removeTab:(GrainTab *)tab
{
	if (_firstTab == tab)
	{
		_firstTab = tab->next;
		delete tab;
		_mustUpdateDimensions = true;
		[self setNeedsDisplay:YES];
	}
	else
	{
		GrainTab *t = _firstTab;
		while (t)
		{
			if (t->next == tab)
			{
				t->next = tab->next;
				delete tab;
				_mustUpdateDimensions = true;
				[self setNeedsDisplay:YES];
				return;
			}
			t = t->next;
		}
	}
}



- (bool)selectTag:(int32_t)tag
{
	GrainTab *tab = _firstTab;
	while (tab)
	{
		if (tab->tag == tag)
		{
			_selectedTag = tag;
			[self deselectAll];
			tab->selected = true;
			[self setNeedsDisplay:YES];
			return true;

		}
		tab = tab->next;
	}
	
	return false;
}



- (GrainTab *)hitTab:(GrainVec2 *)pos
{
	GrainTab *tab = _firstTab;
	while (tab)
	{
		if (tab->enabled)
		{
			if (tab->rect.hit(pos))
				return tab;
		}
		tab = tab->next;
	}

	return nullptr;
}



- (int32_t)getSelectedTag
{
	return _selectedTag;
}



- (void)deselectAll
{
	GrainTab *tab = _firstTab;
	while (tab)
	{
		tab->selected = false;
		tab = tab->next;
	}
	
	[self setNeedsDisplay:YES];
}



- (int16_t)getOrientation { return _orientation; }



- (void)setOrientation:(int16_t)orientation
{
	_orientation = orientation;
	_mustUpdateDimensions = true;
	[self setNeedsDisplay:YES];
}



- (void)setDisplayLines:(bool)flag
{
	_displayLines = flag;
	[self setNeedsDisplay:YES];
}



- (void)_updateDimensions
{
	if (!_mustUpdateDimensions)
		return;
	
	NSDictionary *attr = [[NSDictionary alloc] initWithObjectsAndKeys:
						  _font, NSFontAttributeName,
						  nil];

	_hasIcons = false;
	_horizontal = _orientation == GrainTabsConstants::ORIENTATION_BOTTOM || _orientation == GrainTabsConstants::ORIENTATION_TOP;

	
	GrainTab *tab = _firstTab;
	while (tab)
	{
		if (tab->_iconBezierPath != nil)
			_hasIcons = true;
		tab = tab->next;
	}


	int32_t index = 0;
	real32_t x = 0.0f;
	real32_t y = (real32_t)_bounds.size.height;
	real32_t h = 0.0f;

	tab = _firstTab;
	while (tab)
	{
		NSAttributedString *attrStr = [[NSAttributedString alloc] initWithString:tab->title attributes:attr];

		tab->titleRect.setSize([attrStr size]);

		if (index == 0)
		{
			if (_iconOnly)
				h = _iconHeight + _vPadding * 2;
			else if (_horizontal)
			{
				h = tab->titleRect.height + _vPadding * 2;
				if (_hasIcons)
					h += _iconHeight + _iconSpacing;
			}
			else
			{
				h = MAX(tab->titleRect.height, _iconHeight) + _vPadding * 2;
			}
		}
		
		tab->iconRect.set(_iconWidth, _iconHeight);

		if (_orientation == GrainTabsConstants::ORIENTATION_BOTTOM)
		{
			tab->titleRect.x = x + _hPadding;
			tab->titleRect.y = _vPadding;
			tab->rect.x = x;
			tab->rect.y = 0.0f;
			tab->rect.width = (_iconOnly ? _iconWidth : tab->titleRect.width) + 2 * _hPadding;
			tab->rect.height = h;
			tab->iconRect.x = tab->rect.getCenterX() - _iconWidth / 2.0f;
			tab->iconRect.y = _iconOnly ? tab->rect.getCenterY() - _iconHeight / 2.0f : tab->titleRect.getSecondY() + _iconSpacing;
		}
		else if (_orientation == GrainTabsConstants::ORIENTATION_TOP)
		{
			tab->titleRect.x = x + _hPadding;
			tab->titleRect.y = (real32_t)_bounds.size.height - h + _vPadding;
			tab->rect.x = x;
			tab->rect.y = (real32_t)_bounds.size.height - h;
			tab->rect.width = (_iconOnly ? _iconWidth : tab->titleRect.width) + 2 * _hPadding;
			tab->rect.height = h;
			tab->iconRect.x = tab->rect.getCenterX() - _iconWidth / 2.0f;
			tab->iconRect.y = tab->titleRect.getSecondY() + _iconSpacing;
		}
		else if (!_horizontal)
		{
			tab->titleRect.x = _hasIcons ? (_hPadding + _iconWidth + _iconSpacing) : _hPadding;
			tab->titleRect.y = y - h / 2.0f - tab->titleRect.height / 2.0f;
			tab->rect.x = 0.0f;
			tab->rect.y = y - h;
			tab->rect.width = (real32_t)_bounds.size.width;
			tab->rect.height = h;
			tab->iconRect.x = _hPadding;
			tab->iconRect.y = y - h / 2.0f - _iconHeight / 2.0f;
		}
		
		if (_horizontal)
			x += tab->rect.width;
		else
			y -= tab->rect.height;

		
		[attrStr release];

		index++;
		tab = tab->next;
	}
	
	[attr release];
	
	_mustUpdateDimensions = false;
}



- (void)drawRect:(NSRect)dirtyRect
{
	NSGraphicsContext *gc = [NSGraphicsContext currentContext];
    [gc saveGraphicsState];

    [super drawRect:dirtyRect];

	[self _updateDimensions];


	GrainTab *tab = _firstTab;
	
	bool firstTime = true;
	
	while (tab)
	{
		GrainRect rect = tab->rect;
		real32_t x1 = round(rect.x) + 0.5f;
		real32_t y1 = round(rect.y) + 0.5f;
		real32_t x2 = round(rect.getSecondX()) + 0.5f;
		real32_t y2 = round(rect.getSecondY()) + 0.5f;

		[gc setShouldAntialias:NO];

		NSRect borderRect = NSMakeRect(x1, y1, x2 - x1, y2 - y1);
		NSRect fillRect = NSMakeRect(x1 + 1, y1 + 1, x2 - x1 - 2, y2 - y1 - 2);

		switch (_orientation)
		{
			case GrainTabsConstants::ORIENTATION_LEFT:
				fillRect.size.width += 1;
				break;
			case GrainTabsConstants::ORIENTATION_BOTTOM:
				fillRect.size.height += 1;
				break;
			case GrainTabsConstants::ORIENTATION_TOP:
				fillRect.size.height += 1;
				fillRect.origin.y -= 1;
				break;
		}

		if (firstTime)
		{
			[self getLineColor].nsColorSet();
			switch (_orientation)
			{
				case GrainTabsConstants::ORIENTATION_LEFT:
					NSRectFill(NSMakeRect(x2, 0, 0.5f, self.frame.size.height));
					break;
				case GrainTabsConstants::ORIENTATION_BOTTOM:
					NSRectFill(NSMakeRect(0, y2, self.frame.size.width, 0.5f));
					break;
				case GrainTabsConstants::ORIENTATION_TOP:
					NSRectFill(NSMakeRect(0, y1, self.frame.size.width, 0.5f));
					break;
			}

			firstTime = false;
		}
		
		if (tab->selected && _displayLines)
		{
			[self getLineColor].nsColorSet();
			NSFrameRect(borderRect);
			[self nsColorSet:Grain::UI_COLOR_VIEW_BG];
			NSRectFill(fillRect);
		}
		
		[gc setShouldAntialias:YES];

		
		
		GrainRGB titleColor = [self getTitleColor:tab];

		// Title
		
		if (!_iconOnly)
		{
			GrainRect rect(&tab->titleRect);
			rect.y += _titleYOffset;

			NSDictionary *attr =
				[[NSDictionary alloc] initWithObjectsAndKeys:
					_font, NSFontAttributeName,
					titleColor.getNSColor(), NSForegroundColorAttributeName,
					nil];
			NSAttributedString *attrStr =
				[[NSAttributedString alloc] initWithString:tab->title attributes:attr];
		
			[attrStr drawInRect:rect.getNSRect()];
			[attrStr release];
			[attr release];
		}
		

		// Icon, uses same color as title
		
		if (tab->_iconBezierPath != nil)
		{
			[gc saveGraphicsState];
			titleColor.nsColorSet();
			NSAffineTransform *transform = [NSAffineTransform transform];
			[transform translateXBy:tab->iconRect.getCenterX()  yBy:tab->iconRect.getCenterY()];
			[transform scaleBy:_iconWidth];
			[transform concat];
			[tab->_iconBezierPath fill];
			[gc restoreGraphicsState];
		}
	
		tab = tab->next;
	}

	[gc restoreGraphicsState];
}



- (void)mouseDown:(NSEvent *)event
{
	[super mouseDown:event];
	if (!_mouseActive)
		return;

	_hitTab = [self hitTab:&_mouseDownPos];
	if (_hitTab != nullptr)
	{
		_hoverTab = _hitTab;
		_hovered = true;
		[self display];
	}
}


- (void)mouseDragged:(NSEvent *)event
{
	[super mouseDragged:event];

	if (_mouseDragging)
	{
		_hitTab = [self hitTab:&_mouseDragPos];
		if (_hovered != (_hitTab == _hoverTab))
		{
			_hovered = _hitTab == _hoverTab;
			[self display];
		}
	}
}



- (void)mouseUp:(NSEvent *)event
{
	if (!_mouseActive)
		return;

	[super mouseUp:event];

	int32_t tag = -1;
	if (_hovered && _hoverTab != nullptr)
	{
		[self deselectAll];
		_hoverTab->selected = true;
		tag = _hoverTab->tag;
	}

	_hitTab = _hoverTab = nullptr;
	[self display];

	if (tag >= 0 && tag != _selectedTag)
	{
		_selectedTag = tag;
		[self fireAction];
	}
}



- (GrainRGB)getLineColor
{
	return [self getColor:Grain::uiGetLineColor([self isEnabled])];
}



- (GrainRGB)getTitleColor:(GrainTab *)tab
{
	if (tab == nullptr)
		return GrainRGB();
	

	bool disabled = [self isEnabled] ? !tab->enabled : true;

	if (disabled)
	{
		if (tab->selected)
			return [self getColor:Grain::UI_COLOR_FG_DISABLED];
		return [self getColor:Grain::UI_COLOR_LABEL_DISABLED];
	}

	if (_hovered && tab == _hoverTab)
		return [self getColor:Grain::UI_COLOR_FG];

	if (tab->selected)
		return [self getColor:Grain::UI_COLOR_FG + disabled];

	return [self getColor:Grain::UI_COLOR_LABEL + disabled];
}



@end
