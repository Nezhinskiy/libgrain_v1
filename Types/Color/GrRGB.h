//
//  GrRGB.h
//  GrLib
//
//  Created by Roald Christesen on 23.11.15.
//

/**
 *  @brief RGB Color Description.
 *
 *  An RGB color is defined by its red, green, and blue components. Each of these components has a value within the range
 *  of 0 to 1, representing the intensity of that color channel. By combining different intensities of red, green, and blue,
 *  a wide spectrum of colors can be achieved.
 */

#ifndef __GrRGB_h__
#define __GrRGB_h__

#include "Gr.h"
#include "GrColor.h"


class GrRGB;
class GrHSV;
class GrYUV;
class GrCIEXYZ;
class GrCIExyY;
class GrCDL;
class GrCDL_RGB;
class GrLUT1;


typedef void (*GrRGBCombineFunction)(GrRGB &a, const GrRGB &b);



class GrRGB {

public:
	static GrRGB gBlack;
	static GrRGB gWhite;

public:
	r32_t mData[3] = { 0.0f, 0.0f, 0.0f };
	
public:
	GrRGB() noexcept {}
	GrRGB(r32_t value) noexcept : mData { value, value, value } {}
	GrRGB(r32_t r, r32_t g, r32_t b) noexcept : mData { r, g, b } {}

	GrRGB(i32_t r, i32_t g, i32_t b, i32_t max) noexcept {
		r32_t f = 1.0f / max; mData[0] = f * r; mData[1] = f * g; mData[2] = f * b;
	}

	GrRGB(const GrRGB &rgb, r32_t scale) noexcept {
		mData[0] = rgb.mData[0] * scale; mData[1] = rgb.mData[1] * scale; mData[2] = rgb.mData[2] * scale;
	}

	GrRGB(const GrRGB &a, const GrRGB &b, r32_t blend) noexcept { setBlend(a, b, blend); }
	GrRGB(const GrHSV &hsv) noexcept { set(hsv); }
	GrRGB(const GrYUV &yuv, GrColorSpace yuvColorSpace = GrColorSpace::Rec709) noexcept { set(yuv, yuvColorSpace); }

	GrRGB(const GrCIEXYZ &xyz, GrColorSpace colorSpace, GrColorCalibrationReference calibrationReference) noexcept {
		set(xyz, colorSpace, calibrationReference);
	}

	GrRGB(const GrCIExyY &xyY, GrColorSpace colorSpace, GrColorCalibrationReference calibrationReference) noexcept {
		set(xyY, colorSpace, calibrationReference);
	}

	GrRGB(NSColor *nsColor) noexcept { setByNSsRGB(nsColor); }
	GrRGB(u32_t value) noexcept { set24Bit(value); }
	GrRGB(const char *csv) noexcept { setByCSV(csv); }
	GrRGB(GrGretagMacbethColor index) noexcept;
	GrRGB(GrCrayolaColor index) noexcept;
    
    GrRGB(const GrString &csv) noexcept;

	
	~GrRGB() noexcept {}
	

    // Overloading the << operator.
    friend std::ostream& operator << (std::ostream &os, const GrRGB &rgb) {
        os << rgb.mData[0] << ", " << rgb.mData[1] << ", " << rgb.mData[2];
        return os;
    }



    virtual void print(FILE *stream = stdout) const {
        fprintf(stream, "GrRGB %f, %f, %f\n", mData[0], mData[1], mData[2]);
    }


	// Operator overloading
	
	GrRGB& operator = (r32_t v) { mData[0] = mData[1] = mData[2] = v; return *this; }
	GrRGB& operator = (const GrHSV &v);
	GrRGB& operator = (GrGretagMacbethColor v);
	GrRGB& operator = (GrCrayolaColor v);

    GrRGB& operator = (const GrRGB &v) {
        if (this != &v) {
            mData[0] = v.mData[0];
            mData[1] = v.mData[1];
            mData[2] = v.mData[2];
        }
        return *this;
    }
	
	bool operator == (const GrRGB &v) const {
		return mData[0] == v.mData[0] && mData[1] == v.mData[1] && mData[2] == v.mData[2];
	}

	bool operator != (const GrRGB &v) const {
		return mData[0] != v.mData[0] || mData[1] != v.mData[1] || mData[2] != v.mData[2];
	}
	
