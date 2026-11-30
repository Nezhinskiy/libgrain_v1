//
//  GrHSV.h
//  GrLib
//
//  Created by Roald Christesen on 23.11.15.
//

/**
 *  @brief HSV Color Description.
 *
 *  An HSV color is defined by three attributes:
 *  - Hue: The color's shade on the color wheel.
 *  - Saturation: The intensity or vibrancy of the color.
 *  - Value: The brightness of the color.
 *
 *  Each attribute ranges from 0 to 1. The HSV model is widely used for intuitive color selection
 *  and manipulation in graphics and design.
 */

#ifndef __GrHSV_h__
#define __GrHSV_h__

#include "Gr.h"


class GrRGB;
class GrYUV;
class GrCIEXYZ;
class GrCIExyY;



class GrHSV {

public:
	r32_t mData[3] = { 0.0f, 0.0f, 0.0f };

public:
	GrHSV() noexcept {}
	GrHSV(r32_t h, r32_t s, r32_t v) noexcept {
		mData[0] = h - (i32_t)h;
		mData[1] = s;
		mData[2] = v;
	}
	GrHSV(const GrRGB &rgb) noexcept { set(rgb); }
	GrHSV(const GrYUV &yuv, GrColorSpace yuvColorSpace) noexcept { set(yuv, yuvColorSpace); }

	GrHSV(const GrCIEXYZ &xyz, GrColorSpace colorSpace, GrColorCalibrationReference calibrationReference) noexcept {
		set(xyz, colorSpace, calibrationReference);
	}

	GrHSV(const GrCIExyY &xyY, GrColorSpace colorSpace, GrColorCalibrationReference calibrationReference) noexcept {
		set(xyY, colorSpace, calibrationReference);
	}

	GrHSV(const char *csv) noexcept { set(csv); }

	~GrHSV() noexcept {}
	
	

	// Operator overloading

	GrHSV& operator = (const GrRGB &v);

	bool operator == (const GrHSV &v) const {
		return mData[0] == v.mData[0] && mData[1] == v.mData[1] && mData[2] == v.mData[2];
	}
	
	bool operator != (const GrHSV &v) const {
		return mData[0] != v.mData[0] || mData[1] != v.mData[1] || mData[2] != v.mData[2];
	}


	// Get
	
	r32_t hue() const noexcept { return mData[0]; }
	r32_t saturation() const noexcept { return mData[1]; }
	r32_t value() const noexcept { return mData[2]; }
	
	r32_t *dataPtr() noexcept { return mData; }
    const r32_t *immutableDataPtr() const noexcept { return mData; }

	bool isSame(const GrHSV &hsv) const noexcept {
		return (std::fabsf(mData[0] - hsv.mData[0]) < FLT_MIN &&
                std::fabsf(mData[1] - hsv.mData[1]) < FLT_MIN &&
                std::fabsf(mData[2] - hsv.mData[2]) < FLT_MIN);
	}

	
	// Set
	
	void set(r32_t h, r32_t s, r32_t v) noexcept { mData[0] = h - (i32_t)h; mData[1] = s; mData[2] = v; }

	void set(const r32_t *comp) noexcept {
        if (comp != nullptr) {
			mData[0] = comp[0];
			mData[1] = comp[1];
			mData[2] = comp[2];
		}
	}

	void setHue(r32_t h) noexcept { mData[0] = h - (i32_t)h; }
	void setSaturation(r32_t s) noexcept { mData[1] = s; }
	void setValue(r32_t v) noexcept { mData[2] = v; }

	void set(const GrRGB &rgb) noexcept;
	void set(const GrYUV &yuv, GrColorSpace yuvColorSpace) noexcept;
	void set(const GrCIEXYZ &xyz, GrColorSpace colorSpace, GrColorCalibrationReference calibrationReference) noexcept;
	void set(const GrCIExyY &xyY, GrColorSpace colorSpace, GrColorCalibrationReference calibrationReference) noexcept;
	void setRGB(r32_t r, r32_t g, r32_t b) noexcept;
	void set(NSColor *nsColor) noexcept;
	void set(const char *csv) noexcept;
	
	
	//
	
	void addHue(r32_t v) noexcept { setHue(mData[0] + v); }
	void mulSaturation(r32_t f) noexcept { mData[1] *= f; }
	void mulValue(r32_t f) noexcept { mData[2] *= f; }
};


#endif  /* __GrHSV_h__ */
