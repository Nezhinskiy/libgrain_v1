//
//  GrCIEXYZ.h
//  GrLib
//
//  Created by Roald Christesen on 23.11.15.
//

/**
 *  @brief CIE XYZ Color Space Description.
 *
 *  The CIE XYZ color space represents colors using three components:
 *  - X: The tristimulus value for redness or greenness.
 *  - Y: The tristimulus value for lightness or brightness.
 *  - Z: The tristimulus value for yellowness or blueness.
 *
 *  CIE XYZ provides a device-independent color model that serves as a foundation for other color spaces.
 *  It aids in color matching, color transformation, and color analysis across various applications.
 */

#ifndef __GrCIEXYZ_h__
#define __GrCIEXYZ_h__

#include "Gr.h"
#include "GrMat3.h"


class GrRGB;
class GrCIExyY;



class GrCIEXYZ {

public:
	enum class RGBMatrixType {
		D50_sRGB,
		D50_CIE,
		D50_Adobe1998,
		D50_Apple,
		D50_KodakProPhoto,
		D65_sRGB,
		D65_Adobe1998,
		D65_Apple
	};
	
	enum {
		RGB_MATRIX_COUNT = 8
	};


protected:
	static const GrMat3f gToRGBMatrices[RGB_MATRIX_COUNT];
	static const GrMat3f gFromRGBMatrices[RGB_MATRIX_COUNT];

	
public:
	r32_t mData[3] = { 0.0f };
	
public:
	GrCIEXYZ() noexcept {}
	GrCIEXYZ(r32_t x, r32_t y, r32_t z) noexcept : mData { x, y, z } {}
	GrCIEXYZ(const GrRGB &rgb, GrColorSpace colorSpace, GrColorCalibrationReference calibrationReference) noexcept;
	GrCIEXYZ(const GrCIExyY &xyY) noexcept;

	~GrCIEXYZ() noexcept {}



	bool operator == (const GrCIEXYZ &v) const {
		return mData[0] == v.mData[0] && mData[1] == v.mData[1] && mData[2] == v.mData[2];
	}
	
	bool operator != (const GrCIEXYZ &v) const {
		return mData[0] != v.mData[0] || mData[1] != v.mData[1] || mData[2] != v.mData[2];
	}

	
	r32_t *dataPtr() noexcept { return mData; }
	const r32_t *immutableDataPtr() const noexcept { return mData; }

	r32_t xValue() const noexcept { return mData[0]; }
	r32_t yValue() const noexcept { return mData[1]; }
	r32_t zValue() const noexcept { return mData[2]; }
	
	static const GrMat3f fromRGBMatrix(GrColorSpace colorSpace, GrColorCalibrationReference calibrationReference) noexcept;
	static const GrMat3f toRGBMatrix(GrColorSpace colorSpace, GrColorCalibrationReference calibrationReference) noexcept;

	
	void setX(r32_t x) noexcept { mData[0] = x; }
	void setY(r32_t y) noexcept { mData[1] = y; }
	void setZ(r32_t z) noexcept { mData[2] = z; }

	void set(r32_t x, r32_t y, r32_t z) noexcept { mData[0] = x; mData[1] = y; mData[2] = z; }
	void setKelvin(r32_t temperature) noexcept;
	
	GrVec2f CIExy() const noexcept;
	bool colorTemp(r32_t *temp) const noexcept;

	void transform(const GrMat3f &matrix, GrRGB &outRGB) const noexcept;
};


#endif  /* __GrCIEXYZ_h__ */
