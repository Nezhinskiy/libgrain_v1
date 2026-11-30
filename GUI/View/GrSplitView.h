//
//  GrSplitView.h
//  GrLib
//
//  Created by Roald Christesen on 05.08.12.
//

#ifndef __GrSplitView_h__
#define __GrSplitView_h__

#include "GrComponent.h"
#include "GrView.h"


class GrRGB;


class GrSplitViewItem {

    friend class GrSplitView;

protected:
    i32_t mSize = 40;
    i32_t mMin = 40;
    i32_t mMax = 10000;
    GrView *mView = nullptr;
    r64_t mRealPos = 0.0;
    r64_t mRealSize = 0.0;

public:
    i32_t getSize() const noexcept { return mSize; }
    r64_t getRealSize() const noexcept { return mRealSize; }
    void limitSize() noexcept { if (mSize < mMin) mSize = mMin; else if (mSize > mMax) mSize = mMax; }
    void setSize(r64_t size) noexcept { mSize = size < mMin ? mMin : (size > mMax ? mMax : size); }
    bool canShrink() noexcept { return mMin < mSize; }
    bool canGrow() noexcept { return mMax > mSize; }
};



class GrSplitView : public GrView {

public:
    enum {
        MAX_VIEW_COUNT = 10,
        MAX_DIVIDER_COUNT = MAX_VIEW_COUNT - 1
    };
    
protected:
    i32_t mViewCount = 0;                       // Number of views
    bool mVertical = false;                     // Direction, vertical or horizontal
    GrSplitViewItem mItems[MAX_VIEW_COUNT];     // Item data
    i32_t mDividerSize = 8;                     // Size of the divider, between the views

    i32_t mDividerIndex = -1;                   // Index of active divider, for dragging etc.
    r64_t mPrevMousePos;                        // The previous position of mouse, for dragging etc.

    GrSplitViewItem *mItemA = nullptr;
    GrSplitViewItem *mItemB = nullptr;
    i32_t mDividerDelta = 0;
    i32_t mDividerDeltaMin = 0;
    i32_t mDividerDeltaMax = 0;
    i32_t mItemASize = 0;
    i32_t mItemBSize = 0;
    i32_t mItemBPos = 0;
    
    bool mMustInit = true;



public:
	GrSplitView(const GrRectd &rect, i32_t tag = 0) noexcept;
	~GrSplitView() noexcept;
	
	virtual const char *className() const noexcept override { return "GrSplitView"; }

    static GrSplitView *add(GrView *view, i32_t tag = 0) { return add(view, GrRectd(), tag); }
	static GrSplitView *add(GrView *view, const GrRectd &rect, i32_t tag = 0);

	
	virtual void draw(const GrRectd &dirtyRect) noexcept override;

    virtual i32_t printChildComponents(i32_t counter) noexcept override;
    virtual bool hasDescendant(const GrComponent *component) const noexcept override;
    virtual void parentGeometryChanged() noexcept override;
    virtual void geometryChanged() noexcept override;

    virtual void handleMouseDown(const GrEvent &event) noexcept override;
    virtual void handleMouseDrag(const GrEvent &event) noexcept override;
    virtual void handleMouseUp(const GrEvent &event) noexcept override;
    
    
    GrSplitViewItem *getItem(i32_t index) noexcept { return isViewIndex(index) ? &mItems[index] : nullptr; }
    GrSplitViewItem *getItemByView(GrComponent *component) noexcept;
    i32_t getViewCount() const noexcept { return mViewCount; }
	bool isViewIndex(i32_t index) const noexcept { return index >= 0 && index < getViewCount(); }
	bool isVertical() const noexcept { return mVertical; }
    bool isHorizontal() const noexcept { return !mVertical; }
    GrView *getView(i32_t index) const noexcept;
	GrRectd getViewRect(i32_t index) const noexcept;
    i32_t getDividerSize() const noexcept { return mDividerSize; }
    i32_t getAvailableSize() const noexcept { return size(isVertical()) - (mViewCount - 1) * mDividerSize; }
    i32_t getSplitViewSize() const noexcept { return size(isVertical()); }
    i32_t getTotalSizeOfViews() const noexcept;

		
	void setVertical(bool vertical) noexcept;
    void setViewLimits(i32_t index, i32_t limit) noexcept { setViewLimits(index, limit, limit); }
    void setViewLimits(i32_t index, i32_t min, i32_t max) noexcept;
	void setViewSize(i32_t index, i32_t size) noexcept;

	GrView *addView() noexcept;
	void removeView(GrView *view) noexcept override;

    void initLayout() noexcept;
    void updateRectOfAllViews() noexcept;
    
    void getViewResizePotential(i32_t &outGrowPotential, i32_t &outShrinkPotential, i32_t &outGrowable, i32_t &outShrinkable) noexcept;
    void updateRealPositions() noexcept;
};



#endif  /* __GrSplitView_h__ */
