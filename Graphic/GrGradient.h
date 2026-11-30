//
//  GrGradient.h
//  GrLib
//
//  Created by Roald Christesen on 18.01.13.
//

#ifndef __GrGradient_h__
#define __GrGradient_h__

#include "Gr.h"
#include "GrRefOb.h"
#include "GrString.h"
#include "GrColor.h"
#include "GrHSV.h"
#include "GrRGB.h"
#include "GrRGBA.h"
#include "GrRect.h"



class GrRGBLUT1;
class GrGraphicContext;



/**
 *  @brief A gradient stop.
 *
 *  Gradient stops are utilized in the GrGradient class to specify colors and their corresponding positions within a gradient.
 */
class GrGradientStop {

	friend class GrGradient;

protected:
	r32_t mPos = 0.0f;
	GrRGBA mColor = { 0.0f, 0.0f, 0.0f, 1.0f };
	r32_t mCoef = 1.3f;
	i16_t mStepCount = 0;
	bool mSelected = 0;
	r32_t mRememberedPos;

public:
	GrGradientStop() noexcept;
    GrGradientStop(r32_t pos, const GrRGB &color) noexcept;
	GrGradientStop(r32_t pos, const GrRGBA &color) noexcept;
	~GrGradientStop() noexcept {}
    
    static void _memFunc(void *mem, GrMemAllocMode mode) {
        if (mode == GrMemAllocMode::Init) {
            new (mem)GrGradientStop();
        }
        else if (mode == GrMemAllocMode::Clean) {
        }
    }
    
    virtual void print(FILE *stream = stdout) const {
        fprintf(stream, "GrGradientStop pos: %f, color: %f, %f, %f, %f\n", mPos, mColor.mData[0], mColor.mData[1], mColor.mData[2], mColor.mAlpha);
    }

    void init() noexcept {
		mColor.black();
		mCoef = 1.3f;
		mStepCount = 0;
		mSelected = false;
	}
    
	r32_t pos() const noexcept { return mPos; }
	void color(GrRGBA &outColor) const noexcept { outColor = mColor; }
	bool isSelected() const noexcept { return mSelected; }
	r32_t coef() const noexcept { return mCoef; }
	i16_t stepCount() const noexcept { return mStepCount; }
	r32_t rememberedPos() const noexcept { return mRememberedPos; }

	bool setPos(r32_t pos) noexcept {
		if (pos != mPos) {
			mPos = pos;
			return true;
		}
		return false;
	}
 
	bool setColor(const GrRGB &rgb) noexcept {
		if (rgb != mColor) {
			mColor.set(rgb, 1.0f);
			return true;
		}
		return false;
	}

	bool setCoef(r32_t coef) noexcept {
		if (coef != mCoef) {
			mCoef = coef;
			return true;
		}
		return false;
	}

	bool setStepCount(i16_t stepCount) noexcept {
		if (stepCount != mStepCount) {
			mStepCount = stepCount;
			return true;
		}
		return false;
	}

	void select() noexcept { mSelected = true; }
	void deselect() noexcept { mSelected = false; }
	void toggleSelection() noexcept { mSelected = !mSelected; }

	void remember() noexcept { mRememberedPos = mPos; }

	
private:
	static bool _sortCompare(GrGradientStop &a, const GrGradientStop &b) {
		r32_t d = a.mPos - b.mPos;
		return d > 0 ? 1 : d < 0 ? -1 : 0;
	}
};



/**
 *  @brief Color gradient.
 *
 *  Color gradients are versatile tools in computer programs, allowing designers, developers, and
 *  artists to create visually engaging and dynamic content. They serve to enhance aesthetics,
 *  improve user experience, and convey information effectively. Gradients are an essential element
 *  of modern graphic design and are used in a wide range of applications, from web design to
 *  digital art and beyond.
 */
class GrGradient : public GrRefOb {

	friend class GrGradientStop;

public:
	enum {
		ERR_NS_GRADIENT_CREATION_FAILED = Gr::ERR_SPECIFIC
	};

	
protected:

	std::vector<GrGradientStop> mStops;     //!< An array of gradient stops.
	bool mMustSort = false;                 //!< Indicates, if stops must be sorted befor usage.

	i32_t mLUTResolution = 512;             //!< Number of color samples for representing the gradient as a lookup table (LUT).
	bool mLUTMustUpdate = false;            //!< Indicates, if LUT must be updated before usage.
	GrRGBLUT1 *mLUT = nullptr;              //!< The LUT, will be created, as soon it is needed.

	CGGradientRef mCGGradient = nullptr;    //!< CoreGraphics representation for internal use.
	i32_t mCGResolution = 20;               //!< Define resolution for smoothing, when using CoreGraphics.
	bool mCGGradientMustUpdate;             //!< Indicates, that CoreGraphics representation must be updated.


public:
	GrGradient() noexcept;
	GrGradient(const GrGradient *gradient) noexcept;
	~GrGradient() noexcept;
	
	virtual const char *className() const noexcept override { return "GrGradient"; }

