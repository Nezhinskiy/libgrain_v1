//
//  GrMusicSegment.h
//  GrLib
//
//  Created by Roald Christesen on 27.03.14.
//

#ifndef __GrMusicSegment_h__
#define __GrMusicSegment_h__

#include "GrRefOb.h"
#include "GrString.h"
#include "GrColor.h"
#include "GrRGB.h"
#include "GrArray.h"
#include "GrMusicNote.h"
#include "GrMusicEvent.h"
#include "GrMusicSegmentViewport.h"



class GrMusicNoteRect;
class GrMusicNoteMemPool;
class GrMusicEventRect;
class GrMusicEventMemPool;



class GrMusicSegment : public GrRefOb {
	
	friend class GrMusicSegmentView;
	friend class GrMusicSegmentViewport;
	friend class GrMusicScore;

public:
	enum {
		MASK_ALL_LAYERS = 0xFFFF
	};
	
	enum {
		LAYER_MIN = 0,
		LAYER_MAX = 15,
		LAYER_COUNT = 16
	};
	
	
	enum {
		MASK_TYPE_NOTES = 0x1 << 0,
		MASK_TYPE_EVENTS = 0x1 << 1,
		MASK_TYPE_ALL = 0xFFFF
	};
	
	
	enum {
		PROPERTY_KEY_NOTE_FORMAT = 0,
		PROPERTY_KEY_EVENT_FORMAT,
		PROPERTY_KEY_LAYER,
		PROPERTY_KEY_NOTE_COUNT,
		PROPERTY_KEY_EVENT_COUNT,
		PROPERTY_COUNT
	};
	
	
private:
	i32_t mUid = -1;

	i16_t mActiveLayer = 0;
	u16_t mLayerVisibleMask = MASK_ALL_LAYERS;
	u16_t mLayerRenderMask = MASK_ALL_LAYERS;
	
	GrRGB mColor = { 1.0f, 0.6f, 0.0f };		// Color for graphical representation in score etc.


	// Bars/Beat

	i32_t mBeatCount;
	i32_t mBeatUnit;
	i32_t mBeatDivision;


	// Notes and Events

	i32_t mNoteCount[LAYER_COUNT];				// Count of notes in each layer
	GrMusicNote *mFirstNote[LAYER_COUNT];		// A pointer to the first note in each layer

	i32_t mEventCount[LAYER_COUNT];				// Count of events in each layer
	GrMusicEvent *mFirstEvent[LAYER_COUNT];		// A pointer to the first event in each layer


	// Memory pools

	GrMusicNoteMemPool *mNotePool = nullptr;
	GrMusicEventMemPool *mEventPool = nullptr;


	//

	GrMusicSegmentViewport mViewport;

	//
	
	i32_t mEditVersion = 0;
	i32_t mRenderVersion = 0;
	
	
public:
	GrMusicSegment(i32_t beatCount, i32_t beatUnit, i32_t beatDivision, GrMusicNoteMemPool *notePool, GrMusicEventMemPool *eventPool) noexcept;
	

	GrMusicNote *addNote(GrMusicNote *note) noexcept;
	void addEvent(GrMusicEvent *event) noexcept;


	i32_t getUid() const noexcept { return mUid; }
	i32_t getEditVersion() const noexcept { return mEditVersion; }

	i16_t getActiveLayer() const noexcept { return mActiveLayer; }
	void setActiveLayer(i16_t layer) noexcept { mActiveLayer = layer; }
	u16_t getActiveLayerMask() const noexcept { return (u16_t)(0x1 << mActiveLayer); }

	u16_t getLayerVisibleMask() const noexcept { return mLayerVisibleMask; }
	void setLayerVisibleMask(u16_t mask) noexcept { mLayerVisibleMask = mask; }
	bool isActiveLayer(i16_t layer) const noexcept { return layer == mActiveLayer; }
	bool isLayerVisible(i16_t layer) const noexcept { return mLayerVisibleMask & (0x1 << layer); }
	bool isLayerActive(i16_t layer) const noexcept { return layer == mActiveLayer; }
	bool setLayerVisible(i16_t layer, bool state) noexcept;
	
	u16_t getLayerRenderMask() const noexcept { return mLayerRenderMask; }
	void setLayerRenderMask(u16_t mask) noexcept { mLayerRenderMask = mask; }
	bool isLayerRender(i16_t layer) const noexcept { return mLayerRenderMask & (0x1 << layer); }
	bool setLayerRender(i16_t layer, bool state) noexcept;

	
	const GrRGB *getColorPtr() const noexcept { return &mColor; }
	i32_t getBeatCount() const noexcept { return mBeatCount; }
	i32_t getBeatUnit() const noexcept { return mBeatUnit; }
	i32_t getBeatDivision() const noexcept { return mBeatDivision; }

