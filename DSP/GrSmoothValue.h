//
//  GrSmoothValue.h
//  GrLib
//
//  Created by Roald Christesen on 17.06.19.
//  Copyright (c) 2019 Roald Christesen. All rights reserved.
//

#ifndef __GrSmoothValue_h__
#define __GrSmoothValue_h__

#include "Gr.h"



class GrSmoothValue {
	
public:
	enum ValueMode {
		Linear = 0,
		Logarithmic
	};
	
protected:
	ValueMode mValueMode = ValueMode::Linear;
	r64_t mStartValue;
	r64_t mEndValue;
	r64_t mFPS;
	r64_t mDuration;    // Seconds
	r64_t mDelta;
	r64_t mDeltaPerSec;
	r64_t mOutValue;
	r64_t mCurrentValue;
	r64_t mSmoothedValue = 0.0;
	r64_t _mA, _mB;
	
public:
	GrSmoothValue(r64_t value, r64_t duration, r64_t fps, r64_t smoothTime = 1.0, ValueMode valueMode = ValueMode::Linear) noexcept;
	
	void setValue(r64_t value) noexcept;
	void setValue(r64_t value, r64_t duration) noexcept;

	r64_t getValue(r64_t step) noexcept;
	r64_t getValue() noexcept;

	void setSmoothTime(r64_t smoothTime) noexcept;
		
	r64_t _process(r64_t value) noexcept;
};



#endif
