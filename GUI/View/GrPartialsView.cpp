//
//  GrPartialsView.mm
//  GrLib
//
//  Created by Roald Christesen on 19.03.14.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//

#include "GrPartialsView.h"
#include "GrGraphicContext.h"
#include "GrNSView.h"
#include "GrPosRect.h"
#include "GrApp.h"



GrPartialsView::GrPartialsView(GrComponent *parent, const GrRectd &rect) : GrComponent(parent, rect) {

	mUIType = GrUIType::PartialsView;
	mNSView = [[GrNSView alloc] initForUI:this rect:rect];
	
	mCanGetFocus = true;
	mFlippedView = false;
	mBorderSize = 8;
	mNeedsRedrawAtMouseEnterAndExit = true;

	mDisplayMode = GrPartials::MODE_AMPLITUDE;

	mPartialOffset = 0;

	mHighlightOctaves = false;

	mZoomFactor = 32;
	mZoomReference = 8;
	mZoomMax = mZoomReference * 32;
	_updatePartialDimensions();

	mPartials = nullptr;
	
	mActivePartialIndex = -1;
}



GrPartialsView::~GrPartialsView() {
	
}



void GrPartialsView::drawAmplitudes() {
	/*
	 r32_t yScale = getYScale();
	 r32_t y = mBorderSize;
	 r32_t w = MAX(mPartialWidth, 1.0f);

	 r32_t alpha = mDisplayMode == GrPartials::MODE_AMPLITUDE ? 1.0f : 0.2f;
	 i32_t partialhighlightIndex = mActivePartialIndex;

	for (i32_t i = 0; i < mResolution; i++) {
	 r32_t x = getPartialX(i);
		
		if (i == partialhighlightIndex && mDisplayMode == GrPartials::MODE_AMPLITUDE) {
//			mPartialHighligthedColor.setFillColor(alpha);
			if (mHighlightOctaves)
				partialhighlightIndex *= 2;
		}
//		else
//			mPartialColor.setFillColor(alpha);
		
		GrRectd rect(x, y, w, mPartials->getAmplitude(i) * yScale);
		rect.fillRect();
	}
	 */
}



void GrPartialsView::drawPhases() {
/*
 r32_t height = getYScale() / 2 / M_PI;
 r32_t center = getHeight() / 2;

 r32_t alpha = mDisplayMode == GrPartials::MODE_PHASE ? 1.0f : 0.2f;
 i32_t partialhighlightIndex = mActivePartialIndex;

	for (i32_t i = 0; i < mResolution; i++) {
 r32_t x = getPartialX(i);
 r32_t y0 = center;
 r32_t y1 = center + mPartials->getPhase(i) * height;
		
		if (y0 > y1) {
 r32_t temp = y0;
			y0 = y1;
			y1 = temp;
		}
		
		if (i == partialhighlightIndex && mDisplayMode == GrPartials::MODE_PHASE) {
//			mPartialPhaseHighlightedColor.setFillColor(alpha);
			if (mHighlightOctaves)
				partialhighlightIndex *= 2;
		}
//		else
//			mPartialPhaseColor.setFillColor(alpha);
		
		GrRectd rect(x, y0, mPartialWidth, y1 - y0);
		rect.fillRect();
	}
*/
}



