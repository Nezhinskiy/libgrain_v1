//
//  GrainHSVCurve.mm
//  Grain
//
//  Created by Roald Christesen on 14.08.12.
//  Copyright 2012 Roald Christesen. All rights reserved.
//


#include "GrainHSVCurve.h"
#include "GrainVec2.h"
#include "GrainColor.h"
#include "GrainMatrix3.h"
#include "GrainUtils.h"
#include "GrainBezier.h"



GrainHSVCurve::GrainHSVCurve(int16_t resolution)
{
	Grain::clampInt16(&resolution, MIN_CURVE_RESOLUTION, MAX_CURVE_RESOLUTION);

	hueCurve = new GrainSegmentedCurve(resolution);
	satCurve = new GrainSegmentedCurve(resolution);
	valCurve = new GrainSegmentedCurve(resolution);
	
	this->resolution = resolution;
	amount = 1.0f;
}



GrainHSVCurve::~GrainHSVCurve()
{
}



void GrainHSVCurve::reset()
{
	amount = 1.0f;
}



GrainSegmentedCurve *GrainHSVCurve::getSegmentedCurve(int16_t mode)
{
	switch (mode)
	{
		case MODE_HUE: return hueCurve;
		case MODE_SATURATION: return satCurve;
		case MODE_VALUE: return valCurve;
	}
	
	return nullptr;
}



real32_t *GrainHSVCurve::getValuePtr(int16_t mode)
{
	GrainSegmentedCurve *curve = getSegmentedCurve(mode);
	if (curve != nullptr)
		return curve->getValuePtr();
	return nullptr;
}



/*
 *	GrainHSVCurveComputer
 *
 ********************************************************************************/

