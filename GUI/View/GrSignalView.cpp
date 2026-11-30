//
//  GrSignalView.cpp
//  GrLib
//
//  Created by Roald Christesen on 21.03.14.
//

#include "GrSignalView.h"
#include "GrFix.h"
#include "GrNSView.h"
#include "GrGraphicContext.h"
#include "GrSignal.h"
#include "GrApp.h"
#include "GrIcon.h"
#include "GrSlider.h"
#include "GrTextField.h"
#include "GrRect.h"
#include "GrPosRect.h"
#include "GrAudio.h"
#include "GrView.h"



GrSignalView::GrSignalView(const GrRectd &rect, i32_t tag) : GrViewport(rect, tag) {
	
	mComponentType = GrComponentType::SignalView;
	mFlippedView = true;
	mCanGetFocus = true;
    mKeepProportions = false;
	
	setRange(0, 1000, -1, 1);
	setScrollEnabled(true, false);


    // TODO: Dynamic allocation in method setSignal
	mDisplaySampleValues = (r32_t *)malloc((size_t)mMaxDisplaySampleCount * sizeof(r32_t));
	

	// Colors
	
	mLeftRegionColor.setHSV(135.0f / 360, 0.7f, 0.7f);
	mRightRegionColor.setHSV(0, 0.7f, 0.7f);


	// UI elements
	
	mZoomInIcon = GrApp::iconByIndex(GrApp::IconIndex::TinyPlus);
	mZoomOutIcon = GrApp::iconByIndex(GrApp::IconIndex::TinyMinus);
	mArrowLeftIcon = GrApp::iconByIndex(GrApp::IconIndex::TinyLeftArrow);
	mArrowRightIcon = GrApp::iconByIndex(GrApp::IconIndex::TinyRightArrow);
}



GrSignalView::~GrSignalView() {

	GR_RELEASE(mSignal);

	free(mDisplaySampleValues);
	delete [] mRegionRectArray;
	
	GR_RELEASE(mBezierValueCurve);
}



GrSignalView *GrSignalView::add(GrView *view, const GrRectd &rect, i32_t tag) {
	
	GrSignalView *signalView = nullptr;
	if (view) {
		signalView = new GrSignalView(rect, tag);
		if (signalView) {
			view->addComponent(signalView);
		}
	}

	return signalView;
}



bool GrSignalView::setEnabled(bool enabled) noexcept {

	return true;
}



void GrSignalView::drawRegionHandles(GrGraphicContext &gc, const GrRectd &dirtyRect) noexcept {
	
	if (!mSignal)
		return;
	
	GrRGB bgColor = uiColor(Gr::UI_COLOR_WAVE_BG);
	GrRGB colors[GrSignalRegion::COLOR_COUNT];
	
	colors[GrSignalRegion::COLOR_INDEX_SELECTED] = uiColor(Gr::UI_COLOR_WAVE);
	colors[GrSignalRegion::COLOR_INDEX_NORMAL] = colors[GrSignalRegion::COLOR_INDEX_SELECTED];
	colors[GrSignalRegion::COLOR_INDEX_NORMAL].setBlend(bgColor, 0.5f);
	
	colors[GrSignalRegion::COLOR_INDEX_LOCKED_SELECTED] = uiColor(Gr::UI_COLOR_WAVE);
	colors[GrSignalRegion::COLOR_INDEX_LOCKED] = colors[GrSignalRegion::COLOR_INDEX_LOCKED_SELECTED];
	colors[GrSignalRegion::COLOR_INDEX_LOCKED].setBlend(bgColor, 0.5f);
	
	
	GrSignalRegionRect *regionRect = mRegionRectArray;
	for (i32_t i = 0; i < mRegionInViewCount; i++) {
		
		i32_t colorIndex = regionRect->mRegion->handleColorIndex(regionRect->mRegion == mCurrentRegion);
		
		GrRectd rect = *regionRect;
		rect.mX += 1;
		rect.mWidth -= 2;
		
        gc.setFillColor(colors[colorIndex], 0.4f);
        gc.fillRect(rect, 2);
		
		regionRect++;
	}
}



