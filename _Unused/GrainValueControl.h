//
//  GrainValueControl.h
//  Grain
//
//  Created by Roald Christesen on 25.04.14.
//
//

#ifndef GrainValueControl_h
#define GrainValueControl_h


#include "GrainControl.h"



@interface GrainValueControl : GrainControl
{
@protected

	int32_t _minValue;
	int32_t _maxValue;
	int32_t _value;
	int32_t _offsetValue;
	int32_t _rememberedValue;
	int32_t _defaultValue;
	int32_t _denumerator;
	int32_t _step;
	int32_t _bigStep;

	bool _trackVisible;
}



- (void)setMin:(int32_t)min max:(int32_t)max offset:(int32_t)offset default:(int32_t)def denumerator:(int32_t)denumerator step:(int32_t)step bigStep:(int32_t)bigStep;

- (void)getValueSetting:(int32_t *)outValues;
- (void)setValueSetting:(int32_t *)values;

- (void)setTrackVisible:(bool)trackVisible;
- (void)hideTrack;
- (void)showTrack;
- (bool)isTrackVisible;


@end

#endif
