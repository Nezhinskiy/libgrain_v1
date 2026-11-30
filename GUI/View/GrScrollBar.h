//
//  GrScrollBar.h
//  GrLib
//
//  Created by Roald Christesen on 05.06.15.
//

#ifndef __GrScrollBar_h__
#define __GrScrollBar_h__

#include "GrComponent.h"



class GrView;



class GrScrollBar : public GrComponent {

protected:
	
	r64_t mBarSize;
	r64_t mVisibleFraction;
	r64_t mScrollPosition;

	GrRGB mHandleColor;

	GrRectd mTrackRect;
	GrRectd mHandleRect;

	r64_t mDragThreshold;
	r64_t mMouseDownValue;
	r64_t mMouseDragDelta;
	r64_t mRememberedScrollPosition;

	bool mVertical;

	
public:
	GrScrollBar(const GrRectd &rect, bool vertical);
	~GrScrollBar();
	
	virtual const char *className() const noexcept { return "GrScrollBar"; }

	
	static GrScrollBar *add(GrView *view, const GrRectd &rect, bool vertical);

	
	r64_t getBarSize() { return mBarSize; }
	r64_t getScrollPosition() { return Gr::clampReal64(mScrollPosition); }
	bool isVertical() { return mVertical; }

	void setVisibleFraction(r64_t visibleFraction);
	void setVisibleFraction(r64_t totalSize, r64_t visibleSize);
	void setScrollPosition(r64_t scrollPosition);
	void setScrollPosition(r64_t offset, r64_t maxOffset);
	
	virtual void draw(const GrRectd &dirtyRect) noexcept;
	virtual void handleMouseDown(const GrEvent &event) noexcept;
	virtual void handleMouseDrag(const GrEvent &event) noexcept;
	virtual void handleMouseUp(const GrEvent &event) noexcept;
};



#endif  /* __GrScrollBar_h__ */
