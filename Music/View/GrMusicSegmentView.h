//
//  GrMusicSegmentView.h
//  GrLib
//
//  Created by Roald Christesen on 19.03.14.
//

#ifndef __GrMusicSegmentView_h__
#define __GrMusicSegmentView_h__

#include "GrMusicSegment.h"
#include "GrView.h"
#include "GrMenu.h"
#include "GrAudio.h"
#include "GrMusicSegmentViewport.h"
#include "GrGradient.h"
#include "GrGraphicPath.h"
#include "GrGraphicPathPoint.h"



class GrMusicNote;
class GrMusicNoteRect;

@class GrMusicSegmentLayerSelector;



class GrMusicSegmentView : public GrView {

public:
	enum class VisualMode : i16_t {
		Default,
		Percussion
	};
	
	enum class ParameterMode : i16_t {
		SpatialPosition,
        SpatialElevation,
		VariableA,
		VariableB,
		VariableC,
		VariableD,
        RandomOccurrence,
		RandomVelocity,
		RandomPitch,
        RandomPan,
        RandomDelay
	};
	
	enum class DragMode : i16_t {
		Nothing = 0,
		ZoomView,
		Note,
		Position,
		Length,
		Select,
		Velocity,
		Variable
	};
		
	enum class EditMode : i16_t {
		Select = 0,
		AddNotes
	};

    enum class NoteDrawMode : i16_t {
        SpatialLocation = 0,
        Intensity,
        Elevation
    };

	enum {
		MENU_ITEM_EXEC_SCRIPT = 1,
		MENU_ITEM_EXEC_LAST_SCRIPT,
		MENU_ITEM_SPATIAL_POSITION_MODE,
        MENU_ITEM_SPATIAL_ELEVATION_MODE,
		MENU_ITEM_VARIABLE_A_MODE,
		MENU_ITEM_VARIABLE_B_MODE,
		MENU_ITEM_VARIABLE_C_MODE,
		MENU_ITEM_VARIABLE_D_MODE,
        MENU_ITEM_VARIABLE_RANDOM_OCCURRENCE,
		MENU_ITEM_VARIABLE_RANDOM_VELOCITY,
		MENU_ITEM_VARIABLE_RANDOM_PITCH,
        MENU_ITEM_VARIABLE_RANDOM_PAN,
        MENU_ITEM_VARIABLE_RANDOM_DELAY,
		MENU_ITEM_TRANSFORM,
		MENU_ITEM_SPATIAL_POSITION,
		MENU_ITEM_COPY,
		MENU_ITEM_PASTE,
		MENU_ITEM_LOAD,
		MENU_ITEM_SAVE_AS,
		MENU_ITEM_IMPORT_MIDI,
        MENU_ITEM_IMPORT_CSV,
		MENU_ITEM_EXPORT_MIDI,
        MENU_ITEM_SAVE_TO_PDF
	};
	
	
	enum {
		LOOP_AREA_HEIGHT = 24,
		LOOP_POINT_HANDLE_WIDTH = 14,
		LOOP_POINT_HANDLE_HEIGHT = 14,
	};

	
protected:
	
	EditMode mEditMode = EditMode::Select;
	DragMode mDragMode = DragMode::Nothing;
	VisualMode mVisualMode = VisualMode::Default;
	ParameterMode mParameterMode = ParameterMode::SpatialPosition;

	bool mSnapMode = true;
	bool mShowBarLines = true;
	bool mShowBeatLines = true;
	bool mShowKeyPitches = true;
	bool mHighlightKeys = true;

	u16_t mHighlightedKeys = (0x1 << GrAudio::C) | (0x1 << GrAudio::E) | (0x1 << GrAudio::G);		// Bit mask
	i16_t mBaseKey = GrAudio::C;
	i16_t mLowestKeyPitch = 21;		// A0
	i16_t mHighestKeyPitch = 108;	// C8
	bool mDimUnselectedNotes = true;
	
	r32_t mGridAlpha = 1.0f;

	GrRGB mDeactiveLayerColor = GrRGB::gWhite;
	r32_t mDeactiveLayerAlpha = 0.04f;
	
	
	i64_t mNewNoteLength = GR_NOTE_LENGTH_SIXTEENTH;
	GrVec3f mNewNoteSpatialPos = { 0.0f, 1.0f, 0.0f };

	
	GrMusicSegmentViewport mViewport;
	GrMusicSegmentViewport mRememberedViewport;		// For zooming etc.
	i64_t mRememberedMousePos;
	r64_t mRememberedMousePitch;
	
