//
//  GrainFilterFIR.h
//	GrainLib
//
//  Created by Roald Christesen on 09.06.15.
//  Copyright (c) 2015 Roald Christesen. All rights reserved.
//

#ifndef __GrainFilterFIR_h__
#define __GrainFilterFIR_h__



#include "GrainTypes.h"
#include "GrainFilter.h"



class GrainRingBuffer;



class GrainFilterFIR : public GrainFilter {

public:
	enum class FilterType : int16_t {
		Undefined = -1,
		LowPass = 0,
		HighPass,
		BandPass,
		Notch,
		First = 0,
		Last = Notch
	};

private:
	FilterType ivFilterType;
	int32_t ivTapCount;
	int32_t ivCenter;
	int16_t ivWindowType;
	real32_t ivWindowBeta;
	
	real32_t *ivCoefData;
	real32_t *ivWindowCoef;

	GrainRingBuffer *ivRingBuffer;

	
public:
	GrainFilterFIR(int32_t tapCount);
	~GrainFilterFIR();

	virtual int32_t getOutputDelay() { return ivCenter; }
	
	void _validate();

	uint32_t getTapTapCount() { return ivTapCount; }
	int32_t getCenter() { return ivCenter; }
	
	grain_err_t setWindow(int16_t windowType, real32_t windowBeta);
	void setCoefficients(const real32_t *coefficients);
	bool setUp(FilterType filterType, real32_t freq, real32_t bandWidth);

	virtual void reset();
	virtual real32_t processSample(real32_t input);
};



#endif
