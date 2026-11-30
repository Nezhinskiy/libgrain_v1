//
//  GrColorPaletteControl.h
//  GrLib
//
//  Created by Roald Christesen on 09.01.16.
//

#ifndef __GrColorPaletteControl_h__
#define __GrColorPaletteControl_h__

#include "GrView.h"
#include "GrScrollBar.h"



class GrScrollBar;



class GrColorPaletteControl : public GrView {

protected:
	
	r32_t mWellWidth = 24.0f;
	r32_t mWellHeight = 24.0f;
	r32_t mWellRadius = 2.0f;

	r32_t mScrollWidth = 0.0f;
	r32_t mScrollHeight = 0.0f;
	r32_t mScrollOffset = 0.0f;
	r32_t mScrollMaxOffset = 0.0f;
	
	i32_t mPaletteMaxLength = 32;
	i32_t mPaletteLength = 0;
	GrRGB *mPaletteColors = nullptr;
	
	i32_t mMouseDownWellIndex = -1;
	i32_t mMouseWellIndex = -1;
	
	i32_t mLastPaletteLengthAtFrameAjdust = -1;
	bool mDraggingEntered = false;
	
	GrScrollBar *mScrollBar = nullptr;
	

public:
	GrColorPaletteControl(const GrRectd &rect) noexcept;
	virtual ~GrColorPaletteControl() noexcept;
	
	virtual const char *className() const noexcept override { return "GrColorPaletteControl"; }

	
	static GrColorPaletteControl *add(GrView *view, const GrRectd &rect);


	void _setDraggingEntered(bool draggingEntered) noexcept {
		
		if (draggingEntered != mDraggingEntered) {
			mDraggingEntered = draggingEntered;
			needsDisplay();
		}
	}
	
	void _setMouseWellIndex(i32_t index) noexcept {

		if (index != mMouseWellIndex) {
			mMouseWellIndex = index;
			needsDisplay();
		}
	}
	
	virtual void geometryChanged() noexcept override;
	virtual void draw(const GrRectd &dirtyRect) noexcept override;
	
	virtual void handleScrollWheel(const GrEvent &event) noexcept override;

	virtual void handleDraggingEntered() noexcept override;
	virtual void handleDraggingExited() noexcept override;
	virtual void handleDraggingUpdated() noexcept override;

	
	void _adjustView() noexcept;
	
	i32_t paletteLength() const noexcept { return mPaletteLength; }
	i32_t scrollHeight() const noexcept { return mScrollHeight; }
	GrRectd wellRect(i32_t index, r32_t usedWidth) const noexcept;
	i32_t wellIndexAtPos(const GrVec2d &pos) const noexcept;
	i32_t mouseWellIndex() const noexcept { return mMouseWellIndex; }
	i32_t mouseDownWellIndex() const noexcept { return mMouseDownWellIndex; }
	GrRGB wellColor(i32_t index) const noexcept;
	GrRGB mouseDownWellColor() const noexcept { return wellColor(mMouseDownWellIndex); }

	void setMouseWellIndex(i32_t index) noexcept { mMouseWellIndex = index; }
	void setMouseDownWellIndex(i32_t index) noexcept { mMouseDownWellIndex = index; }
	void setWellDimension(r32_t width, r32_t height) noexcept;
	void setWellColor(i32_t index, const GrRGB &color) noexcept;

	bool checkCapacity(i32_t n) noexcept;
	void swapWellAtIndex(i32_t index0, i32_t index1) noexcept;
	void removeWellColor(i32_t index) noexcept;
	bool isIndex(i32_t index) const noexcept;
	bool addColor(const GrRGB &color) noexcept;
	void setScrollPosition(GrScrollBar *scrollBar) noexcept;
	
	static void _scrollBarAction(GrComponent *component, i32_t tag, void *infoPtr) noexcept;
};



#endif  /* __GrColorPaletteControl_h__ */