	r32_t mVelocityScale = 4.0f;

	GrMusicSegment *mSegment = nullptr;
	GrMusicNote *mHitNote = nullptr;
	GrMusicNote *mDragNote = nullptr;
	bool mHitNoteAlreadySelected = false;
	i32_t mSelectedNotesCount;
	r32_t mSelectedNoteAlpha;
	r32_t mUnselectedNoteAlpha;

	GrAudioLocationControl *mAudioLocationControl = nullptr;

	GrRGB mGridColor;
	GrRGB mFGColor;
	GrRGB mBGColor;
    GrRGB mCenterNoteColor;     //!< Color for notes located at listening center.
	GrGradient *mNoteVariableGradient = nullptr;
    GrRGBRamp mSpatialLocationColorRamp;
    GrRGBRamp mIntensityColorRamp;
    GrRGBRamp mElevationColorRamp;

    NoteDrawMode mNoteDrawMode = NoteDrawMode::SpatialLocation;
    i32_t mNoteDrawIntensityVariableIndex = 0;
    
	r64_t mBeatLength = 0;
	r64_t mBarLength = 0;
	r64_t mBeatDivisionLength = 0;
	r64_t mBeatWidth = 0;
	r64_t mBarWidth = 0;
	r64_t mBeatDivisionWidth = 0;
	i32_t mFirstVisibleBar = 0;
	i32_t mLastVisibleBar = 0;
	i32_t mFirstVisibleBeat = 0;
	i32_t mLastVisibleBeat = 0;

    
    /*********/
     
    CGColorSpaceRef _mNoteGradientColorSpace;
    CGFloat _mNoteGradientLocations[2];
    
     
    /*********/


	GrMenu *mContextMenu = nullptr;
	
	GrGraphicPath _mConnectionGraphicPath;					// For drawing connections between notes


public:
	GrMusicSegmentView(const GrRectd &rect) noexcept;
	~GrMusicSegmentView() noexcept;
	
	virtual const char *className() const noexcept override { return "GrMusicSegmentView"; }
	
	
	static GrMusicSegmentView *add(GrView *view, const GrRectd &rect) {
		return (GrMusicSegmentView *)GrComponent::addComponentToView((GrComponent *)new GrMusicSegmentView(rect), view);
	}


	// View methods
	
	void drawTimeLines(GrGraphicContext &gc, const GrRectd &dirtyRect) noexcept;
	void drawBarNumbers(GrGraphicContext &gc, const GrRectd &dirtyRect) noexcept;
	void drawFreqLines(GrGraphicContext &gc, const GrRectd &dirtyRect) noexcept;
	void drawNote(GrGraphicContext &gc, GrMusicNote *note) noexcept;
	void drawEvent(GrGraphicContext &gc, GrMusicEvent *event) noexcept;
	void drawDragNoteInfo(GrGraphicContext &gc, const GrRectd &dirtyRect) noexcept;
    void drawAllNotes(GrGraphicContext &gc, const GrRectd &dirtyRect) noexcept;
	void drawNotesActiveLayer(GrGraphicContext &gc, const GrRectd &dirtyRect) noexcept;
	void drawNotesInactiveLayers(GrGraphicContext &gc, const GrRectd &dirtyRect) noexcept;
	
	virtual void updateBeforeDrawing(const GrRectd &dirtyRect) noexcept override;
	virtual void draw(const GrRectd &dirtyRect) noexcept override;
	
	virtual bool hit(const GrVec2d &pos) noexcept override;
	virtual void handleMouseDown(const GrEvent &event) noexcept override;
	virtual void handleMouseDrag(const GrEvent &event) noexcept override;
	virtual void handleMouseUp(const GrEvent &event) noexcept override;
	virtual void handleRightMouseDown(const GrEvent &event) noexcept override;
	virtual void handleScrollWheel(const GrEvent &event) noexcept override;
	virtual void handleMagnification(const GrEvent &event) noexcept override;
	virtual void handleKeyDown(const GrEvent &event) noexcept override;
	
	virtual void setByComponent(GrComponent *component) noexcept override;

	
	// Get
	
