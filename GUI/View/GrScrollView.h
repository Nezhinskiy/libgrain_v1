//
//  GrScrollView.h
//  GrLib
//
//  Created by Roald Christesen on 19.12.15.
//

#ifndef __GrScrollView_h__
#define __GrScrollView_h__

#include "GrView.h"



class GrScrollBar;



class GrScrollAreaView : public GrView {

protected:
	bool mMustUpdate = true;

public:
	GrScrollAreaView() noexcept;
	
	virtual bool update() noexcept { return true; }
	void mustUpdate() noexcept { mMustUpdate = true; }
	void updateDone() noexcept { mMustUpdate = false; }
	bool isUpdateNeeded() noexcept { return mMustUpdate; }
	void forcedUpdate() noexcept { mustUpdate(); update(); }
};



class GrScrollView : public GrView {

protected:
	GrScrollAreaView *mScrollAreaView = nullptr;

	GrView *mContentView = nullptr;

	i32_t mContentWidth = 640;
	i32_t mContentHeight = 480;
	i32_t mContentXOffset = 0;
	i32_t mContentYOffset = 0;
	
	r32_t mScrollWheelSpeed = 1.0f;

	GrScrollBar *mHorizontalScrollBar = nullptr;
	GrScrollBar *mVerticalScrollBar = nullptr;
	
	bool mCanScrollHorizontal = true;
	bool mCanScrollVertical = true;
	
    GrRefList mViews;

	
public:
	GrScrollView(const GrRectd &rect) noexcept;
	~GrScrollView() noexcept;

	void _init(GrComponent *parent, const GrRectd &rect) noexcept;

	virtual const char *className() const noexcept { return "GrScrollView"; }

	
    static GrScrollView *add(GrView *view) { return add(view, GrRectd()); }
	static GrScrollView *add(GrView *view, const GrRectd &rect);


	void setScrollAreaView(GrScrollAreaView *view) noexcept;
	
	r32_t getScrollAreaWidth() const noexcept { return mScrollAreaView->width(); }
	r32_t getScrollAreaHeight() const noexcept { return mScrollAreaView->height(); }
	
	i32_t getContentXOffset() { return mContentXOffset; }
	i32_t getContentYOffset() { return mContentYOffset; }
	GrVec2d getContentOffset() noexcept { return GrVec2d(mContentXOffset, mContentYOffset); }

	void setContentView(GrView *contentView) noexcept;
	void removeContentView(GrView *contentView) noexcept;

	void setContentDimension(r32_t width, r32_t height);
	void setScrollPosition(r32_t xPosition, r32_t yPosition);
	void setScrollXPosition(r32_t position) { setScrollPosition(position, FLT_MAX); }
	void setScrollYPosition(r32_t position) { setScrollPosition(FLT_MAX, position); }

	void setOffset(r32_t xOffset, r32_t yOffset);

	bool canScrollHorizontal() { return mCanScrollHorizontal; }
	bool canScrollVertical() { return mCanScrollVertical; }
	void setCanScrollHorizontal(bool flag) {
		mCanScrollHorizontal = flag;
		if (mScrollAreaView)
			mScrollAreaView->mustUpdate();
		needsDisplay();
	}
	void setCanScrollVertical(bool flag) {
		mCanScrollVertical = flag;
		if (mScrollAreaView)
			mScrollAreaView->mustUpdate();
		needsDisplay();
	}
	void disableHorizontal() { setCanScrollHorizontal(false); }
	void disableVertical() { setCanScrollVertical(false); }
	void enableHorizontal() { setCanScrollHorizontal(true); }
	void enableVertical() { setCanScrollVertical(true); }

	void setScrollBarColor(const GrRGB &color) noexcept;
	
	virtual void geometryChanged() noexcept;

	virtual void handleScrollWheel(const GrEvent &event) noexcept;
	virtual void setByComponent(GrComponent *component) noexcept;
};



#endif
