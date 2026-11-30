//
//  GrainValueControl.mm
//  Grain
//
//  Created by Roald Christesen on 25.04.14.
//
//


#include "GrainValueControl.h"
#include "GrainTextField.h"



@implementation GrainValueControl



- (id)initWithFrame:(NSRect)frame
{
    self = [super initWithFrame:frame];
    if (self)
	{
		_minValue = 0;
		_maxValue = 1000;
		_value = 500;
		_offsetValue = 0;
		_defaultValue = 500;
		_denumerator = 1000;
		_step = 1;
		_bigStep = 10;
		
		_trackVisible = true;
	}

    return self;
}



- (GrainUIType)getUIType { return GrainUIType::ValueControl; }



- (void)mouseDown:(NSEvent *)event
{
	_rememberedValue = _value;
	[super mouseDown:event];
}



- (void)setMin:(int32_t)min max:(int32_t)max offset:(int32_t)offset default:(int32_t)def denumerator:(int32_t)denumerator step:(int32_t)step bigStep:(int32_t)bigStep
{
	int32_t values[Grain::UI_VALUE_CONTROL_VALUES_COUNT];
	
	values[Grain::UI_VALUE_CONTROL_VALUE] = def;
	values[Grain::UI_VALUE_CONTROL_MIN] = min;
	values[Grain::UI_VALUE_CONTROL_MAX] = max;
	values[Grain::UI_VALUE_CONTROL_OFFSET] = offset;
	values[Grain::UI_VALUE_CONTROL_DEFAULT] = def;
	values[Grain::UI_VALUE_CONTROL_DENUMERATOR] = denumerator;
	values[Grain::UI_VALUE_CONTROL_STEP] = step;
	values[Grain::UI_VALUE_CONTROL_BIG_STEP] = bigStep;

	[self setValueSetting:values];
}



- (void)getValueSetting:(int32_t *)outValues
{
	if (outValues == nullptr)
		return;

	outValues[Grain::UI_VALUE_CONTROL_VALUE] = _value;
	outValues[Grain::UI_VALUE_CONTROL_MIN] = _minValue;
	outValues[Grain::UI_VALUE_CONTROL_MAX] = _maxValue;
	outValues[Grain::UI_VALUE_CONTROL_OFFSET] = _offsetValue;
	outValues[Grain::UI_VALUE_CONTROL_DEFAULT] = _defaultValue;
	outValues[Grain::UI_VALUE_CONTROL_DENUMERATOR] = _denumerator;
	outValues[Grain::UI_VALUE_CONTROL_STEP] = _step;
	outValues[Grain::UI_VALUE_CONTROL_BIG_STEP] = _bigStep;
}


- (void)setValueSetting:(int32_t *)values
{
	if (values == nullptr)
		return;
	
	_value = values[Grain::UI_VALUE_CONTROL_VALUE];
	_minValue = values[Grain::UI_VALUE_CONTROL_MIN];
	_maxValue = values[Grain::UI_VALUE_CONTROL_MAX];
	_offsetValue = values[Grain::UI_VALUE_CONTROL_OFFSET];
	_defaultValue = values[Grain::UI_VALUE_CONTROL_DEFAULT];
	_denumerator = MAX(values[Grain::UI_VALUE_CONTROL_DENUMERATOR], 1);
	_step = values[Grain::UI_VALUE_CONTROL_STEP];
	_bigStep = values[Grain::UI_VALUE_CONTROL_BIG_STEP];

	if (_minValue > _maxValue)
		Grain::swapInt32(&_minValue, &_maxValue);
	Grain::clampInt32(&_maxValue, _minValue + 1, _maxValue);

	Grain::clampInt32(&_value, _minValue, _maxValue);
	Grain::clampInt32(&_offsetValue, _minValue, _maxValue);
	Grain::clampInt32(&_defaultValue, _minValue, _maxValue);

	if (_textField)
	{
		[_textField setFloatMin:(real32_t)_minValue / _denumerator max:(real32_t)_maxValue / _denumerator];
		[_textField setStepSizeSmall:(real32_t)_step / _denumerator big:(real32_t)_bigStep / _denumerator];
		[_textField setFloatValue:_value];
	}

	[self setNeedsDisplay:YES];
}



- (void)setTrackVisible:(bool)trackVisible { _trackVisible = trackVisible; [self setNeedsDisplay:YES]; }
- (void)hideTrack { _trackVisible = false; [self setNeedsDisplay:YES]; }
- (void)showTrack { _trackVisible = false; [self setNeedsDisplay:YES]; }
- (bool)isTrackVisible { return _trackVisible; }



- (void)setTextField:(GrainNSTextField *)textField
{
	_textField = textField;
	
	if (_textField != nil)
	{
		[_textField setFloatMin:_minValue max:_maxValue];
		[_textField setReceiverControl:self];
		[self updateRepresentations];
	}
}



// Overridden methods of NSControl

- (void)setFloatValue:(float)value
{
	_value = Grain::clampInt32((int32_t)roundf(value * _denumerator), _minValue, _maxValue);
	
	[self setNeedsDisplay:YES];
	[self updateRepresentations];
}




// Overridden methods of NSView+GrainNSViewExtension

- (int32_t)getIntValue { return _value; }
- (real32_t)getFloatValue { return (real32_t)_value / _denumerator; }
- (real32_t)getNormalizedValue { return (real32_t)(_value - _minValue) / (_maxValue - _minValue); }
- (real32_t)getNormalizedOffsetValue { return (real32_t)(_offsetValue - _minValue) / (_maxValue - _minValue); }
- (int32_t)getIntRange { return _maxValue - _minValue; }



@end
