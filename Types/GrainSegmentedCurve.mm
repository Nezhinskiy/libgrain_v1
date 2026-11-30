//
//  GrainSegmentedCurve.mm
//  Grain
//
//  Created by Roald Christesen on 18.03.15.
//
//


#include "GrainSegmentedCurve.h"
#include "GrainVec2.h"
#include "GrainBezier.h"
#include <stdlib.h>
#include <float.h>



GrainSegmentedCurve::GrainSegmentedCurve(int32_t resolution)
{
	Grain::clampInt32(&resolution, MIN_RESOLUTION, MAX_RESOLUTION);

	this->resolution = resolution;
	minValue = -1000000.0f;
	maxValue = 1000000.0f;

	values = (real32_t *)malloc((size_t)resolution * sizeof(real32_t));
	resetValues();

	weightedSamples = new GrainWeightedSamples(DEFAULT_SAMPLE_RESOLUTION);
	
	mustUpdateSamples = true;
	bezierPoints = nullptr;
	mustUpdateBezierPoints = true;
	bezierSmoothness = 0.25f;
}



GrainSegmentedCurve::~GrainSegmentedCurve()
{
	delete weightedSamples;

	free(values);
	free(bezierPoints);
}



int16_t GrainSegmentedCurve::getResolution() { return resolution; }



void GrainSegmentedCurve::setLimits(real32_t minValue, real32_t maxValue)
{
	if (minValue > maxValue)
	{
		real32_t temp = minValue;
		minValue = maxValue;
		maxValue = temp;
	}

	this->minValue = minValue;
	this->maxValue = maxValue;
	
	if (values != nullptr)
	{
		for (int32_t i = 0; i < resolution; i++)
		{
			if (values[i] < minValue)
				setValue(i, minValue);
			else if (values[i] > maxValue)
				setValue(i, maxValue);
		}
	}
}



void GrainSegmentedCurve::setSampleResolution(int32_t resolution)
{
	if (weightedSamples != nullptr)
	{
		weightedSamples->setResolution(resolution);
		mustUpdateSamples = true;
	}
}



void GrainSegmentedCurve::resetValues()
{
	if (values != nullptr)
	{
		for (int32_t i = 0; i < resolution; i++)
			setValue(i, 0.0f);
	}
}



int32_t GrainSegmentedCurve::getSampleResolution()
{
	if (weightedSamples != nullptr)
		return weightedSamples->getResolution();

	return 0;
}




int16_t GrainSegmentedCurve::validIndex(int16_t index)
{
	return (index < 0 || index >= resolution) ? 0 : index;
}



real32_t GrainSegmentedCurve::getValue(int16_t index)
{
	return values == nullptr ? 0.0f : values[validIndex(index)];
}



real32_t GrainSegmentedCurve::setValue(int16_t index, real32_t value)
{
	if (values != nullptr && index >= 0 && index < resolution)
	{
		Grain::clampReal32(&value, minValue, maxValue);
		if (value != values[index])
		{
			values[index] = value;
			mustUpdateBezierPoints = true;
			mustUpdateSamples = true;
		}

		return value;
	}
	
	return 0.0f;
}



real32_t *GrainSegmentedCurve::getValuePtr() { return values; }



GrainVec2 *GrainSegmentedCurve::getBezierPoints()
{
	_updateBezierPoints();
	return bezierPoints;
}



real32_t GrainSegmentedCurve::lookUp(real32_t t)
{
	if (weightedSamples != nullptr)
		return weightedSamples->lookUp(t);
	return 0.0f;
}



void GrainSegmentedCurve::updateBezierPointsNeeded()
{
	mustUpdateBezierPoints = true;
	updateSamplesNeeded();
}



void GrainSegmentedCurve::updateSamplesNeeded()
{
	mustUpdateSamples = true;
}



void GrainSegmentedCurve::_updateSamples()
{
	if (!mustUpdateSamples)
		return;
	
	if (weightedSamples == nullptr)
		return;
	
	_updateBezierPoints();

	if (bezierPoints == nullptr)
		return;


	weightedSamples->clear();
	
	int32_t bezierResolution = weightedSamples->getResolution() / resolution;

	for (int32_t i = 0; i <= resolution; i++)
	{
		int32_t index = 2 + i * 4;
		GrainBezier bezier(&bezierPoints[index], &bezierPoints[index + 1], &bezierPoints[index + 3], &bezierPoints[index + 4]);
		weightedSamples->addBezier(&bezier, bezierResolution);
	}
	

	weightedSamples->finish();

	mustUpdateSamples = false;
}



void GrainSegmentedCurve::_updateBezierPoints()
{
	if (!mustUpdateBezierPoints)
		return;

	if (bezierPoints == nullptr)
		bezierPoints = (GrainVec2 *)malloc(sizeof(GrainVec2) * (resolution * 4 + 1 + 2 * 4));
	
	if (bezierPoints == nullptr)
		return;
	

	real32_t xStep = 1.0f / resolution;
	real32_t x = -xStep;
	bezierPoints[0].x = x;
	bezierPoints[0].y = values[resolution - 1];
	x += xStep;
	for (int32_t i = 0; i < resolution + 2; i++)
	{
		int32_t index = i * 4 + 4;
		bezierPoints[index].x = x;
		if (i < resolution)
			bezierPoints[index].y = values[i];
		else if (i >= resolution)
			bezierPoints[index].y = values[i - resolution];
		x += xStep;
	}
	
	for (int32_t i = 0; i < resolution + 2; i++)
	{
		int32_t index = i * 4;
		bezierPoints[index + 2].set(&bezierPoints[index], &bezierPoints[index + 4], 0.5f);
		bezierPoints[index + 1].set(&bezierPoints[index], &bezierPoints[index + 2], bezierSmoothness);
		bezierPoints[index + 3].set(&bezierPoints[index + 4], &bezierPoints[index + 2], bezierSmoothness);
	}

	mustUpdateSamples = true;
	mustUpdateBezierPoints = false;
}