    GrRGB operator + (const GrRGB &v) const {
		return GrRGB(mData[0] + v.mData[0], mData[1] + v.mData[1], mData[2] + v.mData[2]);
	}
	
	GrRGB operator + (r32_t v) const { return GrRGB(mData[0] + v, mData[1] + v, mData[2] + v); }

	GrRGB operator - (const GrRGB &v) const {
		return GrRGB(mData[0] - v.mData[0], mData[1] - v.mData[1], mData[2] - v.mData[2]);
	}

	GrRGB operator - (r32_t v) const { return GrRGB(mData[0] - v, mData[1] - v, mData[2] - v); }

	GrRGB operator * (const GrRGB &v) const {
		return GrRGB(mData[0] * v.mData[0], mData[1] * v.mData[1], mData[2] * v.mData[2]);
	}

	GrRGB operator * (r32_t v) const { return GrRGB(mData[0] * v, mData[1] * v, mData[2] * v); }

	GrRGB operator / (const GrRGB &v) const {
		return GrRGB(mData[0] / v.mData[0], mData[1] / v.mData[1], mData[2] / v.mData[2]);
	}
	
	GrRGB operator / (r32_t v) const { return GrRGB(mData[0] / v, mData[1] / v, mData[2] / v); }

	GrRGB& operator += (const GrRGB &v) {
		mData[0] += v.mData[0]; mData[1] += v.mData[1]; mData[2] += v.mData[2];
		return *this;
	}

	GrRGB& operator += (r32_t v) { mData[0] += v; mData[1] += v; mData[2] += v; return *this; }

	GrRGB& operator -= (const GrRGB &v) {
		mData[0] -= v.mData[0]; mData[1] -= v.mData[1]; mData[2] -= v.mData[2];
		return *this;
	}

	GrRGB& operator -= (r32_t v) { mData[0] -= v; mData[1] -= v; mData[2] -= v; return *this; }

	GrRGB& operator *= (const GrRGB &v) {
		mData[0] *= v.mData[0]; mData[1] *= v.mData[1]; mData[2] *= v.mData[2];
		return *this;
	}

	GrRGB& operator *= (r32_t v) { mData[0] *= v; mData[1] *= v; mData[2] *= v; return *this; }

	GrRGB& operator /= (const GrRGB &v) {
		mData[0] /= v.mData[0]; mData[1] /= v.mData[1]; mData[2] /= v.mData[2];
		return *this;
	}


	// Get
	
    virtual bool isInvalid() noexcept { return (mData[0] < 0.0f ||  mData[1] < 0.0f || mData[2] < 0.0f); }

    r32_t red() const noexcept { return mData[0]; }
	r32_t green() const noexcept { return mData[1]; }
	r32_t blue() const noexcept { return mData[2]; }

    u8_t redUInt8() const noexcept { return Gr::real32ToUInt8(mData[0]); }
    u8_t greenUInt8() const noexcept { return Gr::real32ToUInt8(mData[1]); }
    u8_t blueUInt8() const noexcept { return Gr::real32ToUInt8(mData[2]); }
    
	u32_t rgb24Bit() const noexcept;

	void hexString(GrString &outString, bool upperCase = false, bool cStyle = false) const noexcept;

	r32_t lumina(GrColorSpace yuvColorSpace = GrColorSpace::Rec709) const noexcept;
	r32_t lumina601() const noexcept;
	r32_t lumina709() const noexcept;
	
	r32_t hsvValue() const noexcept;
	GrVec2f CIExy(GrColorSpace colorSpace, GrColorCalibrationReference calibrationReference) const noexcept;
	r32_t uvAngle() const noexcept;
	r32_t distance(const GrRGB &rgb) const noexcept;

	GrRGB negative() const noexcept { return GrRGB(1.0f - mData[0], 1.0f - mData[1], 1.0f - mData[2]); }
	
	bool isDark() const noexcept;
	bool isSame(const GrRGB &rgb, r32_t tolerance = 0.0001f) const noexcept;

	
	// Set

    virtual void setInvalid() noexcept { mData[0] = mData[1] = mData[2] = -1; }

    virtual void black() noexcept { mData[0] = mData[1] = mData[2] = 0; }
    virtual void white() noexcept { mData[0] = mData[1] = mData[2] = 0; }

