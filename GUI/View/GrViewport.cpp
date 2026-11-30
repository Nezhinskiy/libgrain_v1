//
//  GrViewport.cpp
//  GrLib
//
//  Created by Roald Christesen on 09.04.14.
//

#include "GrViewport.h"
#include "GrNSView.h"
#include "GrApp.h"
#include "GrEvent.h"
#include "GrBezier.h"
#include "GrGraphicContext.h"



GrMenu *GrViewport::gBezierValueCurveContextMenu = nullptr;



/*
 *	GrViewportRuler
 *
 ********************************************************************************/


GrViewportRuler::GrViewportRuler(i32_t group, r64_t pos, r32_t alpha, r32_t size, bool vertical, bool visible) noexcept {
	
	mGroup = group;
	mPos = pos;
	mAlpha = alpha;
	mSize = size;
	mVertical = vertical;
	mVisible = visible;
}



/*
 *	GrViewport
 *
 ********************************************************************************/


GrViewport::GrViewport(const GrRectd &rect, i32_t tag) noexcept : GrComponent(rect, tag) {
	
	mComponentType = GrComponentType::Viewport;
	mNSView = [[GrNSView alloc] initForUI:this rect:rect];
    
    mKeepProportions = true;
    setRange(-1000, 1000, -1000, 1000);

    mRulers.reserve(10);

	_bezierValueCurveBuildContextMenu();
}



GrViewport::~GrViewport() noexcept {

	GR_RELEASE(mBezierValueCurve);
	
	delete gBezierValueCurveContextMenu;
}



GrViewport *GrViewport::add(GrView *view, const GrRectd &rect) {
    
    return (GrViewport *)GrComponent::addComponentToView((GrComponent *)new GrViewport(rect), view);
}



void GrViewport::updateBeforeDrawing(const GrRectd &dirtyRect) noexcept {
	
	if (mRange.width() > FLT_MIN && mRange.height() > FLT_MIN) {
		
		mXScale = (mRect.mWidth - mMarginX * 2) / mRange.width();
		mXOffset = mRange.mMinX * mXScale;

		mYScale = (mRect.mHeight - mMarginY * 2) / mRange.height();
		mYOffset = mRange.mMinY * mYScale;
	}
}



void GrViewport::draw(const GrRectd &dirtyRect) noexcept {
    
    GrGraphicContext gc(this);

    GrRectd boundsRect = this->boundsRect();

    if (mFillBGFlag) {
        GrRGB bgColor = uiViewColor();
        gc.setFillColor(bgColor);
        gc.fillRect(boundsRect, mRadius);
    }
    else {
        gc.setFillClearColor();
        gc.fillRect(boundsRect);
    }

    callDrawFunction();
}



void GrViewport::updateAtMouseDown(const GrEvent &event) noexcept {
	
	if (mEnabled) {
		mPivot.mX = xFromView(event.getMouseDownX());
		mPivot.mY = yFromView(event.getMouseDownY());
		remember();
		needsDisplay();
	}
}



void GrViewport::handleMouseDown(const GrEvent &event) noexcept {
}



void GrViewport::handleMouseDrag(const GrEvent &event) noexcept {
	
	dragZoom(event);
}



void GrViewport::handleMouseUp(const GrEvent &event) noexcept {
	
	needsDisplay();
}



void GrViewport::handleScrollWheel(const GrEvent &event) noexcept {

	r64_t xAmount = -event.getDeltaX() * (getRangeWidth() / width()) * GrApp::scrollWheelSpeed();
	r64_t yAmount = -event.getDeltaY() * (getRangeHeight() / height()) * GrApp::scrollWheelSpeed();
	
	if (!isFlippedView())
		yAmount = -yAmount;
	
	if (mScrollXEnabled) {
		if (mScrollYEnabled)
			mRange.scroll(xAmount, yAmount);
		else
			mRange.scrollX(xAmount);
	}
	if (mScrollYEnabled) {
		mRange.scrollY(yAmount);
	}

	if (mScrollXEnabled || mScrollYEnabled) {
		_mActionType = ActionType::ViewportChanged;
		fireActionAndDisplay();
	}
}



void GrViewport::handleMagnification(const GrEvent &event) noexcept {

	if (mZoomXEnabled && mZoomYEnabled)
		mRange.zoom(event.getValue(), posFromView(event.getMousePos()));
	else if (mZoomXEnabled)
		mRange.zoomX(event.getValue(), xFromView(event.getMouseX()));
	else if (mZoomYEnabled)
		mRange.zoomY(event.getValue(), yFromView(event.getMouseY()));

	if (mZoomXEnabled || mZoomYEnabled) {
		_mActionType = ActionType::ViewportChanged;
		fireActionAndDisplay();
	}
}



void GrViewport::startDragRect(const GrVec2d &pos) noexcept {
    
    mDragRect.zero();
    mDragPos1 = pos;
}


