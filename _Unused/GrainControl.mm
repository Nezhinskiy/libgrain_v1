//
//  GrainControl.mm
//  Grain
//
//  Created by Roald Christesen on 25.04.14.
//
//


#include "GrainControl.h"
#include "GrainGradient.h"
#include "GrainTextField.h"



@implementation GrainControl



- (id)initForUI:(GrainRect)rect
{
	[self initWithFrame:rect.getNSRect()];
	return self;
}



- (id)initWithFrame:(NSRect)frame
{
    self = [super initWithFrame:frame];
    if (self)
	{
		_look = Grain::UI_LOOK_SIMPLE;
		
		_enabled = true;
		_selected = false;
		_highlighted = false;
		_continuousUpdateMode = true;

		_tinted = false;
		_vertical = false;
		
		_displayIcon = true;
		_displayTitle = true;
		_displayValue = true;

		_tag = 0;
		_radioGroup = 0;

		_borderSize = 0.0f;
		_handleSize = 4;
		_trackSize = 3;

		
		_label = nil;
		_textField = nil;
		_receiverView = nil;
		_receiverControl = nil;
		

		// Set all colors to be undefined

		for (int32_t i = 0; i < Grain::UI_COLOR_COUNT; i++)
			_colors[i].set(-1.0f);
		
		_gradient = nullptr;


		[self disableVariable];

		
		_target = nil;
		_action = nil;

		
		_mouseAltPressed = false;
		_mouseControlPressed = false;
		_mouseShiftPressed = false;
		_mouseCommandPressed = false;
		_mouseActive = false;
		_mouseDragging = false;
		_mouseDragCounter = 0;
		_mouseDragThreshold = 0.0f;
		
		_updateMode = Grain::UI_UPDATE_MODE_NONE;
	}

	return self;
}



- (GrainUIType)getUIType { return GrainUIType::Control; }
- (bool)isUIType:(GrainUIType)type { return ([self getUIType] == type); }



- (int16_t)getLook { return _look; }
- (void)setLook:(int16_t)look { _look = look; [self setNeedsDisplay:YES]; }

- (void)setEnabled:(bool)enabled
{
	if (_enabled != enabled)
	{
		_enabled = enabled;

		if (_label != nil)
			[_label setEnabled:enabled];

		if (_textField != nil)
			[_textField setEnabled:enabled];
		
		[self setNeedsDisplay:YES];
	}
}

- (void)enable { [self setEnabled:true]; }
- (void)disable { [self setEnabled:false]; }
- (bool)isEnabled { return _enabled; }


- (void)setSelected:(bool)selected
{
	if (selected != _selected)
	{
		_selected = selected;
		[self setNeedsDisplay:YES];
	}
}

- (void)select { [self setSelected:true]; }
- (void)deselect { [self setSelected:false]; }
- (void)reverseSelected { _selected = !_selected; [self setNeedsDisplay:YES]; }
- (bool)isSelected { return _selected; }

- (void)setHighlighted:(bool)highlighted
{
	if (highlighted != _highlighted)
	{
		_highlighted = highlighted;
		[self setNeedsDisplay:YES];
	}
}
- (void)highlight { [self setHighlighted:true]; }
- (void)deHighlight { [self setHighlighted:false]; }
- (bool)isHighlighted { return _highlighted; }

- (void)setContinuousUpdateMode:(bool)mode { _continuousUpdateMode = mode; }
- (bool)isContinuousUpdateMode { return _continuousUpdateMode; }

- (void)setTinted:(bool)tinted { _tinted = tinted; }
- (bool)isTinted { return _tinted; }

- (void)setVertical:(bool)vertical { _vertical = vertical; }
- (bool)isHorizontal { return !_vertical; }
- (bool)isVertical { return _vertical; }

- (void)setDisplayIcon:(bool)displayIcon { _displayIcon = displayIcon; }
- (bool)isDisplayIcon { return _displayIcon; }
- (bool)displaysIconOnly { return _displayIcon && !_displayTitle; }

- (void)setDisplayTitle:(bool)displayTitle { _displayTitle = displayTitle; }
- (bool)isDisplayTitle { return _displayTitle; }
- (bool)displaysTitleOnly { return _displayTitle && !_displayIcon; }

- (void)setDisplayValue:(bool)displayValue { _displayValue = displayValue; }
- (bool)isDisplayValue { return _displayValue; }



- (void)setTag:(int32_t)tag { _tag = tag; }
- (int32_t)getTag { return _tag; }

- (void)setRadioGroup:(int32_t)radioGroup { _radioGroup = radioGroup; }
- (int32_t)getRadioGroup { return _radioGroup; }

