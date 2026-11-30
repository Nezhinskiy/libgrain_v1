//
//  GrainControl.h
//  Grain
//
//  Created by Roald Christesen on 25.04.14.
//
//


#ifndef GrainControl_h
#define GrainControl_h


#include "Grain.h"
#include "GrainVec2.h"
#include "GrainColor.h"

#import "NSView+GrainNSViewExtension.h"



@class GrainNSLabel;
@class GrainNSTextField;
@class GrainNSSlider;
@class GrainNSView;

class GrainGradient;



@interface GrainControl : NSView
{
@protected

	int16_t _look;					// One of Grain::UI_LOOK_...

	bool _enabled;
	bool _selected;
	bool _highlighted;

	bool _continuousUpdateMode;
	bool _tinted;
	bool _vertical;
	
	bool _displayIcon;
	bool _displayTitle;
	bool _displayValue;

	int32_t _tag;
	int32_t _radioGroup;

	real32_t _borderSize;
	int32_t _handleSize;			// Used by controls with a handle (for example GrainSlider)
	int32_t _trackSize;				// Used by controls with a track (for example GrainSlider)


	// Optional Connections to other UI elements

	GrainNSLabel *_label;
	GrainNSTextField *_textField;
	GrainNSView *_receiverView;
	GrainControl *_receiverControl;

	
	// Colors and optional gradient (for example used by GrainSlider)

	GrainRGB _colors[Grain::UI_COLOR_COUNT];
	GrainGradient *_gradient;


	// Variable used by some sub classes, for example GrainKnob

	GrainType _variableType;
	void *_variablePtr;


	//
	
	id _target;
	SEL _action;
	

	// Some variables for user interaction, used internally, should never be changed by program
	
	bool _mouseAltPressed;			// Alt key pressed flag
	bool _mouseControlPressed;		// Control key pressed flag
	bool _mouseShiftPressed;		// Shift key pressed flag
	bool _mouseCommandPressed;		// Command key pressed flag
	bool _mouseActive;
	GrainVec2 _mouseDownPos;
	GrainVec2 _mouseDragPos;
	GrainVec2 _mouseDragDelta;
	bool _mouseDragging;
	int32_t _mouseDragCounter;
	real32_t _mouseDragThreshold;

	int16_t _updateMode;			// One of Grain::UI_UPDATE_MODE_...

	bool _modifiedSinceMouseDown;
	bool _modifiedWhileMouseDrag;
}



- (id)initForUI:(GrainRect)rect;
- (GrainUIType)getUIType;
- (bool)isUIType:(GrainUIType)type;

- (int16_t)getLook;
- (void)setLook:(int16_t)look;

- (void)setEnabled:(bool)enabled;
- (void)enable;
- (void)disable;
- (bool)isEnabled;

- (void)setSelected:(bool)selected;
- (void)select;
- (void)deselect;
- (void)reverseSelected;
- (bool)isSelected;

- (void)setHighlighted:(bool)highlighted;
- (void)highlight;
- (void)deHighlight;
- (bool)isHighlighted;

- (void)setContinuousUpdateMode:(bool)mode;
- (bool)isContinuousUpdateMode;

- (void)setTinted:(bool)tinted;
- (bool)isTinted;

- (void)setVertical:(bool)vertical;
- (bool)isVertical;
- (bool)isHorizontal;

- (void)setDisplayIcon:(bool)displayIcon;
- (bool)isDisplayIcon;
- (bool)displaysIconOnly;

- (void)setDisplayTitle:(bool)displayTitle;
- (bool)isDisplayTitle;
- (bool)displaysTitleOnly;


- (void)setDisplayValue:(bool)displayValue;
- (bool)isDisplayValue;

- (void)setTag:(int32_t)tag;
- (int32_t)getTag;

- (void)setRadioGroup:(int32_t)radioGroup;
- (int32_t)getRadioGroup;

- (void)setBorderSize:(real32_t)borderSize;
- (int32_t)getBorderSize;

