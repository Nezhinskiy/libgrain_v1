//
//  GrBezierValueCurve.h
//  GrLib
//
//  Created by Roald Christesen on 18.09.19.
//  Copyright (c) 2019 Roald Christesen. All rights reserved.
//

/**
 *  @brief Class for building value curves with bezier segments.
 *
 */


#ifndef __GrBezierValueCurve_h__
#define __GrBezierValueCurve_h__

#include "Gr.h"
#include "GrVec2.h"
#include "GrRect.h"
#include "GrRefOb.h"
#include "GrBezier.h"
#include "GrRGB.h"



class GrBezierValueCurve;
class GrWeightedSamples;
class GrFile;



/**
 *  @brief A single point on a GrBezierValueCurve
 *
 */
class GrBezierValueCurvePoint : public GrOb {

friend class GrBezier;
friend class GrBezierValueCurve;
friend class GrViewport;

public:
	enum Status {
		None = 0x0,
		Selected = 0x1 << 0,
		Undeletable = 0x1 << 1,
		FixedX = 0x1 << 2,
		FixedY = 0x1 << 3,
		DecayBegin = 0x1 << 4,
		
		Fixed = FixedX | FixedY,
		FixedEnd = FixedX | Undeletable
	};
	
	enum class Part {
		None,
		Point,
		Left,
		Right
	};

protected:
    GrBezierValueCurve *mBezierValueCurve = nullptr;

	GrVec2d mPos = { 0.0, 0.0 };				// Coordinate
	GrVec2d mLeft = { 0.0, 0.0 };				// Left control point relative to mPos
	GrVec2d mRight = { 0.0, 0.0 };				// Right control point relative to mPos
	GrVec2d mLeftPos = { 0.0, 0.0 };			// Left control point absolute coordinate
	GrVec2d mRightPos = { 0.0, 0.0 };			// Right control point absolute coordinate
	GrVec2d mUsedLeftPos = { 0.0, 0.0 };		// Limited left control point, absolute coordinate
	GrVec2d mUsedRightPos = { 0.0, 0.0 };		// Limited right control point, absolute coordinate

	GrBezier::PointType mPointType = GrBezier::PointType::Linear;
	Status mStatus = Status::None;
	
	GrVec2d mRememberedPos;
	Status mRememberedStatus;
	

public:
    GrBezierValueCurvePoint() noexcept : GrOb() {
        mBezierValueCurve = nullptr;
        mPointType = GrBezier::PointType::Linear;
        mStatus = Status::None;
    }

    virtual const char *className() const noexcept override { return "GrBezierValueCurvePoint"; }

    virtual void print(FILE *stream = stdout) const override {
        fprintf(stream, "%s\n", className());
        fprintf(stream, "  mPos: %f, %f\n", mPos.mX, mPos.mY);
        fprintf(stream, "  mPointType: %d\n", mPointType);
        fprintf(stream, "  mStatus: %d\n", mStatus);
    };

    static void _memFunc(void *mem, GrMemAllocMode mode) {
        if (mode == GrMemAllocMode::Init) {
            new (mem)GrBezierValueCurvePoint();
        }
        else if (mode == GrMemAllocMode::Clean) {
        }
    }
    
    
    
	GrVec2d pos() const noexcept { return mPos; }
	GrVec2d left() const noexcept { return mLeft; }
	GrVec2d right() const noexcept { return mRight; }
	GrVec2d leftPos() const noexcept { return mLeftPos; }
	GrVec2d rightPos() const noexcept { return mRightPos; }
	GrVec2d usedLeftPos() const noexcept { return mUsedLeftPos; }
	GrVec2d usedRightPos() const noexcept { return mUsedRightPos; }
	GrBezier::PointType pointType() const noexcept { return mPointType; }
	Status status() const noexcept { return mStatus; }
	r64_t leftDistance() const noexcept;
	r64_t rightDistance() const noexcept;

	bool isStatus(Status mask, Status status) const noexcept { return (mStatus & mask) == status; }
	bool isSelected() const noexcept { return mStatus & Status::Selected; }
	bool isDeleteable() const noexcept { return !(mStatus & Status::Undeletable); }
	bool isXFixed() const noexcept { return mStatus & Status::FixedX; }
	bool isYFixed() const noexcept { return mStatus & Status::FixedY; }
	bool isDecayBegin() const noexcept { return mStatus & Status::DecayBegin; }

    bool hasVisibleControlPoints() const noexcept;
    bool hasLeftControl() const noexcept;
    bool hasRightControl() const noexcept;
    bool usesLeftControl() const noexcept;
    bool usesRightControl() const noexcept;
	
    bool isSmooth() const noexcept;
	
	bool setPointType(GrBezier::PointType pointType) noexcept;
	bool changeStatus(Status status, bool flag) noexcept;
	bool select() noexcept { return changeStatus(Status::Selected, true); }
	bool deselect() noexcept { return changeStatus(Status::Selected, false); }
	void invertSelection() noexcept;
	bool setUndeletable(bool flag) noexcept { return changeStatus(Status::Undeletable, true); }
	bool setFixed(bool hFlag, bool vFlag) noexcept;
	bool setHorizontalFixed(bool flag) noexcept { return changeStatus(Status::FixedX, flag); }
	bool setVerticalFixed(bool flag) noexcept { return changeStatus(Status::FixedX, flag); }
	