- (void)setBorderSize:(real32_t)borderSize { _borderSize = borderSize; [self setNeedsDisplay:YES]; }
- (int32_t)getBorderSize { return _borderSize; }

- (void)setHandleSize:(int32_t)handleSize { _handleSize = handleSize; [self setNeedsDisplay:YES]; }
- (int32_t)getHandleSize { return _handleSize; }

- (void)setTrackSize:(int32_t)trackSize { _trackSize = trackSize; [self setNeedsDisplay:YES]; }
- (int32_t)getTrackSize { return _trackSize; }

- (void)hide { [self setHidden:YES]; }
- (void)show { [self setHidden:NO]; }




- (void)dealloc
{
	[self removeGradient];
	[super dealloc];
}



- (BOOL)acceptsFirstMouse:(NSEvent *)event { return YES; }
- (BOOL)canBecomeKeyView { return NO; }
- (BOOL)acceptsFirstResponder { return NO; }
- (BOOL)needsPanelToBecomeKey { return NO; }



- (SEL)getAction { return _action; }
- (id)getTarget { return _target; }

- (void)setAction:(SEL)action { _action = action; }
- (void)setTarget:(id)target { _target = target; }

- (void)setAction:(SEL)action target:(id)target
{
	_action = action;
	_target = target;
}



- (void)drawRect:(NSRect)dirtyRect
{
	[super drawRect:dirtyRect];	// not necessary
}



- (void)mouseDown:(NSEvent *)event
{
	_mouseActive = false;
	if (![self isEnabled])
		return;


	_mouseDownPos = [self getMousePos:event];
	_mouseAltPressed = [event modifierFlags] & NSAlternateKeyMask;
	_mouseControlPressed = [event modifierFlags] & NSControlKeyMask;
	_mouseShiftPressed = [event modifierFlags] & NSShiftKeyMask;
	_mouseCommandPressed = [event modifierFlags] & NSCommandKeyMask;

	_mouseActive = true;
	_mouseDragPos = _mouseDownPos;
	_mouseDragDelta.zero();
	_mouseDragging = false;
	_mouseDragCounter = 0;

	_modifiedSinceMouseDown = false;
	_modifiedWhileMouseDrag = false;

	
	if (![self hit:_mouseDownPos])
		return;
	
	_updateMode = Grain::UI_UPDATE_MODE_DRAG;
	
	[self handleMouseDown:event];
	[self fireUpdate:Grain::UI_UPDATE_MODE_DRAG];
}



- (void)mouseDragged:(NSEvent *)event
{
	if (!_mouseActive)
		return;
	
	[self _setMouseDragPos:[self getMousePos:event]];
	
	if (!_mouseDragging && _mouseDragPos.distance(&_mouseDownPos) > _mouseDragThreshold)
		_mouseDragging = true;

	if (_mouseDragging)
	{
		_mouseDragCounter++;
		[self handleMouseDragged:event];
		[self fireUpdate:Grain::UI_UPDATE_MODE_DRAG];
	}
}



- (void)mouseUp:(NSEvent *)event
{
	if (_mouseActive)
	{
		[self _setMouseDragPos:[self getMousePos:event]];
		
		_mouseAltPressed = false;
		_mouseControlPressed = false;
		_mouseShiftPressed = false;
		_mouseCommandPressed = false;
		_mouseActive = false;
		_mouseDragging = false;
		
		[self handleMouseUp:event];
		[self fireUpdate:Grain::UI_UPDATE_MODE_RELEASE];
	}
}



- (void)rightMouseDown:(NSEvent *)event { [self handleRightMouseDown:event]; }
- (void)rightMouseDragged:(NSEvent *)event { [self handleRightMouseDragged:event]; }
- (void)rightMouseUp:(NSEvent *)event { [self handleRightMouseUp:event]; }



- (void)handleMouseDown:(NSEvent *)event {}
- (void)handleMouseDragged:(NSEvent *)event {}
- (void)handleMouseUp:(NSEvent *)event {}
- (void)handleRightMouseDown:(NSEvent *)event {}
- (void)handleRightMouseDragged:(NSEvent *)event {}
- (void)handleRightMouseUp:(NSEvent *)event {}





- (GrainNSView *)getParentView
{
	return (GrainNSView *)[self superview];
}









- (void)setLabel:(GrainNSLabel *)label { _label = label; }
- (void)setTextField:(GrainNSTextField *)textField { _textField = textField; }
- (void)setReceiverView:(GrainNSView *)view { _receiverView = view; }
- (void)setReceiverControl:(GrainControl *)control { _receiverControl = control; }