void GrViewport::updateDragRect(const GrVec2d &pos) noexcept {
    
    mDragPos2 = pos;
    mDragRect.setPos(mDragPos1);
    mDragRect.setPos2(mDragPos2);
    mDragRect.makePositiveSize();
    needsDisplay();
}



void GrViewport::geometryChanged() noexcept {

    if (width() > 0.0 && height() > 0.0) {

        r64_t w = mRange.width() / width();
        r64_t h = mRange.height() / height();
        r64_t range = mRange.width() / w * h;
        r64_t cx = mRange.centerX();
        mRange.mMinX = cx - range * 0.5;
        mRange.mMaxX = cx + range * 0.5;
        needsDisplay();
    }
}



void GrViewport::setRange(r64_t width, r64_t height) noexcept {
	
	mRange.mMinX = 0;
	mRange.mMaxX = width;
	mRange.mMinY = 0;
	mRange.mMaxY = height;
	fireActionAndDisplay();
}



void GrViewport::setRange(r64_t minX, r64_t maxX, r64_t minY, r64_t maxY) noexcept {

	mRange.mMinX = GR_MIN(minX, maxX);
	mRange.mMaxX = GR_MAX(minX, maxX);
	mRange.mMinY = GR_MIN(minY, maxY);
	mRange.mMaxY = GR_MAX(minY, maxY);
	fireActionAndDisplay();
}



void GrViewport::setRange(GrRangeRectd range) noexcept {
	
	mRange = range;
	fireActionAndDisplay();
}



void GrViewport::setXRange(r64_t minX, r64_t maxX) noexcept {
	
	mRange.mMinX = GR_MIN(minX, maxX);
	mRange.mMaxX = GR_MAX(minX, maxX);
	fireActionAndDisplay();
}



void GrViewport::setYRange(r64_t minY, r64_t maxY) noexcept {
	
	mRange.mMinY = GR_MIN(minY, maxY);
	mRange.mMaxY = GR_MAX(minY, maxY);
	fireActionAndDisplay();
}



void GrViewport::zoom(r64_t f) noexcept {

	mRange.zoom(f);
	_mActionType = ActionType::ViewportChanged;
	fireActionAndDisplay();
}



void GrViewport::zoomX(r64_t f) noexcept {
	
	mRange.zoomX(f);
	_mActionType = ActionType::ViewportChanged;
	fireActionAndDisplay();
}



void GrViewport::zoomY(r64_t f) noexcept {
	
	mRange.zoomY(f);
	_mActionType = ActionType::ViewportChanged;
	fireActionAndDisplay();
}



void GrViewport::transformGraphicContext(GrGraphicContext &gc) const noexcept {

    gc.translate(mMarginX - mXOffset, mMarginY - mYOffset);
    gc.scale(mXScale, mYScale);
}



void GrViewport::clearBG(GrGraphicContext &gc, const GrRGB &color) noexcept {
    
    gc.setFillColor(color);
    gc.fillRect(boundsRect());
}


r64_t GrViewport::widthFromView(r64_t width) const noexcept { return width / mXScale; }
r64_t GrViewport::heightFromView(r64_t height) const noexcept { return height / mYScale; }
r64_t GrViewport::xFromView(r64_t x) const noexcept { return (x + mXOffset - mMarginX) / mXScale; }
r64_t GrViewport::yFromView(r64_t y) const noexcept { return (y + mYOffset - mMarginY) / mYScale; }


GrVec2d GrViewport::posFromView(const GrVec2d &pos) const noexcept {

	return GrVec2d(xFromView(pos.mX), yFromView(pos.mY));
}



GrRectd GrViewport::rectFromView(const GrRectd &rect) const noexcept {
	
	return GrRectd(xFromView(rect.mX), yFromView(rect.mY),
				   widthFromView(rect.mWidth), heightFromView(rect.mHeight));
}


r64_t GrViewport::widthToView(r64_t width) const noexcept { return width * mXScale; }
r64_t GrViewport::heightToView(r64_t height) const noexcept { return height * mYScale; }
r64_t GrViewport::xToView(r64_t x) const noexcept { return x * mXScale - mXOffset + mMarginX; }
r64_t GrViewport::yToView(r64_t y) const noexcept { return y * mYScale - mYOffset + mMarginY; }



GrVec2d GrViewport::posToView(const GrVec2d &pos) const noexcept {
	
	return GrVec2d(xToView(pos.mX), yToView(pos.mY));
}



GrVec2d GrViewport::posToView(r64_t x, r64_t y) const noexcept {
	
	return GrVec2d(xToView(x), yToView(y));
}



void GrViewport::transformPosToView(GrVec2d &pos) const noexcept {
	
	pos.mX = xToView(pos.mX);
	pos.mY = yToView(pos.mY);
}