- (void)setHandleSize:(int32_t)handleSize;
- (int32_t)getHandleSize;

- (void)setTrackSize:(int32_t)trackSize;
- (int32_t)getTrackSize;

- (void)hide;
- (void)show;



- (SEL)getAction;
- (id)getTarget;
- (void)setAction:(SEL)action;
- (void)setTarget:(id)target;
- (void)setAction:(SEL)action target:(id)target;


- (void)handleMouseDown:(NSEvent *)event;
- (void)handleMouseDragged:(NSEvent *)event;
- (void)handleMouseUp:(NSEvent *)event;
- (void)handleRightMouseDown:(NSEvent *)event;
- (void)handleRightMouseDragged:(NSEvent *)event;
- (void)handleRightMouseUp:(NSEvent *)event;



- (GrainNSView *)getParentView;


- (void)setLabel:(GrainNSLabel *)label;
- (void)setTextField:(GrainNSTextField *)textField;
- (void)setReceiverView:(GrainNSView *)view;
- (void)setReceiverControl:(GrainControl *)control;


- (void)setColor:(int32_t)index color:(GrainRGB)color;
- (void)setColor:(int32_t)index red:(real32_t)r green:(real32_t)g blue:(real32_t)b;
- (void)setHandleAndIndicatorColor:(GrainRGB)color handleValue:(real32_t)handleValue indicatorValue:(real32_t)indicatorValue;


- (GrainRGB)getColor:(int32_t)index;
- (GrainRGB)getBGColorEnabled:(bool)enabled selected:(bool)selected highlighted:(bool)highlighted;
- (GrainRGB)getFGColorEnabled:(bool)enabled selected:(bool)selected highlighted:(bool)highlighted;
- (GrainRGB)getSwitchColorEnabled:(bool)enabled selected:(bool)selected highlighted:(bool)highlighted;

- (void)nsColorSet:(int32_t)index;
- (void)nsColorSet:(int32_t)index alpha:(real32_t)alpha;

- (void)removeGradient;
- (void)setGradient:(GrainGradient *)gradient;
- (GrainGradient *)getGradientPtr;

- (int16_t)getUpdateMode;
- (bool)isUpdateRelease;


- (int32_t)getWidth;
- (int32_t)getHeight;
- (int32_t)getLength;



- (GrainRect)getQuadraticRect;
- (GrainVec2)getCenter;
- (real32_t)getCenterX;
- (real32_t)getCenterY;
- (real32_t)getRadius;

- (GrainVec2)getMousePos:(NSEvent *)event;
- (real32_t)getMouseX:(NSEvent *)event;
- (real32_t)getMouseY:(NSEvent *)event;
- (real32_t)getMouseValue:(NSEvent *)event;
- (real32_t)getMouseNormalizedX:(NSEvent *)event;
- (real32_t)getMouseNormalizedY:(NSEvent *)event;
- (real32_t)getMouseNormalizedValue:(NSEvent *)event;
- (bool)isDragging;
- (bool)hit:(GrainVec2)pos;

- (bool)isAltPressed:(NSEvent *)event;
- (bool)isShiftPressed:(NSEvent *)event;
- (bool)isControlPressed:(NSEvent *)event;
- (bool)isCommandPressed:(NSEvent *)event;

- (void)fireUpdate:(int16_t)updateMode;
- (void)fireAction;
- (void)disableVariable;
- (void)setInt16Variable:(int16_t *)ptr;
- (void)setInt32Variable:(int32_t *)ptr;
- (void)setReal32Variable:(real32_t *)ptr;
- (void)updateVariable;

- (void)setByTextField:(GrainNSTextField *)textField;
- (void)setByControl:(GrainControl *)control;


- (void)setIntValue:(int32_t)value;
- (void)setFloatValue:(real32_t)value;


- (void)updateRepresentations;

- (void)_setMouseDragPos:(GrainVec2)pos;



@end



#endif