void GrSignalView::draw(const GrRectd &dirtyRect) noexcept {

	GrGraphicContext gc(this);
    gc.save();

	_updateValues();


	GrRectd boundsRect = this->boundsRect();
	r32_t width = boundsRect.mWidth;
	r32_t height = boundsRect.mHeight;

	bool showRegion = mEnabled && mShowRegions && hasCurrentRegion();
	r32_t dimAlpha = 0.5f;


	// Colors

	GrRGB gridColor = uiColor(Gr::UI_COLOR_GRID);
	GrRGB subGridColor = uiColor(Gr::UI_COLOR_SUBGRID);
	GrRGB selectionColor = uiColor(Gr::UI_COLOR_EDITOR_COLOR1);
	GrRGB regionLineColor = uiColor(Gr::UI_COLOR_EDITOR_FG);
	GrRGB lockedRegionLineColor = regionLineColor;	// TODO

	GrRGB bgColor = uiColor(Gr::UI_COLOR_WAVE_BG);
	GrRGB bgSelectedColor = uiColor(Gr::UI_COLOR_WAVE_BG_SELECTED);
	GrRGB fgColor = uiColor(Gr::UI_COLOR_EDITOR_FG);
	
	GrRGB waveColor = uiColor(Gr::UI_COLOR_WAVE);
	if (!mEnabled)
		waveColor.setBlend(bgColor, 0.7f);

	//
	
	GrComponentText infoText[6];
	i32_t infoTextIndex = 0;

	
	// Background
	
    gc.setFillColor(bgColor);
    gc.fillRect(boundsRect);
	

	// Infinity db line
	
	GrRectd lineRect(0, yToView(0), width, 1);
    gc.setFillColor(fgColor, 0.4f);
    gc.fillRect(lineRect);
	
	
	// 0, -10, -20 db lines
	
	lineRect.mY = yToView(1);
    gc.fillRect(lineRect);
	lineRect.mY = yToView(-1);
    gc.fillRect(lineRect);

    gc.setFillColor(fgColor, 0.1f);

	lineRect.mY = yToView(GrAudio::amplitudeFromDezibel(-10));
    gc.fillRect(lineRect);
	lineRect.mY = yToView(-GrAudio::amplitudeFromDezibel(-10));
    gc.fillRect(lineRect);

	lineRect.mY = yToView(GrAudio::amplitudeFromDezibel(-20));
    gc.fillRect(lineRect);
	lineRect.mY = yToView(-GrAudio::amplitudeFromDezibel(-20));
    gc.fillRect(lineRect);


	// Highlight selection
	
	if (mEnabled && mCanSelect && hasSelection()) {
		
		r32_t x1 = xToView(mSelectionSampleIndex[0]);
		r32_t x2 = xToView(mSelectionSampleIndex[1]);
		
		GrFont *font = GrApp::smallUiFont();
		
		GrRectd dragRect(x1, 8, x2 - x1, height - 16);
		drawDragRect(gc, dragRect);
		
		GrRectd textRect(0, height - 24, 100, 20);
		char text[100];
		textRect.mX = ((x1 < x2) ? x1 : x2) - 100 - 6;
		if (mSelectionSampleIndex[0] < mSelectionSampleIndex[1])
			snprintf(text, 100, "%d", mSelectionSampleIndex[0]);
		else
			snprintf(text, 100, "%d", mSelectionSampleIndex[1]);
		infoText[infoTextIndex].set(text, textRect, font, fgColor, 1, GrAlignment::Right);
		infoTextIndex++;


		if (mSelectionSampleIndex[1] > mSelectionSampleIndex[0])
			snprintf(text, 100, "%d", mSelectionSampleIndex[1]);
		else
			snprintf(text, 100, "%d", mSelectionSampleIndex[0]);
		textRect.mX = ((x1 > x2) ? x1 : x2) + 6;
		infoText[infoTextIndex].set(text, textRect, font, fgColor, 1, GrAlignment::Left);
		infoTextIndex++;
						
		textRect.mX = dragRect.centerX() - 50;
		textRect.mY = 4;
		snprintf(text, 100, "%d", std::abs(mSelectionSampleIndex[0] - mSelectionSampleIndex[1] + 1));
		infoText[infoTextIndex].set(text, textRect, font, fgColor, 1, GrAlignment::Center);
		infoTextIndex++;
	}
	
	
	// Region handles
	
	if (mEnabled && mShowRegions) {

		drawRegionHandles(gc, dirtyRect);
		

		// Active region
		
		if (hasCurrentRegion()) {
			
			GrRectd iconRect;
			r32_t iconSize = 18;
			r32_t iconRadius = 3;
			GrRGB iconBGColor = bgColor;
			GrRGB iconBorderColor = fgColor;
			GrRGB iconColor(0.0f);
			GrIcon *zoomIcon = (mSamplesPerPixel < 0.1) ? mZoomOutIcon : mZoomInIcon;
			
			r32_t lineWidth = 2;
			GrRectd lineRect(0, 0, lineWidth, height);
			
			r32_t leftX = xToView(mCurrentRegion->left());
			r32_t rightX = xToView(mCurrentRegion->right());
			r32_t w = 10;
			r32_t r = 7;
			r32_t iconOffs = 0;
			if (rightX - leftX < r * 2)
				iconOffs = (r * 2 - (rightX - leftX)) / 2;
				
				
			if (leftX > -w && leftX < width + w) {
					
				lineRect.mX = leftX - lineWidth;
                gc.setFillColor(mLeftRegionColor);
                gc.fillRect(lineRect);
					
				if (!mCurrentRegion->isLocked()) {
						
					iconRect.set(leftX - iconSize, height - 30, iconSize);
					mUIIconRect[0] = iconRect;
                    gc.drawIconInRoundRect(mArrowRightIcon, iconRect, 0, 0, iconRadius, iconRadius, mLeftRegionColor, iconColor, iconBorderColor, 0, 1, 1, 0.5f);
						
					iconRect.mY -= iconSize + 2;
					mUIIconRect[1] = iconRect;
                    gc.drawIconInRoundRect(zoomIcon, iconRect, 0, 0, iconRadius, iconRadius, mLeftRegionColor, iconColor, iconBorderColor, 0, 1, 1, 0.5f);
				}
			}
			
			
			if (rightX > -w && rightX < width + w) {
				
				lineRect.mX = rightX;
                gc.setFillColor(mRightRegionColor);
                gc.fillRect(lineRect);
				
				if (!mCurrentRegion->isLocked()) {
					
					iconRect.set(rightX, height - 30, iconSize);
					mUIIconRect[2] = iconRect;
                    gc.drawIconInRoundRect(mArrowLeftIcon, iconRect, iconRadius, iconRadius, 0, 0, mRightRegionColor, iconColor, iconBorderColor, 0, 1, 1, 0.5f);
					
					iconRect.mY -= iconSize + 2;
					mUIIconRect[3] = iconRect;
                    gc.drawIconInRoundRect(zoomIcon, iconRect, iconRadius, iconRadius, 0, 0, mRightRegionColor, iconColor, iconBorderColor, 0, 1, 1, 0.5f);
				}
			}
			
			if (leftX < width && rightX >= 0) {
				r32_t lx = GR_MAX(leftX, 0);
				r32_t rx = GR_MIN(rightX, width);
				char text[100];
				r32_t freq = (r32_t)mSignal->sampleRate() / mCurrentRegion->length();
				snprintf(text, 100, "%d samples, %.2f Hz", mCurrentRegion->length(), freq);
				infoText[infoTextIndex].set(text, GrRectd(lx, height - 80, rx - lx, 80), nullptr, fgColor);
				infoTextIndex++;
			}
		}
	}
		
		
	// Draw the wave
	
	if (mSamplesInViewCount > 0 && mSamplesUpdateValid) {

		r64_t x = mLineStartX;
        gc.moveToPoint(x, mDisplaySampleValues[0]);
		for (i32_t i = 1; i < mSamplesDrawCount; i++) {
			x += mLineXStep;
            gc.lineToPoint(x, mDisplaySampleValues[i]);
		}
		
		
		r32_t alpha = Gr::remapclampedf(64, 1024, 1, 0.8f, mSamplesPerPixel);
        // strokeWidth < 0.5 for optimal render speed, also with Retina display
        r32_t strokeWidth = Gr::remapclampedf(0.1f, 16, 2, 0.49f, mSamplesPerPixel);
		
        gc.setStrokeColor(waveColor, alpha);
        gc.setStrokeWidth(strokeWidth);
        gc.setStrokeJoinStyle(GrStrokeJoinStyle::Round);
        gc.strokePath();
		
		if (mSamplesPerPixel < 0.1) {
			
			// Draw a dot at each sample value
			
            gc.setFillColor(waveColor);

			r64_t x = mLineStartX;
			for (i32_t i = 0; i < mSamplesDrawCount; i++) {
                gc.fillCircle(x, mDisplaySampleValues[i], 2.5);
				x += mLineXStep;
			}
		}
    }


	if (showRegion) {
		
		r32_t regionLeftX = this->regionLeftX();
		r32_t regionRightX = this->regionRightX();
		
        gc.setFillColor(bgColor, dimAlpha);
		
		GrRectd dimRect(0, 0, 0, boundsRect.mHeight);
		
		if (regionLeftX > 0) {
			dimRect.mWidth = regionLeftX;
            gc.fillRect(dimRect);
		}
		
		if (regionRightX < boundsRect.mWidth) {
			dimRect.mX = regionRightX;
			dimRect.mWidth = boundsRect.mWidth - regionRightX;
            gc.fillRect(dimRect);
		}
	}


	//

	if (mBezierValueCurve && mShowBezierValueCurve) {
		GrBezierValueCurveDrawSettings settings;
		if (mEditMode == EditMode::BezierValueCurve && mEnabled)
			settings.enable();
		drawBezierValueCurve(dirtyRect, mBezierValueCurve, settings);
	}

	
	
	if (mSignal && mSignal->channelCount() > 1) {

        // If there is more than one channel,show an indicator/selector

        GrPosRect rect(6, 6, 8, 8);
		rect.setSpacing(4);
		for (i32_t i = 0; i < mSignal->channelCount(); i++) {
			if (i == mChannel)
                gc.setFillColor(GrRGB::gWhite);
			else
                gc.setFillColor(GrRGB::gWhite, 0.2f);
            gc.fillOval(rect);
			rect.right();
		}
	}
	

	//
	
	if (GrApp::isDebugInfoInViews()) {

		GrVec2d pos(10, 10);
		char buffer[200];
	
        snprintf(buffer, 200, "x: %f, %f, diff: %f", mRange.mMinX, mRange.mMaxX, mRange.mMaxX - mRange.mMinX);
        gc.drawDebugText(buffer, pos);
		snprintf(buffer, 200, "y: %f, %f", mRange.mMinY, mRange.mMaxY);
        gc.drawDebugText(buffer, pos);
		snprintf(buffer, 200, "samplesInViewCount: %d, samplesPerPixel: %f", mSamplesInViewCount, mSamplesPerPixel);
        gc.drawDebugText(buffer, pos);
		snprintf(buffer, 200, "firstSampleIndex: %d, lastSampleIndex: %d, sampleStep: %d", mFirstSampleIndex, mLastSampleIndex, mSampleStep);
        gc.drawDebugText(buffer, pos);
		snprintf(buffer, 200, "firstVisibleSampleIndex: %d", mFirstVisibleSampleIndex);
        gc.drawDebugText(buffer, pos);
		snprintf(buffer, 200, "samplesDrawCount: %d", mSamplesDrawCount);
        gc.drawDebugText(buffer, pos);
	}
	
	if (infoTextIndex > 0) {
		for (i32_t i = 0; i < infoTextIndex; i++) {
			infoText[i].draw(gc);
		}
	}
	
    
    if (!mSamplesUpdateValid) {
        // TODO: Implement!
    }


	//
	
	drawFocusFrame(gc);

    gc.restore();
}



