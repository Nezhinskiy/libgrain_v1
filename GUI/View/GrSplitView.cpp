//
//  GrSplitView.cpp
//  GrLib
//
//  Created by Roald Christesen on 05.08.12.
//

#include "GrSplitView.h"
#include "GrGraphicContext.h"



GrSplitView::GrSplitView(const GrRectd &rect, i32_t tag) noexcept : GrView(rect) {

	mComponentType = GrComponentType::SplitView;
	mNSView = [[GrNSView alloc] initForUI:this rect:rect];
}



GrSplitView::~GrSplitView() noexcept {
    
    // TODO: Realease resources
}



GrSplitView *GrSplitView::add(GrView *view, const GrRectd &rect, i32_t tag) {
	
	GrSplitView *splitView = nullptr;
	if (view) {
		splitView = new GrSplitView(rect, tag);
		view->addComponent(splitView);
	}

	return splitView;
}



void GrSplitView::draw(const GrRectd &dirtyRect) noexcept {

    if (mMustInit) {
        initLayout();
        mMustInit = false;
    }

	GrGraphicContext context(this);
	
	GrRectd boundsRect = this->boundsRect();
    GrRGB bgColor = uiViewColor();

	context.setFillColor(bgColor);
	context.fillRect(boundsRect);
	
	GrRGB lineColor = uiColor(Gr::UI_COLOR_FG);
	context.setFillColor(lineColor, 0.3f);
	
	r32_t dividerSize = getDividerSize();
	GrRectd dividerRect;
	
	GrRectd splitRect;
	if (mVertical)
        splitRect.set(0.0f, (i32_t)(dividerSize / 2) - 0.5f, boundsRect.mWidth, 1.0f);
	else
        splitRect.set((i32_t)(dividerSize / 2) - 0.5f, 0.0f, 1.0f, boundsRect.mHeight);

	i32_t n = getViewCount();
	for (i32_t i = 0; i < n; i++) {
				
		GrRectd viewRect = getViewRect(i);
				
		mVertical ? splitRect.mY += viewRect.mHeight : splitRect.mX += viewRect.mWidth;
//        context.fillRect(splitRect);
		mVertical ? splitRect.mY += dividerSize : splitRect.mX += dividerSize;

//        getView(i)->needsDisplay();
    }
}



i32_t GrSplitView::printChildComponents(i32_t counter) noexcept {
    
    for (i32_t i = 0; i < getViewCount(); i++) {
        GrView *view = mItems[i].mView;
        printf("Component %d: Class = %s, %f, %f - %f x %f\n", counter++, view->className(), view->x(), view->y(), view->width(), view->height());
        counter = view->printChildComponents(counter);
    }

    return counter;
}



bool GrSplitView::hasDescendant(const GrComponent *component) const noexcept {
    
    for (i32_t i = 0; i < getViewCount(); i++) {
        if (mItems[i].mView->hasDescendant(component))
            return true;
    }

    return false;
}




void GrSplitView::parentGeometryChanged() noexcept {

    GrComponent::parentGeometryChanged();
}