- (void)setColor:(int32_t)index color:(GrainRGB)color
{
	if (index >= Grain::UI_COLOR_FIRST && index <= Grain::UI_COLOR_LAST)
		_colors[index] = color;
}



- (void)setColor:(int32_t)index red:(real32_t)r green:(real32_t)g blue:(real32_t)b
{
	if (index >= Grain::UI_COLOR_FIRST && index <= Grain::UI_COLOR_LAST)
		_colors[index].set(r, g, b);
}



- (void)setHandleAndIndicatorColor:(GrainRGB)color handleValue:(real32_t)handleValue indicatorValue:(real32_t)indicatorValue
{
	GrainRGB handleColor(color, handleValue);
	GrainRGB indicatorColor(color, indicatorValue);
	[self setColor:Grain::UI_COLOR_HANDLE color:&handleColor];
	[self setColor:Grain::UI_COLOR_INDICATOR color:&indicatorColor];
}




- (GrainRGB)getColor:(int32_t)index
{
	if (Grain::uiIsColorIndex(index))
	{
		if (_colors[index].isValidUIColor())
			return _colors[index];

		return [[self getParentView] getColor:index];
	}

	return GrainRGB();
}



- (GrainRGB)getBGColorEnabled:(bool)enabled selected:(bool)selected highlighted:(bool)highlighted
{
	return [self getColor:Grain::uiGetBGColorIndex(enabled, selected, highlighted)];
}



- (GrainRGB)getFGColorEnabled:(bool)enabled selected:(bool)selected highlighted:(bool)highlighted
{
	return [self getColor:Grain::uiGetFGColorIndex(enabled, selected, highlighted)];
}



- (GrainRGB)getSwitchColorEnabled:(bool)enabled selected:(bool)selected highlighted:(bool)highlighted
{
	return [self getColor:Grain::uiGetSwitchColorIndex(enabled, selected, highlighted)];
}



- (void)nsColorSet:(int32_t)index
{
	[self nsColorSet:index alpha:1];
}



- (void)nsColorSet:(int32_t)index alpha:(real32_t)alpha
{
	GrainRGB color = [self getColor:index];
	color.nsColorSet(alpha);
}



- (void)removeGradient
{
	if (_gradient != nullptr)
	{
		delete _gradient;
		_gradient = nullptr;
	}
}



- (void)setGradient:(GrainGradient *)gradient
{
	[self removeGradient];
	_gradient = new GrainGradient(gradient);
}



- (GrainGradient *)getGradientPtr
{
	return _gradient;
}



- (int16_t)getUpdateMode { return _updateMode; }



- (bool)isUpdateRelease
{
	return _updateMode == Grain::UI_UPDATE_MODE_RELEASE;
}



- (int32_t)getWidth { return (int32_t)_bounds.size.width; }
- (int32_t)getHeight { return (int32_t)_bounds.size.height; }



- (int32_t)getLength
{
	return [self isHorizontal] ? (int32_t)_bounds.size.width : (int32_t)_bounds.size.height;
}






- (GrainRect)getQuadraticRect
{
	GrainRect rect(_bounds);
	if ([self isHorizontal])
	{
		rect.x = (rect.width - rect.height) / 2.0f;
		rect.width = rect.height;
	}
	else
	{
		rect.y = (rect.height - rect.width) / 2.0f;
		rect.height = rect.width;
	}
	
	return rect;
}



- (GrainVec2)getCenter
{
	return GrainVec2((real32_t)_bounds.size.width / 2.0f, (real32_t)_bounds.size.height / 2.0f);
}



- (real32_t)getCenterX
{
	return (real32_t)_bounds.size.width / 2.0f;
}



- (real32_t)getCenterY
{
	return (real32_t)_bounds.size.height / 2.0f;
}



- (real32_t)getRadius
{
	return (real32_t)([self isHorizontal] ? _bounds.size.height / 2.0 : _bounds.size.width / 2.0);
}



- (void)fireUpdate:(int16_t)updateMode
{
	_updateMode = updateMode;

	
	[self setNeedsDisplay:YES];
	[self updateRepresentations];


	if (_receiverControl != nil)
		[_receiverControl setByControl:self];

	if (_receiverView != nil)
		[_receiverView setByControl:self];
		

	if (_variablePtr != nullptr) {
		switch (_variableType) {
			case GrainType::Real32: *((real32_t *)_variablePtr) = [self getFloatValue]; break;
			case GrainType::Int16: *((int16_t *)_variablePtr) = (int16_t)[self getIntValue]; break;
			case GrainType::Int32: *((int32_t *)_variablePtr) = (int32_t)[self getIntValue]; break;
			default:
				break;
		}
	}

	
	bool flag = false;
	if (updateMode == Grain::UI_UPDATE_MODE_FORCED || updateMode == Grain::UI_UPDATE_MODE_RELEASE)
		flag = true;
	else if ([self isContinuousUpdateMode] && _modifiedWhileMouseDrag)
		flag = true;

	if (flag)
		[self fireAction];
}



