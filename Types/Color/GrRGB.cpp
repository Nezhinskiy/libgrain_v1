//
//  GrRGB.cpp
//  GrLib
//
//  Created by Roald Christesen on 23.11.15.
//

#include "GrRGB.h"
#include "GrHSV.h"
#include "GrYUV.h"
#include "GrCIEXYZ.h"
#include "GrCIExyY.h"
#include "GrCDL.h"
#include "GrNamedColor.h"
#include "GrLUT1.h"
#include "GrMat3.h"
#include "GrCSVString.h"
#include "GrApp.h"
#include <math.h>



GrRGB GrRGB::gBlack = { 0, 0, 0 };
GrRGB GrRGB::gWhite = { 1, 1, 1 };



GrRGB::GrRGB(GrGretagMacbethColor index) noexcept {
	
	set(GrNamedColor::gretagMacbethColorDataPtr(index));
}



GrRGB::GrRGB(GrCrayolaColor index) noexcept {
	
	set(GrNamedColor::crayolaColorDataPtr(index));
}



GrRGB::GrRGB(const GrString &csv) noexcept {
    
    GrCSVString csvString(csv);
    
    // std::cout << "GrRGB csv: " << csv << std::endl;

    r32_t values[6];
    i32_t index = 0;
    while (index < 6 && csvString.nextReal32(values[index])) {
        index++;
    }

    // std::cout << "  index: " << index << std::endl;

    if (index == 3) {
        mData[0] = values[0];
        mData[1] = values[1];
        mData[2] = values[2];
    }
    else if (index == 4) {
        r32_t d = values[3];
        if (d > FLT_EPSILON) {
            mData[0] = values[0] / d;
            mData[1] = values[1] / d;
            mData[2] = values[2] / d;
        }
    }
}



GrRGB& GrRGB::operator = (const GrHSV &v) {

	set(v);
	return *this;
}



GrRGB& GrRGB::operator = (GrGretagMacbethColor v) {
	
	*this = GrRGB(v);
	return *this;
}



GrRGB& GrRGB::operator = (GrCrayolaColor v) {
	
	*this = GrRGB(v);
	return *this;
}



u32_t GrRGB::rgb24Bit() const noexcept {
	
	return
		((u32_t)Gr::real32ToUInt8(mData[0]) << 16) +
		((u32_t)Gr::real32ToUInt8(mData[1]) << 8) +
		(u32_t)Gr::real32ToUInt8(mData[2]);
}



void GrRGB::hexString(GrString &outString, bool upperCase, bool cStyle) const noexcept {
	
    static const char *formatStrings[] = { "%06x", "%06X", "0x%06x", "0x%06X" };
    outString.setFormatted(16, formatStrings[upperCase | (cStyle << 1)], rgb24Bit());
}



r32_t GrRGB::lumina(GrColorSpace yuvColorSpace) const noexcept {

	return yuvColorSpace == GrColorSpace::Rec601 ? lumina601() : lumina709();
}



r32_t GrRGB::lumina601() const noexcept {
	
	return GR_LUMINA_601_SCALE_R * mData[0] + GR_LUMINA_601_SCALE_G * mData[1] + GR_LUMINA_601_SCALE_B * mData[2];
}



r32_t GrRGB::lumina709() const noexcept {
	
	return GR_LUMINA_709_SCALE_R * mData[0] + GR_LUMINA_709_SCALE_G * mData[1] + GR_LUMINA_709_SCALE_B * mData[2];
}



r32_t GrRGB::hsvValue() const noexcept {
	
	return GR_MAX3(mData[0], mData[1], mData[2]);
}



GrVec2f GrRGB::CIExy(GrColorSpace colorSpace, GrColorCalibrationReference calibrationReference) const noexcept {
	
	return GrCIEXYZ(*this, colorSpace, calibrationReference).CIExy();
}