GrRectd GrViewport::rectToView(const GrRectd &rect) const noexcept {
	
	return GrRectd(xToView(rect.mX), yToView(rect.mY), widthToView(rect.mWidth), heightToView(rect.mHeight));
}



GrRectd GrViewport::rectToView(r64_t x, r64_t y, r64_t width, r64_t height) const noexcept {
	
	return GrRectd(xToView(x), yToView(y), widthToView(width), heightToView(height));
}



void GrViewport::transformRectToView(GrRectd &rect) const noexcept {
	
	rect.mX = xToView(rect.mX);
	rect.mY = yToView(rect.mY);
	rect.mWidth = widthToView(rect.mWidth);
	rect.mHeight = heightToView(rect.mHeight);
}



void GrViewport::bezierToView(GrBezier &bezier) const noexcept {

	for (i32_t i = 0; i < 4; i++) {
		transformPosToView(bezier.mPoints[i]);
	}
}



r64_t GrViewport::hitBezier(const GrBezier &bezier, const GrVec2d &pos, r64_t radius) const noexcept {

	GrBezier b = bezier;
	b.toViewport(*this);
	return b.hit(pos, radius);
}



void GrViewport::deltaFromView(const GrVec2d &delta, GrVec2d &outDelta) const noexcept {
	
	outDelta = posFromView(posToView(0.0f, 0.0f) + delta);
}



GrVec2d GrViewport::deltaFromView(const GrVec2d &delta) const noexcept {
	
	GrVec2d outDelta;
	deltaFromView(delta, outDelta);
	return outDelta;
}



void GrViewport::dragZoom(const GrEvent &event) noexcept {

	r64_t zoomFactor = 1.0;

	GrRangeRectd oldRange = mRange;

	if (mKeepProportions) {
		r64_t deltaX = event.getMouseDragDeltaX();
		zoomFactor = deltaX >= 0.0 ? 1.0 / (1.0 + deltaX / mZoomXStep) : 1.0 - deltaX / mZoomXStep;
	}

	if (mZoomXEnabled) {
		if (!mKeepProportions) {
			r64_t deltaX = event.getMouseDragDeltaX();
			zoomFactor = deltaX >= 0.0f ? 1.0f / (1.0f + deltaX / mZoomXStep) : 1.0f - deltaX / mZoomXStep;
		}
		
		r64_t px = getPivotX();
		r64_t minX = px + (mRememberedRange.mMinX - px) * zoomFactor;
		r64_t maxX = px + (mRememberedRange.mMaxX - px) * zoomFactor;
		
		if (maxX - minX > 0.001) {
			mRange.mMinX = minX;
			mRange.mMaxX = maxX;
		}
	}
	
	if (mZoomYEnabled) {
		if (!mKeepProportions) {
			r64_t deltaY = event.getMouseDragDeltaY();
			if (isFlippedView())
				deltaY = -deltaY;
			zoomFactor = deltaY >= 0.0 ? 1.0 / (1.0 + deltaY / mZoomYStep) : 1.0 - deltaY / mZoomYStep;
		}
		
		r64_t py = getPivotY();
		r64_t minY = py + (mRememberedRange.mMinY - py) * zoomFactor;
		r64_t maxY = py + (mRememberedRange.mMaxY - py) * zoomFactor;
		if (maxY - minY > 0.001) {
			mRange.mMinY = minY;
			mRange.mMaxY = maxY;
		}
	}
	
	if (mRange != oldRange) {
		_mActionType = ActionType::ViewportChanged;
		fireActionAndDisplay();
	}
}



void GrViewport::addRuler(i32_t group, r64_t pos, r32_t alpha, float size, bool vertical, bool visible) noexcept {

	try {
		mRulers.push_back(GrViewportRuler(group, pos, alpha, size, vertical, visible));
	}
	catch (...) {
		
	}
}



/*
 *	Bezier curve methods
 *
 ********************************************************************************/


void GrViewport::setBezierValueCurve(GrBezierValueCurve *bezierValueCurve) noexcept {
	
	if (bezierValueCurve != mBezierValueCurve) {
		GR_RELEASE(mBezierValueCurve);
		GR_RETAIN(bezierValueCurve);
		mBezierValueCurve = bezierValueCurve;
	}
}


void GrViewport::_getBezierPointPositionData(GrBezierValueCurvePoint *point, GrVec2d &pos, GrVec2d &leftPos, GrVec2d &rightPos) noexcept {

	pos = posToView(point->mPos);
	leftPos = point->usesLeftControl() ? posToView(point->mUsedLeftPos) : pos;
	rightPos = point->usesRightControl() ? posToView(point->mUsedRightPos) : pos;
}



