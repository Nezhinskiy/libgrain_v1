//
//  GrainSegmentedCurve.h
//  Grain
//
//  Created by Roald Christesen on 18.03.15.
//
//

#ifndef GrainSegmentedCurve_h
#define GrainSegmentedCurve_h


#include "GrainTypes.h"
#include "GrainVec2.h"
#include "GrainWeightedSamples.h"



class GrainSegmentedCurve
{
public:
	enum
	{
		MIN_RESOLUTION = 2,
		MAX_RESOLUTION = 512,
		DEFAULT_RESOLUTION = 8,
		
		MIN_SAMPLE_RESOLUTION = 256,
		MAX_SAMPLE_RESOLUTION = 8192,
		DEFAULT_SAMPLE_RESOLUTION = 1024
	};
	
private:
	int16_t resolution;
	real32_t minValue, maxValue;
	real32_t *values;

	GrainWeightedSamples *weightedSamples;
	
//	int32_t sampleResolution;
//	real32_t *samples;
//	real32_t *weights;
	bool mustUpdateSamples;
	
	GrainVec2 *bezierPoints;
	bool mustUpdateBezierPoints;
	
	real32_t bezierSmoothness;

	
public:
	GrainSegmentedCurve(int32_t resolution = DEFAULT_RESOLUTION);
	~GrainSegmentedCurve();
	

	int16_t getResolution();

	void setLimits(real32_t minValue, real32_t maxValue);
	void setSampleResolution(int32_t resolution);
	int32_t getSampleResolution();

	void resetValues();

	int16_t validIndex(int16_t index);

	real32_t getValue(int16_t index);
	real32_t setValue(int16_t index, real32_t value);
	real32_t *getValuePtr();

	GrainVec2 *getBezierPoints();

	real32_t lookUp(real32_t t);
	
	
	void updateBezierPointsNeeded();
	void updateSamplesNeeded();
	
	void _updateSamples();
	void _updateBezierPoints();
};



#endif