r32_t GrRGB::uvAngle() const noexcept {
	
	GrYUV yuv(*this);
	
	GrVec2f va(0, 0);
	GrVec2f vb(0, 1);
	GrVec2f vc(yuv.mData[1], yuv.mData[2]);
	
	r32_t angle = va.angle(vb, vc);
	
	return vc.mX > 0 ? -angle : angle;
}




r32_t GrRGB::distance(const GrRGB &rgb) const noexcept {
	
	r32_t dx = rgb.mData[0] - mData[0];
	r32_t dy = rgb.mData[1] - mData[1];
	r32_t dz = rgb.mData[2] - mData[2];
	
	return sqrtf(dx * dx + dy * dy + dz * dz);
}




bool GrRGB::isDark() const noexcept {
	
	return lumina() < GrApp::darkColorThreshold();
}



bool GrRGB::isSame(const GrRGB &rgb, r32_t tolerance) const noexcept {
	
	return (std::fabsf(mData[0] - rgb.mData[0]) <= tolerance &&
            std::fabsf(mData[1] - rgb.mData[1]) <= tolerance &&
            std::fabsf(mData[2] - rgb.mData[2]) <= tolerance);
}



void GrRGB::set24Bit(u32_t value) noexcept {

	mData[0] = Gr::gUInt8ToReal32LUT[(value >> 16) & 0xFF];
	mData[1] = Gr::gUInt8ToReal32LUT[(value >> 8) & 0xFF];
	mData[2] = Gr::gUInt8ToReal32LUT[value & 0xFF];
}



void GrRGB::setUInt8(u8_t r, u8_t g, u8_t b) noexcept {
	
	mData[0] = Gr::gUInt8ToReal32LUT[r];
	mData[1] = Gr::gUInt8ToReal32LUT[g];
	mData[2] = Gr::gUInt8ToReal32LUT[b];
}



void GrRGB::set(const r32_t *comp) noexcept {

	if (comp != nullptr) {
		mData[0] = comp[0];
		mData[1] = comp[1];
		mData[2] = comp[2];
	}
}



void GrRGB::set(const r32_t *comp, r32_t scale) noexcept {
	
    if (comp != nullptr) {
		mData[0] = comp[0] * scale;
		mData[1] = comp[1] * scale;
		mData[2] = comp[2] * scale;
	}
}



void GrRGB::set(i32_t r, i32_t g, i32_t b, i32_t max) noexcept {
	
	r32_t f = 1.0f / max;
	mData[0] = f * r;
	mData[1] = f * g;
	mData[2] = f * b;
}



void GrRGB::setHSV(r32_t h, r32_t s, r32_t v) noexcept {
	
	r32_t hsv[3] = { h, s, v };
	GrColor::hsv_to_rgb(hsv, mData);
}



void GrRGB::set(const GrHSV &hsv) noexcept {

	GrColor::hsv_to_rgb(hsv.immutableDataPtr(), mData);
}



void GrRGB::set(const GrYUV &yuv, GrColorSpace yuvColorSpace) noexcept {

	switch (yuvColorSpace) {
		
		case GrColorSpace::Rec601:
			setYUV601(yuv);
			break;

		case GrColorSpace::Rec709:
		default:
			setYUV709(yuv);
			break;
	}
}



void GrRGB::setYUV601(const GrYUV &yuv) noexcept {

	GrColor::yuv601_to_rgb(yuv.immutableDataPtr(), mData);
}



void GrRGB::setYUV709(const GrYUV &yuv) noexcept {
	
	GrColor::yuv709_to_rgb(yuv.immutableDataPtr(), mData);
}



void GrRGB::set(const GrCIEXYZ &xyz, GrColorSpace colorSpace, GrColorCalibrationReference calibrationReference) noexcept {
	
	set(xyz, GrCIEXYZ::toRGBMatrix(colorSpace, calibrationReference));
}