void GrViewport::drawBezierValueCurve(const GrRectd &dirtyRect, GrBezierValueCurve *bezierValueCurve, GrBezierValueCurveDrawSettings &bezierValueCurveDrawSettings) noexcept {
	
	if (!bezierValueCurve)
		return;
	
	
	GrGraphicContext gc(this);
    gc.save();
	
	GrRectd boundsRect = this->boundsRect();
	
	bool enabled = mEnabled && bezierValueCurveDrawSettings.isEnabled();
	bool standardMode = false;
	bool envelopeMode = false;
	bool normalScaleFlag = false;
	bool pitchScaleFlag = false;
	bool levelScaleFlag = false;		// Dezibel scale
	bool dynamicScaleFlag = false;		// Todo ...
	bool fillFlag = false;

	switch (bezierValueCurve->mode()) {
			
		case GrBezierValueCurve::Mode::Standard:
			standardMode = true;
			normalScaleFlag = enabled;
			break;
			
		case GrBezierValueCurve::Mode::Envelope:
			normalScaleFlag = enabled;
			envelopeMode = true;
			fillFlag = true;
			break;

		case GrBezierValueCurve::Mode::Filter:
			normalScaleFlag = enabled;
			break;

		default:
			break;
	}
	
	
	GrRGB gridColor = uiColor(Gr::UI_COLOR_GRID);
	GrRGB subGridColor = uiColor(Gr::UI_COLOR_SUBGRID);
	GrRGB bgColor = uiColor(Gr::UI_COLOR_EDITOR_BG);
	GrRGB editorColor1 = uiColor(Gr::UI_COLOR_EDITOR_COLOR1);
	GrRGB strokeColor;
	GrRGB pointColors[6];
	GrRGB controlLineColor;
	GrRGB lightKeyColor(1.0f);
	GrRGB darkKeyColor(0.2f);
	
	r32_t strokeWidth = bezierValueCurveDrawSettings.mStrokeWidth;
	r32_t strokeAlpha = bezierValueCurveDrawSettings.mAlpha;
	r32_t pointAlpha = bezierValueCurveDrawSettings.mPointAlpha;
	r32_t fillAlpha = bezierValueCurveDrawSettings.mFillAlpha;
	r64_t pointRadius = bezierValueCurveDrawSettings.mPointRadius;
	r64_t selectedPointRadius = bezierValueCurveDrawSettings.mActivePointRadius;
	r64_t controlRadius = bezierValueCurveDrawSettings.mControlRadius;
	
	r32_t keyboardAlpha = 0.06f;

	if (enabled) {
		
		strokeColor = uiColor(Gr::UI_COLOR_EDITOR_FG);
		controlLineColor = uiColor(Gr::UI_COLOR_EDITOR_FG);
		strokeAlpha = bezierValueCurveDrawSettings.alpha();
		
		for (i32_t i = 0; i < 6; i++) {
			pointColors[i] = bezierValueCurveDrawSettings.mPointColors[i];
		}
	}
	else {
		strokeColor = uiColor(Gr::UI_COLOR_EDITOR_FG);	// Todo ...
	}
	
	
	r64_t rootFreq = 20.0;
	r64_t topFreq = (1024.0 - 1.0) * rootFreq;
	
	
	if (bezierValueCurveDrawSettings.mShowKeyboard) {
        gc.drawHorizontalKeyboard(21, 108, 60, rootFreq, topFreq, xToView(0), xToView(1), 0, boundsRect.mHeight, lightKeyColor, darkKeyColor, bgColor, editorColor1, keyboardAlpha);
	}

	
	if (normalScaleFlag) {

		GrRectd lineRect(0, 0, boundsRect.mWidth, 1);
		lineRect.mY = yToView(0) - 0.5;
        gc.setFillColor(gridColor, 1);
        gc.fillRect(lineRect);
		lineRect.mY = yToView(1) - 0.5;
        gc.fillRect(lineRect);
		lineRect.mY = yToView(0.25) - 0.5;
        gc.setFillColor(subGridColor, 1);
        gc.fillRect(lineRect);
		lineRect.mY = yToView(0.5) - 0.5;
        gc.fillRect(lineRect);
		lineRect.mY = yToView(0.75) - 0.5;
        gc.fillRect(lineRect);
		
		if (envelopeMode && bezierValueCurve) {
			GrBezierValueCurvePoint *decayPoint = bezierValueCurve->decayPoint();
            if (decayPoint) {
                if (decayPoint->isDecayBegin()) {
                    lineRect.set(xToView(decayPoint->pos().mX) - 0.5, 0, 1, boundsRect.mHeight);
                    gc.fillRect(lineRect);
                }
			}
		}
	}
	else if (dynamicScaleFlag) {	// Todo ...
	}
	
	
	// Draw the curve
	
	mBezierValueCurve->_update();
	
    GrBezier::PointType aPointType = GrBezier::PointType::Undefined;
    GrBezier::PointType bPointType = GrBezier::PointType::Undefined;
	GrVec2d aPos, alPos, arPos;
	GrVec2d bPos, blPos, brPos;
	i32_t index = 0;


	
	// Fill

	if (fillFlag) {

		// Todo ...
	}
	
	// Control tangents and control points
	
	{
        gc.setStrokeColor(strokeColor);
        gc.setFillColor(bgColor);
        gc.setStrokeWidth(1);

		index = 0;
        i32_t lastIndex = bezierValueCurve->lastPointIndex();
        
        for (auto &point : bezierValueCurve->points()) {

			if (point.isSelected()) {
				
				aPointType = point.mPointType;
				aPos = posToView(point.mPos);

				if (index > 0 && point.hasLeftControl()) {
					alPos = posToView(point.mLeftPos);
                    gc.setStrokeColor(strokeColor, strokeAlpha / 2);
                    gc.strokeLine(aPos, alPos);
//					gc.fillCircle(alPos, controlRadius);
                    gc.strokeCircle(alPos, controlRadius);
				}

				if (index < lastIndex && point.hasRightControl()) {
					arPos = posToView(point.mRightPos);
                    gc.setStrokeColor(strokeColor, strokeAlpha / 2);
                    gc.strokeLine(aPos, arPos);
//					gc.fillCircle(arPos, controlRadius);
                    gc.strokeCircle(arPos, controlRadius);
				}
			}

			if (GrApp::isDebugInfoInViews()) {

				if (point.mPointType == GrBezier::PointType::Right && index < lastIndex) {
                    gc.setStrokeColor(bezierValueCurveDrawSettings.pointColor(&point));
                    gc.strokeLine(posToView(point.mPos), posToView(point.mUsedRightPos));
				}
				else if (point.mPointType == GrBezier::PointType::Left && index > 0) {
                    gc.setStrokeColor(bezierValueCurveDrawSettings.pointColor(&point));
                    gc.strokeLine(posToView(point.mPos), posToView(point.mUsedLeftPos));
				}
			}

			index++;
		}
	}
	
	
	// Stroke

	index = 0;
    for (auto &point : bezierValueCurve->points()) {

		if (index == 0) {
			bPointType = point.mPointType;
			_getBezierPointPositionData(&point, bPos, blPos, brPos);
		}
		else {
			aPointType = bPointType;
			aPos = bPos;
			alPos = blPos;
			arPos = brPos;

			bPointType = point.mPointType;
			_getBezierPointPositionData(&point, bPos, blPos, brPos);

            gc.moveToPoint(aPos);
			if (aPointType == GrBezier::PointType::Linear && bPointType == GrBezier::PointType::Linear) {
                gc.lineToPoint(bPos);
			}
			else {
                gc.curveToPoint(arPos, blPos, bPos);
			}
					
            gc.setStrokeColor(strokeColor, strokeAlpha);
            gc.setStrokeWidth(strokeWidth);
            gc.setStrokeJoinStyle(GrStrokeJoinStyle::Bevel);
            gc.setStrokeCapStyle(GrStrokeCapStyle::Round);
            gc.strokePath();
		}

		index++;
	}

	
	// Points
	
	{
		index = 0;
        for (auto &point : bezierValueCurve->points()) {
            gc.setFillColor(pointColors[(i32_t)point.mPointType], pointAlpha);
            gc.fillCircle(posToView(point.mPos), point.isSelected() ? selectedPointRadius : pointRadius);
			index++;
		}
	}

	
	if (GrApp::isDebugInfoInViews()) {

		// Todo ...
	}
	
    gc.restore();
}