    virtual void print(FILE *stream = stdout) const override {
        fprintf(stream, "%s\n",  className());
        fprintf(stream, "  stopCount: %d\n", stopCount());
        fprintf(stream, "  mLUTResolution: %d\n", mLUTResolution);
        fprintf(stream, "  mCGResolution: %d\n", mCGResolution);
        i32_t n = Gr::minOfInt32(stopCount(), 16);
        for (i32_t i = 0; i < n; i++) {
            auto stop = immutableStopPtrAtIndex(i);
            fprintf(stream, "  stop %d, pos: %f, color: %f, %f, %f, %f\n", i, stop->mPos, stop->mColor.mData[0], stop->mColor.mData[1], stop->mColor.mData[2], stop->mColor.mAlpha);
        }
    };
    
	void set(const GrGradient *gradient) noexcept;
	void buildKelvinGradient(r32_t k0, r32_t k1, r32_t s, r32_t v, i32_t resolution = 16) noexcept;
	void buildHueGradient(r32_t s, r32_t v, i32_t resolution = 16) noexcept;
	void buildHSVGradient(const GrHSV &hsvA, const GrHSV &hsvB) noexcept;

	bool hasStops() const noexcept { return mStops.size() > 0; }
	bool canAccessStop(i32_t index) const noexcept { return index >= 0 || index < mStops.size(); }

    i32_t stopCount() const noexcept { return (i32_t)mStops.size(); }
    i32_t lastStopIndex() const noexcept { return (i32_t)mStops.size() - 1; }
	i32_t selectedStopCount() const noexcept;

	i32_t firstSelectedStopIndex() const noexcept;
	i32_t lastSelectedStopIndex() const noexcept;
	i32_t selectedStopIndices(i32_t *outFirstIndex, i32_t *outLastIndex) const noexcept;
	
	void selectAllStops() noexcept;
	void deselectAllStops() noexcept;
	void revertStopSelection() noexcept;
	void selectStopEach(i32_t step) noexcept;
	bool smoothSelectedStops() noexcept;
	bool stepSelectedStops(i16_t stepCount) noexcept;
	void removeAllStops() noexcept;
	void removeStop(i32_t index) noexcept;
	void removeSelectedStops() noexcept;

    void addStop(r32_t pos, const GrRGB &rgb) noexcept;
    void addStop(r32_t pos, const GrRGBA &rgba) noexcept;
	void addStop(const GrGradientStop *stop) noexcept;

	GrGradientStop *stopPtrAtIndex(i32_t index) noexcept;
    const GrGradientStop *immutableStopPtrAtIndex(i32_t index) const noexcept;
    GrGradientStop *firstStopPtr() noexcept { return stopPtrAtIndex(0); }
    GrGradientStop *lastStopPtr() noexcept { return stopPtrAtIndex(lastStopIndex()); }

	void colorAtIndex(i32_t index, GrRGBA &outColor) const noexcept;
    void lookUpColor(r32_t pos, GrRGB &outColor) noexcept;
	void lookUpColor(r32_t pos, GrRGBA &outColor) noexcept;
	bool setColorAtIndex(i32_t index, const GrRGB &rgb) noexcept;
	bool setColorAtIndex(i32_t index, const GrHSV &hsv) noexcept;
	
	void rememberSelectedStops() noexcept;
	bool moveSelectedStops(r32_t delta) noexcept;
	bool setColorOfSelectedStops(const GrRGB &rgb) noexcept;
	bool setCoefOfSelectedStops(r32_t coef) noexcept;
	bool setStepCountOfSelectedStops(i16_t stepCount) noexcept;

	void mustUpdate() noexcept;
	bool reset() noexcept;
	bool flip() noexcept;
	bool distribute() noexcept;
	bool stretch() noexcept;

	CGGradientRef cgGradient(GrGraphicContext &gc) noexcept;
	i32_t cgColorCount() noexcept;
	
	void sortStops() noexcept;
	static bool sortCompareFunction(const GrGradientStop &a, const GrGradientStop &b);
	
	GrRGBLUT1 *lutPtr() noexcept { updateLUT(); return mLUT; }
	i32_t lutResolution() const noexcept { return mLUTResolution; }
	void setLUTResolution(i32_t resolution) noexcept;
	bool updateLUT() noexcept;
	bool lutLookUp(r32_t pos, GrRGB &outRGB) noexcept;

	gr_err_t saveDataFile(const GrString &filePath, bool canOverwrite = false) const noexcept;
	gr_err_t setFromDataFile(const GrString &filePath) noexcept;
	
	void draw(GrGraphicContext &gc, const GrVec2d &startPos, const GrVec2d &endPos) noexcept;
	void draw(GrGraphicContext &gc, const GrVec2d &startPos, const GrVec2d &endPos, bool drawBefore, bool drawAfter) noexcept;
	void drawInRect(GrGraphicContext &gc, const GrRectd &rect, GrDirection direction) noexcept;
	void drawInRect(GrGraphicContext &gc, const GrRectd &rect, GrDirection direction, bool drawBefore, bool drawAfter) noexcept;


private:
	void _init() noexcept;
};



#endif  /* __GrGradient_h__ */