void GrSplitView::geometryChanged() noexcept {

    r64_t availableSize = getAvailableSize();
    
    for (i32_t i = 0; i < mViewCount; i++) {
        auto item = getItem(i);
        item->setSize(item->mRealSize * availableSize);
    }
    
    updateRectOfAllViews();


    availableSize = getAvailableSize();
    i32_t totalViewSize = getTotalSizeOfViews();

    i32_t growPotential;
    i32_t shrinkPotential;
    i32_t growableCount;
    i32_t shrinkableCount;
    getViewResizePotential(growPotential, shrinkPotential, growableCount, shrinkableCount);
    
    i32_t rest = availableSize - totalViewSize;
    
    if (rest > 0 && growableCount > 0) {

        i32_t loopIndex = 0;
        while (rest > 0 && loopIndex < 10) {

            if (rest < growableCount) {
                for (i32_t i = 0; i < mViewCount; i++) {
                    auto item = getItem(i);
                    if (item->canGrow()) {
                        item->setSize(item->mSize + 1);
                        rest--;
                    }
                    if (rest < 1)
                        break;
                }
                rest = 0;
            }
            else {
                totalViewSize = 0;
                for (i32_t i = 0; i < mViewCount; i++) {
                    auto item = getItem(i);
                    if (item->canGrow()) {
                        item->setSize(item->mSize + rest / growableCount);
                    }
                    totalViewSize += item->mSize;
                }
        
                rest = availableSize - totalViewSize;
            }
            loopIndex++;
        }

        updateRectOfAllViews();
    }
    else if (rest < 0 && shrinkableCount > 0) {

        rest = -rest;
        i32_t loopIndex = 0;
        while (rest > 0 && loopIndex < 10) {

            if (rest < shrinkableCount) {
                for (i32_t i = 0; i < mViewCount; i++) {
                    auto item = getItem(i);
                    if (item->canShrink()) {
                        item->setSize(item->mSize - 1);
                        rest--;
                    }
                    if (rest < 1)
                        break;
                }
                rest = 0;
            }
            else {
                totalViewSize = 0;
                for (i32_t i = 0; i < mViewCount; i++) {
                    auto item = getItem(i);
                    if (item->canShrink()) {
                        item->setSize(item->mSize - rest / shrinkableCount);
                    }
                    totalViewSize += item->mSize;
                }
        
                rest = totalViewSize - availableSize;
            }
            loopIndex++;
        }

        updateRectOfAllViews();
    }
}



void GrSplitView::handleMouseDown(const GrEvent &event) noexcept {
    
    mPrevMousePos = isVertical() ? event.getMouseY() : event.getMouseX();
    mDividerIndex = -1;

    for (i32_t i = 1; i < mViewCount && mDividerIndex < 0; i++) {
        auto item = getItem(i);
        GrRectd viewRect = item->mView->rect();
        if (isVertical()) {
            if (event.getMouseY() < viewRect.y())
                mDividerIndex = i - 1;
        }
        else {
            if (event.getMouseX() < viewRect.x())
                mDividerIndex = i - 1;
        }
    }


    if (mDividerIndex >= 0) {

        mItemA = getItem(mDividerIndex);
        mItemB = getItem(mDividerIndex + 1);

        i32_t deltaMinA = mItemA->mMin - mItemA->mSize;
        i32_t deltaMaxA = mItemA->mMax - mItemA->mSize;
        i32_t deltaMinB = mItemB->mSize - mItemB->mMax;
        i32_t deltaMaxB = mItemB->mSize - mItemB->mMin;
        mDividerDeltaMin = GR_MAX(deltaMinA, deltaMinB);
        mDividerDeltaMax = GR_MIN(deltaMaxA, deltaMaxB);

        // Remember sizes and positions

        mItemASize = mItemA->mSize;
        mItemBSize = mItemB->mSize;
    }
}



void GrSplitView::handleMouseDrag(const GrEvent &event) noexcept {
    
    if (mDividerIndex >= 0 && mDividerIndex < mViewCount) {
        
        r64_t newMousePos = isVertical() ? event.getMouseY() : event.getMouseX();
        i32_t delta = (i32_t)std::round(newMousePos - mPrevMousePos);
        GR_CLAMP(delta, mDividerDeltaMin, mDividerDeltaMax);
        
        mItemA->mSize = mItemASize + delta;
        mItemB->mSize = mItemBSize - delta;
        
        updateRectOfAllViews();
        updateRealPositions();
    }
}



void GrSplitView::handleMouseUp(const GrEvent &event) noexcept {
    
    mDividerIndex = -1;
}



GrSplitViewItem *GrSplitView::getItemByView(GrComponent *component) noexcept {

    for (i32_t i = 0; i < mViewCount; i++) {
        auto item = getItem(i);
        if ((GrComponent *)item->mView == component)
            return item;
    }

    return nullptr;
}



GrView *GrSplitView::getView(i32_t index) const noexcept {
	
	return isViewIndex(index) ? mItems[index].mView : nullptr;
}



GrRectd GrSplitView::getViewRect(i32_t index) const noexcept {
	
	return isViewIndex(index) ? mItems[index].mView->rect() : GrRectd();
}



i32_t GrSplitView::getTotalSizeOfViews() const noexcept {

    r64_t totalSize = 0.0;

    for (i32_t i = 0; i < mViewCount; i++)
        totalSize += isVertical() ? mItems[i].mView->height() : mItems[i].mView->width();

    return (i32_t)totalSize;
}



