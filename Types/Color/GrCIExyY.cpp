//
//  GrCIExyY.cpp
//  GrLib
//
//  Created by Roald Christesen on 23.11.15.
//

#include "GrCIExyY.h"
#include "Gr.h"
#include "GrRGB.h"
#include "GrCIEXYZ.h"



GrCIExyY::GrCIExyY(const GrRGB &rgb, GrColorSpace colorSpace, GrColorCalibrationReference calibrationReference) noexcept {

	set(rgb, colorSpace, calibrationReference);
}



GrCIExyY::GrCIExyY(const GrCIEXYZ &xyz) noexcept {

	set(xyz);
}



/*
 *	Set
 *
 ********************************************************************************/



void GrCIExyY::set(const GrRGB &rgb, GrColorSpace colorSpace, GrColorCalibrationReference calibrationReference) noexcept{

	GrCIEXYZ xyz(rgb, colorSpace, calibrationReference);
	set(xyz);
}



void GrCIExyY::set(const GrCIEXYZ &xyz) noexcept {

	r32_t sum = xyz.mData[0] + xyz.mData[1] + xyz.mData[2];
	if (sum > 0) {
		mPos.mX = xyz.mData[0] / sum;
		mPos.mY = xyz.mData[0] / sum;
	}
	else {
		mPos.mX = 0;
		mPos.mY = 0;
	}

	mY = xyz.mData[1];
}



/*
 *	Get
 *
 ********************************************************************************/



bool GrCIExyY::toCIEXYZ(GrCIEXYZ &outXYZ) const noexcept {

	outXYZ.mData[1] = mY;
	r32_t y = GR_MAX(mPos.mY, FLT_EPSILON);
	if (y > 0) {
		outXYZ.mData[0] = (mPos.mX * mY) / y;
		outXYZ.mData[2] = ((1.0f - mPos.mX - mPos.mY) * mY) / y;
		return true;
	}
	else {
		outXYZ.mData[0] = outXYZ.mData[2] = 0;
		return false;
	}
}



void GrCIExyY::rotate(const GrVec2f &pivot, r32_t deg) noexcept {
	
	mPos.rotate(pivot, deg);
}

