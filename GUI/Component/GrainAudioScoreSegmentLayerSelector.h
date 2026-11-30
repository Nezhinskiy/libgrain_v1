//
//  GrainAudioScoreSegmentLayerSelector.h
//  Grain
//
//  Created by Roald Christesen on 29.04.15.
//  Copyright 2015 Roald Christesen. All rights reserved.
//


#ifndef GrainAudioScoreSegmentLayerSelector_h
#define GrainAudioScoreSegmentLayerSelector_h


#include "GrainVec2.h"
#include "GrainNSView.h"



@class GrainAudioScoreSegmentView;
class GrainAudioScoreSegment;



@interface GrainAudioScoreSegmentLayerSelector : GrainNSView
{
	GrainAudioScoreSegment *_audioScoreSegment;
	GrainAudioScoreSegmentView *_audioScoreSegmentView;
	
	GrainRGB _signalColor;
	
	int32_t _hitRow, _hitColumn;
	int32_t _currRow, _currColumn;
	bool _selectMode;

	int16_t _rememberedLayer;
	uint16_t _rememberedVisibleMask;
	uint16_t _rememberedRenderMask;
	
	int32_t _buttonRadius;
	int32_t _buttonWidth;
	int32_t _buttonSpacing;
}


- (id)initForUI:(GrainRect)rect;

- (void)setAudioScoreSegmentView:(GrainAudioScoreSegmentView *)view;
- (void)setAudioScoreSegment:(GrainAudioScoreSegment *)segment;
- (GrainAudioScoreSegment *)getAudioScoreSegment;

- (GrainRect)getButtonRect:(int32_t)index mode:(int32_t)mode;


@end



#endif
