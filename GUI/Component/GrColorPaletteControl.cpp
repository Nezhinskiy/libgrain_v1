//
//  GrColorPaletteView.cpp
//  GrLib
//
//  Created by Roald Christesen on 09.01.16.
//

#include "GrColorPaletteControl.h"
#include "GrNSColorPaletteView.h"
#include "GrScrollBar.h"
#include "GrGraphicContext.h"



GrColorPaletteControl::GrColorPaletteControl(const GrRectd &rect) noexcept : GrView(rect) {

	mComponentType = GrComponentType::ColorPaletteControl;
	mNSView = [[GrNSColorPaletteView alloc] initForUI:this rect:rect];

	mPaletteColors = (GrRGB *)malloc(sizeof(GrRGB) * mPaletteMaxLength);
	
	mScrollBar = GrScrollBar::add(this, GrRectd(), true);
	mScrollBar->setAction(_scrollBarAction, (void *)this);

	GrComponent::DraggedType dragTypes[] = { GrComponent::DraggedType::Color, GrComponent::DraggedType::Undefined };
	registerDraggedTypes(dragTypes);

	
	_adjustView();
}



GrColorPaletteControl::~GrColorPaletteControl() noexcept {
	
}



GrColorPaletteControl *GrColorPaletteControl::add(GrView *view, const GrRectd &rect) {
	
	return (GrColorPaletteControl *)GrComponent::addComponentToView((GrComponent *)new GrColorPaletteControl(rect), view);
}



void GrColorPaletteControl::geometryChanged() noexcept {
	_adjustView();
}



void GrColorPaletteControl::draw(const GrRectd &dirtyRect) noexcept {

	GrGraphicContext context(this);
	context.save();

	
	GrRectd boundsRect = this->boundsRect();
	GrRGB viewBGColor = uiViewColor();

	context.setFillColor(viewBGColor);
	context.fillRect(boundsRect);


	GrRGB bgColor = uiBGColor(false, mDraggingEntered);
	r32_t alpha = mEnabled ? 1.0f : 0.2f;
	
	for (i32_t i = 0; i < mPaletteLength + 1; i++) {

		GrRectd wellRect = this->wellRect(i, mScrollWidth);
		
		if (i < mPaletteLength) {
			context.setFillColor(wellColor(i), alpha);
			context.fillRoundRect(wellRect, mWellRadius);
		}
		
		if (i <= mPaletteLength) {
			context.setStrokeColor(uiLineColor());
			context.setStrokeWidth(1);
			context.strokeRoundRect(wellRect, mWellRadius);
			if (i == mPaletteLength) {
//				[self drawCrossInRect:&wellRect size:12 lineWidth:2];	TODO: !!!
			}
		}
	}
	
	context.restore();
}



void GrColorPaletteControl::handleScrollWheel(const GrEvent &event) noexcept {
	
	r32_t newOffset = Gr::clampReal32(mScrollOffset - event.getDeltaY() * GrApp::scrollWheelSpeed(), 0, mScrollMaxOffset);

	if (newOffset != mScrollOffset) {
		mScrollOffset = newOffset;
		mScrollBar->setScrollPosition(mScrollOffset, mScrollMaxOffset);
		needsDisplay();
	}
}



void GrColorPaletteControl::handleDraggingEntered() noexcept {

	// Todo implement ...
	needsDisplay();
}



void GrColorPaletteControl::handleDraggingExited() noexcept {

	// Todo implement ...
	needsDisplay();
}



void GrColorPaletteControl::handleDraggingUpdated() noexcept {

	// Todo implement ...
/*
	GrVec2d mousePos = getMousePos();
	GrAudioSampleItem *item = getItemAtPos(mousePos);
	if (item != mDropDestinationItem) {
 mDropDestinationItem = item;
		needsDisplay();
	}
*/
}



void GrColorPaletteControl::_adjustView() noexcept {
	
	r32_t viewWidth = width();
	r32_t viewHeight = height();
	r32_t newScrollWidth = viewWidth;
	r32_t newScrollHeight = viewHeight;

	r32_t margin = 2;
	r32_t scrollBarSize = mScrollBar->getBarSize();
	mScrollBar->setRect(viewWidth - scrollBarSize, 0, scrollBarSize, viewHeight);

	GrRectd wellRect = this->wellRect(mPaletteLength, mScrollWidth);

	if ((wellRect.y2() + mScrollOffset + margin) >= viewHeight) {

		newScrollWidth = viewWidth - scrollBarSize;
		wellRect = this->wellRect(mPaletteLength, newScrollWidth);
		newScrollHeight = wellRect.y2() + mScrollOffset + margin;
	}
	
	if (newScrollWidth != mScrollWidth || newScrollHeight != mScrollHeight) {

		mScrollWidth = newScrollWidth;
		mScrollHeight = newScrollHeight;
		mScrollMaxOffset = mScrollHeight - viewHeight;
		
		if (mScrollHeight > viewHeight) {
			mScrollBar->setVisibleFraction(mScrollHeight, viewHeight);
			mScrollBar->show();
			setScrollPosition(mScrollBar);
		}
		else {
			mScrollBar->hide();
		}
		
		needsDisplay();
	}
}