- (void)fireAction
{
	if (_target)
	{
		if ([_target respondsToSelector:_action])
			[_target performSelector:_action withObject:self];
	}
	
	_modifiedSinceMouseDown = false;
	_modifiedWhileMouseDrag = false;
}



- (GrainVec2)getMousePos:(NSEvent *)event
{
	NSPoint mousePointInView = [self convertPoint:[event locationInWindow] fromView:nil];
	GrainVec2 pos((real32_t)mousePointInView.x, (real32_t)mousePointInView.y);
	return pos;
}



- (real32_t)getMouseX:(NSEvent *)event
{
	return (real32_t)[self convertPoint:[event locationInWindow] fromView:nil].x;
}



- (real32_t)getMouseY:(NSEvent *)event
{
	return (real32_t)[self convertPoint:[event locationInWindow] fromView:nil].y;
}



- (real32_t)getMouseValue:(NSEvent *)event
{
	return [self isHorizontal] ? [self getMouseX:event] : [self getMouseY:event];
}



- (real32_t)getMouseNormalizedX:(NSEvent *)event
{
	return [self getMouseX:event] / (real32_t)_bounds.size.width;
}



- (real32_t)getMouseNormalizedY:(NSEvent *)event
{
	return [self getMouseY:event] / (real32_t)_bounds.size.height;
}



- (real32_t)getMouseNormalizedValue:(NSEvent *)event
{
	if ([self isHorizontal])
		return [self getMouseX:event] / (real32_t)_bounds.size.width;
	else
		return [self getMouseY:event] / (real32_t)_bounds.size.height;
}



- (bool)isDragging
{
	return _mouseDragging;
}



- (bool)hit:(GrainVec2)pos
{
	return pos.hit(_bounds);
}



- (bool)isAltPressed:(NSEvent *)event
{
	return [event modifierFlags] & NSAlternateKeyMask;
}



- (bool)isShiftPressed:(NSEvent *)event
{
	return [event modifierFlags] & NSShiftKeyMask;
}



- (bool)isControlPressed:(NSEvent *)event
{
	return [event modifierFlags] & NSControlKeyMask;
}



- (bool)isCommandPressed:(NSEvent *)event
{
	return [event modifierFlags] & NSCommandKeyMask;
}



- (void)disableVariable
{
	_variableType = GrainType::None;
	_variablePtr = nullptr;
}



- (void)setInt16Variable:(int16_t *)ptr
{
	_variableType = GrainType::Int16;
	_variablePtr = ptr;
}



- (void)setInt32Variable:(int32_t *)ptr
{
	_variableType = GrainType::Int32;
	_variablePtr = ptr;
}



- (void)setReal32Variable:(real32_t *)ptr
{
	_variableType = GrainType::Real32;
	_variablePtr = ptr;
}



- (void)updateVariable
{
	if (_variablePtr != nullptr)
	{
		switch (_variableType) {
			case GrainType::Real32: *((real32_t *)_variablePtr) = [self getFloatValue]; break;
			case GrainType::Int16: *((int16_t *)_variablePtr) = (int16_t)[self getIntValue]; break;
			case GrainType::Int32: *((int32_t *)_variablePtr) = (int32_t)[self getIntValue]; break;
			default:
				break;
		}
	}
}



- (void)setByTextField:(GrainTextField *)textField
{
	[self setFloatValue:[textField getFloatValue]];
	[self fireUpdate:Grain::UI_UPDATE_MODE_RELEASE];
}



- (void)setByControl:(GrainControl *)control
{
	[self setFloatValue:[control getFloatValue]];
	[self fireUpdate:[control getUpdateMode]];
}



- (void)setIntValue:(int32_t)value
{
	
}



- (void)setFloatValue:(real32_t)value
{
	
}



- (void)updateRepresentations
{
	if (_textField != nil)
		[_textField setFloatValue:[self getFloatValue]];
}



- (void)_setMouseDragPos:(GrainVec2 )pos
{
	_mouseDragPos = pos;
	_mouseDragDelta.setDelta(&_mouseDownPos, &_mouseDragPos);
	if (_mouseControlPressed)
		_mouseDragDelta.scale(0.1f);
}


@end
