//
//  GrLevelCurve.h
//  GrLib
//
//  Created by Roald Christesen on 28.12.12.
//  Copyright 2012 Roald Christesen. All rights reserved.
//

#ifndef __GrLevelCurve_h__
#define __GrLevelCurve_h__

#include "Gr.h"
#include "GrVec2.h"



class GrLevelCurve {

public:
	r32_t mY0, mX1, mY1, mX2, mY2, mY3;
	r32_t mAmount;
	

public:
	GrLevelCurve();
	~GrLevelCurve();
	
	void reset();
	void setCurve(GrLevelCurve *curve);

	r32_t *getPtr();
	GrVec2f getPoint(i32_t index);
	bool resetPoint(i32_t index);
};



class GrLevelCurveComputer {

private:
	GrLevelCurve mCurve;
	i32_t mResolution;
	i32_t mMaxIndex;
	
	GrVec2f *mBezierSamples;
	r32_t *mSamples;
	r32_t *mAccumulationSamples;

	bool mMustUpdateSamples;

	
public:
	GrLevelCurveComputer(i32_t resolution);
	~GrLevelCurveComputer();

	void setCurve(GrLevelCurve *curve);
	void combineCurve(GrLevelCurve *curve);
	r32_t lookUp(r32_t t);
	r32_t lookUp(r32_t t, r32_t *samples);
	r32_t *buildLUT(r32_t *lut, i32_t resolution);
	
	
private:
	r32_t _bezierLookUp(r32_t t);
	void _updateSamples();
	void _storeSamplesForAccumulation();
	void _combine();
};



#endif