void GrSignalView::handleMouseDown(const GrEvent &event) noexcept {
	
	mDragMode = DragMode::Nothing;
	mDragStarted = false;
	
	GrVec2d mouseDownPos = event.getMouseDownPos();
	
	if (!mSignal)
		return;
	
	if (event.isAltPressedOnly()) {
		mDragMode = DragMode::ZoomX;
		return;
	}
	
	if (event.isAltPressed() && event.isShiftPressed()) {
		mDragMode = DragMode::ZoomY;
		return;
	}
	
	
	for (i32_t i = 0; i < 4; i++) {
		
		if (mUIIconRect[i].hit(mouseDownPos)) {
			
			switch (i) {
				case 0:	showRegionRight(); break;
				case 2:	showRegionLeft(); break;
				case 1: zoomRegionLeft(); break;
				case 3: zoomRegionRight(); break;
			}
			
			return;
		}
	}
	
	
	if (mShowRegions && hasCurrentRegion()) {
		
		if (!mCurrentRegion->isLocked()) {
			r32_t leftRegionDistance  = std::fabs(mouseDownPos.mX - regionLeftX());
			r32_t rightRegionDistance = std::fabs(mouseDownPos.mX - regionRightX());
			
			if (leftRegionDistance < 8 && leftRegionDistance < rightRegionDistance) {
				
				mRememberedSampleIndex = mCurrentRegion->left();
				
				if (!mCurrentRegion->isLocked())
					mDragMode = DragMode::RegionLeft;
					
					return;
			}
			
			if (rightRegionDistance < 8 && rightRegionDistance < leftRegionDistance) {
				
				mRememberedSampleIndex = mCurrentRegion->right();
				
				if (!mCurrentRegion->isLocked())
					mDragMode = DragMode::RegionRight;
					
					return;
			}
		}
	}
	
	
	if (mShowRegions) {
		
		for (i32_t i = 0; i < mRegionInViewCount; i++) {
			
			GrSignalRegionRect *regionRect = &(mRegionRectArray[i]);
			if (regionRect->hit(mouseDownPos)) {
				
				if (regionRect->mRegion != mCurrentRegion) {
					mCurrentRegion = regionRect->mRegion;
					fireActionAndDisplay();
				}
				
				mRememberedSampleIndex = mCurrentRegion->left();
				
				if (!mCurrentRegion->isLocked())
					mDragMode = DragMode::Region;
					
					return;
			}
		}
	}
	
	
	if (mCanSelect) {
		
		mSelectionSampleIndex[0] = sampleIndexFromViewX(mouseDownPos.mX);
		mSelectionSampleIndex[1] = -1;
		mDragMode = DragMode::Select;
		
		needsDisplay();
		
		return;
	}
}