void GrRGB::set(const GrCIEXYZ &xyz, const GrMat3f &matrix) noexcept {

	GrColor::xyz_to_rgb(xyz.immutableDataPtr(), matrix, mData);
}



void GrRGB::set(const GrCIExyY &xyY, GrColorSpace colorSpace, GrColorCalibrationReference calibrationReference) noexcept {

	GrCIEXYZ xyz(xyY);
	set(xyz, colorSpace, calibrationReference);
}



void GrRGB::setByNSsRGB(NSColor *nsColor) noexcept {
	
	if (nsColor != nil) {
		NSColor *color = [nsColor colorUsingColorSpace:[NSColorSpace sRGBColorSpace]];
		mData[0] = [color redComponent];
		mData[1] = [color greenComponent];
		mData[2] = [color blueComponent];
	}
}



void GrRGB::setHex(i32_t hexValue) noexcept {
	
	mData[0] = (r32_t)((hexValue & 0xFF0000) >> 16) / 255;
	mData[1] = (r32_t)((hexValue & 0xFF00) >> 8) / 255;
	mData[2] = (r32_t)(hexValue & 0xFF) / 255;
}



void GrRGB::setByCSV(const char *csv) noexcept {
    
    setByCSV(csv, 1.0f);
}



void GrRGB::setByCSV(const char *csv, r32_t max) noexcept {
    
    if (csv != nullptr) {

        GrCSVString csvString(csv);

        r32_t values[3];
        i32_t result = csvString.nextReal32(3, values);
        
        switch (result) {
            case 1:
                set(values[0], values[0], values[0]);
                break;
            case 3:
                set(values[0], values[1], values[2]);
                break;
        }
        
        if (max > FLT_EPSILON) {
            scale(1.0f / max);
        }
    }
    else {
        set(0, 0, 0);
    }
}




void GrRGB::setCIExy(const GrVec2f &xy, GrColorSpace colorSpace, GrColorCalibrationReference calibrationReference) noexcept {
	
	GrCIEXYZ xyz(xy.mX, xy.mY, 1);
	set(xyz, colorSpace, calibrationReference);
}



void GrRGB::setSkinColor(GrColorSkinType skinType, r32_t value) noexcept {

	// Todo: Support the different skin types Skin types
	
	r32_t min = 140.0f / 255;
	r32_t max = 180.0f / 255;
	
	r32_t rScale = 1.5f;
	r32_t gScale = 1.15f;
	
    value = Gr::clampReal32(value);
	mData[2] = value * max + (1 - value) * min;
	mData[0] = mData[2] * rScale;
	mData[1] = mData[2] * gScale;
}



void GrRGB::setKelvin(r32_t temperature) noexcept {

	GrCIEXYZ xyz;
	xyz.setKelvin(temperature);
	set(xyz, GrColorSpace::sRGB, GrColorCalibrationReference::D50);
	clamp();
}



void GrRGB::setPosColor(const GrVec3d &pos) noexcept {

    GrVec3d loc = pos.posToLoc();
    setByPosOnCircle(loc.mX, loc.mY);
}



void GrRGB::setByPosOnCircle(r32_t angle, r32_t distance) noexcept {

    r32_t hsv[3];
	hsv[0] = Gr::limitDegree360(angle + 45) / 360;
	hsv[1] = std::pow(GR_IN_RANGE(distance, 0.0, 1.0), 1.6);
	hsv[2] = 1.0;
	GrColor::hsv_to_rgb(hsv, mData);
}



void GrRGB::random() noexcept {
	
	mData[0] = Gr::random();
	mData[1] = Gr::random();
	mData[2] = Gr::random();
}



void GrRGB::random(r32_t min, r32_t max) noexcept {
    
    mData[0] = Gr::random(min, max);
    mData[1] = Gr::random(min, max);
    mData[2] = Gr::random(min, max);
}



void GrRGB::randomGrey() noexcept {
	
	mData[0] = mData[1] = mData[2] = Gr::random();
}



