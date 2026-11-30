//
//  GrainNSColorWheel.h
//  Grain
//
//  Created by Roald Christesen on 01.02.13
//  Copyright 2012 Roald Christesen. All rights reserved.
//


#ifndef GrainColorWheel_h
#define GrainColorWheel_h



#include "GrainControl.h"
#include "GrainColorWell.h"
#include "GrainHSV.h"



class GrainColorWheelConstants
{
public:
	enum		// Todo: Constants not as enum here
	{
		MOUSE_MODE_NONE = 0,
		MOUSE_MODE_HUE_SATURATION = 1,
		MOUSE_MODE_VALUE = 2
	};
};



@interface GrainColorWheel : GrainControl
{
@protected

	int32_t _valueSize;
	int32_t _spacerSize;
	int32_t _hueSize;


	GrainVec2 _center;	// Todo, rename
	real32_t _outerRadius;
	real32_t _spacerRadius;
	real32_t _hueRadius;
	real32_t _innerRadius;
	GrainRect _outerRect;
	GrainRect _spacerRect;
	GrainRect _hueRect;
	GrainRect _innerRect;
	
	GrainHSV _hsvColor;
	GrainHSV _defaultHSVColor;
	
	GrainVec2 _rememberedColorPoint;

	IBOutlet GrainNSSlider *_hueSlider;
	IBOutlet GrainNSSlider *_saturationSlider;
	IBOutlet GrainNSSlider *_valueSlider;
	
	IBOutlet GrainNSTextField *_hueTextField;
	IBOutlet GrainNSTextField *_saturationTextField;
	IBOutlet GrainNSTextField *_valueTextField;
	
	IBOutlet GrainColorWell *_colorWell;
	
	NSBitmapImageRep *_bgImageRep;
	int32_t _bgImageWidth;
	int32_t _bgImageHeight;

	int16_t _mouseMode;	// Todo!!!! check!

	GrainHSV _mouseDownHSVColor;
	GrainHSV _currentHSVColor;

	
	GrainHSV *_colorVariablePtr;
}



- (void)setHueTextField:(GrainNSTextField *)textField;
- (void)setSaturationTextField:(GrainNSTextField *)textField;
- (void)setValueTextField:(GrainNSTextField *)textField;
- (void)setHueSlider:(GrainNSSlider *)slider;
- (void)setSaturationSlider:(GrainNSSlider *)slider;
- (void)setValueSlider:(GrainNSSlider *)slider;
- (void)setColorWell:(GrainColorWell *)colorWell;

- (void)drawValueRing;

- (void)updateBackgroundImage;
- (void)updateDimensions;
- (GrainVec2)getColorPoint;
- (real32_t)getHueAngle:(GrainVec2 *)point;
- (real32_t)getValueAngle:(GrainVec2 *)point;
- (real32_t)getDistance:(GrainVec2 *)point;
- (void)setHueSaturation:(GrainVec2 *)point;

- (void)_mousePointerAction:(bool)buttonDownFlag;

- (void)setColorVariable:(GrainHSV *)variablePtr;	// TODO: ...
- (void)disableColorVariable;



@end



@protocol GrainColorWheelProtocol <NSObject>	// TODO: ... ???
@required
- (void)colorWheelUpdate:(GrainColorWheel *)colorWheel;
@end



#endif