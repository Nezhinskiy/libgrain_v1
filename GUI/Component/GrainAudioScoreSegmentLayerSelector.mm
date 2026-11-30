//
//  GrainAudioScoreSegmentLayerSelector.mm
//  Grain
//
//  Created by Roald Christesen on 29.04.15.
//  Copyright 2015 Roald Christesen. All rights reserved.
//


#include "GrainAudioScoreSegmentLayerSelector.h"
#include "GrainAudioScoreSegmentView.h"
#include "GrainColor.h"
#include "Grain.h"
#include "GrainNSView.h"
#include "GrainApp.h"


@implementation GrainAudioScoreSegmentLayerSelector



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
		_audioScoreSegmentView = nil;
		_audioScoreSegment = nullptr;
		
		_signalColor = GrainApp::getColor(GrainApp::COLOR_SIGNAL);
		
		_hitRow = _hitColumn = _currRow =_currColumn = -1;
		
		_buttonRadius = 6;
		_buttonWidth = _buttonRadius * 2;
		_buttonSpacing = 4;
	}

	return self;
}



- (GrainUIType)getUIType { return GrainUIType::AudioScoreSegmentLayerSelector; }



- (void)drawRect:(NSRect)dirtyRect
{
	NSGraphicsContext *gc = [NSGraphicsContext currentContext];
	[gc saveGraphicsState];

	
	bool disabled = _audioScoreSegment == nullptr;
	uint16_t visibleMask = _audioScoreSegment->getLayerVisibleMask();
	uint16_t renderMask = _audioScoreSegment->getLayerRenderMask();
	int16_t activeLayer = _audioScoreSegment->getActiveLayer();
	
	GrainRGB bgColor = [self getColor:disabled ? Grain::UI_COLOR_BG_DISABLED : Grain::UI_COLOR_BG];
	
	for (int32_t i = 0; i < GrainAudioScoreSegment::LAYER_COUNT; i++)
	{
		GrainRect rect = [self getButtonRect:i mode:0];
		GrainVec2 center = rect.getCenter();

		if (_audioScoreSegment->getNoteAndEventCount(i) > 0)
			_signalColor.nsColorSet();
		else
			bgColor.nsColorSet();
		[self fillCircle:&center radius:_buttonRadius - 3];

		bgColor.nsColorSet();
		rect = [self getButtonRect:i mode:1];
		rect.inset(3);
		[self fillRoundedRect:&rect radius:1.0f];

		bgColor.nsColorSet();
		rect = [self getButtonRect:i mode:2];
		rect.inset(3);
		[self fillRoundedRect:&rect radius:1.0f];

		if (_audioScoreSegment != nullptr)
		{
			bool sameHit = i == _hitColumn && _hitRow == 0 && _currRow == 0 && _hitColumn == _currColumn;
			if (i == activeLayer || sameHit)
			{
				int32_t colorIndex = Grain::uiGetSwitchColorIndex(!disabled, i == activeLayer, sameHit);
//				if (_audioScoreSegment->getNoteAndEventCount(i) > 0)
//					_signalColor.nsColorSet();
//				else
					[self nsColorSet:colorIndex];

				[self drawCircle:&center radius:_buttonRadius - 1 fill:false lineWidth:2.5];
			}

			
			[self nsColorSet:disabled ? Grain::UI_COLOR_FG_DISABLED : Grain::UI_COLOR_FG];

			if (visibleMask & (0x1 << i))
			{
				rect = [self getButtonRect:i mode:1];
				rect.inset(2);
				[self fillRoundedRect:&rect radius:2.0f];
			}

			if (renderMask & (0x1 << i))
			{
				rect = [self getButtonRect:i mode:2];
				rect.inset(2);
				[self fillRoundedRect:&rect radius:2.0f];
			}
		}
	}


	[gc restoreGraphicsState];
}



