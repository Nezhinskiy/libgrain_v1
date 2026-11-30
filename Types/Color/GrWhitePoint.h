//
//  GrWhitePoint.h
//  GrLib
//
//  Created by Roald Christesen on 23.11.15.
//

#ifndef __GrWhitePoint_h__
#define __GrWhitePoint_h__

#include "GrOb.h"
#include "GrVec2.h"
#include "GrString.h"


class GrRGB;



class GrWhitePoint {

public:
	enum class WBType : i16_t {
		A = 0,		// Incandescent / Tungsten
		B,			// (obsolete) Direct sunlight at noon
		C,			// (obsolete) Average / North sky Daylight
		D50, 		// Horizon Light. ICC profile PCS
		D55, 		// Mid-morning / Mid-afternoon Daylight
		D65, 		// Noon Daylight: Television, sRGB color space
		D75, 		// North sky Daylight
		E, 			// Equal energy
		F1, 		// Daylight Fluorescent
		F2, 		// Cool White Fluorescent
		F3, 		// White Fluorescent
		F4, 		// Warm White Fluorescent
		F5, 		// Daylight Fluorescent
		F6, 		// Lite White Fluorescent
		F7, 		// D65 simulator, Daylight simulator
		F8, 		// D50 simulator, Sylvania F40 Design 50
		F9, 		// Cool White Deluxe Fluorescent
		F10, 		// Philips TL85, Ultralume 50
		F11, 		// Philips TL84, Ultralume 40
		F12, 		// Philips TL83, Ultralume 30
	};
	
	enum class WBModel : i16_t {
		CIE_1931_2Degrees = 0,
		CIE_1964_10Degrees
	};
	
	enum {
		WB_TYPE_COUNT = 20
	};

public:
	static const GrWhitePoint gWhitePoints[WB_TYPE_COUNT];

public:
	GrString mShortName;
    GrString mName;
    r32_t mKelvin;          // Temperature in kelvin
	GrVec2f mP2;			// CIE 1931 2°
	GrVec2f mP10;			// CIE 1964 10°
	
	
public:
	GrWhitePoint(const GrString &shortName, const GrString &name, i32_t p2x, i32_t p2y, i32_t p10x, i32_t p10y, i32_t kelvin) noexcept;
	~GrWhitePoint() noexcept;

	
	static const GrWhitePoint &whitePoint(WBType type) noexcept;
	GrRGB rgb(WBModel model, GrColorSpace colorSpace, GrColorCalibrationReference calibrationReference, r32_t Y) const noexcept;

};



#endif  /* __GrWhitePoint_h__ */
