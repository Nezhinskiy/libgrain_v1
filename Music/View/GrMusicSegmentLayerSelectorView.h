//
//  GrMusicSegmentLayerSelectorView.h
//  GrLib
//
//  Created by Roald Christesen on 12.11.19.
//

#ifndef __GrMusicSegmentLayerSelectorView_h__
#define __GrMusicSegmentLayerSelectorView_h__

#include "GrView.h"
#include "GrMusicSegmentView.h"



class GrMusicSegmentLayerSelectorView : public GrView {

public:
	enum class SwitchType {
		Select = 0,
		Visible,
		Render
	};
	
	enum class MouseMode {
		None = 0,
		Select,
		Deselect
	};
	

protected:
	GrMusicSegmentView *mMusicSegmentView = nullptr;
	i32_t mSwitchSize = 12;
	i32_t mLabelWidth = 54;
	i32_t mPadding = 8;
	i32_t mSpacing = 2;
	SwitchType mSwitchType = SwitchType::Select;
	MouseMode mMouseMode = MouseMode::None;


public:
	GrMusicSegmentLayerSelectorView(GrMusicSegmentView *musicSegmentView) noexcept;
	virtual ~GrMusicSegmentLayerSelectorView() noexcept;
	
	virtual const char *className() const noexcept { return "GrMusicSegmentLayerSelectorView"; }


	virtual void draw(const GrRectd &dirtyRect) noexcept;
	virtual void handleMouseDown(const GrEvent &event) noexcept;
	virtual void handleMouseDrag(const GrEvent &event) noexcept;

	void getSwitchRect(i32_t layer, SwitchType switchType, GrRectd &outRect) noexcept;
	bool getSwitchAtPos(const GrVec2d &pos, SwitchType &switchType, i32_t &layer) noexcept;

	GrMusicSegment *getSegment() noexcept { return mMusicSegmentView->getSegment(); }

	void displayNewState() {
		needsDisplay();
		if (mMusicSegmentView)
			mMusicSegmentView->needsDisplay();
	}
};



#endif  /* __GrMusicSegmentLayerSelectorView_h__ */