void GrRGB::randomGrey(r32_t min, r32_t max) noexcept {
    
    mData[0] = mData[1] = mData[2] = Gr::random(min, max);
}



void GrRGB::randomHSV(r32_t minH, r32_t maxH, r32_t minS, r32_t maxS, r32_t minV, r32_t maxV) noexcept {
	
	GrHSV hsv(Gr::random(minH, maxH), Gr::random(minS, maxS), Gr::random(minV, maxV));
	set(hsv);
}



void GrRGB::normalize() noexcept {
	
	r32_t max = GR_MAX3(mData[0], mData[1], mData[2]);
	if (max > FLT_MIN) {
		r32_t f = 1.0f / max;
		mData[0] *= f;
		mData[1] *= f;
		mData[2] *= f;
	}
}



void GrRGB::clamp() noexcept {
	
    clamp(0.0f, 1.0f);
}



void GrRGB::clamp(r32_t max) noexcept {
	
	if (mData[0] > max) mData[0] = max;
	if (mData[1] > max) mData[1] = max;
	if (mData[2] > max) mData[2] = max;
}



void GrRGB::clamp(r32_t min, r32_t max) noexcept {
	
	if (mData[0] < min) mData[0] = min; else if (mData[0] > max) mData[0] = max;
	if (mData[1] < min) mData[1] = min; else if (mData[1] > max) mData[1] = max;
	if (mData[2] < min) mData[2] = min; else if (mData[2] > max) mData[2] = max;
}



void GrRGB::clamp(const GrRGB &min, const GrRGB &max) noexcept {

	clampMin(min);
	clampMax(max);
}



void GrRGB::clampMin(const GrRGB &min) noexcept {
	
	if (mData[0] < min.mData[0]) mData[0] = min.mData[0];
	if (mData[1] < min.mData[1]) mData[1] = min.mData[1];
	if (mData[2] < min.mData[2]) mData[2] = min.mData[2];
}



void GrRGB::clampMax(const GrRGB &max) noexcept {
	
	if (mData[0] > max.mData[0]) mData[0] = max.mData[0];
	if (mData[1] > max.mData[1]) mData[1] = max.mData[1];
	if (mData[2] > max.mData[2]) mData[2] = max.mData[2];
}



void GrRGB::invert() noexcept {
	
	mData[0] = 1.0f - mData[0];
	mData[1] = 1.0f - mData[1];
	mData[2] = 1.0f - mData[2];
}



void GrRGB::rotateHue(r32_t angle) noexcept {

	GrHSV hsv(*this);
	hsv.setHue(hsv.mData[0] + angle / 360);
	set(hsv);
}



void GrRGB::applyPow(r32_t e) noexcept {

	if (mData[0] >= FLT_EPSILON)
		mData[0] = powf(mData[0], e);
	if (mData[1] >= FLT_EPSILON)
		mData[1] = powf(mData[1], e);
	if (mData[2] >= FLT_EPSILON)
		mData[2] = powf(mData[2], e);
}



void GrRGB::linearTosRGB() noexcept {
	
	mData[0] = GrColor::linear_to_sRGB(mData[0]);
	mData[1] = GrColor::linear_to_sRGB(mData[1]);
	mData[2] = GrColor::linear_to_sRGB(mData[2]);
}



void GrRGB::sRGBTolinear() noexcept {
	
	mData[0] = GrColor::sRGB_to_linear(mData[0]);
	mData[1] = GrColor::sRGB_to_linear(mData[1]);
	mData[2] = GrColor::sRGB_to_linear(mData[2]);
}



void GrRGB::sonySLog2ToLinear() noexcept {

	mData[0] = GrColor::sony_SLog2_to_linear(mData[0]);
	mData[1] = GrColor::sony_SLog2_to_linear(mData[1]);
	mData[2] = GrColor::sony_SLog2_to_linear(mData[2]);
}



