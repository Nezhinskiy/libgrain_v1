//
//  GrColor.cpp
//  GrLib
//
//  Created by Roald Christesen on 28.06.12.
//

#include "Gr.h"
#include "GrColor.h"



void GrColor::rgb_to_hsv(const r32_t *rgb, r32_t *outHSV) noexcept {

	if (outHSV) {
		if (!rgb) {
			outHSV[0] = outHSV[1] = outHSV[2] = 0;
		}
		else {
			r32_t r = rgb[0];
			r32_t g = rgb[1];
			r32_t b = rgb[2];

			r32_t min = GR_MIN3(r, g, b);
			r32_t max = GR_MAX3(r, g, b);
			r32_t v = max;
			r32_t delta = max - min;
			r32_t h, s;

			if (max == 0) {
				h = -1;
				s = 0;
			}
			else {
				s = delta / max;

				if (r == max)
					h = (g - b) / delta;			// between yellow and magenta
				else if (g == max)
					h = 2.0f + (b - r) / delta;		// between cyan and yellow
				else
					h = 4.0f + (r - g) / delta;		// between magenta and cyan

				h /= 6;	// [0, 1]
				if (h < 0)
					h += 1;
			}

			outHSV[0] = h;
			outHSV[1] = s;
			outHSV[2] = v;
		}
	}
}



void GrColor::hsv_to_rgb(const r32_t *hsv, r32_t *outRGB) noexcept {
	
	if (outRGB) {
		if (!hsv) {
			outRGB[0] = outRGB[1] = outRGB[2] = 0;
		}
		else {
			r32_t h = hsv[0] * 6;
			r32_t s = hsv[1];
			r32_t v = hsv[2];

			if (s != 0) {
				
				if (h < 0)
					h += 6;
				else if (h >= 6)
					h -= 6;

				i32_t i = std::floorf(h);
				r32_t f = h - (r32_t)i;
				r32_t p = v * (1.0f - s);
				r32_t q = v * (1.0f - s * f);
				r32_t t = v * (1.0f - s * (1.0f - f));

				switch (i) {
					case 0:  outRGB[0] = v; outRGB[1] = t; outRGB[2] = p; break;
					case 1:  outRGB[0] = q; outRGB[1] = v; outRGB[2] = p; break;
					case 2:  outRGB[0] = p; outRGB[1] = v; outRGB[2] = t; break;
					case 3:  outRGB[0] = p; outRGB[1] = q; outRGB[2] = v; break;
					case 4:  outRGB[0] = t; outRGB[1] = p; outRGB[2] = v; break;
					default: outRGB[0] = v; outRGB[1] = p; outRGB[2] = q; break;
				}
			}
			else {
				outRGB[0] = outRGB[1] = outRGB[2] = v;
			}
		}
	}
}



void GrColor::rgb_to_hsl(const r32_t *rgb, r32_t *outHSL) noexcept {

	if (outHSL) {
		if (!rgb) {
			outHSL[0] = outHSL[1] = outHSL[2] = 0;
		}
		else {
			r32_t r = rgb[0];
			r32_t g = rgb[1];
			r32_t b = rgb[2];

			r32_t h, s, l;
			r32_t max = GR_MAX3(r, g, b);
			r32_t min = GR_MIN3(r, g, b);
    
			l = (max + min) / 2;
	
		    if (max == min) {
				h = s = 0;	// Achromatic
			}
			else {
				r32_t d = max - min;
				s = l > 0.5f ? d / (2.0f - max - min) : d / (max + min);
		
		        if (r > g && r > b)
					h = (g - b) / d + (g < b ? 6 : 0);
    		    else if (g > r && g > b)
					h = (b - r) / d + 2;
				else
					h = (r - g) / d + 4;
		
		        h /= 6;
		    }

			outHSL[0] = h;
			outHSL[1] = s;
			outHSL[2] = l;
		}
	}
}




inline r32_t _gr_hsl_to_rgb_helper(r32_t p, r32_t q, r32_t t) {
	
	if (t < 0) t += 1;
	if (t > 1) t -= 1;
	if (t < 1.0f / 6)
		return p + (q - p) * 6 * t;
	if (t < 1.0f / 2)
		return q;
	if (t < 2.0f / 3)
		return p + (q - p) * (2.0f / 3 - t) * 6;
	return p;
}



void GrColor::hsl_to_rgb(const r32_t *hsl, r32_t *outRGB) noexcept {

	if (outRGB) {
		if (!hsl) {
			outRGB[0] = outRGB[1] = outRGB[2] = 0;
		}
		else {
			r32_t h = hsl[0];
			r32_t s = hsl[1];
			r32_t l = hsl[2];

			if (s <= 0) {
				outRGB[0] = outRGB[1] = outRGB[2] = l;	// Achromatic
			}
			else {
				r32_t q = l < 0.5f ? l * (1.0f + s) : l + s - l * s;
				r32_t p = 2.0f * l - q;

				outRGB[0] = _gr_hsl_to_rgb_helper(p, q, h + 1.0f / 3);
				outRGB[1] = _gr_hsl_to_rgb_helper(p, q, h);
				outRGB[2] = _gr_hsl_to_rgb_helper(p, q, h - 1.0f / 3);
			}
		}
	}
}