void GrSignalView::handleMouseDrag(const GrEvent &event) noexcept {
	
	if (mDragMode == DragMode::ZoomX) {
		mZoomXEnabled = true;
		mZoomYEnabled = false;
		dragZoom(event);
		return;
	}

	if (mDragMode == DragMode::ZoomY) {
		mZoomXEnabled = false;
		mZoomYEnabled = true;
		mUseFixPivotY = true;
		dragZoom(event);
        return;
	}


	i32_t deltaSamples = (i32_t)std::round(samplesForWidth(event.getMouseDragDeltaX()));
	
	
	if (mShowRegions && hasCurrentRegion()) {
		
		if (!mDragStarted && std::fabs(event.getMouseDragDeltaX()) > mDragThreshold) {
			mDragStarted = true;
		}

		if (!mDragStarted)
			return;
		
		i32_t leftSampleIndex = mCurrentRegion->left();
		i32_t rightSampleIndex = mCurrentRegion->right();
		i32_t newSampleIndex = mRememberedSampleIndex + deltaSamples;
		
		switch (mDragMode) {

			case DragMode::RegionLeft:
				if (newSampleIndex >= rightSampleIndex)
					newSampleIndex = rightSampleIndex - 1;
				if (newSampleIndex != leftSampleIndex) {
					mCurrentRegion->setLeft(newSampleIndex);
					fireActionAndDisplay();
					return;
				}
				break;
			
			case DragMode::RegionRight:
				if (newSampleIndex <= leftSampleIndex)
					newSampleIndex = leftSampleIndex + 1;
				if (newSampleIndex != rightSampleIndex) {
					mCurrentRegion->setRight(newSampleIndex);
					fireActionAndDisplay();
					return;
				}
				break;

			case DragMode::Region:
				{
					i32_t lMax = mSignal->length() - mCurrentRegion->length();
					i32_t l = GR_IN_RANGE(newSampleIndex, 0, lMax);
					i32_t r = l + mCurrentRegion->length() - 1;
					mCurrentRegion->setLeftAndRight(l, r);
					fireActionAndDisplay();
					return;
				}
				break;

			default:
				break;
		}
	}
	

	if (mDragMode == DragMode::Select) {
		
		mSelectionSampleIndex[1] = sampleIndexFromViewX(event.getMouseX());
		needsDisplay();
		return;
	}
}