void GrRGB::sonySLog3ToLinear() noexcept {
	
	mData[0] = GrColor::sony_SLog3_to_Linear(mData[0]);
	mData[1] = GrColor::sony_SLog3_to_Linear(mData[1]);
	mData[2] = GrColor::sony_SLog3_to_Linear(mData[2]);
}



void GrRGB::sonyLinearToSLog2() noexcept {
	
	mData[0] = GrColor::sony_Linear_to_SLog2(mData[0]);
	mData[1] = GrColor::sony_Linear_to_SLog2(mData[1]);
	mData[2] = GrColor::sony_Linear_to_SLog2(mData[2]);
}



void GrRGB::sonyLinearToSLog3() noexcept {
	
	mData[0] = GrColor::sony_Linear_to_SLog3(mData[0]);
	mData[1] = GrColor::sony_Linear_to_SLog3(mData[1]);
	mData[2] = GrColor::sony_Linear_to_SLog3(mData[2]);
}



void GrRGB::transform(const GrMat3f &matrix) noexcept {

	matrix.transform3(mData, mData);
}



void GrRGB::transform(const GrMat3f &matrix, GrRGB &outRGB) const noexcept {

	matrix.transform3(mData, outRGB.mData);
}



void GrRGB::transform(const GrMat3f &matrix, GrCIEXYZ &outXYZ) const noexcept {
	
	matrix.transform3(mData, outXYZ.dataPtr());
}



void GrRGB::transform(const GrMat3f &matrix, r32_t *outValues) const noexcept {
	
	matrix.transform3(mData, outValues);
}



GrRGB GrRGB::blend(const GrRGB &rgb, r32_t blend) noexcept {

    blend = Gr::clampReal32(blend);
    return rgb * blend + *this * (1.0f - blend);
}
    


void GrRGB::setBlend(const GrRGB &rgb, r32_t blend) noexcept {

	r32_t f2 = Gr::clampReal32(blend);
	r32_t f1 = 1.0f - f2;
	mData[0] = mData[0] * f1 + rgb.mData[0] * f2;
	mData[1] = mData[1] * f1 + rgb.mData[1] * f2;
	mData[2] = mData[2] * f1 + rgb.mData[2] * f2;
}



void GrRGB::setBlend(const GrRGB &a, const GrRGB &b, r32_t blend) noexcept {
	
	r32_t f2 = Gr::clampReal32(blend);
	r32_t f1 = 1.0f - f2;
	mData[0] = a.mData[0] * f1 + b.mData[0] * f2;
	mData[1] = a.mData[1] * f1 + b.mData[1] * f2;
	mData[2] = a.mData[2] * f1 + b.mData[2] * f2;
}



void GrRGB::setBlend(const GrRGB &a, const GrRGB &b, const GrRGB &c, r32_t t) noexcept {

	t = Gr::clampReal32(t);
	t >= 0.5f ? setBlend(b, c, t * 2 - 1) : setBlend(a, b, t * 2);
}



void GrRGB::setBlendWhite(r32_t blend) noexcept {

	r32_t f2 = Gr::clampReal32(blend);
	r32_t f1 = 1.0f - f2;
	mData[0] = mData[0] * f1 + f2;
	mData[1] = mData[1] * f1 + f2;
	mData[2] = mData[2] * f1 + f2;
}



void GrRGB::setBlendBlack(r32_t blend) noexcept {

	r32_t f = 1.0f - Gr::clampReal32(blend);
	mData[0] *= f;
	mData[1] *= f;
	mData[2] *= f;
}



void GrRGB::scale(r32_t scale) noexcept {
    
    mData[0] *= scale;
    mData[1] *= scale;
    mData[2] *= scale;
}



void GrRGB::scaleValue(r32_t scale) noexcept {
	
	GrHSV hsv(*this);
	hsv.mData[2] *= scale;
	set(hsv);
}