void GrViewport::bezierValueCurveSetTypeOfSelectedPoints(GrBezier::PointType pointType) noexcept {
	
	if (mBezierValueCurve) {
		if (mBezierValueCurve->setTypeOfSelectedPoints(pointType)) {
			mBezierValueCurve->mustUpdate();
			bezierValueCurveUpdateAndAction(true);
		}
	}
}



void GrViewport::bezierValueCurveHandleMouseDown(const GrEvent &event) noexcept {
	
	if (mBezierValueCurve == nullptr) {
		event.mousePressedFinished();
		return;
	}
	
	mBezierValueCurveModificationCountAtMouseDown = mBezierValueCurve->modificationCount();
	
	mBezierValueCurveDragPoint = nullptr;
	mBezierValueCurveDragMode = BezierValueCurveDragMode::Nothing;
	
	GrVec2d mouseDownPos = event.getMouseDownPos();

	if (event.isAltPressedOnly()) {
		remember();
		mBezierValueCurveDragMode = BezierValueCurveDragMode::ZoomView;
		return;
	}

    GrBezierValueCurvePoint *hitPoint = nullptr;
    GrBezierValueCurvePoint::Part part;
    
    i32_t hitPointIndex = bezierValueCurveHitPointIndex(mouseDownPos, 8.0f, part);
    if (hitPointIndex >= 0) {

        hitPoint = mBezierValueCurve->pointAtIndex(hitPointIndex);
        if (hitPoint != nullptr) {
            if (part == GrBezierValueCurvePoint::Part::Point) {
                
                if (event.isShiftPressed()) {
                    hitPoint->invertSelection();
                }
                else if (!hitPoint->isSelected()) {
                    mBezierValueCurve->deselectAllPoints();
                    hitPoint->select();
                }
                
                mBezierValueCurveRememberedMouseDragOrigin = posToView(hitPoint->mPos);
            }
            else if (part == GrBezierValueCurvePoint::Part::Left) {
                mBezierValueCurveRememberedMouseDragOrigin = posToView(hitPoint->mLeftPos);
            }
            else if (part == GrBezierValueCurvePoint::Part::Right) {
                mBezierValueCurveRememberedMouseDragOrigin = posToView(hitPoint->mRightPos);
            }
        }
	}
	else {
			
		// Does the mouse hit the curve?
			
		for (i32_t i = 1; i < mBezierValueCurve->length(); i++) {
			GrBezierValueCurvePoint *pointA = mBezierValueCurve->pointAtIndex(i - 1);
			GrBezierValueCurvePoint *pointB = mBezierValueCurve->pointAtIndex(i);
				
			GrBezier bezier(*pointA, *pointB);
			bezier.toViewport(*this);
			r64_t t = bezier.hit(mouseDownPos, 6.0);
			if (t > 0.0f && t < 1.0f) {
					
				// Yes, it hits ... split the curve segment into two segments
					
				mBezierValueCurve->deselectAllPoints();
				if (mBezierValueCurve->split(i - 1, t, true)) {
					bezierValueCurveUpdateAndAction(true);
				}
				return;
			}
		}
			
		if (!event.isShiftPressed())
			mBezierValueCurve->deselectAllPoints();
	}

	mBezierValueCurveDragPoint = nullptr;
	needsDisplay();
		
		
	mBezierValueCurve->rememberAllPoints();
		
    if (hitPoint != nullptr) {
        mBezierValueCurveDragPoint = hitPoint;
        mBezierValueCurveDragPointPart = part;
        mBezierValueCurveDragPoint->startMouseAction(mBezierValueCurveDragPointPart, *this);
        mBezierValueCurvePointRememberedPosInView = posToView(hitPoint->mPos);
        mBezierValueCurvePointRememberedLeftPosInView = posToView(hitPoint->mLeftPos);
        mBezierValueCurvePointRememberedRightPosInView = posToView(hitPoint->mRightPos);
        mBezierValueCurvePointRememberedLeftLength = mBezierValueCurvePointRememberedLeftPosInView.distance(mBezierValueCurvePointRememberedPosInView);
        mBezierValueCurvePointRememberedRightLength = mBezierValueCurvePointRememberedRightPosInView.distance(mBezierValueCurvePointRememberedPosInView);
    }
	else {
		startDragRect(event.getMouseDownPos());
		mBezierValueCurveDragMode = BezierValueCurveDragMode::Select;
	}
}



