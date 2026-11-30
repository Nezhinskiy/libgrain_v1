//
//  GrWhitePoint.cpp
//  GrLib
//
//  Created by Roald Christesen on 23.11.15.
//

#include "GrWhitePoint.h"
#include "GrRGB.h"
#include "GrCIEXYZ.h"
#include "GrCIExyY.h"



const GrWhitePoint GrWhitePoint::gWhitePoints[GrWhitePoint::WB_TYPE_COUNT] = {
	GrWhitePoint("A", "Incandescent / Tungsten", 44757, 40745, 45117, 40594, 2856),
	GrWhitePoint("B", "Direct sunlight at noon", 34842, 35161, 34980, 35270, 4874),
	GrWhitePoint("C", "Average / North sky Daylight", 31006, 31616, 31039, 31905, 6774),
	GrWhitePoint("D50", "Horizon Light. ICC profile PCS", 34567, 35850, 34773, 35952, 5003),
	GrWhitePoint("D55", "Mid-morning / Mid-afternoon Daylight", 33242, 34743, 33411, 34877, 5503),
	GrWhitePoint("D65", "Noon Daylight: Television, sRGB color space", 31271, 32902, 31382, 33100, 6504),
	GrWhitePoint("D75", "North sky Daylight", 29902, 31485, 29968, 31740, 7504),
	GrWhitePoint("E", "Equal energy", 33333, 33333, 33333, 33333, 5454),
	GrWhitePoint("F1", "Daylight Fluorescent", 31310, 33727, 31811, 33559, 6430),
	GrWhitePoint("F2", "Cool White Fluorescent", 37208, 37529, 37925, 36733, 4230),
	GrWhitePoint("F3", "White Fluorescent", 40910, 39430, 41761, 38324, 3450),
	GrWhitePoint("F4", "Warm White Fluorescent", 44018, 40329, 44920, 39074, 2940),
	GrWhitePoint("F5", "Daylight Fluorescent", 31379, 34531, 31975, 34246, 6350),
	GrWhitePoint("F6", "Lite White Fluorescent", 37790, 38835, 38660, 37847, 4150),
	GrWhitePoint("F7", "D65 simulator, Daylight simulator", 31292, 32933, 31569, 32960, 6500),
	GrWhitePoint("F8", "D50 simulator, Sylvania F40 Design 50", 34588, 35875, 34902, 35939, 5000),
	GrWhitePoint("F9", "Cool White Deluxe Fluorescent", 37417, 37281, 37829, 37045, 4150),
	GrWhitePoint("F10", "Philips TL85, Ultralume 50", 34609, 35986, 35090, 35444, 5000),
	GrWhitePoint("F11", "Philips TL84, Ultralume 40", 38052, 37713, 38541, 37123, 4000),
	GrWhitePoint("F12", "Philips TL83, Ultralume 30", 43695, 40441, 44256, 39717, 3000)
};



GrWhitePoint::GrWhitePoint(const GrString &shortName, const GrString &name, i32_t p2x, i32_t p2y, i32_t p10x, i32_t p10y, i32_t kelvin) noexcept {
	
	mShortName = shortName;
	mName = name;
	mP2.set(0.00001 * p2x, 0.00001 * p2y);
	mP10.set(0.00001 * p10x, 0.00001 * p10y);
	mKelvin = kelvin;
}



GrWhitePoint::~GrWhitePoint() noexcept {

}



const GrWhitePoint &GrWhitePoint::whitePoint(WBType type) noexcept {
	
	return GrWhitePoint::gWhitePoints[(i32_t)type];
}



GrRGB GrWhitePoint::rgb(WBModel model, GrColorSpace colorSpace, GrColorCalibrationReference calibrationReference, r32_t Y) const noexcept {

	GrCIExyY xyY;
	xyY.mY = Y;

	switch (model) {
		case WBModel::CIE_1931_2Degrees: xyY.mPos = mP2; break;
		case WBModel::CIE_1964_10Degrees: xyY.mPos = mP10; break;
	}
	
	GrCIEXYZ xyz(xyY);
	return GrRGB(xyz, colorSpace, calibrationReference);
}