void GrSignalView::handleMouseUp(const GrEvent &event) noexcept {
	
	mDragMode = DragMode::Nothing;
}



void GrSignalView::handleKeyDown(const GrEvent &event) noexcept {
	
	if (event.isSingleKeyChar()) {
		
		switch (event.getKeyChar()) {

			case GrKeyCode::FunctionLeftArrow:
				if (event.isAltPressedOnly())
					slipRegionRight();
				else
					scrollRight();
				break;

			case GrKeyCode::FunctionRightArrow:
				if (event.isAltPressedOnly())
					slipRegionLeft();
				else
					scrollLeft();
				break;

			case '+':
				zoomX(2);
				break;

			case '-':
				zoomX(0.5f);
				break;

			case '1': setChannel(0); break;
			case '2': setChannel(1); break;
			case '3': setChannel(2); break;
			case '4': setChannel(3); break;
			case '5': setChannel(4); break;
			case '6': setChannel(5); break;
			case '7': setChannel(6); break;
			case '8': setChannel(7); break;

			case 'r': zoomRegion(); break;
			case 'f': zoomFit(); break;
			case 's': showRegionLeft(); break;
			case 'e': showRegionRight(); break;
			case 'i': setRegionLeftToMouseX(); break;
			case 'o': setRegionRightToMouseX(); break;
			case 'n': addRegionAtSelection(); break;
			case 'l': toggleRegionLock(); break;

			default:
				break;
		}
	}
}



void GrSignalView::handleMagnification(const GrEvent &event) noexcept {
	
	mRange.zoomX(event.getValue(), posFromView(event.getMousePos()).mX);
	fireActionAndDisplay();
}



i32_t GrSignalView::lastSampleIndex() const noexcept {
	
	return mSignal ? mSignal->lastSampleIndex() : 0;
}



bool GrSignalView::hasSelection() const noexcept{
	
	return mSelectionSampleIndex[0] >= 0 && mSelectionSampleIndex[1] >= 0 && (mSelectionSampleIndex[1] != mSelectionSampleIndex[0]);
}



void GrSignalView::removeSelection() noexcept {
	
	mSelectionSampleIndex[0] = -1;
	mSelectionSampleIndex[1] = -1;
	fireAction();
	needsDisplay();
}



bool GrSignalView::isSampleInView(i32_t index) const noexcept {

	return (r64_t)index >= mRange.mMinX && (r64_t)index <= mRange.mMaxX;
}