void GrViewport::bezierValueCurveHandleMouseDrag(const GrEvent &event) noexcept {
	
	GrVec2d mousePos = event.getMousePos();


	if (mBezierValueCurveDragMode == BezierValueCurveDragMode::Select) {
		
        updateDragRect(mousePos);
		bezierValueCurveSelectInRect(mDragRect);
		needsDisplay();
		return;
	}
	
	if (mBezierValueCurveDragMode == BezierValueCurveDragMode::ZoomView) {
		
		dragZoom(event);
		return;
	}
	
	
	GrVec2d mouseDelta = event.getMouseDragDelta();
	
	if (event.isShiftPressedOnly()) {
		if (mouseDelta.isHorizontal()) {
			mouseDelta.mY = 0.0f;
		}
		else {
			mouseDelta.mX = 0.0f;
		}
	}
	
	GrVec2d newPosInView = mBezierValueCurveRememberedMouseDragOrigin + mouseDelta;

	if (mBezierValueCurveDragPoint) {
		
		mBezierValueCurveDragMode = BezierValueCurveDragMode::Point;
		
		if (mBezierValueCurveDragPointPart == GrBezierValueCurvePoint::Part::Point) {
			GrVec2d delta = deltaFromView(mouseDelta);
			if (mBezierValueCurve->moveRememberedSelectedPoints(delta))
				bezierValueCurveUpdateAndAction();
		}
		else if (mBezierValueCurveDragPointPart == GrBezierValueCurvePoint::Part::Left) {
			
			// First hit and control key pressed?
			if (event.getMouseDragCount() == 1 && event.isControlPressedOnly()) {
				
                if (mBezierValueCurveDragPoint->pointType() != GrBezier::PointType::Corner) {
                    mBezierValueCurveDragPoint->setPointType(GrBezier::PointType::Corner);
                }
                else {
                    mBezierValueCurveDragPoint->setPointType(GrBezier::PointType::Smooth1);
                }
			}

			mBezierValueCurveDragPoint->mLeft = posFromView(newPosInView) - mBezierValueCurveDragPoint->mPos;

			if (mBezierValueCurveDragPoint->isSmooth()) {

                // Adjust the right (opposite) control point.
                GrVec2d tangentInView = -(newPosInView - mBezierValueCurvePointRememberedPosInView);
                if (mBezierValueCurveDragPoint->mPointType == GrBezier::PointType::Smooth1) {
                    tangentInView.setLength(mBezierValueCurvePointRememberedRightLength);
				}
                GrVec2d rightInView = mBezierValueCurvePointRememberedPosInView + tangentInView;
				mBezierValueCurveDragPoint->mRight = posFromView(rightInView) - mBezierValueCurveDragPoint->mPos;
			}

			mBezierValueCurve->mustUpdate();
			bezierValueCurveUpdateAndAction();
		}
		else if (mBezierValueCurveDragPointPart == GrBezierValueCurvePoint::Part::Right) {
			
			// First hit and control key pressed?
			if (event.getMouseDragCount() == 1 && event.isControlPressedOnly()) {
                if (mBezierValueCurveDragPoint->pointType() != GrBezier::PointType::Corner) {
                    mBezierValueCurveDragPoint->setPointType(GrBezier::PointType::Corner);
                }
                else {
                    mBezierValueCurveDragPoint->setPointType(GrBezier::PointType::Smooth1);
                }
			}
			
			mBezierValueCurveDragPoint->mRight = posFromView(newPosInView) - mBezierValueCurveDragPoint->mPos;

			
			if (mBezierValueCurveDragPoint->isSmooth()) {

                // Adjust the left (opposite) control point.
                GrVec2d tangentInView = -(newPosInView - mBezierValueCurvePointRememberedPosInView);
                if (mBezierValueCurveDragPoint->mPointType == GrBezier::PointType::Smooth1) {
                    tangentInView.setLength(mBezierValueCurvePointRememberedLeftLength);
                }
                GrVec2d leftInView = mBezierValueCurvePointRememberedPosInView + tangentInView;
                mBezierValueCurveDragPoint->mLeft = posFromView(leftInView) - mBezierValueCurveDragPoint->mPos;
			}

			mBezierValueCurve->mustUpdate();
			bezierValueCurveUpdateAndAction();
		}
	}
}



