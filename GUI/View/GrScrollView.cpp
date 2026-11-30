//
//  GrScrollView.cpp
//  GrLib
//
//  Created by Roald Christesen on 19.12.15.
//

#include "GrScrollView.h"
#include "GrScrollBar.h"



GrScrollAreaView::GrScrollAreaView() noexcept : GrView(GrRectd(0, 0, 100, 100)) {
}



GrScrollView::GrScrollView(const GrRectd &rect) noexcept : GrView(rect) {
	
	_init(nullptr, rect);
}



GrScrollView::~GrScrollView() noexcept {
	
	delete mScrollAreaView;
	delete mHorizontalScrollBar;
	delete mVerticalScrollBar;
}



GrScrollView *GrScrollView::add(GrView *view, const GrRectd &rect) {
	
	return (GrScrollView *)GrComponent::addComponentToView((GrComponent *)new GrScrollView(rect), view);
}



void GrScrollView::_init(GrComponent *parent, const GrRectd &rect) noexcept {
	
	mComponentType = GrComponentType::ScrollView;

	mScrollWheelSpeed = GrApp::scrollWheelSpeed();
	
	setScrollAreaView(new GrScrollAreaView());
	
	mHorizontalScrollBar = (GrScrollBar *)addComponent(new GrScrollBar(GrRectd(), false));
	mHorizontalScrollBar->setReceiverComponent(this);
	mHorizontalScrollBar->hide();
	
	mVerticalScrollBar = (GrScrollBar *)addComponent(new GrScrollBar(GrRectd(), true));
	mVerticalScrollBar->setReceiverComponent(this);
	mVerticalScrollBar->hide();
	
	setRect(rect);
}



void GrScrollView::setScrollAreaView(GrScrollAreaView *view) noexcept {

	if (view != mScrollAreaView) {
		removeComponent(mScrollAreaView);
//		delete mScrollAreaView;	// TODO:!!!!
		addView(view);
		mScrollAreaView = view;
		if (view)
			view->setDimensions(width(), height());
	}
}



void GrScrollView::setContentView(GrView *contentView) noexcept {

	if (mScrollAreaView && contentView != mContentView) {

		bool viewInArrayFlag = false;
	
        GrRefListIterator iter(mViews);
		while (auto view = (GrView *)iter.next()) {

			if (view == contentView) {
				view->show();
				viewInArrayFlag = true;
			}
			else {
				view->hide();
			}
		}

		if (viewInArrayFlag == false) {
			mViews.addRef(contentView);
			mScrollAreaView->addView(contentView);
		}

		mContentView = contentView;
		if (contentView != nullptr) {
			contentView->setPosition(0, 0);
			mContentWidth = contentView->width();
			mContentHeight = contentView->height();
			geometryChanged();
			needsDisplay();
		}
	}

	setScrollPosition(0, 0);
}



void GrScrollView::removeContentView(GrView *contentView) noexcept {
	
    GrRefListIterator iter(mViews);
	while (auto view = (GrView *)iter.next()) {
		if (view == contentView) {
			mViews.removeRef(contentView);
			if (contentView == mContentView)
				mContentView = nullptr;
			break;
		}
	}
}



void GrScrollView::setContentDimension(r32_t width, r32_t height) {

	mContentWidth = width;
	mContentHeight = height;

	if (mContentView)
		mContentView->setDimensions(width, height);
	
	geometryChanged();
	needsDisplay();
}



void GrScrollView::setScrollPosition(r32_t xPosition, r32_t yPosition) {

	GrRectd contentRect;

	if (mContentView) {
		contentRect = mContentView->rect();
		mContentWidth = contentRect.mWidth;
		mContentHeight = contentRect.mHeight;
	}
	
	
	bool xChanged = false;
	bool yChanged = false;

	if (mCanScrollHorizontal && xPosition < FLT_MAX) {

        xPosition = Gr::clampReal32(xPosition);
		if (mHorizontalScrollBar)
			mHorizontalScrollBar->setScrollPosition(xPosition);
		
		r32_t xOffset = xPosition * (mContentWidth - getScrollAreaWidth());
		if (xOffset != mContentXOffset) {
			mContentXOffset = xOffset;
			xChanged = true;

			if (mContentView)
				contentRect.mX = -mContentXOffset;
		}
	}

	if (mCanScrollVertical && yPosition < FLT_MAX) {
		
        yPosition = Gr::clampReal32(yPosition);
		if (mVerticalScrollBar)
			mVerticalScrollBar->setScrollPosition(yPosition);

		r32_t yOffset = yPosition * (mContentHeight - getScrollAreaHeight());
		if (yOffset != mContentYOffset) {
			mContentYOffset = yOffset;
			yChanged = true;
			
			if (mContentView)
				contentRect.mY = -mContentYOffset;
		}
	}

	if (mContentView && (xChanged || yChanged))
		mContentView->setRect(contentRect);
	else
		mScrollAreaView->needsDisplay();
}