bool GrSignalView::isRegionInView(const GrSignalRegion *region) const noexcept {
	
	if (region)
		return !(region->right() < mRange.mMinX || region->left() > mRange.mMaxX);
	
	return false;
}



void GrSignalView::slipRegionLeft() noexcept {
	
	if (isRegionInView()) {
		mCurrentRegion->slipLeft();
		centerAtIndex(mCurrentRegion->center());
	}
}



void GrSignalView::slipRegionRight() noexcept {
	
	if (isRegionInView()) {
		mCurrentRegion->slipRight();
		centerAtIndex(mCurrentRegion->center());
	}
}



void GrSignalView::scrollLeft() noexcept {

	mRange.scrollX(mRange.width() / 4.0);
	fireActionAndDisplay();
}



void GrSignalView::scrollRight() noexcept {
	
	mRange.scrollX(-mRange.width() / 4.0);
	fireActionAndDisplay();
}



void GrSignalView::centerAtIndex(i32_t index) noexcept {
	
    index = Gr::clampInt32(index, 0, lastSampleIndex());
	r64_t w = mRange.width();
	mRange.mMinX = index - w / 2;
	mRange.mMaxX = index + w / 2;
	fireActionAndDisplay();
}



void GrSignalView::zoomUpToOneSamplePerPixel() noexcept {
	
	r64_t c = mRange.centerX();
	r64_t w = width() / 2.0;
	setXRange(c - w, c + w);
}



void GrSignalView::zoomToRegion(GrSignalRegion *region) noexcept {
	
	if (!region)
		region = mCurrentRegion;
		
	if (region) {
		r64_t rangeWidth = region->right() - region->left();
		mRange.mMinX = region->left() - rangeWidth / 10.0;
		mRange.mMaxX = region->right() + rangeWidth / 10.0;
		fireActionAndDisplay();
	}
}



void GrSignalView::zoomRegion() noexcept {
	
	zoomToRegion(mCurrentRegion);
}



void GrSignalView::zoomRegionLeft() noexcept {

	if (hasCurrentRegion()) {
		
		if (mSamplesPerPixel < 0.1) {
			zoomRegion();
		}
		else {
			r64_t rangeWidth = (width() - mMarginX * 2) * 0.1;
			mRange.mMinX = mCurrentRegion->left() - rangeWidth / 5.0;
			mRange.mMaxX = mRange.mMinX + rangeWidth;
			fireActionAndDisplay();
		}
	}
}



void GrSignalView::zoomRegionRight() noexcept {
	
	if (hasCurrentRegion()) {
		if (mSamplesPerPixel < 0.1) {
			zoomRegion();
		}
		else {
			r64_t rangeWidth = (width() - mMarginX * 2) * 0.1;
			mRange.mMaxX = mCurrentRegion->right() + rangeWidth / 5.0;
			mRange.mMinX = mRange.mMaxX - rangeWidth;
			fireActionAndDisplay();
		}
	}
}



void GrSignalView::zoomFit() noexcept {
	
	if (hasSelection()) {
		setXRange(mSelectionSampleIndex[0], mSelectionSampleIndex[1]);
		removeSelection();
	}
	else {
		setXRange(0, lastSampleIndex());
		removeSelection();
	}
}



void GrSignalView::showRegionLeft() noexcept {
	
	if (hasCurrentRegion()) {

		r64_t w = mRange.width();
		mRange.mMinX = mCurrentRegion->left() - w / 5.0;
		mRange.mMaxX = mRange.mMinX + w;

		fireActionAndDisplay();
	}
}



void GrSignalView::showRegionRight() noexcept {
	
	if (hasCurrentRegion()) {

		r64_t w = mRange.width();
		mRange.mMaxX = mCurrentRegion->right() + w / 5.0;
		mRange.mMinX = mRange.mMaxX - w;
		
		fireActionAndDisplay();
	}
}



void GrSignalView::setRegionLeftToMouseX() noexcept {
	
	if (hasCurrentRegion() && !mCurrentRegion->isLocked()) {
 
		i32_t leftIndex = sampleIndexFromViewX(mouseX());
        leftIndex = Gr::clampInt32(leftIndex, 0, lastSampleIndex() - 1);
		i32_t rightIndex = mCurrentRegion->right();
        rightIndex = Gr::clampInt32(rightIndex, leftIndex + 1, lastSampleIndex());
		
		mCurrentRegion->setLeftAndRight((i32_t)leftIndex, (i32_t)rightIndex);

		fireActionAndDisplay();
	}
}



