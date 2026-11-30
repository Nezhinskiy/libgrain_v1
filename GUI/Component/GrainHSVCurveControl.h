//
//  GrainHSVCurveControl.h
//  Grain
//
//  Created by Roald Christesen on 21.06.12.
//  Copyright 2012 Roald Christesen. All rights reserved.
//


#ifndef GrainHSVCurveControl_h
#define GrainHSVCurveControl_h


#import <Cocoa/Cocoa.h>

#include "Grain.h"
#include "GrainControl.h"
#include "GrainTextField.h"
#include "GrainNSButton.h"
#include "GrainSlider.h"
#include "GrainColorModeControl.h"
#include "GrainPixelImage.h"
#include "GrainHSVCurve.h"
#include "GrainSegmentedCurve.h"



@interface GrainHSVCurveControl : GrainControl
{
@protected

	GrainPixelImage *_image;
	NSBitmapImageRep *_bmrep;

	GrainHSVCurve *_hsvCurve;
	real32_t _oldValue;
	real32_t _rememberedValue;


	IBOutlet GrainNSSlider *_amountSlider;
	IBOutlet GrainTextField *_amountTextField;
	IBOutlet GrainColorModeControl *_colorModeControl;
	IBOutlet GrainNSButton *_hueButton;
	IBOutlet GrainNSButton *_satButton;
	IBOutlet GrainNSButton *_valButton;
	
	int16_t _mode;
	int32_t _pointIndex;
	
	GrainSegmentedCurve *_curve;
	real32_t *_curveValues;
	int16_t _curveResolution;
	GrainVec2 *_curvePoints;
}


- (void)pointToView:(GrainVec2 *)inPoint :(GrainVec2 *)outPoint;
- (bool)_activateCurve:(int16_t)mode;
- (void)drawCurve:(int16_t)mode;

//- (void)setImage:(GrainImage *)image;
- (void)setMode:(int16_t)mode;
- (void)updateBackgroundImage;
- (real32_t *)getValuePtr:(int16_t)mode;

- (void)setAmountSlider:(GrainNSSlider *)slider;
- (void)setAmountTextField:(GrainTextField *)textField;
- (void)setColorModeControl:(GrainColorModeControl *)control;
- (void)setHueButton:(GrainNSButton *)button;
- (void)setSatButton:(GrainNSButton *)button;
- (void)setValButton:(GrainNSButton *)button;

- (GrainHSVCurve *)getHSVCurve;
- (GrainSegmentedCurve *)getSegmentedCurve:(int16_t)mode;

- (void)setHSVCurve:(GrainHSVCurve *)hsvCurve;



@end


// TODO: ???
@protocol GrainHSVCurveControlProtocol <NSObject>
@required
- (void)hsvCurveControlUpdate:(GrainHSVCurveControl *)hsvCurveControl;
@end



#endif