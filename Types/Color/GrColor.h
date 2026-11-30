//
//  GrColor.h
//  GrLib
//
//  Created by Roald Christesen on 28.06.12.
//

/**
 *  @brief Color functionality.
 *
 *  This class contains static functions for working with colors of different types.
 *  It has functions for converting between different color systems like RGB, HSV, YUV and others.
 */

#ifndef __GrColor_h__
#define __GrColor_h__


#include "Gr.h"
#include "GrMat3.h"



class GrColor {
	
public:
	static void rgb_to_hsv(const r32_t *rgb, r32_t *outHSV) noexcept;
	static void hsv_to_rgb(const r32_t *hsv, r32_t *outRGB) noexcept;
	static void rgb_to_hsl(const r32_t *rgb, r32_t *outHSL) noexcept;
	static void hsl_to_rgb(const r32_t *hsl, r32_t *outRGB) noexcept;
	static void yuv601_to_rgb(const r32_t *yuv, r32_t *outRGB) noexcept;
	static void yuv709_to_rgb(const r32_t *yuv, r32_t *outRGB) noexcept;
	static void rgb_to_yuv601(const r32_t *rgb, r32_t *outYUV) noexcept;
	static void rgb_to_yuv709(const r32_t *rgb, r32_t *outYUV) noexcept;
	static void lab_to_rgb(const r32_t *lab, r32_t *outRGB) noexcept;
	static void rgb_to_lab(const r32_t *rgb, r32_t *outLAB) noexcept;
	static void xyz_to_rgb(const r32_t *xyz, const GrMat3f &matrix, r32_t *outRGB) noexcept;
	static void xyz_to_rgb(const r32_t *xyz, const r32_t *m, r32_t *outRGB) noexcept;

	static r32_t sRGB_to_linear(r32_t value) noexcept;
	static r32_t linear_to_sRGB(r32_t value) noexcept;

	static r32_t sony_SLog2_to_linear(r32_t v) noexcept;
	static r32_t sony_Linear_to_SLog2(r32_t v) noexcept;
	static r32_t sony_SLog3_to_Linear(r32_t v) noexcept;
	static r32_t sony_Linear_to_SLog3(r32_t v) noexcept;

	static r32_t combineOverlay(r32_t b, r32_t f) noexcept;
	static r32_t combineScreen(r32_t b, r32_t f) noexcept;
	static r32_t combineSoftLight(r32_t b, r32_t f) noexcept;
	static r32_t combineHardLight(r32_t b, r32_t f) noexcept;
	static r32_t combineLuminance(r32_t r, r32_t g, r32_t b, r32_t l) noexcept;
};


#endif  /* __GrColor_h__ */