void GrSignalView::setRegionRightToMouseX() noexcept {
	
	if (hasCurrentRegion()) {

		i32_t rightIndex = sampleIndexFromViewX(mouseX());
        rightIndex = Gr::clampInt32(rightIndex, 1, lastSampleIndex());
		i32_t leftIndex = mCurrentRegion->left();
        leftIndex = Gr::clampInt32(leftIndex, 0, rightIndex - 1);
		
		mCurrentRegion->setLeftAndRight((i32_t)leftIndex, (i32_t)rightIndex);
		
		fireActionAndDisplay();
	}
}



void GrSignalView::addRegionAtSelection() noexcept {
	
	if (hasSelection() && mSignal) {
		
		mCurrentRegion = (GrSignalRegion *)mSignal->addRegion(GrString("Unnamed"), -1, mSelectionSampleIndex[0], mSelectionSampleIndex[1]);
		removeSelection();
		
		fireActionAndDisplay();
	}
}



void GrSignalView::toggleRegionLock() noexcept {
	
	if (hasCurrentRegion()) {
		mCurrentRegion->toggleLocked();
		needsDisplay();
	}
}



void GrSignalView::setSignal(GrSignal *signal) noexcept {

	removeSelection();
	
	if (signal) {
		if (signal->dataType() != GrDataType::Real32)		// TODO: Support other data types
			signal = nullptr;
	}
	
	GR_RELEASE(mSignal);
	
	mSignal = signal;
	mCurrentRegion = nullptr;
	
	if (mSignal) {

		GR_RETAIN(mSignal);
		
//		mCurrentRegion = (GrSignalRegion *)mSignal->getFirstRegion();	// TODO:
		setRange(0, mSignal->lastSampleIndex(), -1, 1);
	}
	
	needsDisplay();
}



bool GrSignalView::canEditRegion() const noexcept {
	
	return hasCurrentRegion() ? !mCurrentRegion->isLocked() : false;
}



bool GrSignalView::selectRegion(GrSignalRegion *region) noexcept {
	
	if (mSignal && mCurrentRegion != region) {

		GrSignalRegion *r = (GrSignalRegion *)mSignal->firstRegionPtr();
		while (r) {
			if (r == region) {
				mCurrentRegion = region;
				needsDisplay();
				return true;
			}
			
			r = (GrSignalRegion *)r->next();
		}

	}
	
	return false;
}



bool GrSignalView::isRegionLeftInView() const noexcept {
	
	return hasCurrentRegion() ? isSampleInView(mCurrentRegion->left()) : false;
}



bool GrSignalView::isRegionRightInView() const noexcept {
	
	return hasCurrentRegion() ? isSampleInView(mCurrentRegion->right()) : false;
}



bool GrSignalView::isRegionInView() const noexcept {
	
	if (hasCurrentRegion())
		return isSampleInView(mCurrentRegion->left()) & isSampleInView(mCurrentRegion->left());
		return false;
}



r32_t GrSignalView::regionLeftX() const noexcept {
	
	return hasCurrentRegion() ? xToView(mCurrentRegion->left()) : 0;
}



r32_t GrSignalView::regionRightX() const noexcept {
	
	return hasCurrentRegion() ? xToView(mCurrentRegion->right()) : 0;
}



void GrSignalView::regionRect(GrSignalRegion *region, GrRectd &outRect) const noexcept {
	
	if (region) {
		r32_t x0 = xToView(region->left());
		r32_t x1 = xToView(region->right());
		outRect.set(x0, 0, x1 - x0, height());
	}
}



GrRectd GrSignalView::regionHandleRect(GrSignalRegion *region) const noexcept {
	
	if (!region)
		return GrRectd();
		
	// -0.001 is a tolerance to avoid flickering in display after sorting the regions
	
	r32_t x0 = xToView(region->left());
	r32_t x1 = xToView(region->right() - 0.001f);
	
	r32_t width = x1 - x0;
	return GrRectd(x0, 12, GR_MAX(width, mRegionHandleMinWidth), mRegionHandleSize);
}



void GrSignalView::manageRegionRectArray(i32_t n) noexcept {

	if (n > mRegionRectArrayCapacity) {
		
		mRegionRectArrayCapacity = n + 32;
		delete [] mRegionRectArray;
		mRegionRectArray = new GrSignalRegionRect[mRegionRectArrayCapacity];
	}
}



void GrSignalView::setChannel(i32_t channel) noexcept {

	if (mSignal) {
		if (mSignal->hasChannelAndData(channel) && channel != mChannel) {
			mChannel = channel;
			needsDisplay();
		}
	}
}



i32_t GrSignalView::sampleIndexFromViewX(r32_t x) const noexcept {

	i64_t index = std::round(xFromView(x));
	i64_t lastIndex = lastSampleIndex();
	return (i32_t)(index < 0 ? 0 : (index > lastIndex ? lastIndex : index));
}