void GrColor::yuv601_to_rgb(const r32_t *yuv, r32_t *outRGB) noexcept {

	if (outRGB) {
		if (!yuv) {
			outRGB[0] = outRGB[1] = outRGB[2] = 0;
		}
		else {
			outRGB[0] = yuv[0] + 1.4020f * yuv[2];
			outRGB[1] = yuv[0] - 0.3441f * yuv[1] - 0.7141f * yuv[2];
			outRGB[2] = yuv[0] + 1.7720f * yuv[1];
		}
	}
}



void GrColor::yuv709_to_rgb(const r32_t *yuv, r32_t *outRGB) noexcept {

	if (outRGB) {
		if (!yuv) {
			outRGB[0] = outRGB[1] = outRGB[2] = 0;
		}
		else {
			outRGB[0] = yuv[0] + 1.5748f * yuv[2];
			outRGB[1] = yuv[0] - 0.1873f * yuv[1] - 0.4681f * yuv[2];
			outRGB[2] = yuv[0] + 1.8556f * yuv[1];
		}
	}
}



void GrColor::rgb_to_yuv601(const r32_t *rgb, r32_t *outYUV) noexcept {

	if (outYUV) {
		if (!rgb) {
			outYUV[0] = outYUV[1] = outYUV[2] = 0;
		}
		else {
			r32_t r = rgb[0];
			r32_t g = rgb[1];
			r32_t b = rgb[2];
			outYUV[0] = GR_LUMINA_601_SCALE_R * r + GR_LUMINA_601_SCALE_G * g + GR_LUMINA_601_SCALE_B * b;
			outYUV[1] = -0.16873f * r - 0.33127f * g + 0.50001f * b;
			outYUV[2] = 0.50001f * r - 0.4187f * g - 0.08131f * b;
		}
	}
}



void GrColor::rgb_to_yuv709(const r32_t *rgb, r32_t *outYUV) noexcept {
	
	if (outYUV) {
		if (!rgb) {
			outYUV[0] = outYUV[1] = outYUV[2] = 0;
		}
		else {
			r32_t r = rgb[0];
			r32_t g = rgb[1];
			r32_t b = rgb[2];
			outYUV[0] = GR_LUMINA_709_SCALE_R * r + GR_LUMINA_709_SCALE_G * g + GR_LUMINA_709_SCALE_B * b;
			outYUV[1] = -0.114569f * r - 0.385436f * g + 0.500004f * b;
			outYUV[2] = 0.500004f * r - 0.454162f * g - 0.045842f * b;
		}
	}
}



void GrColor::lab_to_rgb(const r32_t *lab, r32_t *outRGB) noexcept {

	if (outRGB) {
		if (!lab) {
			outRGB[0] = outRGB[1] = outRGB[2] = 0;
		}
		else {
			r32_t l = lab[0];
			r32_t a = lab[1];
			r32_t b = lab[2];

			r32_t Y = l * (1.0f / 116) + 16.0f / 116;
			r32_t X = a * (1.0f / 500) + Y;
			r32_t Z = b * (-1.0f / 200) + Y;

			X = X > 6.0f / 29 ? X * X * X : X * (108.0f / 841) - 432.0f / 24389;
			Y = l > 8 ? Y * Y * Y : l * (27.0f / 24389);
			Z = Z > 6.0f / 29 ? Z * Z * Z : Z * (108.0f / 841) - 432.0f / 24389;

			// normalized XYZ -> linear sRGB
			
			outRGB[0] = X * (1219569.0f / 395920) + Y * (-608687.0f / 395920) + Z * (-107481.0f / 197960);
			outRGB[1] = X * (-80960619.0f / 87888100) + Y * (82435961.0f / 43944050) + Z * (3976797.0f / 87888100);
			outRGB[2] = X * (93813.0f / 1774030) + Y * (-180961.0f / 887015) + Z * (107481.0f / 93370);
		}
	}
}




inline r32_t _gr_rgb_to_lab_helper(r32_t c) {
	
	return c > 216.0f / 24389 ? std::pow(c, 1.0f / 3) : c * (841.0f / 108) + (4.0f / 29);
}