	EditMode getEditMode() const noexcept { return mEditMode; }
	bool getShowBarLines() const noexcept { return mShowBarLines; }
	bool getShowBeatLines() const noexcept { return mShowBeatLines; }
	bool getShowKeyPitches() const noexcept { return mShowKeyPitches; }
	bool getHighlightKeys() const noexcept { return mHighlightKeys; }
	u16_t getHighlightedKeysMask() const noexcept { return mHighlightedKeys; }
	bool getDimUnselectedNotes() const noexcept { return mDimUnselectedNotes; }
	r32_t getGridAlpha() const noexcept { return mGridAlpha; }
	GrMusicSegment *getSegment() const noexcept { return mSegment; }
	bool getNoteRect(const GrMusicNote *note, GrMusicNoteRect *outRect, r32_t verticalScale) const noexcept;
	bool getEventRect(const GrMusicEvent *event, GrMusicEventRect *outRect, r32_t verticalScale) const noexcept;
	void getNoteValuesAtPos(const GrVec2d &pos, GrMusicNote &outNote) const noexcept;

	
	// Set
	
	void setEditMode(EditMode mode) noexcept { mEditMode = mode; }
	void setVisualMode(VisualMode mode) noexcept { mVisualMode = mode; }
	void setParameterMode(ParameterMode mode) noexcept { mParameterMode = mode; needsDisplay(); }

	
	void setShowBarLines(bool flag) noexcept { mShowBarLines = flag; needsDisplay(); }
	void setShowBeatLines(bool flag) noexcept { mShowBeatLines = flag; needsDisplay(); }
	void setShowKeyPitches(bool flag) noexcept { mShowKeyPitches = flag; needsDisplay(); }
	void setHighlightKeys(bool flag) noexcept { mHighlightKeys = flag; needsDisplay(); }
	void setHighlightedKeysMask(u16_t mask) noexcept { mHighlightedKeys = mask; needsDisplay(); }
	void setDimUnselectedNotes(bool flag) noexcept { mDimUnselectedNotes = flag; needsDisplay(); }
	void setGridAlpha(r32_t alpha) noexcept { mGridAlpha = alpha; needsDisplay(); }
    void setSegment(GrMusicSegment *segment) noexcept;


	// View helper methods
	
	void zoomIn() noexcept;
	void zoomOut() noexcept;
	void zoomAllNotes() noexcept;
	void zoomSelectedNotes() noexcept;


	// Note

	void updateNoteRect(GrMusicNote *note, bool layerIsActive) const noexcept;
    void noteDrawColor(const GrMusicNote *note, GrRGB &outColor) const noexcept;
	bool hitNote(GrMusicNote *note, const GrVec2d &pos) noexcept;
	void rememberNotes() noexcept;
	gr_err_t connectSelectedNotes() const noexcept;
	void disconnectSelectedNotes() const noexcept;
	void deleteSelectedNotes() const noexcept;
    

	// Segment

	void clearAll() const noexcept;


	// Selection

	i32_t selectAtPos(const GrVec2d &pos, bool shiftMode) noexcept;
	void selectInRect(const GrRectd &rect) const noexcept;
	void selectAllNotes() const noexcept;


	// Modify

	void posStepSelectedNotes(i64_t step) noexcept;
	void pitchStepSelectedNotes(r32_t step) noexcept;
	void snapPitchSelectedNotes() noexcept;
    void setLocationAngleSelectedNotes(r32_t angle) noexcept;
    void setSpatialPos(const GrVec3f &audioPos, bool selectedOnly) noexcept;

	
	// UI components

	void setAudioLocationControl(GrAudioLocationControl *AudioLocationControl) noexcept;

//	void setLayerSelector(GrMusicSegmentLayerSelector *layerSelector);	// TODO:!!!!


	// Helpers

	r64_t xFromPos(i64_t pos) const noexcept;
	i64_t posFromX(r64_t x) const noexcept;
	r64_t widthFromLength(r64_t length) const noexcept;
	
	r64_t yFromPitch(r64_t pitch) const noexcept;
	r64_t pitchFromY(r64_t y) const noexcept;

	
	// Context menu

	GrMenu *buildContextMenu() noexcept;
	static void _menuAction(GrMenu *menu, i32_t tag, void *infoPtr) noexcept;
};



#endif  /* __GrMusicSegmentView_h__ */
