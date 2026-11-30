//
//  GrViewport.h
//  GrLib
//
//  Created by Roald Christesen on 09.04.14.
//

#ifndef __GrViewport_h__
#define __GrViewport_h__

#include "Gr.h"
#include "GrVec2.h"
#include "GrRangeRect.h"
#include "GrComponent.h"
#include "GrBezier.h"
#include "GrBezierValueCurve.h"
#include "GrMenu.h"



class GrViewportRuler {     // TODO:!!! Is it used? Should it be used?

public:
	i32_t mGroup = 0;
	r64_t mPos = 0.0;
	r32_t mAlpha = 1.0f;
	r32_t mSize = 1.0f;
	bool mVertical = true;
	bool mVisible = true;
	
public:
	GrViewportRuler(i32_t group, r64_t pos, r32_t alpha, float size, bool vertical, bool visible) noexcept;
};



class GrViewport : public GrComponent {

public:
	enum class BezierValueCurveDragMode : i16_t {
		Nothing = 0,
		ZoomView,
		Point,
		Select
	};
	
	enum {
		BEZIER_CURVE_MENU_LINEAR = 1,
		BEZIER_CURVE_MENU_CORNER,
		BEZIER_CURVE_MENU_SMOOTH1,
		BEZIER_CURVE_MENU_SMOOTH2,
		BEZIER_CURVE_MENU_RIGHT,
		BEZIER_CURVE_MENU_LEFT,
		BEZIER_CURVE_MENU_DELETE,
		BEZIER_CURVE_MENU_FLIP_VERTICAL,
		BEZIER_CURVE_MENU_ALIGN_TOP,
		BEZIER_CURVE_MENU_ALIGN_CENTER,
		BEZIER_CURVE_MENU_ALIGN_BOTTOM,
		BEZIER_CURVE_MENU_ALIGN_ZERO,
		BEZIER_CURVE_MENU_HELP
	};


	
protected:
	r64_t mXScale;
	r64_t mXOffset;
	r64_t mYScale;
	r64_t mYOffset;

	r64_t mMarginX = 0.0;
	r64_t mMarginY = 0.0;

	GrRangeRectd mRange;
	GrRangeRectd mRememberedRange;

	bool mScrollbarVisibility = false;
	
	bool mScrollXEnabled = true;
	bool mScrollYEnabled = true;

	bool mKeepProportions = false;
	bool mZoomXEnabled = true;
	bool mZoomYEnabled = true;
	bool mUseFixPivotX = false;
	bool mUseFixPivotY = false;
	r64_t mZoomXStep = 100.0;
	r64_t mZoomYStep = 100.0;

	GrVec2d mPivot = { 0.0, 0.0 };		// Used for zooming
	GrVec2d mFixPivot = { 0.0, 0.0 };	// Used for zooming, when fixed pivot should be used
    GrVec2d mDragPos1, mDragPos2;
	GrRectd mDragRect;
	
	
	std::vector<GrViewportRuler> mRulers;	// Todo: Implement rulers

	
	// Bezier value curve

	GrBezierValueCurve *mBezierValueCurve = nullptr;	// Pointer to current bezier value curve

	r32_t mBezierValueCurveWidth = 2.0f;			// Width of stroke
	r32_t mBezierValueCurveAlpha = 0.7f;			// Transparency of stroke
	r32_t mBezierPointAlpha = 0.8f;					// Transparency of points

	GrBezierValueCurvePoint *mBezierValueCurveDragPoint = nullptr;	// Pointer to the control point which is currently dragged
	GrBezierValueCurvePoint::Part mBezierValueCurveDragPointPart = GrBezierValueCurvePoint::Part::None;
	GrVec2d mBezierValueCurveRememberedMouseDragOrigin;
	i64_t mBezierValueCurveModificationCountAtMouseDown;

	GrVec2d mBezierValueCurvePointRememberedPosInView;
	GrVec2d mBezierValueCurvePointRememberedLeftPosInView;
	GrVec2d mBezierValueCurvePointRememberedRightPosInView;
	r64_t mBezierValueCurvePointRememberedLeftLength;
	r64_t mBezierValueCurvePointRememberedRightLength;

	BezierValueCurveDragMode mBezierValueCurveDragMode = BezierValueCurveDragMode::Nothing;
	
	static GrMenu *gBezierValueCurveContextMenu;



public:
	GrViewport(const GrRectd &rect, i32_t tag = 0) noexcept;
	~GrViewport() noexcept;

	virtual const char *className() const noexcept override { return "GrViewport"; }

    static GrViewport *add(GrView *view) { return add(view, GrRectd()); }
    static GrViewport *add(GrView *view, const GrRectd &rect);
    
    
	virtual void updateBeforeDrawing(const GrRectd &dirtyRect) noexcept override;
    virtual void draw(const GrRectd &dirtyRect) noexcept override;
	
	virtual void updateAtMouseDown(const GrEvent &event) noexcept override;
	virtual void handleMouseDown(const GrEvent &event) noexcept override;
	virtual void handleMouseDrag(const GrEvent &event) noexcept override;
	virtual void handleMouseUp(const GrEvent &event) noexcept override;
	
	virtual void handleScrollWheel(const GrEvent &event) noexcept override;
	virtual void handleMagnification(const GrEvent &event) noexcept override;