void GrViewport::bezierValueCurveHandleMouseUp(const GrEvent &event) noexcept {
	
	mBezierValueCurveDragPoint = nullptr;
	
	if (mBezierValueCurveDragMode == BezierValueCurveDragMode::Point) {
		if (!mContinuousUpdate) {
			if (mBezierValueCurveModificationCountAtMouseDown != mBezierValueCurve->modificationCount())
				_mActionType = ActionType::StateChanged;
			fireAction();
		}
	}
	
	BezierValueCurveDragMode usedDragMode = mBezierValueCurveDragMode;
	mBezierValueCurveDragMode = BezierValueCurveDragMode::Nothing;
	
	if (usedDragMode == BezierValueCurveDragMode::Select)
		needsDisplay();
}



void GrViewport::bezierValueCurveHandleRightMouseDown(const GrEvent &event) noexcept {
	
	GrVec2d pos = event.getMouseDownPos();
	pos.translate(2, 8);
	
	gBezierValueCurveContextMenu->setAction(_bezierValueCurveMenuAction, this, true);

	gBezierValueCurveContextMenu->popUp(this, pos);
	event.rightMousePressedFinished();
}



void GrViewport::bezierValueCurveFitToView() noexcept {
	
	if (mBezierValueCurve) {
		mBezierValueCurve->setViewportToFit(*this, false);
		_mActionType = ActionType::ViewportChanged;
		fireAction();
		needsDisplay();
	}
}



i32_t GrViewport::bezierValueCurveHitPointIndex(const GrVec2d &pos, r64_t radius, GrBezierValueCurvePoint::Part &outPart) const noexcept {
	
    i32_t hitPointIndex = -1;

    r64_t minDistance = radius;
    i32_t index = 0;
    for (auto &point : mBezierValueCurve->points()) {
		GrBezierValueCurvePoint::Part part = point.hit(*this, pos, minDistance);
		if (part != GrBezierValueCurvePoint::Part::None) {
			hitPointIndex = index;
			outPart = part;
		}
        index++;
	}
	
	return hitPointIndex;
}



void GrViewport::bezierValueCurveSelectInRect(const GrRectd &rect) noexcept {
	
    mBezierValueCurve->selectPointsInRect(rectFromView(rect));
}



bool GrViewport::bezierValueCurveUpdate() noexcept {
	
	if (mBezierValueCurve) {
		
		if (mBezierValueCurve->_update()) {
			
			mModifiedSinceMouseDown = true;
			mModifiedWhileMouseDrag = true;
			needsDisplay();
			
			return true;
		}
	}
	
	return false;
}



