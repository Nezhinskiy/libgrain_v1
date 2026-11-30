//
//  GrHSV.cpp
//  GrLib
//
//  Created by Roald Christesen on 23.11.15.
//

#include "GrHSV.h"
#include "GrRGB.h"



GrHSV& GrHSV::operator = (const GrRGB &v) { set(v); return *this; }



void GrHSV::set(const GrRGB &rgb) noexcept {

	GrColor::rgb_to_hsv(rgb.mData, mData);
}



void GrHSV::set(const GrYUV &yuv, GrColorSpace yuvColorSpace) noexcept {

	GrRGB rgb(yuv, yuvColorSpace);
	set(rgb);
}



void GrHSV::set(const GrCIEXYZ &xyz, GrColorSpace colorSpace, GrColorCalibrationReference calibrationReference) noexcept {

	GrRGB rgb(xyz, colorSpace, calibrationReference);
	set(rgb);
}



void GrHSV::set(const GrCIExyY &xyY, GrColorSpace colorSpace, GrColorCalibrationReference calibrationReference) noexcept {

	GrRGB rgb(xyY, colorSpace, calibrationReference);
	set(rgb);
}



void GrHSV::setRGB(r32_t r, r32_t g, r32_t b) noexcept {

	set(GrRGB(r, g, b));
}



void GrHSV::set(NSColor *nsColor) noexcept {

	set(GrRGB(nsColor));
}



void GrHSV::set(const char *csv) noexcept {

	if (csv) {
//		GrCSVString csvString(csv);		// TODO; uncomment!
//		csvString.nextHSV(*this);
	}
	else
		set(0, 0, 0);
}