void GrRGB::applyCDL(const GrCDL &cdl) noexcept {

	GrCDL_RGB cdlRGB;
	cdl.buildCDL_RGB(cdlRGB);
	applyCDL(cdlRGB);
}



void GrRGB::applyCDL(const GrCDL_RGB &cdlRGB) noexcept {

	mData[0] = (powf(mData[0], cdlRGB.mGammaRGB.mData[0]) - cdlRGB.mShift1RGB.mData[0]) * cdlRGB.mGainRGB.mData[0] + cdlRGB.mShift2RGB.mData[0];
	
	mData[1] = (powf(mData[1], cdlRGB.mGammaRGB.mData[1]) - cdlRGB.mShift1RGB.mData[1]) * cdlRGB.mGainRGB.mData[1] + cdlRGB.mShift2RGB.mData[1];
	
	mData[2] = (powf(mData[2], cdlRGB.mGammaRGB.mData[2]) - cdlRGB.mShift1RGB.mData[2]) * cdlRGB.mGainRGB.mData[2] + cdlRGB.mShift2RGB.mData[2];
}



void GrRGB::applyRGBLUT(const GrLUT1 &redLUT, const GrLUT1 &greenLUT, const GrLUT1 &blueLUT) noexcept {

	mData[0] = redLUT.lookUp(mData[0]);
	mData[1] = greenLUT.lookUp(mData[1]);
	mData[2] = blueLUT.lookUp(mData[2]);
}



GrRGBCombineFunction GrRGB::rgbCombineFunction(GrColorCombine combineMode) noexcept {
	
	switch (combineMode) {
		case GrColorCombine::Normal: return GrRGB::combineNormal;
		case GrColorCombine::Add: return GrRGB::combineAdd;
		case GrColorCombine::Subtract: return GrRGB::combineSubtract;
		case GrColorCombine::Multiply: return GrRGB::combineMultiply;
		case GrColorCombine::Screen: return GrRGB::combineScreen;
		case GrColorCombine::Overlay: return GrRGB::combineOverlay;
		case GrColorCombine::SoftLight: return GrRGB::combineSoftLight;
		case GrColorCombine::HardLight: return GrRGB::combineHardLight;
		case GrColorCombine::Hue: return GrRGB::combineHue;
		case GrColorCombine::Color: return GrRGB::combineColor;
		case GrColorCombine::Luminosity: return GrRGB::combineLuminosity;
	}
	
	return combineNormal;
}



void GrRGB::combineNormal(GrRGB &a, const GrRGB &b) noexcept {

	a.mData[0] = b.mData[0];
	a.mData[1] = b.mData[1];
	a.mData[2] = b.mData[2];
}



void GrRGB::combineAdd(GrRGB &a, const GrRGB &b) noexcept {

	a.mData[0] += b.mData[0];
	a.mData[1] += b.mData[1];
	a.mData[2] += b.mData[2];
}



void GrRGB::combineSubtract(GrRGB &a, const GrRGB &b) noexcept {

	a.mData[0] -= b.mData[0];
	a.mData[1] -= b.mData[1];
	a.mData[2] -= b.mData[2];
}



void GrRGB::combineMultiply(GrRGB &a, const GrRGB &b) noexcept {
	
	a.mData[0] *= b.mData[0];
	a.mData[1] *= b.mData[1];
	a.mData[2] *= b.mData[2];
}



void GrRGB::combineScreen(GrRGB &a, const GrRGB &b) noexcept {
	
	a.mData[0] = GrColor::combineScreen(a.mData[0], b.mData[0]);
	a.mData[1] = GrColor::combineScreen(a.mData[1], b.mData[1]);
	a.mData[2] = GrColor::combineScreen(a.mData[2], b.mData[2]);
}



void GrRGB::combineOverlay(GrRGB &a, const GrRGB &b) noexcept {
	
	a.mData[0] = GrColor::combineOverlay(a.mData[0], b.mData[0]);
	a.mData[1] = GrColor::combineOverlay(a.mData[1], b.mData[1]);
	a.mData[2] = GrColor::combineOverlay(a.mData[2], b.mData[2]);
}