GrRectd GrColorPaletteControl::wellRect(i32_t index, r32_t usedWidth) const noexcept {

	GrRectd wellRect(0, 0, 0, 0);
	if (index < 0 || index >= mPaletteMaxLength)
		return wellRect;

	i32_t columnCount = (i32_t)(usedWidth / mWellWidth);
	if (columnCount < 1)
		return wellRect;

	i32_t rowCount = std::ceil((r32_t)mPaletteMaxLength / columnCount);
	if (rowCount < 1)
		return wellRect;
	
	i32_t rowIndex = index / columnCount;
	i32_t columnIndex = index -  rowIndex * columnCount;

	wellRect.mX = columnIndex * mWellWidth + 0.5f;
	wellRect.mY = rowIndex * mWellHeight + 0.5f - mScrollOffset;
	wellRect.mWidth = mWellWidth;
	wellRect.mHeight = mWellHeight;
	wellRect.inset(2);
	
	return wellRect;
}



i32_t GrColorPaletteControl::wellIndexAtPos(const GrVec2d &pos) const noexcept {

	for (i32_t i = 0; i <= mPaletteLength; i++) {
		GrRectd rect = wellRect(i, mScrollWidth);
		if (rect.hit(pos)) {
			return i;
		}
	}
	
	return -1;
}



GrRGB GrColorPaletteControl::wellColor(i32_t index) const noexcept {
	
	if (!isIndex(index) || !mPaletteColors)
		return GrRGB();
		
		return mPaletteColors[index];
}



void GrColorPaletteControl::setWellDimension(r32_t width, r32_t height) noexcept {
	
	mWellWidth = Gr::clampReal32(width, 6, 128);
	mWellHeight = Gr::clampReal32(height, 6, 128);
	_adjustView();
	needsDisplay();
}



void GrColorPaletteControl::setWellColor(i32_t index, const GrRGB &color) noexcept {
	
	if (mPaletteColors && isIndex(index)) {
		mPaletteColors[index] = color;
		needsDisplay();
	}
}



void GrColorPaletteControl::setScrollPosition(GrScrollBar *scrollBar) noexcept {
	
	if (scrollBar) {
		i32_t newScrollOffset = (i32_t)std::round(scrollBar->getScrollPosition() * mScrollMaxOffset);
		if (newScrollOffset != mScrollOffset) {
			mScrollOffset = newScrollOffset;
			needsDisplay();
		}
	}
}



bool GrColorPaletteControl::checkCapacity(i32_t n) noexcept {

	if (mPaletteLength + n >= mPaletteMaxLength) {
		
		// Must grow
		
		i32_t newMaxLength = mPaletteMaxLength + n + 32;
		
		GrRGB * newPaletteColors = (GrRGB *)realloc(mPaletteColors, sizeof(GrRGB) * newMaxLength);
		if (!newPaletteColors)
			return false;
		
		mPaletteMaxLength = newMaxLength;
		mPaletteColors = newPaletteColors;

		return true;
	}
	
	return true;
}



void GrColorPaletteControl::swapWellAtIndex(i32_t index0, i32_t index1) noexcept {

	if (isIndex(index0) && isIndex(index1) && index0 != index1 && mPaletteColors) {
		GrRGB::swap(mPaletteColors[index0], mPaletteColors[index1]);
		needsDisplay();
	}
}



void GrColorPaletteControl::removeWellColor(i32_t index) noexcept {

	if (isIndex(index)) {

		for (i32_t i = index + 1; i < mPaletteLength; i++)
			mPaletteColors[i - 1] = mPaletteColors[i];
			
		mPaletteLength--;
		_adjustView();
		needsDisplay();
	}
}



bool GrColorPaletteControl::isIndex(i32_t index) const noexcept {
	
	return index >= 0 && index < mPaletteLength;
}



bool GrColorPaletteControl::addColor(const GrRGB &color) noexcept {

	if (!checkCapacity(1))
		return false;

	i32_t index = mPaletteLength;
	mPaletteLength++;

	new (&mPaletteColors[index]) GrRGB();
	setWellColor(index, color);

	_adjustView();
	return true;
}



void GrColorPaletteControl::_scrollBarAction(GrComponent *component, i32_t tag, void *infoPtr) noexcept {

	GrScrollBar *scrollBar = (GrScrollBar *)component;
	GrColorPaletteControl *colorPaletteControl = (GrColorPaletteControl *)infoPtr;
	
	colorPaletteControl->setScrollPosition(scrollBar);
}