	bool set(i32_t beatUnit, i32_t beatCount, i32_t beatDivision) noexcept;
	bool setBeatDivision(i32_t beatDivision) noexcept { return Gr::setInt32(mBeatDivision, GR_MAX(beatDivision, 1)); }


	// Notes
	
	i32_t getNoteCountAllLayers() const noexcept { return getNoteCount(MASK_ALL_LAYERS); }
	i32_t getNoteCountActiveLayer() const noexcept { return getNoteCount(0x1 << mActiveLayer); }
	i32_t getRenderNoteCount() const noexcept;

	i32_t getNoteCountOnLayer(i16_t layer) const noexcept;
	i32_t getNoteCount(u16_t layerMask) const noexcept;
	i32_t getSelectedNotesCount() const noexcept;
	i32_t pushSelectedNotesToArray(GrMusicNote **array, i32_t maxLength) const noexcept;
	i32_t getMinMaxPosAllLayers(i64_t *outMin, i64_t *outMax, bool selectedOnly = false) const noexcept;
	i32_t getMinMaxPosActiveLayer(i64_t *outMin, i64_t *outMax, bool selectedOnly = false) const noexcept;
	i32_t getMinMaxPos(u16_t layerMask, i64_t *outMin, i64_t *outMax, bool selectedOnly = false) const noexcept;
	GrMusicNote *getFirstNoteActiveLayer() const noexcept { return mFirstNote[mActiveLayer]; }
	GrMusicNote *getFirstNote(i16_t layer) const noexcept;
	void selectAllNotes() noexcept;
	void deselectAllNotes(GrMusicNote *excludeNote = nullptr) noexcept;
	
	i32_t connectSelectedNotes() noexcept;
	i32_t disconnectSelectedNotes() noexcept;
	i32_t disconnectSelectedNotesPreceding() noexcept;
	i32_t deleteSelectedNotes() noexcept;
	void deleteNote(GrMusicNote *note) noexcept;
	i32_t posStepSelectedNotes(i64_t step) noexcept;
	i32_t pitchStepSelectedNotes(r32_t step) noexcept;

	i32_t setAudioPos(const GrVec3f &audioPos, bool selectedOnly) noexcept;
	i32_t transform(bool selectedOnly) noexcept;
	
	i32_t interpolateSelectedNotes() noexcept;
	
	GrMusicNote *getNoteByLayerAndUID(i16_t layer, i32_t uid) const noexcept;
	void clearAllNoteUIDs() noexcept;
	void updateAllNoteUIDs() noexcept;
	void updateAllNoteConnections() noexcept;
	

	// Events

	i32_t getEventCountAllLayers() const noexcept { return getEventCount(MASK_ALL_LAYERS); }
	i32_t getEventCountActiveLayers() const noexcept { return getEventCount(0x1 << mActiveLayer); }

	i32_t getEventCountOnLayer(i16_t layer) const noexcept;
	i32_t getEventCount(u16_t layerMask) const noexcept;
	i32_t getSustainPedalCountForLayer(i16_t layer) const noexcept;
	i32_t getSelectedEventsCount() const noexcept;
	GrMusicEvent *getFirstEventActiveLayer() const noexcept { return mFirstEvent[mActiveLayer]; }
	GrMusicEvent *getFirstEvent(i16_t layer) const noexcept;
	void deleteEvent(GrMusicEvent *event) noexcept;


	// Notes and Events
	
	i32_t getNoteAndEventCount(i16_t layer) const noexcept;
	i32_t clearAll() noexcept;
	
	static i64_t snapPos(i64_t pos, i32_t beatUnit, i32_t beatCount, i32_t beatDivision) noexcept;
	i64_t snapPos(i64_t pos) const noexcept;
	

	// MIDI
	
	i64_t posFromMIDITime(i64_t midiTime, i16_t timePerBeat) noexcept;
	gr_err_t loadMIDIFile() noexcept;
	// TODO: saveMIDIFileAs

    // CSV

    gr_err_t loadCSVFile() noexcept;

	
	// File

	gr_err_t loadFile() noexcept;
	void saveFileAs() noexcept;


	// Viewport
		
	void fitInViewport(GrMusicSegmentViewport *viewport, u16_t layerMask, u16_t typeMask, bool selectedOnly) noexcept;

		
	GrMusicNoteMemPool *getNotePool() const noexcept { return mNotePool; }
	GrMusicEventMemPool *getEventPool() const noexcept { return mEventPool; }


	//

	static int _comparePos(const void *notePtr0, const void *notePtr1) noexcept;

	
	// Script
	
	gr_err_t execScript() noexcept;
	gr_err_t execLastScript() noexcept;

	
	// Data File
	
	gr_err_t saveDataFile(const GrString &filePath, bool canOverwrite = false) noexcept;
	gr_err_t readDataFile(const GrString &filePath) noexcept;
};



#endif  /* __GrMusicSegment_h__ */