	void setRed(r32_t red) noexcept { mData[0] = red; }
	void setGreen(r32_t green) noexcept { mData[1] = green; }
	void setBlue(r32_t blue) noexcept { mData[2] = blue; }

	void set(r32_t r, r32_t g, r32_t b) noexcept { mData[0] = r; mData[1] = g; mData[2] = b; }
	void set(r32_t value) noexcept { mData[0] = mData[1] = mData[2] = value; };
	void set24Bit(u32_t value) noexcept;
	void setUInt8(u8_t r, u8_t g, u8_t b) noexcept;
	virtual void set(const r32_t *comp) noexcept;
    virtual void set(const r32_t *comp, r32_t scale) noexcept;
	void set(i32_t r, i32_t g, i32_t b, i32_t max) noexcept;
	void setHSV(r32_t h, r32_t s, r32_t v) noexcept;
	void set(const GrHSV &hsv) noexcept;
	void set(const GrYUV &yuv, GrColorSpace yuvColorSpace = GrColorSpace::Rec709) noexcept;
	void setYUV601(const GrYUV &yuv) noexcept;
	void setYUV709(const GrYUV &yuv) noexcept;
	void set(const GrCIEXYZ &xyz, GrColorSpace colorSpace, GrColorCalibrationReference calibrationReference) noexcept;
	void set(const GrCIEXYZ &xyz, const GrMat3f &matrix) noexcept;
	void set(const GrCIExyY &xyY, GrColorSpace colorSpace, GrColorCalibrationReference calibrationReference) noexcept;
	void setByNSsRGB(NSColor *nsColor) noexcept;
	void setHex(i32_t hexValue) noexcept;
	virtual void setByCSV(const char *csv) noexcept;
    virtual void setByCSV(const char *csv, r32_t max) noexcept;
	void setCIExy(const GrVec2f &xy, GrColorSpace colorSpace, GrColorCalibrationReference calibrationReference) noexcept;
	void setSkinColor(GrColorSkinType skinType, r32_t value) noexcept;
	void setKelvin(r32_t temperature) noexcept;
	
	void setPosColor(const GrVec3d &pos) noexcept; // Todo: Rename!
	void setByPosOnCircle(r32_t angle, r32_t distance) noexcept;

	
	// Randomize

	void random() noexcept;
    void random(r32_t min, r32_t max) noexcept;
	void randomGrey() noexcept;
    void randomGrey(r32_t min, r32_t max) noexcept;
	void randomHSV(r32_t minH, r32_t maxH, r32_t minS, r32_t maxS, r32_t minV, r32_t maxV) noexcept;

	
	// Modify

	void normalize() noexcept;

	void clamp() noexcept;
	void clamp(r32_t max) noexcept;
	void clamp(r32_t min, r32_t max) noexcept;
	void clamp(const GrRGB &min, const GrRGB &max) noexcept;
	void clampMin(const GrRGB &min) noexcept;
	void clampMax(const GrRGB &max) noexcept;
	
	void invert() noexcept;
	void rotateHue(r32_t angle) noexcept;


	// Gamma etc.

	void applyPow(r32_t e) noexcept;

	void linearTosRGB() noexcept;
	void sRGBTolinear() noexcept;

	void sonySLog2ToLinear() noexcept;
	void sonySLog3ToLinear() noexcept;
	void sonyLinearToSLog2() noexcept;
	void sonyLinearToSLog3() noexcept;
	
	
	// Transform

	void transform(const GrMat3f &matrix) noexcept;
	void transform(const GrMat3f &matrix, GrRGB &outRGB) const noexcept;
	void transform(const GrMat3f &matrix, GrCIEXYZ &outXYZ) const noexcept;
	void transform(const GrMat3f &matrix, r32_t *outValues) const noexcept;


	// Blend

    GrRGB blend(const GrRGB &rgb, r32_t blend) noexcept;
	void setBlend(const GrRGB &rgb, r32_t blend) noexcept;
	void setBlend(const GrRGB &a, const GrRGB &b, r32_t blend) noexcept;
	void setBlend(const GrRGB &a, const GrRGB &b, const GrRGB &c, r32_t blend) noexcept;
	void setBlendWhite(r32_t blend) noexcept;
	void setBlendBlack(r32_t blend) noexcept;
	

