//
//  GrainHSVCurve.h
//  Grain
//
//  Created by Roald Christesen on 14.08.12.
//  Copyright 2012 Roald Christesen. All rights reserved.
//


#ifndef GrainHSVCurve_h
#define GrainHSVCurve_h


#include "GrainTypes.h"
#include "GrainLUT3.h"
#include "GrainSegmentedCurve.h"



class GrainHSVCurve
{
public:
	enum
	{
		MODE_HUE = 0,
		MODE_SATURATION = 1,
		MODE_VALUE = 2
	};

	enum
	{
		MIN_CURVE_RESOLUTION = 2,
		MAX_CURVE_RESOLUTION = 32,
		DEFAULT_CURVE_RESOLUTION = 8
	};

public:
	GrainSegmentedCurve *hueCurve;
	GrainSegmentedCurve *satCurve;
	GrainSegmentedCurve *valCurve;

	int16_t resolution;
	real32_t amount;

public:
	GrainHSVCurve(int16_t resolution = DEFAULT_CURVE_RESOLUTION);
	~GrainHSVCurve();

	void reset();
	GrainSegmentedCurve *getSegmentedCurve(int16_t mode);
	real32_t *getValuePtr(int16_t mode);
};


/*
class GrainHSVCurveComputer
{
private:
	GrainHSVCurve curve;
	int32_t samplesPerSection;
	GrainVec2 *hSamples;
	GrainVec2 *sSamples;
	GrainVec2 *vSamples;
	
public:
	GrainHSVCurveComputer(int32_t samplesPerSection);
	~GrainHSVCurveComputer();

	void setCurve(GrainHSVCurve *curve);
	real32_t getSample(real32_t x, int16_t mode);
	real32_t _getSample(real32_t x, GrainVec2 *samples);
	GrainVec2 *getSamples(int16_t mode);
	real32_t getHueSample(real32_t x);
	real32_t getSaturationSample(real32_t x);
	real32_t getValueSample(real32_t x);

	void _updateSamples();
	void _updateSamples(real32_t *values, GrainVec2 *samples);
	
	void buildLUT(GrainLUT3 *lut);
};
*/





#endif