void GrRGB::combineSoftLight(GrRGB &a, const GrRGB &b) noexcept {
	
	a.mData[0] = GrColor::combineSoftLight(a.mData[0], b.mData[0]);
	a.mData[1] = GrColor::combineSoftLight(a.mData[1], b.mData[1]);
	a.mData[2] = GrColor::combineSoftLight(a.mData[2], b.mData[2]);
}



void GrRGB::combineHardLight(GrRGB &a, const GrRGB &b) noexcept {
	
	a.mData[0] = GrColor::combineHardLight(a.mData[0], b.mData[0]);
	a.mData[1] = GrColor::combineHardLight(a.mData[1], b.mData[1]);
	a.mData[2] = GrColor::combineHardLight(a.mData[2], b.mData[2]);
}



void GrRGB::combineHue(GrRGB &a, const GrRGB &b) noexcept {
	
	GrHSV hvsA(a);
	GrHSV hsvB(b);
	hvsA.mData[0] = hsvB.mData[0];
	a.set(hvsA);
}



void GrRGB::combineColor(GrRGB &a, const GrRGB &b) noexcept {

	GrHSV hvsA(a);
	GrHSV hsvB(b);
	hvsA.mData[0] = hsvB.mData[0];
	hvsA.mData[1] = hsvB.mData[1];
	a.set(hvsA);
}



void GrRGB::combineLuminosity(GrRGB &a, const GrRGB &b) noexcept {
	
	GrHSV hvsA(a);
	GrHSV hsvB(b);
	hvsA.mData[2] = hsvB.mData[2];
	a.set(hvsA);
}



/**
 *  @brief Get an NSColor representation of the color.
 *
 *  @return An NSColor object. The caller must release this object after use.
 */

NSColor *GrRGB::createNSColor(r32_t alpha) const noexcept {

	return [NSColor colorWithCalibratedRed:mData[0] green:mData[1] blue:mData[2] alpha:alpha];
}



/**
 *  @brief Get an NSColor representation of the color in the sRGB color space.
 *
 *  @return An NSColor object. The caller must release this object after use.
 */

NSColor *GrRGB::createNSColor_sRGB(r32_t alpha) const noexcept {

	CGFloat components[4] = { mData[0], mData[1], mData[2], alpha };
	return [NSColor colorWithColorSpace:[NSColorSpace sRGBColorSpace] components:components count:4];
}



CGColorRef GrRGB::createCGColor(r32_t alpha) const noexcept {

	CGFloat colorComp[4] = { mData[0], mData[1], mData[2], alpha };
	return CGColorCreate(GrApp::deviceRGBColorSpace(), colorComp);
}



void GrRGB::readFromMem(const r32_t *ptr) noexcept {
	
	if (ptr) {
		mData[0] = ptr[0];
		mData[1] = ptr[1];
		mData[2] = ptr[2];
	}
}



void GrRGB::writeToMem(r32_t *ptr) const noexcept {
	
	if (ptr) {
		ptr[0] = mData[0];
		ptr[1] = mData[1];
		ptr[2] = mData[2];
	}
}



void GrRGB::writeToMemUInt8(u8_t *ptr) const noexcept {

	ptr[0] = Gr::real32ToUInt8(mData[0]);
	ptr[1] = Gr::real32ToUInt8(mData[1]);
	ptr[2] = Gr::real32ToUInt8(mData[2]);
}



void GrRGB::writeToMemUInt16(u16_t *ptr) const noexcept {
	
	ptr[0] = Gr::real32ToUInt16(mData[0]);
	ptr[1] = Gr::real32ToUInt16(mData[1]);
	ptr[2] = Gr::real32ToUInt16(mData[2]);
}