	// Modify
	
    virtual void scale(r32_t scale) noexcept;
    
	void scaleValue(r32_t scale) noexcept;

	void applyCDL(const GrCDL &cdl) noexcept;
	void applyCDL(const GrCDL_RGB &cdlRGB) noexcept;
	
	void applyRGBLUT(const GrLUT1 &redLUT, const GrLUT1 &greenLUT, const GrLUT1 &blueLUT) noexcept;

	void swapRedGreen() noexcept { r32_t temp = mData[0]; mData[0] = mData[1]; mData[1] = temp; }
	void swapRedBlue() noexcept { r32_t temp = mData[0]; mData[0] = mData[2]; mData[2] = temp; }
	void swapGreenBlue() noexcept { r32_t temp = mData[1]; mData[1] = mData[2]; mData[2] = temp; }
	void swap(GrRGB &color) noexcept { GrRGB temp = *this; *this = color; color = temp; }

	
	
	// Combine

	static GrRGBCombineFunction rgbCombineFunction(GrColorCombine combineMode) noexcept;

	static void combineNormal(GrRGB &a, const GrRGB &b) noexcept;
	static void combineAdd(GrRGB &a, const GrRGB &b) noexcept;
	static void combineSubtract(GrRGB &a, const GrRGB &b) noexcept;
	static void combineMultiply(GrRGB &a, const GrRGB &b) noexcept;
	static void combineScreen(GrRGB &a, const GrRGB &b) noexcept;
	static void combineOverlay(GrRGB &a, const GrRGB &b) noexcept;
	static void combineSoftLight(GrRGB &a, const GrRGB &b) noexcept;
	static void combineHardLight(GrRGB &a, const GrRGB &b) noexcept;
	static void combineHue(GrRGB &a, const GrRGB &b) noexcept;
	static void combineColor(GrRGB &a, const GrRGB &b) noexcept;
	static void combineLuminosity(GrRGB &a, const GrRGB &b) noexcept;


	// NSColor

	NSColor *createNSColor(r32_t alpha = 1.0f) const noexcept;
	NSColor *createNSColor_sRGB(r32_t alpha = 1.0f) const noexcept;


	// CGColor

	CGColorRef createCGColor(r32_t alpha = 1) const noexcept;


	// Direct to memory conversion

	void readFromMem(const r32_t *ptr) noexcept;
	void writeToMem(r32_t *ptr) const noexcept;
	void writeToMemUInt8(u8_t *ptr) const noexcept;
	void writeToMemUInt16(u16_t *ptr) const noexcept;


	// User interface

	bool isValidUiColor() const noexcept { return mData[0] >= 0; }
	GrRGB uiTextColor(bool enabled) const noexcept;
	static GrRGB statusColor(bool selected, bool highlighted, const GrRGB &bgColor, const GrRGB &fgColor) noexcept;


	//
	
	static void swap(GrRGB &a, GrRGB &b) noexcept {
		GrRGB temp = a;
		a = b;
		b = temp;
	}
};



/**
 *  @brief Fast and easy RGB color ramp with equally distributed color spots.
 *
 *  It can be looked up in different modes.
 */
class GrRGBRamp {
    
    enum {
        MAX_SPOT_COUNT = 17
    };
    
    i32_t mSpotCount = 0;
    GrRGB mSpotsColors[MAX_SPOT_COUNT];
    
public:
    GrRGBRamp();
    
    void dedaultLocationRamp() noexcept;
    
    i32_t spotCount() const noexcept { return mSpotCount; }
    bool spotColorAtIndex(i32_t index, GrRGB &outColor) const noexcept;
    
    void addSpot(const GrRGB &color) noexcept;
    void setSpotCount(i32_t spotCount) noexcept { mSpotCount = spotCount; }
    void setSpotColorAtIndex(i32_t index, const GrRGB &color) noexcept;
    
    void lookUp(r32_t t, GrRGB &outColor) const noexcept;
    void lookUp(r32_t t, r32_t *outValues) const noexcept;
    void lookUpRing(r32_t t, GrRGB &outColor) const noexcept;
    void lookUpRing(r32_t t, r32_t *outValues) const noexcept;
};



#endif  /* __GrRGB_h__ */
