//
//  GrCIExyY.h
//  GrLib
//
//  Created by Roald Christesen on 23.11.15.
//

/**
 *  @brief CIE xyY Color Space Description.
 *
 *  The CIE xyY color space represents colors using three components:
 *  - x: The chromaticity coordinate along the red-green axis.
 *  - y: The chromaticity coordinate along the blue-yellow axis.
 *  - Y: The luminance or brightness of the color.
 *
 *  CIE xyY is used to describe color perception independently of luminance. It provides a compact
 *  representation for color analysis and allows color transformations between different color spaces.
 */

#ifndef __GrCIExyY_h__
#define __GrCIExyY_h__

#include "Gr.h"
#include "GrVec2.h"


class GrRGB;
class GrCIEXYZ;


class GrCIExyY {

public:
	GrVec2f mPos = { 0.0f, 0.0f };
	r32_t mY = 0.0f;
	
public:
	GrCIExyY() noexcept {}
	GrCIExyY(r32_t x, r32_t y, r32_t Y) noexcept : mPos(x, y), mY(Y) {}
	GrCIExyY(const GrRGB &rgb, GrColorSpace colorSpace, GrColorCalibrationReference calibrationReference) noexcept;
	GrCIExyY(const GrCIEXYZ &xyz) noexcept;

	~GrCIExyY() noexcept {}
	
	

	bool operator == (const GrCIExyY &v) const {
		return mPos.mX == v.mPos.mX && mPos.mY == v.mPos.mY && mY == v.mY;
	}
	
	bool operator != (const GrCIExyY &v) const {
		return mPos.mX != v.mPos.mX || mPos.mY != v.mPos.mY || mY == v.mY;
	}
	

	GrVec2f pos() const noexcept { return mPos; }
	r32_t yValue() const noexcept { return mY; }

	void setPos(GrVec2f &pos) noexcept { mPos = pos; }
	void setY(r32_t y) noexcept { mY = y; }

	void set(r32_t x, r32_t y, r32_t Y) noexcept { mPos.mX = x; mPos.mY = y; mY = Y; }
	void set(const GrRGB &rgb, GrColorSpace colorSpace, GrColorCalibrationReference calibrationReference) noexcept;
	void set(const GrCIEXYZ &xyz) noexcept;
	
	bool toCIEXYZ(GrCIEXYZ &outXYZ) const noexcept;
	
	void translate(r32_t tx, r32_t ty) noexcept { mPos.mX += tx; mPos.mY += ty; }
	void rotate(const GrVec2f &pivot, r32_t deg) noexcept;
};



#endif  /* __GrCIExyY_h__ */
