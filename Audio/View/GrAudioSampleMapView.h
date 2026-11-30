//
//  GrAudioSampleMapView.h
//  GrLib
//
//  Created by Roald Christesen on 06.04.16.
//

#ifndef __GrAudioSampleMapView_h__
#define __GrAudioSampleMapView_h__

#include "GrViewport.h"



class GrImage;
class GrAudioSampleSound;
class GrAudioSampleMap;
class GrAudioSampleItem;



class GrAudioSampleMapView : public GrViewport {

public:
	enum {
		MENU_ITEM_ADD_SAMPLE = 1,
		MENU_ITEM_DELETE_SAMPLE,
		MENU_ITEM_GROUP_1,
		MENU_ITEM_GROUP_2,
		MENU_ITEM_GROUP_3,
		MENU_ITEM_GROUP_4,
		MENU_ITEM_GROUP_5,
		MENU_ITEM_GROUP_6,
		MENU_ITEM_GROUP_7,
		MENU_ITEM_GROUP_8,
		
		MENU_ITEM_MODE_MAP,
		MENU_ITEM_MODE_LOOP,
		MENU_ITEM_MODE_REVERSE,
		MENU_ITEM_MODE_POSITION
	};
	
	enum {
		
		HANDLE_CENTER = 0,
		HANDLE_LEFT,
		HANDLE_RIGHT,
		HANDLE_BOTTOM,
		HANDLE_TOP,
		HANDLE_COUNT,
		
		DATA_PITCH = 0,
		DATA_LO_PITCH,
		DATA_HI_PITCH,
		DATA_LO_VELOCITY,
		DATA_HI_VELOCITY,
		DATA_COUNT
	};

	enum class DragMode {
		
		Nothing = 0,
		ZoomView,
		Select,
		MovePitch,
		MoveItems,
		MoveLoPitch,
		MoveHiPitch,
		MoveLoVelocity,
		MoveHiVelocity
	};

	
protected:
	
	GrAudioSampleMap *mSampleMap = nullptr;
	i32_t mGroupIndex = 0;			// Active group index
	
	DragMode mDragMode = DragMode::Nothing;
	i32_t mPitchDelta = 0;
	i32_t mVelocityDelta = 0;
	GrAudioSampleItem *mHitItem = nullptr;
	GrAudioSampleItem *mSelectedItem = nullptr;
	GrAudioSampleItem *mDropDestinationItem = nullptr;		// For file dropping
	
	
	GrRGB mItemColor;		// Colors are set in the draw method
	GrRGB mSelectedItemColor;
	GrRGB mPitchHandleColor;
	GrRGB mSelectedPitchHandleColor;


	i32_t mSelectedItemCount = 0;
	GrRectd mHandleRects[HANDLE_COUNT];
	i32_t mRememberedHandleValue = 0;
	
	GrVec2d mMouseDownPos;
	GrVec2d mDragMousePos;
	
	i32_t mMinPitchDelta, mMaxPitchDelta;
	i32_t mMinVelocityDelta, mMaxVelocityDelta;

	GrMenu *mContextMenu = nullptr;


public:
	GrAudioSampleMapView(const GrRectd &rect) noexcept;
	~GrAudioSampleMapView() noexcept;

	virtual const char *className() const noexcept override { return "GrAudioSampleMapView"; }
	
	static GrAudioSampleMapView *add(GrView *view, const GrRectd &rect);

	
	void drawVerticalGrid(GrGraphicContext &gc) noexcept;
	void drawHorizontalGrid(GrGraphicContext &gc) noexcept;
	void drawItem(GrGraphicContext &gc, GrAudioSampleItem *item) noexcept;
	void drawItemBorder(GrGraphicContext &gc, GrAudioSampleItem *item) noexcept;
	void drawItemPitch(GrGraphicContext &gc, GrAudioSampleItem *item) noexcept;

	virtual void draw(const GrRectd &dirtyRect) noexcept override;
	virtual void handleMouseDown(const GrEvent &event) noexcept override;
	virtual void handleRightMouseDown(const GrEvent &event) noexcept override;
	virtual void handleMouseDrag(const GrEvent &event) noexcept override;
	virtual void handleMouseUp(const GrEvent &event) noexcept override;
	
	virtual void handleMouseEntered(const GrEvent &event) noexcept override;
	virtual void handleMouseExited(const GrEvent &event) noexcept override;
	virtual void handleMouseMoved(const GrEvent &event) noexcept override;
	virtual void handleKeyDown(const GrEvent &event) noexcept override;

	virtual void handleDraggingEntered() noexcept override;
	virtual void handleDraggingExited() noexcept override;
	virtual void handleDraggingUpdated() noexcept override;

	virtual void filesDropped(const GrStringList &pathList) noexcept override;


	GrVec2d getMouseDownPos() const noexcept { return mMouseDownPos; }
	GrVec2d getDragMousePos() const noexcept { return mDragMousePos; }
	i32_t getMouseDownPitch() const noexcept { return pitchFromViewX(mMouseDownPos.mX); }
	i32_t getMouseDownVelocity() const noexcept { return velocityFromViewY(mMouseDownPos.mY); }
	
	i32_t pitchFromViewX(r32_t x) const noexcept { return std::floor(xFromView(x)); }
	i32_t velocityFromViewY(r32_t y) const noexcept { return std::floor(yFromView(y)); }
	
	void getItemRect(GrAudioSampleItem *item, GrRectd &outRect) const noexcept;
	void getItemRect(GrAudioSampleItem *item, GrRectd &outRect, GrRectd &outPitchRect) const noexcept;
	void getItemData(GrAudioSampleItem *item, i32_t outData[5]) const noexcept;

	i32_t hitItem(GrAudioSampleItem *item, GrVec2d &pos) noexcept;
	i32_t hitItem(GrAudioSampleItem *item, GrRectd &rect) noexcept;
	GrAudioSampleItem *getItemAtPos(GrVec2d &pos) noexcept;
	void deselectAllItems() noexcept;

	void setGroup(i32_t groupIndex) noexcept;
	void zoomSelected() noexcept;
	void deleteSelected() noexcept;
	
	GrAudioSampleMap *getSampleMap() const noexcept { return mSampleMap; }
	void setSampleMap(GrAudioSampleMap *sampleMap) noexcept;
	GrAudioSampleSound *getSampleSoundViewPos(i32_t index, GrVec2d &outPos) noexcept;

	i32_t getGroupIndex() const noexcept { return mGroupIndex; }
	
	void updateMoveItemsDeltaRange() noexcept;

	
	// Context sensitive menu
	
	GrMenu *_buildContextMenu() noexcept;
	static void _menuAction(GrMenu *menu, i32_t tag, void *infoPtr) noexcept;
};



#endif  /* __GrAudioSampleMapView_h__ */
