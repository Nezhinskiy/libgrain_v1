//
//  GrLMS.h
//  GrLib
//
//  Created by Roald Christesen on 23.11.15.
//

/**
 *  @brief LMS Color System Description.
 *
 *  The LMS color system is based on three components:
 *  - L: Long-wavelength cone response, sensitive to red-green differences.
 *  - M: Medium-wavelength cone response, sensitive to green-yellow differences.
 *  - S: Short-wavelength cone response, sensitive to blue-violet differences.
 *
 *  LMS is used to model human color vision and perception, offering insights into how the brain processes colors.
 *  It helps explain color blindness and informs color space transformations in various applications.
 */

#ifndef __GrLMS_h__
#define __GrLMS_h__

#include "GrOb.h"
#include "GrMat3.h"



class GrLMS {

public:
	enum class Method : i16_t {
		VonKries = 0,
		Bradford,
		Sharp,
		CMCCAT2000,
		CAT02
	};

	enum {
		METHOD_COUNT = 5
	};


public:
	static const GrMat3f gFromCIEXYZMatrices[METHOD_COUNT];
	static const GrMat3f gToCIEXYZMatrices[METHOD_COUNT];
	
public:
	r32_t mData[3] = { 0.0f };
	
public:
	GrLMS() noexcept {}
	GrLMS(r32_t l, r32_t m, r32_t s) noexcept : mData { l, m, s } {}
	
	bool operator == (const GrLMS &v) const {
		return mData[0] == v.mData[0] && mData[1] == v.mData[1] && mData[2] == v.mData[2];
	}
	
	bool operator != (const GrLMS &v) const {
		return mData[0] != v.mData[0] || mData[1] != v.mData[1] || mData[2] != v.mData[2];
	}

	
    r32_t *dataPtr() noexcept { return mData; }
    const r32_t *immutableDataPtr() const noexcept { return mData; }

	r32_t lValue() const noexcept { return mData[0]; }
	r32_t mValue() const noexcept { return mData[1]; }
	r32_t sValue() const noexcept { return mData[2]; }

	static const GrMat3f fromCIEXYZMatrix(GrLMS::Method method);
	static const GrMat3f toCIEXYZMatrix(GrLMS::Method method);

	
	void setL(r32_t l) noexcept { mData[0] = l; }
	void setM(r32_t m) noexcept { mData[1] = m; }
	void setS(r32_t s) noexcept { mData[2] = s; }
	void set(r32_t l, r32_t m, r32_t s) noexcept { mData[0] = l; mData[1] = m; mData[2] = s;}
};


#endif  /* __GrLMS_h__ */