r64_t GrSignalView::samplesInView() const noexcept {

	return mRange.width();
}



r64_t GrSignalView::samplesPerPixel() const noexcept {

	return width() > 0 ? mRange.width() / width() : 0.0;
}



r64_t GrSignalView::samplesForWidth(r32_t width) const noexcept {

	return samplesPerPixel() * width;
}



void GrSignalView::_updateValues() noexcept {
	
	_updateSampleValues();
	_updateRegionValues();
}



void GrSignalView::_updateSampleValues() noexcept {

    mSamplesUpdateValid = false;
    mSamplesInViewCount = 0;


    // Center vertical

	mRange.mMaxY = (mRange.mMaxY - mRange.mMinY) / 2.0;
	mRange.mMinY = -mRange.mMaxY;


	if (!mSignal)
		return;

	i32_t n = mSignal->length();
	mFirstSampleIndex = (i32_t)Gr::clampReal64(mRange.mMinX, 0, INT32_MAX);
	mLastSampleIndex = (i32_t)Gr::clampReal64((i32_t)mRange.mMaxX, mFirstSampleIndex, n - 1);
	mSamplesInViewCount = mLastSampleIndex - mFirstSampleIndex + 1;
	mSamplesPerPixel = (mRange.mMaxX - mRange.mMinX) / width();

    mSampleStep = (i32_t)(mSamplesPerPixel / 4.0);
	if (mSampleStep > 512) {
		mSampleStep = 512;		// TODO!!!
	}
	else if (mSampleStep < 1) {
		mSampleStep = 1;
	}
	else {
		for (i32_t step = 256; step > 1; step /= 2) {
			if (mSampleStep > step) {
				mSampleStep = step;
				break;
			}
		}
	}
		
	mFirstSampleIndex = (mFirstSampleIndex / mSampleStep) * mSampleStep;
	if (mFirstSampleIndex < 0)
		mFirstSampleIndex += mSampleStep;
	
	mLastSampleIndex = Gr::clampInt32(mLastSampleIndex + mSampleStep * 2, 0, mSignal->lastSampleIndex());

	
	i32_t sStep = mSignal->sampleStep() * mSampleStep;
	mFirstVisibleSampleIndex = Gr::clampInt32(mFirstSampleIndex, 0, mLastSampleIndex);
	
	r32_t *s = (r32_t *)mSignal->dataPtr(mChannel, mFirstSampleIndex);
	r32_t scale = -mYScale;
	r32_t offs = mMarginY - mYOffset;

    
    // TODO: Develop optimized version of signal display when mSampleStep < a specific number, ie. 64


    // Check if there will be to many samples to be displayed
    
    if ((mLastSampleIndex - mFirstSampleIndex) / mSampleStep >= mMaxDisplaySampleCount)
        return;


    i32_t sampleIndex = 0;
    for (i32_t i = mFirstSampleIndex; i <= mLastSampleIndex; i += mSampleStep) {
            
        r32_t v = *s;
        if (GR_IS_NAN(v))
            v = 0;

        mDisplaySampleValues[sampleIndex] = v * scale + offs;
        s += sStep;
                            
        sampleIndex++;
    }

    mSamplesDrawCount = sampleIndex;
    mLineStartX = xToView(mFirstSampleIndex);
	mLineXStep = mSampleStep * mXScale;
    
    mSamplesUpdateValid = true;
}



void GrSignalView::_updateRegionValues() noexcept {

	if (!mSignal)
		return;

	manageRegionRectArray(mSignal->regionCount());

	if (!mRegionRectArray)
		return;

	mSignal->sortRegions();
		
	i32_t index = 0;
	GrSignalRegion *region = (GrSignalRegion *)mSignal->firstRegionPtr();
	while (region) {
		GrSignalRegionRect *regionRect = &mRegionRectArray[index];
		GrRectd rect = regionHandleRect(region);	// regionRect
		regionRect->set(rect);
		regionRect->mRegion = region;
			
		index++;
		region = (GrSignalRegion *)region->next();
	}
		
	mRegionInViewCount = index;
		
		
	// Adjust y position, so that regions do not overlap
		
	bool yChanged;
	do {
		yChanged = false;
		for (i32_t i = 0; i < mRegionInViewCount - 1; i++) {
			GrSignalRegionRect *rectA = &mRegionRectArray[i];
			for (i32_t j = i + 1; j < mRegionInViewCount; j++) {
				GrSignalRegionRect *rectB = &mRegionRectArray[j];
				if (rectB->mX > rectA->x2()) {
					break;
				}
					
				if (rectA->hit(*rectB)) {
					rectB->mY = rectA->mY + mRegionHandleSize + mRegionHandleSpacing;
					yChanged = true;
				}
			}
		}
	} while (yChanged);
}
