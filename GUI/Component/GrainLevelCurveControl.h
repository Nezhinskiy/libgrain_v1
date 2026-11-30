//
//  GrainLevelCurveControl.h
//  Grain
//
//  Created by Roald Christesen on 29.12.12.
//  Copyright 2012 Roald Christesen. All rights reserved.
//


#ifndef GrainLevelCurveControl_h
#define GrainLevelCurveControl_h


#include "Grain.h"

#include "GrainControl.h"
#include "GrainSlider.h"
#include "GrainTextField.h"
#include "GrainTypes.h"
#include "GrainImage.h"
#include "GrainLevelCurve.h"
#include "GrainContextMenu.h"



@interface GrainLevelCurveControl : GrainControl
{
@protected

	GrainLevelCurve _levelCurve;

	GrainContextMenu *_contextMenu;
	GrainNSSlider *_amountSlider;
	GrainTextField *_amountTextField;
	
	int _pointIndex;
	GrainVec2 _rememberedPointPos;
}


- (void)setAmountSlider:(GrainNSSlider *)slider;
- (void)setAmountTextField:(GrainTextField *)textField;


- (void)drawCurve;

- (void)dragPoint:(int32_t)pointIndex pos:(GrainVec2)pos;

- (void)getLevelCurveValues:(GrainLevelCurve *)levelCurve;
- (void)setLevelCurveValues:(GrainLevelCurve *)levelCurve;


- (GrainContextMenu *)buildContextMenu;
- (void)contextMenuWithEvent:(NSEvent *)event forView:(NSView *)view;


@end



#endif