void GrPartialsView::draw(const GrRectd &dirtyRect) noexcept {
	/*
	GrGraphicContext context(this);
	GrDraw::saveState();

	if (!mMouseActive)
		_updateActivePartialIndex();
	
	GrRectd boundsRect = getBoundsRect();
	
	
	GrRGB bgColor;
	GrRGB fgColor;

	if (mEnabled) {
		bgColor = getUIColor(Gr::UI_COLOR_EDITOR_BG);
		fgColor = getUIColor(Gr::UI_COLOR_EDITOR_FG);

	 mPartialColor = getUIColor(Gr::UI_COLOR_EDITOR_COLOR1);
	 mPartialPhaseColor = getUIColor(Gr::UI_COLOR_EDITOR_COLOR2);
	}
	else {
		bgColor = getUIColor(Gr::UI_COLOR_EDITOR_BG);	// TODO:-----
		fgColor = getUIColor(Gr::UI_COLOR_EDITOR_FG);	// TODO:-----

	 mPartialColor = getUIColor(Gr::UI_COLOR_EDITOR_FG);	// TODO:-----
	 mPartialPhaseColor = getUIColor(Gr::UI_COLOR_EDITOR_FG);	// TODO:-----
	}

	
	 mPartialColor.mul(0.8f);
	 mPartialHighligthedColor = mPartialColor;
	 mPartialHighligthedColor.mul(1.5f);
	
	 mPartialPhaseColor.mul(0.8f);
	 mPartialPhaseHighlightedColor = mPartialPhaseColor;
	 mPartialPhaseHighlightedColor.mul(1.5f);



	// Draw the background

	bgColor.setFillColor();
	boundsRect.fillRect();

	
	if (hasPartials()) {
	 r32_t yScale = getYScale();
	 r32_t y = mBorderSize;
	 r32_t w = MAX(mPartialWidth, 1.0f);

		if (mMouseInView && mActivePartialIndex >= 0) {
	 r32_t x = getPartialX(mActivePartialIndex);
			GrRGB(0.0f).setFillColor();
			GrRectd(x, y, w, yScale).fillRect();
		}

		if (mDisplayMode == GrPartials::MODE_AMPLITUDE) {
			drawAmplitudes();
			drawPhases();
		}
		else {
			drawPhases();
			drawAmplitudes();
		}
		
		
		GrVec2d mousePos = getMousePos();


		// Draw info for active partial

		if (mActivePartialIndex >= 0 && (mMouseInView || mMouseActive)) {

			GrRGB color(0.9f, 0.1f, 0.0f);
			GrRectd infoRect = drawInfoRectAtPos(&context, &mousePos, 48, 24, &color);
			GrRGB infoTextColor(1.0f);
			
			char buffer[100];
			if (mMouseActive) {
				if (mDisplayMode == GrPartials::MODE_AMPLITUDE)
					sprintf(buffer, "%.1f", mPartials->getAmplitude(mActivePartialIndex) * 100.0);
				else
					sprintf(buffer, "%.2f", mPartials->getPhase(mActivePartialIndex));
			}
			else
				sprintf(buffer, "#%d", mActivePartialIndex);

//--			infoRect.drawCenteredText(buffer, getFont(), &infoTextColor);
		}


		if (GrApp::isDebugInfoInViews()) {

			GrRGB fontColor = getUIColor(Gr::UI_COLOR_EDITOR_FG);
			GrFontAttributes fontAttr(getFont(), &fontColor);
			GrAlignment alignment = GrAlignment::Left;
			
			char buffer[256];
			GrPosRect posRect(10, 10, boundsRect.mWidth, 16);
			
			sprintf(buffer, "mResolution: %d", mResolution);
//--			posRect.drawText(buffer, &fontAttr, alignment);
			posRect.down();

			sprintf(buffer, "mActivePartialIndex: %d", mActivePartialIndex);
//--			posRect.drawText(buffer, &fontAttr, alignment);
			posRect.down();

			sprintf(buffer, "zoom: %f", ((r32_t)mZoomFactor / mZoomReference));
//--			posRect.drawText(buffer, &fontAttr, alignment);
			posRect.down();
		}
	}
	else {
		drawCenteredMessage(&context, "Nothing connected");
	}


	drawFocusFrame(&context);

	
	GrDraw::restoreState();
	 */
}



