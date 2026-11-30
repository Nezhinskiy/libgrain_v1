//
//  GrMusicScoreView.h
//  GrLib
//
//  Created by Roald Christesen on 19.03.14.
//

#ifndef __GrMusicScoreView_h__
#define __GrMusicScoreView_h__

#include "GrViewport.h"
#include "GrMusicScore.h"
#include "GrMusicItem.h"
#include "GrIconButton.h"
#include "GrPosRect.h"



class GrMusicScore;
class GrGraphicContext;
class GrMusicTrackView;
class GrMusicSegmentView;
class GrMenu;



class GrMusicScoreView : public GrView {

	friend class GrMusicTrackView;
	
public:
	
	enum {
		VIEW_RESOLUTION = 64	// 1/64 note resolution
	};
	
	enum {
        MENU_ITEM_NEW_SCORE,
        MENU_ITEM_OPEN_SCORE,
        MENU_ITEM_CLOSE_SCORE,
        MENU_ITEM_SAVE_SCORE,
        MENU_ITEM_SAVE_SCORE_AS,

        
		MENU_ITEM_ADD_TRACK,
		MENU_ITEM_ADD_SEGMENT,
		MENU_ITEM_SNAP_OFF,
		MENU_ITEM_SNAP_1_1,
		MENU_ITEM_SNAP_1_2,
		MENU_ITEM_SNAP_1_4,
		MENU_ITEM_SNAP_1_8,
		MENU_ITEM_SNAP_1_16,
		MENU_ITEM_SNAP_1_32,
		MENU_ITEM_SNAP_1_64,

        SUBMENU_SCORE = 1,
		SUBMENU_SNAP
	};

	enum class DragMode {
		Nothing = 0,
        Playhead,
		Item,
		ItemHead,
		ItemTail,
		PartLoop,
		Select,
        ZoomView
	};
	
	
protected:
	GrMusicScore* mScore = nullptr;
	
	bool mSnap = true;              //!< Time snapping on/off.
	i32_t mSnapFactor = 8;          //!< Time snapping on/off.
	bool mShowBeatGrid = true;      //!< Show beat grid on/off.
	bool mShowBeatSubGrid = true;   //!< Show beat subgrid on/off.

	r64_t mViewLeftPos = 0;         //!< Left position of visible range of score.
	r64_t mViewRightPos = 64 * 32;	//!< Right position of visible range of score.

    r64_t mControlsWidth = 140;     //!< Width of control area.

    r64_t mSectionHeight = 24;      //!< Height of section handles.
    r64_t mPlayheadAreaHeight = 24; //!< Height of playhead area.
	r64_t mTrackHeight = 24;        //!< Height of track.

	
    // The following variables will be computed before drawing the view.
	
    i32_t mItemCount;               //!< Number of items.
	i32_t mHighlightedItemCount;    //!< Number of highlighted items.

	GrRectd mBoundsRect;            //!< View bounds.
    GrRectd mSectionAreaRect;       //!< The rect section handles are drawn.
	GrRectd mPlayheadAreaRect;      //!< The rect where the playhead can be positioned directly.
    GrRectd mPlayheadRect;          //!< The rect sensible for hitting the playhead.
    GrRectd mControlsRect;          //!< Rect of control area, where track names are displayed.
    GrRectd mScoreTitleRect;        //!< Rect of score name dispplay, also responsible for the score menu.

    
    GrRectd mTrackAreaRect;         //!< Rect of area, where track items are displayed.
	r64_t mTracksHeight;            //!< Height of all tracks.
	r64_t mTrackMaxYOffs;           //!< Max y offset for vertical scrolling.
	r64_t mTrackYOffs = 0;          //!< Current y offset for vertical scrolling.


	r64_t mHorizontalScale = 1;     //!< Scaling factor.
	bool mViewIsDark;               //!< Flag for dark-mode.
	
    // Colors.
	GrRGB mViewColor;
	GrRGB mEditorColor;
	GrRGB mBGColor;
	GrRGB mBGSelectedColor;
	GrRGB mFGColor;
	GrRGB mFGSelectedColor;
	GrRGB mLineColor;
	GrRGB mGridColor;
    GrRGB mDefaultTrackColor;
    GrRGB mItemBorderColor;
	GrRGB mItemLockedColor;


	//
	
	DragMode mDragMode = DragMode::Nothing;
	i32_t mRememberedTrackIndex;
	r64_t mRememberedPos;
	r64_t mRememberedLength;
    r64_t mRememberedViewLeftPos;
    r64_t mRememberedViewRightPos;
    
    
	GrMusicItem *mDragItem = nullptr;
	GrMusicItem *mHitItem = nullptr;
	GrMusicScoreHitDetail mHitDetail = GrMusicScoreHitDetail::Nothing;


	GrMusicSegmentView *mSegmentView = nullptr;     //!< Connection to the segment view responsible for editing segment data.

	GrMenu *mContextMenu = nullptr;         //!< Main context menu
	
	
public:
	GrMusicScoreView(const GrRectd &rect) noexcept;
	~GrMusicScoreView() noexcept;
	
	virtual const char *className() const noexcept override { return "GrMusicScoreView"; }


	static GrMusicScoreView *add(GrView *view, const GrRectd &rect) {
		return (GrMusicScoreView *)GrComponent::addComponentToView((GrComponent *)new GrMusicScoreView(rect), view);
	}


	virtual void updateBeforeDrawing(const GrRectd &dirtyRect) noexcept override;
	virtual void draw(const GrRectd &dirtyRect) noexcept override;

