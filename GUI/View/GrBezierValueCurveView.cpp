//
//  GrBezierValueCurveView.cpp
//  GrLib
//
//  Created by Roald Christesen on 19.03.14.
//

#include "GrBezierValueCurveView.h"
#include "GrGraphicContext.h"
#include "GrView.h"
#include "GrBezier.h"
#include "GrLine.h"
#include "GrPosRect.h"
#include "GrLUT1.h"
#include "GrApp.h"
#include "GrAudio.h"



GrBezierValueCurveView::GrBezierValueCurveView(const GrRectd &rect, i32_t tag) : GrViewport(rect, tag) {

	mFlippedView = false;
	mCanGetFocus = true;
    mKeepProportions = false;
	mRange.set(-0.2f, 1.2f, -0.2f, 1.2f);
}



GrBezierValueCurveView::~GrBezierValueCurveView() {
}



GrBezierValueCurveView *GrBezierValueCurveView::add(GrView *view, const GrRectd &rect, i32_t tag) {
	
	GrBezierValueCurveView *bezierValueCurveView = nullptr;
	if (view) {
		bezierValueCurveView = new GrBezierValueCurveView(rect, tag);
		if (bezierValueCurveView) {
			view->addComponent(bezierValueCurveView);
		}
	}

	return bezierValueCurveView;

}



void GrBezierValueCurveView::draw(const GrRectd &dirtyRect) noexcept {

	GrGraphicContext context(this);
	context.save();

	
	GrRectd boundsRect = this->boundsRect();
	GrRGB bgColor = uiColor(Gr::UI_COLOR_EDITOR_BG);

	// Background
	
	context.setFillColor(bgColor);
	context.fillRect(boundsRect);


	if (!mBezierValueCurve) {
		drawCenteredMessage(context, "Nothing connected", nullptr, uiFGColor());
	}
	else {
		GrBezierValueCurveDrawSettings drawSettings;
		if (mEnabled)
			drawSettings.enable();
		drawSettings.setShowKeyboard(mShowKeyboard);
		drawBezierValueCurve(dirtyRect, mBezierValueCurve, drawSettings);
	}

	if (mBezierValueCurveDragMode == BezierValueCurveDragMode::Select)
		drawDragRect(context, mDragRect);
	
	drawFocusFrame(context);


	context.restore();
}



void GrBezierValueCurveView::handleMouseDown(const GrEvent &event) noexcept {

	bezierValueCurveHandleMouseDown(event);
}



void GrBezierValueCurveView::handleMouseDrag(const GrEvent &event) noexcept {

	bezierValueCurveHandleMouseDrag(event);
}



void GrBezierValueCurveView::handleMouseUp(const GrEvent &event) noexcept {
	
	bezierValueCurveHandleMouseUp(event);
}



void GrBezierValueCurveView::handleRightMouseDown(const GrEvent &event) noexcept {

	bezierValueCurveHandleRightMouseDown(event);
}



void GrBezierValueCurveView::handleKeyDown(const GrEvent &event) noexcept {

	if (!mBezierValueCurve)
		return;

	if (event.isSingleKeyChar()) {
		switch (event.getKeyChar()) {
			case GrKeyCode::Backspace:
			case GrKeyCode::Delete:
				if (mBezierValueCurve->removeSelectedPoints() > 0) {
					bezierValueCurveUpdateAndAction(true);
				}
				break;
				
			case GrKeyCode::FunctionUpArrow:
				mRange.scrollUp();
				_mActionType = ActionType::ViewportChanged;
				fireAction();
				needsDisplay();
				break;
				
			case GrKeyCode::FunctionDownArrow:
				mRange.scrollDown();
				_mActionType = ActionType::ViewportChanged;
				fireAction();
				needsDisplay();
				break;
				
			case GrKeyCode::FunctionLeftArrow:
				mRange.scrollLeft();
				_mActionType = ActionType::ViewportChanged;
				fireAction();
				needsDisplay();
				break;
				
			case GrKeyCode::FunctionRightArrow:
				mRange.scrollRight();
				_mActionType = ActionType::ViewportChanged;
				fireAction();
				needsDisplay();
				break;
				
			case '+':
				mRange.zoomIn();
				_mActionType = ActionType::ViewportChanged;
				fireAction();
				needsDisplay();
				break;
				
			case '-':
				mRange.zoomOut();
				_mActionType = ActionType::ViewportChanged;
				fireAction();
				needsDisplay();
				break;

			case 'f':
				bezierValueCurveFitToView();
				break;

			case 't':
				if (mBezierValueCurve->alignSelectedPoints(GrAlignment::Top)) {
					bezierValueCurveUpdateAndAction(true);
				}
				break;

			case 'b':
				if (mBezierValueCurve->alignSelectedPoints(GrAlignment::Bottom)) {
					bezierValueCurveUpdateAndAction(true);
				}
				break;

			case 'c':
				if (mBezierValueCurve->alignSelectedPoints(GrAlignment::Center)) {
					bezierValueCurveUpdateAndAction(true);
				}
				break;

			case 'z':
				if (mBezierValueCurve->alignSelectedPoints(GrAlignment::Zero)) {
					bezierValueCurveUpdateAndAction(true);
				}
				break;

			case 'h':
				if (mBezierValueCurve->horizontalCenterSelectedPoints()) {
					bezierValueCurveUpdateAndAction(true);
				}
				break;

			case 'v':
				if (mBezierValueCurve->verticalCenterSelectedPoints()) {
					bezierValueCurveUpdateAndAction(true);
				}
				break;

			case 's': // TODO:!!!!!!
/*				if (mBezierValueCurve->horizontalTangentsSelectedPoints()) {
					bezierValueCurveUpdateAndAction(true);
				}
*/
				break;
			case 'a':
				if (event.isCommandPressed()) {
					mBezierValueCurve->selectAllPoints();
					needsDisplay();
				}
				break;

			case '1': bezierValueCurveSetTypeOfSelectedPoints(GrBezier::PointType::Linear); break;
			case '2': bezierValueCurveSetTypeOfSelectedPoints(GrBezier::PointType::Corner); break;
			case '3': bezierValueCurveSetTypeOfSelectedPoints(GrBezier::PointType::Smooth1); break;
			case '4': bezierValueCurveSetTypeOfSelectedPoints(GrBezier::PointType::Smooth2); break;
			case '5': bezierValueCurveSetTypeOfSelectedPoints(GrBezier::PointType::Left); break;
			case '6': bezierValueCurveSetTypeOfSelectedPoints(GrBezier::PointType::Right); break;

			default:
				break;
		}
	}
}



void GrBezierValueCurveView::geometryChanged() noexcept {

    // TODO:!!!!
/*    r64_t w = mRange.getWidth() / getWidth();
    r64_t h = mRange.getHeight() / getHeight();
    r64_t range = mRange.getWidth() / w * h;
    r64_t cx = mRange.getCenterX();

    mRange.mMinX = cx - range / 2;
    mRange.mMaxX = cx + range / 2;
    
    needsDisplay();*/
}
