//
//  GrScrollView.cpp
//  GrLib
//
//  Created by Roald Christesen on 05.06.15.
//

#include "GrScrollBar.h"
#include "GrView.h"
#include "GrNSView.h"



GrScrollBar::GrScrollBar(const GrRectd &rect, bool vertical) : GrComponent(rect) {

	mComponentType = GrComponentType::ScrollBar;
	mDelayed = true;
	
	mPadding.set(3.0f);
	mBarSize = 12.0f;
	mVertical = vertical;

	mVisibleFraction = 1.0f;
	mScrollPosition = 0.0f;

	mTrackRect.zero();
	mHandleRect.zero();
	
	mNSView = [[GrNSView alloc] initForUI:this rect:rect];
}



GrScrollBar::~GrScrollBar() {
}



GrScrollBar *GrScrollBar::add(GrView *view, const GrRectd &rect, bool vertical) {
	
	GrScrollBar *scrollBar = nullptr;
	if (view) {
		scrollBar = new GrScrollBar(rect, vertical);
		if (scrollBar) {
			view->addComponent(scrollBar);
		}
	}

	return scrollBar;
}



void GrScrollBar::setVisibleFraction(r64_t visibleFraction) {

	mVisibleFraction = Gr::clampReal64(visibleFraction, DBL_MIN, 1);
	needsDisplay();
}



void GrScrollBar::setVisibleFraction(r64_t totalSize, r64_t visibleSize) {
	
	setVisibleFraction(totalSize > DBL_MIN ? visibleSize / totalSize : 1.0f);
	needsDisplay();
}



void GrScrollBar::setScrollPosition(r64_t scrollPosition) {
	
	if (scrollPosition != mScrollPosition) {
		mScrollPosition = Gr::clampReal64(scrollPosition);
		needsDisplay();
	}
}



void GrScrollBar::setScrollPosition(r64_t offset, r64_t maxOffset) {
	
	if (maxOffset < DBL_EPSILON)
		setScrollPosition(0.0f);
	else {
		setScrollPosition(offset / maxOffset);
	}
}



void GrScrollBar::draw(const GrRectd &dirtyRect) noexcept {

	GrGraphicContext context(this);
	context.save();
	
	GrRectd boundsRect = this->boundsRect();

	GrRGB bgColor = uiViewColor();

	context.setFillColor(bgColor);
	context.fillRect(boundsRect);

	mTrackRect = boundsRect;
	mTrackRect.inset(mPadding);
	r64_t radius = 0;
	
	mHandleRect = mTrackRect;
	
	if (mVertical) {
		r64_t minSize = mTrackRect.mWidth;
		mHandleRect.mHeight = Gr::clampReal64(mTrackRect.mHeight * mVisibleFraction, minSize, mTrackRect.mHeight);
		mHandleRect.mY = mTrackRect.mY + (mTrackRect.mHeight - mHandleRect.mHeight) * mScrollPosition;
		radius = mTrackRect.mWidth / 2.0f;
	}
	else {
		r64_t minSize = mTrackRect.mHeight;
		mHandleRect.mWidth = Gr::clampReal64(mHandleRect.mWidth * mVisibleFraction, minSize, mTrackRect.mWidth);
		mHandleRect.mX = mTrackRect.mX + (mTrackRect.mWidth - mHandleRect.mWidth) * mScrollPosition;
		radius = mHandleRect.mHeight / 2.0f;
	}
	
	GrRGB handleColor = uiBGColor();
	context.setFillColor(handleColor);
	context.fillRoundBar(mHandleRect);
	
	context.restore();
}



void GrScrollBar::handleMouseDown(const GrEvent &event) noexcept {
	
	if (mHandleRect.hit(event.getMouseDownPos())) {
		mRememberedScrollPosition = mScrollPosition;
		highlight();
	}
	else {
		event.mousePressedFinished();
	}
}



void GrScrollBar::handleMouseDrag(const GrEvent &event) noexcept {
	
	if (mVisibleFraction < 1.0f) {
		if (mVertical) {
			r64_t length = (mTrackRect.mHeight - mHandleRect.mHeight);
			if (length > DBL_EPSILON) {
				mScrollPosition = Gr::clampReal64(mRememberedScrollPosition + event.getMouseDragDeltaY() / length);
				needsDisplay();
				fireAction();
			}
		}
		else {
			r64_t length = (mTrackRect.mWidth - mHandleRect.mWidth);
			if (length > DBL_EPSILON) {
				mScrollPosition = Gr::clampReal64(mRememberedScrollPosition + event.getMouseDragDeltaX() / length);
				needsDisplay();
				fireAction();
			}
		}
	}
}



void GrScrollBar::handleMouseUp(const GrEvent &event) noexcept {
	
	dehighlight();
}