    virtual void startDragRect(const GrVec2d &pos) noexcept;
    virtual void updateDragRect(const GrVec2d &pos) noexcept;

    virtual void geometryChanged() noexcept override;
	
	
	r64_t getRangeWidth() const noexcept { return mRange.width(); }
	r64_t getRangeHeight() const noexcept { return mRange.height(); }
	GrRangeRectd getRange() const noexcept { return mRange; }
		
	void setRange(r64_t width, r64_t height) noexcept;
	void setRange(r64_t minX, r64_t maxX, r64_t minY, r64_t maxY) noexcept;
	void setRange(GrRangeRectd range) noexcept;
	void setXRange(r64_t minX, r64_t maxX) noexcept;
	void setYRange(r64_t minY, r64_t maxY) noexcept;
	void zoom(r64_t f) noexcept;
	void zoomX(r64_t f) noexcept;
	void zoomY(r64_t f) noexcept;

	void setKeepProportions(bool keepProportions) noexcept { mKeepProportions = keepProportions; }
	void setScrollEnabled(bool xEnabled, bool yEnabled) noexcept { mScrollXEnabled = xEnabled; mScrollYEnabled = yEnabled; }
	void setZoomEnabled(bool xEnabled, bool yEnabled) noexcept { mZoomXEnabled = xEnabled; mZoomYEnabled = yEnabled; }
	r64_t getPivotX() const noexcept { return mUseFixPivotX ? mFixPivot.mX : mPivot.mX; }
	r64_t getPivotY() const noexcept { return mUseFixPivotY ? mFixPivot.mY : mPivot.mY; }

	
	void dragZoom(const GrEvent &event) noexcept;



    void transformGraphicContext(GrGraphicContext &gc) const noexcept;
    void clearBG(GrGraphicContext &gc, const GrRGB &color) noexcept;
    

    r64_t widthFromView(r64_t width) const noexcept;
	r64_t heightFromView(r64_t height) const noexcept;
	r64_t xFromView(r64_t x) const noexcept;
	r64_t yFromView(r64_t y) const noexcept;
	GrVec2d posFromView(const GrVec2d &pos) const noexcept;
	GrRectd rectFromView(const GrRectd &rect) const noexcept;
    
	r64_t widthToView(r64_t width) const noexcept;
	r64_t heightToView(r64_t height) const noexcept;
	r64_t xToView(r64_t x) const noexcept;
	r64_t yToView(r64_t y) const noexcept;
	GrVec2d posToView(const GrVec2d &pos) const noexcept;
	GrVec2d posToView(r64_t x, r64_t y) const noexcept;
	void transformPosToView(GrVec2d &pos) const noexcept;

	GrRectd rectToView(const GrRectd &rect) const noexcept;
	GrRectd rectToView(r64_t x, r64_t y, r64_t width, r64_t height) const noexcept;
	void transformRectToView(GrRectd &rect) const noexcept;

	void bezierToView(GrBezier &bezier) const noexcept;
	r64_t hitBezier(const GrBezier &bezier, const GrVec2d &pos, r64_t radius) const noexcept;

	
	void deltaFromView(const GrVec2d &delta, GrVec2d &outDelta) const noexcept;
	GrVec2d deltaFromView(const GrVec2d &delta) const noexcept;
	
	void remember() noexcept{ mRememberedRange = mRange; }
	
	void addRuler(i32_t group, r64_t pos, r32_t alpha, r32_t size, bool vertical, bool visible) noexcept;
	
	
	// Bezier value curve methods

	void setBezierValueCurve(GrBezierValueCurve *bezierValueCurve) noexcept;

	GrBezierValueCurve *getBezierValueCurve() const noexcept { return mBezierValueCurve; }

	void _getBezierPointPositionData(GrBezierValueCurvePoint *point, GrVec2d &pos, GrVec2d &leftPos, GrVec2d &rightPos) noexcept;

	void drawBezierValueCurve(const GrRectd &dirtyRect, GrBezierValueCurve *bezierValueCurve, GrBezierValueCurveDrawSettings &bezierValueCurveDrawSettings) noexcept;

	void bezierValueCurveSetTypeOfSelectedPoints(GrBezier::PointType pointType) noexcept;
	
	void bezierValueCurveHandleMouseDown(const GrEvent &event) noexcept;
	void bezierValueCurveHandleMouseDrag(const GrEvent &event) noexcept;
	void bezierValueCurveHandleMouseUp(const GrEvent &event) noexcept;
	void bezierValueCurveHandleRightMouseDown(const GrEvent &event) noexcept;
	void bezierValueCurveFitToView() noexcept;
	i32_t bezierValueCurveHitPointIndex(const GrVec2d &pos, r64_t radius, GrBezierValueCurvePoint::Part &outPart) const noexcept;
	void bezierValueCurveSelectInRect(const GrRectd &rect) noexcept;
	bool bezierValueCurveUpdate() noexcept;
	void bezierValueCurveUpdateAndAction(bool forced = false) noexcept;

	void _bezierValueCurveBuildContextMenu() noexcept;
	static void _bezierValueCurveMenuAction(GrMenu *menu, i32_t tag, void *infoPtr) noexcept;
};



#endif  /* __GrViewport_h__ */