void GrPartialsView::handleMouseDown(const GrEvent &event) noexcept {
	mActivePartialIndex = -1;
	
	if (!hasPartials())
		return;

	mDragMode = DRAG_NOTHING;
 
	if (event.isAltPressedOnly()) {
		mRememberedValue = mPartialOffset;
		mDragMode = DRAG_SCROLL_VIEW;
	}
	else if (mPartialWidth >= 1) {
		_updateActivePartialIndex();
		
		if (mActivePartialIndex >= 0) {
			if (event.isControlPressedOnly()) {
				mRememberedValue = getPartialValue(mActivePartialIndex);
				mDragMode = DRAG_PARTIAL_VALUE_PRECISE;
			}
			else {
				if (event.isCommandPressedOnly()) {
					mPrevChangedPartialIndex = mActivePartialIndex;
					mDragMode = DRAG_PARTIAL_PEN;
				}
				else
					mDragMode = DRAG_PARTIAL_VALUE;

				if (mDisplayMode == GrPartials::MODE_AMPLITUDE)
					mPartials->setAmplitude(mActivePartialIndex, getPartialAmplitudeAtPos(event.getMouseDownPos()));
				else
					mPartials->setPhase(mActivePartialIndex, getPartialPhaseAtPos(event.getMouseDownPos()));
			}
		}

		needsDisplay();
	}
}



void GrPartialsView::handleMouseDrag(const GrEvent &event) noexcept {
	
	if (!hasPartials())
		return;

	bool penMode = mDragMode == DRAG_PARTIAL_PEN;
	
	if (mDragMode == DRAG_PARTIAL_VALUE || penMode) {
		if (penMode)
			_updateActivePartialIndex();
			
		if (mDisplayMode == GrPartials::MODE_AMPLITUDE)
			mPartials->setAmplitude(mActivePartialIndex, getPartialAmplitudeAtPos(event.getMousePos()));
		else
			mPartials->setPhase(mActivePartialIndex, getPartialPhaseAtPos(event.getMousePos()));
		

		if (penMode) {
			mPartials->interpolate(mPrevChangedPartialIndex, mActivePartialIndex, mDisplayMode);
			mPrevChangedPartialIndex = mActivePartialIndex;
		}

		needsDisplay();
	}
	else if (mDragMode == DRAG_PARTIAL_VALUE_PRECISE) {
		r32_t value = mRememberedValue + event.getMouseDragDeltaY() / getYScale();
		
		if (mDisplayMode == GrPartials::MODE_AMPLITUDE)
			mPartials->setAmplitude(mActivePartialIndex, value);
		else
			mPartials->setPhase(mActivePartialIndex, value);

		needsDisplay();
	}
	else if (mDragMode == DRAG_SCROLL_VIEW) {
		setPartialOffset(mRememberedValue + round(event.getMouseDragDeltaX() / mPartialWidth));
		_updateActivePartialIndex();
		needsDisplay();
	}
}



void GrPartialsView::handleMouseUp(const GrEvent &event) noexcept {
	if (!hasPartials())
		return;

	mDragMode = DRAG_NOTHING;

	_updateActivePartialIndex();
	needsDisplay();
}



void GrPartialsView::handleMouseEntered(const GrEvent &event) noexcept {
	needsDisplay();
}



void GrPartialsView::handleMouseExited(const GrEvent &event) noexcept {
	
	needsDisplay();
}



void GrPartialsView::handleMouseMoved(const GrEvent &event) noexcept {
	
	if (hasPartials()) {
		_updateActivePartialIndex();
		needsDisplay();
 	}
}



void GrPartialsView::handleScrollWheel(const GrEvent &event) noexcept {

	setPartialOffset(mPartialOffset - round((event.getDeltaX())));
	_updateActivePartialIndex();
	needsDisplay();
}