	virtual void handleMouseDown(const GrEvent &event) noexcept override;
	virtual void handleRightMouseDown(const GrEvent &event) noexcept override;
	virtual void handleMouseDrag(const GrEvent &event) noexcept override;
	virtual void handleMouseUp(const GrEvent &event) noexcept override;
	virtual void handleMouseEntered(const GrEvent &event) noexcept override;
	virtual void handleMouseExited(const GrEvent &event) noexcept override;
	virtual void handleMouseMoved(const GrEvent &event) noexcept override;
	virtual void handleScrollWheel(const GrEvent &event) noexcept override;
	virtual void handleMagnification(const GrEvent &event) noexcept override;
	virtual void handleKeyDown(const GrEvent &event) noexcept override;

	virtual bool hit(const GrVec2d &pos) noexcept override;

	
	void drawSections(GrGraphicContext &gc, const GrRectd &dirtyRect) noexcept;
	void drawTracks(GrGraphicContext &gc, const GrRectd &dirtyRect) noexcept;
	void drawTempoItems(GrGraphicContext &gc, const GrRectd &dirtyRect) noexcept;
	void drawItem(GrGraphicContext &gc, const GrRectd &dirtyRect, GrMusicItem *item) noexcept;
	void drawItems(GrGraphicContext &gc, const GrRectd &dirtyRect) noexcept;
	void drawControls(GrGraphicContext &gc, const GrRectd &dirtyRect) noexcept;
	void drawPlayhead(GrGraphicContext &gc, const GrRectd &dirtyRect) noexcept;


	//
	
	
	void _updateRange() {
		mHorizontalScale = (width() - mControlsWidth) / (mViewRightPos - mViewLeftPos);
	}
	
	r64_t posToViewX(r64_t pos) const noexcept {
		return mControlsWidth + mHorizontalScale * (pos - mViewLeftPos);
	}

	r64_t posFromViewX(r64_t x) const noexcept {
		return mViewLeftPos + (x - mControlsWidth) / mHorizontalScale;
	}

	r64_t posFromViewX(r64_t x, GrMusicSection *section) const noexcept;
	r64_t posDeltaFromViewDelta(r64_t delta) const noexcept {
		return (r64_t)delta / mHorizontalScale;
	}

	r64_t snapPos(r64_t pos, r64_t factor) const noexcept { return std::round(pos / factor) * factor; }
	r64_t movePos(r64_t pos, r64_t deltaX) const noexcept;



	void zoom(r64_t factor) noexcept;
	void zoomSelected() noexcept;
	void scroll(r64_t value) noexcept;
	

	void setScore(GrMusicScore *score) noexcept;
    GrMusicScore *getScore() noexcept { return mScore; }

	bool getSnap() const noexcept { return mSnap; }

	i32_t getSnapFactor() const noexcept { return mSnapFactor; }
	i32_t getSnapGridStep() const noexcept { return mSnapFactor > 0 ? 64 / mSnapFactor : 0; }

	void setSnap(bool snap) noexcept {
		mSnap = snap;
		_menuUpdateSnapState();
	}
	
	void setSnapFactor(i32_t snapFactor) noexcept {
		mSnap = snapFactor != 0;
		mSnapFactor = snapFactor;
		_menuUpdateSnapState();
	}
	
	
	void setShowBeatGrid(bool flag) noexcept { mShowBeatGrid = flag; needsDisplay(); }
	void setShowSubBeatGrid(bool flag) noexcept { mShowBeatSubGrid = flag; needsDisplay(); }

	
	i32_t getTrackHeight() const noexcept { return mTrackHeight; }
	void setTrackHeight(i32_t height) noexcept;
	

	r64_t getPlayheadViewX() const noexcept;
	void setPlayheadByViewX(r64_t x) noexcept;
	
	
	// Section
	
    GrRefList *getSectionsPtr() noexcept { return mScore ? mScore->sectionsPtr() : nullptr; }
	i32_t getSectionIndexAtViewX(r64_t x) const noexcept;
	GrMusicSection *hitSection(GrVec2d pos) noexcept;
	void deselectAllSections() noexcept;
	
	
	// Items
	
	i32_t getItemCount() const noexcept;
	GrMusicItem *getItemAtIndex(i32_t index) const noexcept;

    GrRefList *getItemsPtr() noexcept { return mScore ? mScore->itemsPtr() : nullptr; }

	void updateItemViewRect(GrMusicItem *item) const noexcept;
	GrMusicItem *hitItem(GrVec2d pos) noexcept;
	void selectItemsInRect(const GrRectd &rect) noexcept;
	
	void deselectAllItems() noexcept;
	void rememberAllItems() noexcept;
	void dragSelectedItems(r64_t posDelta, i32_t trackDelta) noexcept;
	void setLockedOfSelectedItems(bool locked) noexcept;
	void toggleLockedSelectedItems() noexcept;
	void setColorOfSelectedItems(const GrRGB &color) noexcept;
	
	
	void removeSelectedItems() noexcept;
	
	
	// Tracks
	
	i32_t getTrackCount() const noexcept;
	i32_t getSelectedTrackIndex() const noexcept;

    GrRefList *getTracks() const noexcept;
	bool selectTrack(i32_t index) noexcept;
		
	
	void setSegmentView(GrMusicSegmentView *segmentView) noexcept {
		mSegmentView = segmentView;
	}
	

	// Menu

	GrMenu *buildContextMenu() noexcept;
	static void _menuAction(GrMenu *menu, i32_t tag, void *infoPtr) noexcept;
	void _menuUpdateSnapState() noexcept;
};



#endif  /* __GrMusicScoreView_h__ */