void GrSplitView::setVertical(bool vertical) noexcept {

    if (vertical != mVertical) {
        mVertical = vertical;
        updateRectOfAllViews();
    }
}



void GrSplitView::setViewLimits(i32_t index, i32_t min, i32_t max) noexcept {
    
    if (GrSplitViewItem *item = getItem(index)) {
        mItems[index].mMin = min;
        mItems[index].mMax = max;
        updateRectOfAllViews();
    }
}



void GrSplitView::setViewSize(i32_t index, i32_t size) noexcept {
	
    if (GrSplitViewItem *item = getItem(index)) {
        mItems[index].mSize = size;
        updateRectOfAllViews();
    }
}



GrView *GrSplitView::addView() noexcept {
	
    GrView *view = nullptr;

    if (mViewCount < MAX_VIEW_COUNT) {

        view = GrView::addView(GrRectd(0, 0, 100, 100));
        if (view) {
            view->mSplitViewFlag = true;
            mItems[mViewCount].mView = view;
            mViewCount++;
            updateRectOfAllViews();
        }
    }
	
	return view;
}



void GrSplitView::removeView(GrView *view) noexcept {
    // TODO: Implement!
	/*
	i32_t index = 0;

    while (auto v = getView(index)) {
		if (v == view) {
//			[view->getNSView() removeFromSuperview];
			mViews->removeRef(view);
			delete view;
			break;
		}
		index++;
	}
     */
}



void GrSplitView::initLayout() noexcept {

    i32_t availableSize = getAvailableSize();
    i32_t totalViewSize = getTotalSizeOfViews();

    i32_t growPotential;
    i32_t shrinkPotential;
    i32_t growableCount;
    i32_t shrinkableCount;
    getViewResizePotential(growPotential, shrinkPotential, growableCount, shrinkableCount);

    
    i32_t rest = availableSize - totalViewSize;
    
    if (growableCount > 1) {

        i32_t loopIndex = 0;
        while (rest > 0 && loopIndex < 10) {

            if (rest < growableCount) {
                for (i32_t i = 0; i < mViewCount; i++) {
                    auto item = getItem(i);
                    if (item->canGrow()) {
                        item->setSize(item->mSize + 1);
                        rest--;
                    }
                    if (rest < 1)
                        break;
                }
            }
            else {
                totalViewSize = 0;
                for (i32_t i = 0; i < mViewCount; i++) {
                    auto item = getItem(i);
                    if (item->canGrow()) {
                        item->setSize(item->mSize + rest / growableCount);
                    }
                    totalViewSize += item->mSize;
                }
        
                rest = availableSize - totalViewSize;
            }
            loopIndex++;
        }
    }

    updateRealPositions();
    updateRectOfAllViews();
}



void GrSplitView::updateRectOfAllViews() noexcept {

    i32_t pos = 0;

    for (i32_t i = 0; i < mViewCount; i++) {

        auto item = getItem(i);
        if (isVertical())
            item->mView->setRect(0, pos, width(), item->mSize);
        else
            item->mView->setRect(pos, 0, item->mSize, height());
        pos += item->mSize + mDividerSize;
    }
}



void GrSplitView::getViewResizePotential(i32_t &outGrowPotential, i32_t &outShrinkPotential, i32_t &outGrowable, i32_t &outShrinkable) noexcept {

    outGrowPotential = 0;
    outShrinkPotential = 0;
    outGrowable = 0;
    outShrinkable = 0;

    for (i32_t i = 0; i < mViewCount; i++) {
        auto item = getItem(i);
        if (item->canGrow()) {
            outGrowable++;
        }
        if (item->canShrink()) {
            outShrinkable++;
        }

        outGrowPotential += item->mMax - item->mSize;
        outShrinkPotential += item->mSize - item->mMin;
    }
}



void GrSplitView::updateRealPositions() noexcept {

    i32_t availableSize = getAvailableSize();
    r64_t p = 0.0;

    for (i32_t i = 0; i < mViewCount; i++) {
        auto item = getItem(i);
        item->mRealPos = p / availableSize;
        item->mRealSize = (r64_t)item->mSize/ availableSize;
        item->mView->needsDisplay();
        p += item->mSize;
    }
}