void GrPartialsView::handleKeyDown(const GrEvent &event) noexcept {


	if (event.isSingleKeyChar()) {
	
		switch (event.getKeyChar()) {
			
			case GrKeyCode::FunctionLeftArrow:
				setPartialOffset(mPartialOffset - getPartialCountInView() / 2);
				needsDisplay();
				break;
				
			case GrKeyCode::FunctionRightArrow:
				setPartialOffset(mPartialOffset + getPartialCountInView() / 2);
				needsDisplay();
				break;
				
			case '+':
				zoomIn();
				break;

			case '-':
				zoomOut();
				break;
				
			case 'm':
				if (mDisplayMode == GrPartials::MODE_AMPLITUDE)
					mDisplayMode = GrPartials::MODE_PHASE;
				else
					mDisplayMode = GrPartials::MODE_AMPLITUDE;
				needsDisplay();
				break;

			default:
				break;
		}
	}
}


#pragma mark -

void GrPartialsView::setPartials(GrPartials *partials) {

	if (partials != mPartials) {
		GR_RELEASE(mPartials);
		GR_RETAIN(partials);
		mPartials = partials;
	}

	if (mPartials) {
		mResolution = mPartials->getResolution();
	}
	else
		mResolution = 0;
	
	needsDisplay();
}



bool GrPartialsView::hasPartial(i32_t index) {

	if (mPartials)
		return index >= 0 && index < mPartials->getResolution();
	return false;
}



void GrPartialsView::setPartialOffset(i32_t offset) {
	mPartialOffset = Gr::getClampedInt32(offset, 0, mResolution);
}



i32_t GrPartialsView::getPartialOffset() {
	return Gr::getClampedInt32(round(mPartialOffset), 0, mResolution);
}



i32_t GrPartialsView::getPartialCountInView() {
	return (i32_t)(getWidth() / (mPartialWidth + mPartialSpacing));
}



i32_t GrPartialsView::getPartialIndexAtPos(GrVec2d pos) {
	
	GrRectd rect(0, 0, mPartialWidth + mPartialSpacing, getHeight());

	for (i32_t i = 0; i < mResolution; i++) {
		rect.mX = getPartialX(i) - mPartialSpacing / 2;
		if (rect.hit(pos))
			return i;
	}

	return -1;
}



r32_t GrPartialsView::getPartialAmplitudeAtPos(GrVec2d pos) {
	
	r32_t amplitude = (pos.mY - mBorderSize) / getYScale();
	return Gr::getClampedReal32(amplitude);
}



r32_t GrPartialsView::getPartialPhaseAtPos(GrVec2d pos) {

	r32_t phase = (pos.mY - mBorderSize) / getYScale() * M_TAU - M_PI;
	return GR_IN_RANGE(phase, -M_PI, M_PI);
}



r32_t GrPartialsView::getPartialX(i32_t index) {

	return mBorderSize + ((index - getPartialOffset()) * (mPartialWidth + mPartialSpacing));
}



r32_t GrPartialsView::getPartialValue(i32_t index) {

	return hasPartial(index) ? mPartials->getValue(index, mDisplayMode) : 0.0f;
}



r32_t GrPartialsView::getYScale() {

	r32_t yScale = getHeight() - 2 * mBorderSize;
	return MAX(yScale, 1.0f);
}



void GrPartialsView::zoomIn() {

	if (mZoomFactor < mZoomMax) {
		mZoomFactor <<= 1;
		_updatePartialDimensions();
		_updateActivePartialIndex();
		needsDisplay();
	}
}



void GrPartialsView::zoomOut() {

	if (mZoomFactor > 1) {
		mZoomFactor >>= 1;
		_updatePartialDimensions();
		_updateActivePartialIndex();
		needsDisplay();
	}
}



void GrPartialsView::_updatePartialDimensions() {
	
	mPartialWidth = (r32_t)mZoomFactor / mZoomReference;
	mPartialSpacing = mPartialWidth / 8.0f;

	if (mZoomFactor >= mZoomReference)
		Gr::clampReal32(mPartialSpacing, 1.0f, 2.0f);
}



void GrPartialsView::_updateActivePartialIndex() {

	if (mMouseInView)
		mActivePartialIndex = getPartialIndexAtPos(getMousePos());
}