void GrViewport::bezierValueCurveUpdateAndAction(bool forced) noexcept {
	
	if (bezierValueCurveUpdate() || forced) {
		if (mContinuousUpdate || forced) {
			_mActionType = GrComponent::ActionType::StateChanged;
			needsDisplay();
			fireAction();
		}
	}
}



void GrViewport::_bezierValueCurveBuildContextMenu() noexcept {
	
	if (!gBezierValueCurveContextMenu) {

		GrMenu *menu = new GrMenu();
	
		menu->addItem("Linear", BEZIER_CURVE_MENU_LINEAR);
		menu->addItem("Corner", BEZIER_CURVE_MENU_CORNER);
		menu->addItem("Smooth 1st degree", BEZIER_CURVE_MENU_SMOOTH1);
		menu->addItem("Smooth 2nd degree", BEZIER_CURVE_MENU_SMOOTH2);
		menu->addItem("Continue right", BEZIER_CURVE_MENU_RIGHT);
		menu->addItem("Continue left", BEZIER_CURVE_MENU_LEFT);
	
		menu->addSeparator();
	
		menu->addItem("Delete", BEZIER_CURVE_MENU_DELETE);
	
		menu->addSeparator();
		menu->addItem("Flip vertical", BEZIER_CURVE_MENU_FLIP_VERTICAL);
	
		GrMenu *subMenu = menu->addSubMenu("Align");
		subMenu->addItem("Top", BEZIER_CURVE_MENU_ALIGN_TOP);
		subMenu->addItem("Center", BEZIER_CURVE_MENU_ALIGN_CENTER);
		subMenu->addItem("Bottom", BEZIER_CURVE_MENU_ALIGN_BOTTOM);
		subMenu->addItem("Zero", BEZIER_CURVE_MENU_ALIGN_ZERO);
	
		menu->setAction(_bezierValueCurveMenuAction, this);
		subMenu->setAction(_bezierValueCurveMenuAction, this);
	
		menu->addSeparator();
		menu->addItem("Help", BEZIER_CURVE_MENU_HELP);

		gBezierValueCurveContextMenu = menu;
	}
}



void GrViewport::_bezierValueCurveMenuAction(GrMenu *menu, i32_t tag, void *infoPtr) noexcept {
	
	if (!infoPtr)
		return;
	
	GrViewport *view = (GrViewport *)infoPtr;
	if (!view)
		return;

	GrBezierValueCurve *bezierValueCurve = view->getBezierValueCurve();
	if (!bezierValueCurve)
		return;

	switch (tag) {
		case BEZIER_CURVE_MENU_LINEAR:
			view->bezierValueCurveSetTypeOfSelectedPoints(GrBezier::PointType::Linear);
			break;
			
		case BEZIER_CURVE_MENU_CORNER:
			view->bezierValueCurveSetTypeOfSelectedPoints(GrBezier::PointType::Corner);
			break;
			
		case BEZIER_CURVE_MENU_SMOOTH1:
			view->bezierValueCurveSetTypeOfSelectedPoints(GrBezier::PointType::Smooth1);
			break;
			
		case BEZIER_CURVE_MENU_SMOOTH2:
			view->bezierValueCurveSetTypeOfSelectedPoints(GrBezier::PointType::Smooth2);
			break;
			
		case BEZIER_CURVE_MENU_RIGHT:
			view->bezierValueCurveSetTypeOfSelectedPoints(GrBezier::PointType::Right);
			break;
			
		case BEZIER_CURVE_MENU_LEFT:
			view->bezierValueCurveSetTypeOfSelectedPoints(GrBezier::PointType::Left);
			break;
			
		case BEZIER_CURVE_MENU_DELETE:
			bezierValueCurve->removeSelectedPoints();
			view->bezierValueCurveUpdateAndAction();
			break;
			
		case BEZIER_CURVE_MENU_FLIP_VERTICAL:
			bezierValueCurve->flipVertical();
			view->bezierValueCurveUpdateAndAction();
			break;
			
		case BEZIER_CURVE_MENU_ALIGN_TOP:
			bezierValueCurve->alignSelectedPoints(GrAlignment::Top);
			view->bezierValueCurveUpdateAndAction();
			break;
			
		case BEZIER_CURVE_MENU_ALIGN_CENTER:
			bezierValueCurve->alignSelectedPoints(GrAlignment::Center);
			view->bezierValueCurveUpdateAndAction();
			break;
			
		case BEZIER_CURVE_MENU_ALIGN_BOTTOM:
			bezierValueCurve->alignSelectedPoints(GrAlignment::Bottom);
			view->bezierValueCurveUpdateAndAction();
			break;
			
		case BEZIER_CURVE_MENU_ALIGN_ZERO:
			bezierValueCurve->alignSelectedPoints(GrAlignment::Zero);
			view->bezierValueCurveUpdateAndAction();
			break;
			
		case BEZIER_CURVE_MENU_HELP:
			break;
	}
}