void GrScrollView::setOffset(r32_t xOffset, r32_t yOffset) {

	r32_t maxX = mContentWidth - getScrollAreaWidth();
	r32_t maxY = mContentHeight - getScrollAreaHeight();

    xOffset = Gr::clampReal32(xOffset, 0, maxX);
    yOffset = Gr::clampReal32(yOffset, 0, maxY);

	r32_t x = canScrollHorizontal() && maxX > FLT_EPSILON ? xOffset / maxX : 0;
	r32_t y = canScrollVertical() && maxY > FLT_EPSILON ? yOffset / maxY : 0;

	setScrollPosition(x, y);
}



void GrScrollView::setScrollBarColor(const GrRGB &color) noexcept {

	if (mHorizontalScrollBar)
		mHorizontalScrollBar->setUiColor(Gr::UI_COLOR_BG, color);

		if (mVerticalScrollBar)
			mVerticalScrollBar->setUiColor(Gr::UI_COLOR_BG, color);
}



void GrScrollView::geometryChanged() noexcept {

	if (mContentView) {
		mContentWidth = mContentView->width();
		mContentHeight = mContentView->height();
	}
	
	GrRectd boundsRect = this->boundsRect();

	r32_t scrollAreaWidth = width();
	r32_t scrollAreaHeight = height();
	
	bool hScrollBarFlag = mContentWidth > scrollAreaWidth && mCanScrollHorizontal;
	bool vScrollBarFlag = mContentHeight > scrollAreaHeight && mCanScrollVertical;

	if (hScrollBarFlag) {
		scrollAreaHeight -= mHorizontalScrollBar->getBarSize();
		if (mContentHeight > scrollAreaHeight)
			vScrollBarFlag = true;
	}

	if (vScrollBarFlag)
		scrollAreaWidth -= mHorizontalScrollBar->getBarSize();
	
	mScrollAreaView->setDimensions(scrollAreaWidth, scrollAreaHeight);

	r32_t hBarSize = hScrollBarFlag ? mHorizontalScrollBar->getBarSize() : 0;
	r32_t vBarSize = vScrollBarFlag ? mVerticalScrollBar->getBarSize() : 0;

	mHorizontalScrollBar->setVisibility(hScrollBarFlag);
	if (hScrollBarFlag) {
		mHorizontalScrollBar->setRect(0, boundsRect.mHeight - hBarSize, boundsRect.mWidth - vBarSize, hBarSize);
		mHorizontalScrollBar->setVisibleFraction(mContentWidth, scrollAreaWidth);
	}

	mVerticalScrollBar->setVisibility(vScrollBarFlag);
	if (vScrollBarFlag) {
		mVerticalScrollBar->setRect(boundsRect.mWidth - vBarSize, 0, vBarSize, boundsRect.mHeight - hBarSize);
		mVerticalScrollBar->setVisibleFraction(mContentHeight, scrollAreaHeight);
	}


	r32_t maxXOffset = Gr::clampReal32(mContentWidth - scrollAreaWidth, 0, mContentWidth - 1);
	r32_t maxYOffset = Gr::clampReal32(mContentHeight - scrollAreaHeight, 0, mContentHeight - 1);

	if (mContentXOffset > maxXOffset)
		mContentXOffset = maxXOffset;

	if (mContentYOffset > maxYOffset)
		mContentYOffset = maxYOffset;

	if (mContentView) {
		mContentView->setPosition(-mContentXOffset, -mContentYOffset);
	}

	mHorizontalScrollBar->setScrollPosition(maxXOffset > FLT_EPSILON ? mContentXOffset / maxXOffset : 0);
	mVerticalScrollBar->setScrollPosition(maxYOffset > FLT_EPSILON ? mContentYOffset / maxYOffset : 0);
}



void GrScrollView::handleScrollWheel(const GrEvent &event) noexcept {

	GrVec3d delta = event.getDelta() * mScrollWheelSpeed;
	setOffset(mContentXOffset - delta.mX, mContentYOffset - delta.mY);
}



void GrScrollView::setByComponent(GrComponent *component) noexcept {

	if (component) {
		if (component->componentType() == GrComponentType::ScrollBar) {
			GrScrollBar *scrollBar = (GrScrollBar *)component;
			r32_t position = scrollBar->getScrollPosition();
			scrollBar->isVertical() ? setScrollYPosition(position) : setScrollXPosition(position);
		}
	}
}