	void setPos(const GrVec2d &pos) noexcept;
    void setX(r64_t x) noexcept;
    void setY(r64_t y) noexcept;

    void clampX(const r64_t min, const r64_t max) noexcept;
    void clampY(const r64_t min, const r64_t max) noexcept;

	void curveMustUpdate() const noexcept;
	
	void remember() noexcept;
	void backToRememberedStatus() noexcept;
	void startMouseAction(GrBezierValueCurvePoint::Part part, const GrViewport &viewport) noexcept;

	Part hit(const GrViewport &viewport, const GrVec2d &pos, r64_t &minDistance) const noexcept;
	
	i32_t compare(const GrBezierValueCurvePoint *point) const noexcept;
	
	void saveData(GrFile *file, i32_t fractionalDigits = 2);
    
    virtual gr_err_t fileReaderSetValue(GrFileReader *reader) noexcept override;
};



class GrBezierValueCurve : public GrRefOb {

public:
	
	enum {
		ERR_TO_FEW_POINTS = Gr::ERR_SPECIFIC,
		ERR_START_INDEX_OUT_OG_RANGE,
		ERR_END_INDEX_OUT_OG_RANGE,
		ERR_INVALID_WIDTH
	};

	enum class Mode {
		Standard = 0,
		Envelope,
		Filter
	};
	
	
protected:
	std::vector<GrBezierValueCurvePoint> mPoints;
	GrWeightedSamples *mWeightedSamples = nullptr;
    
    i32_t mDefaultResolution = 1000;
    
	Mode mMode = Mode::Standard;
	r64_t mLimitMinX = 0.0;
	r64_t mLimitMaxX = 1000.0;
	r64_t mLimitMinY = -1000.0;
	r64_t mLimitMaxY = 1000.0;
	
	i32_t mFractionalDigits = 6;
	
	bool _mMustSort = false;
	bool _mMustUpdate = true;
	i32_t _mModificationCount = 0;
	
	i32_t _mWeightedSamplesModificationCount = 0;
	i32_t _mWeightedSamplesResolution = -1;
	i32_t _mWeightedSamplesStartPointIndex = -1;
    i32_t _mWeightedSamplesEndPointIndex = -1;
    i32_t _mReadDecayPointIndex = -1;

	
public:
	GrBezierValueCurve() noexcept;
	GrBezierValueCurve(const GrBezierValueCurve &bezierValueCurve) noexcept;
	~GrBezierValueCurve() noexcept;
    

    virtual const char *className() const noexcept override { return "GrBezierValueCurve"; }
    
    bool isValid() const noexcept;
	
    i32_t defaultResolution() noexcept { return mDefaultResolution; }
    void setDefaultResolution(i32_t resolution) noexcept { mDefaultResolution = resolution < 2 ? 2 : resolution; }

    i32_t length() const noexcept { return (i32_t)mPoints.size(); }
    i32_t lastPointIndex() const noexcept { return (i32_t)mPoints.size() - 1; }
	bool hasPoints() const noexcept { return length() > 0; }

	i32_t selectedPointsCount() const noexcept;
	i32_t modificationCount() const noexcept { return _mModificationCount; }

    i32_t decayPointIndex() const noexcept;
    GrBezierValueCurvePoint *decayPoint() noexcept { return pointAtIndex(decayPointIndex()); };

	void rangeY(r64_t &outMinY, r64_t &outMaxY) const noexcept;
    const GrRectd boundingBox(bool selectedOnly) const noexcept;
		
    std::vector<GrBezierValueCurvePoint> points() noexcept { return mPoints; }
	GrBezierValueCurvePoint *pointAtIndex(i32_t index) noexcept;
    const GrBezierValueCurvePoint *immutablePointAtIndex(i32_t index) const noexcept;
    GrBezierValueCurvePoint *firstPoint() noexcept { return pointAtIndex(0); }
    const GrBezierValueCurvePoint *immutableFirstPoint() const noexcept { return immutablePointAtIndex(0); }
    GrBezierValueCurvePoint *lastPoint() noexcept { return pointAtIndex((i32_t)mPoints.size() - 1); }
    const GrBezierValueCurvePoint *immutableLastPoint() const noexcept { return immutablePointAtIndex((i32_t)mPoints.size() - 1); }

    GrBezierValueCurvePoint *firstSelectedPoint() noexcept;
	GrBezierValueCurvePoint *decayBeginPoint() noexcept;