GrRGB GrRGB::uiTextColor(bool enabled) const noexcept {
	
	GrRGB color = isDark() ? GrRGB::gWhite : GrRGB::gBlack;
	color.setBlend(*this, enabled ? 0.3f : 0.8f);
	return color;
}



GrRGB GrRGB::statusColor(bool selected, bool highlighted, const GrRGB &bgColor, const GrRGB &fgColor) noexcept{

	GrRGB color = bgColor;
	
	if (highlighted) {
		color.setBlend(fgColor, 0.5f);
		return color;
	}
	
	if (selected)
		color = fgColor;
	
	return color;
}


/*
 *  GrRGBRamp
 *
 ********************************************************************************/


GrRGBRamp::GrRGBRamp() {
}



void GrRGBRamp::dedaultLocationRamp() noexcept {

    // Todo:!!!!
    
    addSpot(GrRGB(229, 199, 79, 255));
    addSpot(GrRGB(205, 95, 85, 255));
    addSpot(GrRGB(37, 61, 167, 255));
    addSpot(GrRGB(28, 130, 145, 255));
}



bool GrRGBRamp::spotColorAtIndex(i32_t index, GrRGB &outColor) const noexcept {

    if (index >= 0 && index < mSpotCount) {
        outColor = mSpotsColors[index];
        return true;
    }
    else {
        return false;
    }
}



void GrRGBRamp::addSpot(const GrRGB &color) noexcept {

    if (mSpotCount < MAX_SPOT_COUNT) {
        mSpotsColors[mSpotCount] = color;
        mSpotCount++;
    }
}



void GrRGBRamp::setSpotColorAtIndex(i32_t index, const GrRGB &color) noexcept {

    if (index >= 0 && index < mSpotCount) {
        mSpotsColors[index] = color;
    }
}



void GrRGBRamp::lookUp(r32_t t, GrRGB &outColor) const noexcept {

    if (mSpotCount == 1) {
        outColor = mSpotsColors[0];
    }
    else if (mSpotCount > 1) {
        
        i32_t n = mSpotCount;
        i32_t m = n - 1;
        r32_t d = t;

        if (d <= 0.0f) {
            outColor = mSpotsColors[0];
            return;
        }
        else if (d >= 1.0f) {
            outColor = mSpotsColors[mSpotCount - 1];
            return;
        }

        i32_t i = static_cast<i32_t>(d * m);
        if (i > m) {
            i = m;
        }
        
        i32_t j = i + 1;
        if (j > m) {
            j = m;
        }
          
        r32_t b = (d * m) - i;
        outColor.setBlend(mSpotsColors[i], mSpotsColors[j], b);
    }
}



void GrRGBRamp::lookUp(r32_t t, r32_t *outValues) const noexcept {

    if (outValues != nullptr) {
        GrRGB rgb;
        lookUp(t, rgb);
        outValues[0] = rgb.mData[0];
        outValues[1] = rgb.mData[1];
        outValues[2] = rgb.mData[2];
    }
}



void GrRGBRamp::lookUpRing(r32_t t, GrRGB &outColor) const noexcept {
    
    r32_t d = fmod(t, 1.0f);
    i32_t n = mSpotCount;
    
    if (d < 0.0f) {
        d += 1.0f;
    }
    
    i32_t i = static_cast<i32_t>(d * n);
    if (i >= n) {
        i -= n;
    }

    i32_t j = i + 1;
    if (j >= n) {
        j -= n;
    }
    
    r32_t b = (d * n) - i;
    outColor.setBlend(mSpotsColors[i], mSpotsColors[j], b);
}



void GrRGBRamp::lookUpRing(r32_t t, r32_t *outValues) const noexcept {

    if (outValues != nullptr) {
        GrRGB rgb;
        lookUpRing(t, rgb);
        outValues[0] = rgb.mData[0];
        outValues[1] = rgb.mData[1];
        outValues[2] = rgb.mData[2];
    }
}