- (void)handleMouseDown:(NSEvent *)event
{/*
	if (_audioScoreSegment == nullptr)
		return;


	_rememberedLayer = _audioScoreSegment->getActiveLayer();
	_rememberedVisibleMask = _audioScoreSegment->getLayerVisibleMask();
	_rememberedRenderMask = _audioScoreSegment->getLayerRenderMask();
	
	for (int32_t column = 0; column < GrainAudioScoreSegment::LAYER_COUNT; column++)
	{
		for (int32_t row = 0; row < 3; row++)
		{
			GrainRect rect = [self getButtonRect:column mode:row];
			if (rect.hit(&_mouseDownPos))
			{
				_hitRow = _currRow = row;
				_hitColumn = _currColumn = column;
				
				if (_hitRow == 1)
				{
					_selectMode = !_audioScoreSegment->isLayerVisible(column);
					_audioScoreSegment->setLayerVisible(column, _selectMode);
				}
				else if (_hitRow == 2)
				{
					_selectMode = !_audioScoreSegment->isLayerRender(column);
					_audioScoreSegment->setLayerRender(column, _selectMode);
				}
				
				[self setNeedsDisplay:YES];
				return;
			}
		}
	}*/
}



- (void)handleMouseDragged:(NSEvent *)event
{/*
	if (_audioScoreSegment == nullptr)
		return;
	

	_currRow = -1;
	_currColumn = -1;
	for (int32_t column = 0; column < GrainAudioScoreSegment::LAYER_COUNT; column++)
	{
		GrainRect rect = [self getButtonRect:column mode:_hitRow];
		if (rect.hit(&_mouseDragPos))
		{
			_currRow = _hitRow;
			_hitColumn = _currColumn = column;

			if (_hitRow == 1)
				_audioScoreSegment->setLayerVisible(column, _selectMode);
			else if (_hitRow == 2)
				_audioScoreSegment->setLayerRender(column, _selectMode);

			[self setNeedsDisplay:YES];
			return;
		}
	}*/
}



- (void)handleMouseUp:(NSEvent *)event
{
	if (_audioScoreSegment == nullptr)
		return;
	
	if (_hitRow == 0 && _currRow == 0 && _currColumn != _audioScoreSegment->getActiveLayer() && _currColumn >= 0)
	{
		_audioScoreSegment->setActiveLayer(_hitColumn);
	}

	if (_rememberedLayer != _audioScoreSegment->getActiveLayer() ||
		_rememberedVisibleMask != _audioScoreSegment->getLayerVisibleMask() ||
		_rememberedRenderMask != _audioScoreSegment->getLayerRenderMask())
		[_audioScoreSegmentView setNeedsDisplay:YES];

	_hitRow = _hitColumn = _currRow =_currColumn = -1;
	[self setNeedsDisplay:YES];
}




- (void)setAudioScoreSegmentView:(GrainAudioScoreSegmentView *)view
{
	_audioScoreSegmentView = view;
	
	if (view != nil)
	{
		_audioScoreSegment = [view getAudioScoreSegment];
		[view setLayerSelector:self];
	}
	else
		_audioScoreSegment = nullptr;

	[self setNeedsDisplay:YES];
}
		


- (void)setAudioScoreSegment:(GrainAudioScoreSegment *)segment
{
	_audioScoreSegment = segment;
	[self setNeedsDisplay:YES];
}



- (GrainAudioScoreSegment *)getAudioScoreSegment
{
	return _audioScoreSegment;
}



- (GrainRect)getButtonRect:(int32_t)index mode:(int32_t)mode
{
	if (index < 0 || index > GrainAudioScoreSegment::LAYER_COUNT ||
		mode < 0 || mode > 2)
		return GrainRect(0.0f, 0.0f);

	GrainRect rect(_buttonWidth);
	rect.x = index * (_buttonWidth + _buttonSpacing);
	rect.y = mode * (_buttonWidth + _buttonSpacing);

	return rect;
}

		


@end