    Mode mode() const noexcept { return mMode; }
	void setMode(Mode mode) noexcept { mMode = mode; }
	
	
	void setLimits(r64_t minX, r64_t maxX, r64_t minY, r64_t maxY) noexcept;
	i32_t decayBeginIndex() const noexcept;
	void setDecayBeginIndex(i32_t decayBeginIndex) noexcept;

		
	bool setTypeOfSelectedPoints(GrBezier::PointType pointType) noexcept;
	bool horizontalCenterSelectedPoints() noexcept;
	bool verticalCenterSelectedPoints() noexcept;
	bool alignSelectedPoints(GrAlignment align) noexcept;

	void selectAllPoints() noexcept;
	void deselectAllPoints() noexcept;
    void selectPointsInRect(const GrRectd &rect) noexcept;
    
    GrBezierValueCurvePoint *addPoint() noexcept;
	GrBezierValueCurvePoint *addPoint(r64_t x, r64_t y, r64_t lx, r64_t ly, r64_t rx, r64_t ry, GrBezier::PointType pointType, GrBezierValueCurvePoint::Status status = GrBezierValueCurvePoint::Status::None) noexcept;
	bool removePoint(i32_t index) noexcept;
	i32_t removeSelectedPoints() noexcept;
    void removeAllPoints() noexcept { mPoints.clear(); }
	void clear() noexcept;
	void flipVertical() noexcept;

	bool split(i32_t segmentIndex, r32_t t, bool select = false) noexcept;

	void rememberAllPoints() noexcept;
	bool moveRememberedSelectedPoints(const GrVec2d &delta) noexcept;

	void mustSort() noexcept;
	void mustUpdate() noexcept;
		
    r32_t lookUp(r32_t t) noexcept { return lookUp(t, mDefaultResolution); }
	r32_t lookUp(r32_t t, i32_t resolution) noexcept;
	bool fillLUT(GrLUT1 *lut) noexcept;
	bool fillEnvelopeAttackLUT(GrLUT1 *lut) noexcept;
	bool fillEnvelopeDecayLUT(GrLUT1 *lut) noexcept;
	gr_err_t fillBuffer(i32_t startIndex, i32_t endIndex, r32_t *buffer, i32_t length) noexcept;

	bool _updateWeightedSamples(i32_t resolution) noexcept;
	bool _updateWeightedSamples(i32_t startPointIndex, i32_t endPointIndex, i32_t resolution) noexcept;
	gr_err_t _updateLUT(GrLUT1 *lut) noexcept;
	gr_err_t _updateLUT(GrLUT1 *lut, i32_t startPointIndex, i32_t endPointIndex) noexcept;

		
	void _sortPoints() noexcept;
    static bool sortPointsCompareFunction(const GrBezierValueCurvePoint &a, const GrBezierValueCurvePoint &b);
	bool _update() noexcept;
		
		
	void setViewportToFit(GrViewport &viewport, bool fitAllFlag) noexcept;
		
	void saveData(GrFile *file);
	void readData(GrFile *file);
    
    virtual gr_err_t fileReaderSetValue(GrFileReader *reader) noexcept override;
    virtual gr_err_t fileReaderNewObject(GrFileReader *reader) noexcept override;
};



class GrBezierValueCurveDrawSettings {
		
	friend class GrViewport;

public:
	enum {
		POINT_COLOR_COUNT = 6
	};
		
protected:
	bool mEnabled = false;
	bool mShowKeyboard = false;
		
	r32_t mAlpha = 1;
	r32_t mFillAlpha = 0;
	r32_t mPointAlpha = 0.8f;
	GrRGB mStrokeColor;
	GrRGB mPointColors[POINT_COLOR_COUNT];
	r32_t mStrokeWidth = 1.4f;
	r32_t mPointRadius = 3;
	r32_t mActivePointRadius = 6;
	r32_t mControlRadius = 4;

public:
	GrBezierValueCurveDrawSettings() noexcept;
		
		
	void enable() noexcept { mEnabled = true; }
	void disable() noexcept { mEnabled = false; }
	bool isEnabled() const noexcept { return mEnabled; }
		
	bool shouldShowKeyboard() const noexcept { return mShowKeyboard; }

	r32_t alpha() const noexcept { return mAlpha; }
	r32_t fillAlpha() const noexcept { return mFillAlpha; }
	r32_t pointAlpha() const noexcept { return mPointAlpha; }
	GrRGB strokeColor() const noexcept { return mStrokeColor; }
	GrRGB pointColor(GrBezierValueCurvePoint *point) const noexcept;
	r32_t strokeWidth() const noexcept { return mStrokeWidth; }

	void setShowKeyboard(bool showKeyboard) noexcept { mShowKeyboard = showKeyboard; }
	void setAlpha(r32_t alpha) noexcept { mAlpha = alpha; }
	void setFillAlpha(r32_t fillAlpha) noexcept { mFillAlpha = fillAlpha; }
	void setPointAlpha(r32_t pointAlpha) noexcept { mPointAlpha = pointAlpha; }
	void setStrokeColor(GrRGB &strokeColor) noexcept;
	void setPointColor(GrRGB &strokeColor) noexcept { mStrokeColor = strokeColor; }
	void setStrokeWidth(r32_t strokeWidth) noexcept { mStrokeWidth = strokeWidth; }
};



#endif