void GrColor::rgb_to_lab(const r32_t *rgb, r32_t *outLAB) noexcept {
	
	if (outLAB) {
		if (!rgb) {
			outLAB[0] = outLAB[1] = outLAB[2] = 0;
		}
		else {
			r32_t r = rgb[0];
			r32_t g = rgb[1];
			r32_t b = rgb[2];

			// linear sRGB -> normalized XYZ (X,Y,Z are all in 0...1)
			
			r32_t X = _gr_rgb_to_lab_helper(r * (10135552.0f / 23359437) + g * (8788810.0f / 23359437) + b * (4435075.0f / 23359437));
			r32_t Y = _gr_rgb_to_lab_helper(r * (871024.0f / 4096299) + g * (8788810.0f / 12288897) + b * (887015.0f / 12288897));
			r32_t Z = _gr_rgb_to_lab_helper(r * (158368.0f / 8920923) + g * (8788810.0f / 80288307) + b * (70074185.0f / 80288307));

			// normalized XYZ -> Lab
			
			outLAB[0] = Y * 116.0f - 16;
			outLAB[1] = (X - Y) * 500;
			outLAB[2] = (Y - Z) * 200;
		}
	}
}



void GrColor::xyz_to_rgb(const r32_t *xyz, const GrMat3f &matrix, r32_t *outRGB) noexcept {
	
	if (xyz && outRGB) {
		outRGB[0] = matrix.mData[0][0] * xyz[0] + matrix.mData[0][1] * xyz[1] + matrix.mData[0][2] * xyz[2];
		outRGB[1] = matrix.mData[1][0] * xyz[0] + matrix.mData[1][1] * xyz[1] + matrix.mData[1][2] * xyz[2];
		outRGB[2] = matrix.mData[2][0] * xyz[0] + matrix.mData[2][1] * xyz[1] + matrix.mData[2][2] * xyz[2];
	}
}


void GrColor::xyz_to_rgb(const r32_t *xyz, const r32_t *m, r32_t *outRGB) noexcept {
	
	if (xyz && m && outRGB) {
		outRGB[0] = m[0] * xyz[0] + m[1] * xyz[1] + m[2] * xyz[2];
		outRGB[1] = m[3] * xyz[0] + m[4] * xyz[1] + m[5] * xyz[2];
		outRGB[2] = m[6] * xyz[0] + m[7] * xyz[1] + m[8] * xyz[2];
	}
}



// sRGB



r32_t GrColor::sRGB_to_linear(r32_t value) noexcept {
	
	return value <= 0.04045f ? value / 12.92f : powf((value + 0.055f) / 1.055f, 2.4f);
}



r32_t GrColor::linear_to_sRGB(r32_t value) noexcept {
	
	return value <= 0.0031308f ? value * 12.92f : powf(1.055f * value, 1.0f / 2.4f) - 0.055f;
}



// Sony SLog2 and SLog3



r32_t GrColor::sony_SLog2_to_linear(r32_t v) noexcept {

	if (v >= 0.030001222851889303f)
		return 219.0f * (powf(10, ((v - 0.616596f - 0.03f) / 0.432699f)) - 0.037584f) / 155;
	else
		return (v - 0.030001222851889303f) / 3.53881278538813f;
}



r32_t GrColor::sony_Linear_to_SLog2(r32_t v) noexcept {
	
	if (v > 0)
		return (0.432699f * std::log10(155.0f * v / 219 + 0.037584f) + 0.616596f) + 0.03f;
	else
		return v * 3.53881278538813f + 0.030001222851889303f;
}



r32_t GrColor::sony_SLog3_to_Linear(r32_t v) noexcept {
	
	if (v >= 171.2102946929f / 1023)
		return powf(10, (v * 1023.0f - 420) / 261.5f) * (0.18f + 0.01f) - 0.01f;
	else
		return (v * 1023.0f - 95) * 0.01125f / (171.2102946929f - 95);
}



r32_t GrColor::sony_Linear_to_SLog3(r32_t v) noexcept {
	
	if (v >= 0.01125f)
		return (420.0f + std::log10((v + 0.01f) / (0.18f + 0.01f)) * 261.5f) / 1023;
	else
		return (v * (171.2102946929f - 95) / 0.01125f + 95.0) / 1023;
}



r32_t GrColor::combineOverlay(r32_t b, r32_t f) noexcept {
	
	return b < 0.5f ? f * b / 0.5f : 1.0f - ((1.0f - f) * (1.0f - b) / 0.5f);
}



r32_t GrColor::combineScreen(r32_t b, r32_t f) noexcept {
	
	return 1.0f - (1.0f - f) * (1.0f - b);
}



r32_t GrColor::combineSoftLight(r32_t b, r32_t f) noexcept {
	
	return f <= 0.5f ? (2.0f * f - 1) * (b - b * b) + b : (2.0f * f - 1) * (sqrtf(b) - b) + b;
}



r32_t GrColor::combineHardLight(r32_t b, r32_t f) noexcept {
	
	return f <= 0.5f ? 2.0f * f * b : 1.0f - 2.0f * (1.0f - f) * (1.0f - b);
}



r32_t GrColor::combineLuminance(r32_t r, r32_t g, r32_t b, r32_t l) noexcept {
	
	return l * r * 0.3f + l * g * 0.59f + l * b * 0.11f;
}


