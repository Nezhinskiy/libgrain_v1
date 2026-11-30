//
//  GrYUV.h
//  GrLib
//
//  Created by Roald Christesen on 23.11.15.
//

/**
 *  @brief YUV Color Description.
 *
 *  The YUV color model represents colors using three components:
 *  - Y (Luma): The brightness or intensity of the color.
 *  - U: The chrominance along the blue-yellow axis.
 *  - V: The chrominance along the red-green axis.
 *
 *  YUV is commonly used in video and image compression, where separating luma (brightness)
 *  from chroma (color) can lead to efficient data representation.
 */

#ifndef __GrYUV_h__
#define __GrYUV_h__

#include "Gr.h"
#include "GrMat3.h"


class GrRGB;


class GrYUV {

public:
	static const GrMat3f gToRGBMatrix601;
	static const GrMat3f gToRGBMatrix709;
	static const GrMat3f gFromRGBMatrix601;
	static const GrMat3f gFromRGBMatrix709;

public:
	r32_t mData[3] = { 0.0f, 0.0f, 0.0f };

public:
	GrYUV() noexcept {}
	GrYUV(r32_t y, r32_t u, r32_t v) noexcept : mData { y, u, v } {}
	GrYUV(const GrRGB &rgb, GrColorSpace colorSpace = GrColorSpace::Rec709) noexcept;

	~GrYUV() noexcept {}



	bool operator == (const GrYUV &v) const {
		return mData[0] == v.mData[0] && mData[1] == v.mData[1] && mData[2] == v.mData[2];
	}
	
	bool operator != (const GrYUV &v) const {
		return mData[0] != v.mData[0] || mData[1] != v.mData[1] || mData[2] != v.mData[2];
	}


	r32_t *dataPtr() noexcept { return mData; }
	const r32_t *immutableDataPtr() const noexcept { return mData; }

	r32_t yValue() const noexcept { return mData[0]; }
	r32_t uValue() const noexcept { return mData[1]; }
	r32_t vValue() const noexcept { return mData[2]; }

	
	void setY(r32_t y) noexcept { mData[0] = y; }
	void setU(r32_t u) noexcept { mData[1] = u; }
	void setV(r32_t v) noexcept { mData[2] = v; }
	void set(r32_t y, r32_t u, r32_t v) noexcept { mData[0] = y; mData[1] = u; mData[2] = v; }
	void setRGB601(const GrRGB &rgb) noexcept;
	void setRGB709(const GrRGB &rgb) noexcept;
};


#endif  /* __GrYUV_h__ */