/*

GrainHSVCurveComputer::GrainHSVCurveComputer(int32_t samplesPerSection)
{
	curve.reset();

	this->samplesPerSection = GRAIN_MAX(samplesPerSection, 16);
	
	size_t size = (GrainHSVCurve::SECTION_COUNT * (size_t)this->samplesPerSection + 1) * sizeof(GrainVec2);

	hSamples = (GrainVec2 *)malloc(size);
	sSamples = (GrainVec2 *)malloc(size);
	vSamples = (GrainVec2 *)malloc(size);
}


GrainHSVCurveComputer::~GrainHSVCurveComputer()
{
	free(hSamples);
	free(sSamples);
	free(vSamples);
}


void GrainHSVCurveComputer::setCurve(GrainHSVCurve *curve)
{
	if (curve != nullptr)
		this->curve = *curve;
	else
		this->curve.reset();
}


real32_t GrainHSVCurveComputer::getSample(real32_t x, int16_t mode)
{
	return _getSample(x, getSamples(mode));
}


real32_t GrainHSVCurveComputer::_getSample(real32_t x, GrainVec2 *samples)
{
	int32_t resolution = GrainHSVCurve::SECTION_COUNT * samplesPerSection;

	if (x <= 0.0f)
		return samples[0].y;
	if (x >= 1.0f)
		return samples[resolution].y;
	
	for (int32_t i = 0; i < resolution; i++)
	{
		if (x >= samples[i].x && x <= samples[i + 1].x)
		{
			real32_t length = samples[i + 1].x - samples[i].x;
			real32_t f1 = (x - samples[i].x) / length;
			real32_t f2 = 1.0f - f1;
			return f2 * samples[i].y + f1 * samples[i + 1].y;
		}
	}
	
	return 0.0f;
}


GrainVec2 *GrainHSVCurveComputer::getSamples(int16_t mode)
{
	switch (mode)
	{
		case GrainHSVCurve::MODE_HUE:
			return hSamples;
		case GrainHSVCurve::MODE_SATURATION:
			return sSamples;
		case GrainHSVCurve::MODE_VALUE:
			return vSamples;
	}

	return vSamples;
}


real32_t GrainHSVCurveComputer::getHueSample(real32_t x) { return _getSample(x, hSamples ); }
real32_t GrainHSVCurveComputer::getSaturationSample(real32_t x) { return _getSample(x, sSamples); }
real32_t GrainHSVCurveComputer::getValueSample(real32_t x) { return _getSample(x, vSamples); }


void GrainHSVCurveComputer::_updateSamples()
{
//	_updateSamples(curve.hValues, hSamples);	// TODO!!!!
//	_updateSamples(curve.sValues, sSamples);
//	_updateSamples(curve.vValues, vSamples);
}



void GrainHSVCurveComputer::_updateSamples(real32_t *values, GrainVec2 *samples)
{
	int32_t resolution = GrainHSVCurve::SECTION_COUNT * samplesPerSection;
	
	GrainVec2 points[GrainHSVCurve::SECTION_COUNT + 1];
	GrainVec2 tangents[GrainHSVCurve::SECTION_COUNT + 1];	// Vector to the right

	for (int32_t i = 0; i < GrainHSVCurve::SECTION_COUNT; i++)
	{
		points[i].x = i;
		points[i].y = values[i];
	}

	points[GrainHSVCurve::SECTION_COUNT].x = GrainHSVCurve::SECTION_COUNT;
	points[GrainHSVCurve::SECTION_COUNT].y = points[0].y;
	

	/////////

	GrainVec2 p1;
	GrainVec2 p2;
	GrainVec2 t;
	real32_t d;	// Dot product
	for (int32_t i = 1; i < GrainHSVCurve::SECTION_COUNT; i++)
	{
		p1 = points[i - 1];
		p2 = points[i + 1];
		
		t.x = p2.x - p1.x;
		t.y = p2.y - p1.y;
		real32_t length = sqrtf(t.x * t.x + t.y * t.y);
		d = t.x / length;	
		t.x /= length * 3.0f;
		t.y /= length * 3.0f;
		t.x *= d;
		t.y *= d;
		tangents[i] = t;
	}
	
	p1.x = -1.0f;
	p1.y = points[GrainHSVCurve::SECTION_COUNT - 1].y;
	p2.x = 1.0f;
	p2.y = points[1].y;
	
	t.x = p2.x - p1.x;
	t.y = p2.y - p1.y;
	real32_t length = sqrtf(t.x * t.x + t.y * t.y);
	d = t.x / length;	
	t.x /= length * 3.0f;
	t.y /= length * 3.0f;
	t.x *= d;
	t.y *= d;
	tangents[0] = t;
	tangents[GrainHSVCurve::SECTION_COUNT].x = t.x;
	tangents[GrainHSVCurve::SECTION_COUNT].y = t.y;

	
	/////////
	
	int32_t sampleIndex = 0;
	GrainBezier bezier;
	
	for (int32_t i = 0; i < GrainHSVCurve::SECTION_COUNT; i++)
	{
		int32_t j = i + 1;
		
		bezier.p0 = points[i];
		bezier.p1.x = points[i].x + tangents[i].x;
		bezier.p1.y = points[i].y + tangents[i].y;
		bezier.p2.x = points[j].x - tangents[j].x;
		bezier.p2.y = points[j].y - tangents[j].y;
		bezier.p3 = points[j];
		
		for (int32_t k = 0; k < samplesPerSection; k++)
		{
			real32_t t = (real32_t)k / samplesPerSection;
			GrainVec2 pt = bezier.sample(t);
			pt.x /= (real32_t)GrainHSVCurve::SECTION_COUNT;
			samples[sampleIndex] = pt;
			sampleIndex++;
		}
	}

	samples[resolution].x = 1.0f;
	samples[resolution].y = points[GrainHSVCurve::SECTION_COUNT].y;
}


void GrainHSVCurveComputer::buildLUT(GrainLUT3 *lut)
{
	if (lut == nullptr)
		return;

	_updateSamples();
	
	GrainMatrix3 saturationMatrix;

	lut->reset();
	int resolution = lut->getResolution();
	for (int32_t ri = 0; ri < resolution; ri++)
	{
		for (int32_t gi = 0; gi < resolution; gi++)
		{
			for (int32_t bi = 0; bi < resolution; bi++)
			{
				GrainRGB *rgbColor = lut->getRGBDataPtr(ri, gi, bi);
				GrainHSV hsvColor;
				hsvColor.set(rgbColor);
				
				real32_t newH = hsvColor.h + getHueSample(hsvColor.h) / 10.0f;
				real32_t newV = hsvColor.v + getValueSample(hsvColor.h) * hsvColor.v * hsvColor.s * hsvColor.s;
				rgbColor->setHSV(newH, hsvColor.s, newV);
				
				saturationMatrix.colorSaturation(getSaturationSample(hsvColor.h) + 1.0f);
				rgbColor->transform(&saturationMatrix);
			}
		}
	}
}

*/
