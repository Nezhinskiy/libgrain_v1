//
//  GrainAudioScoreSegment.h
//  Grain
//
//  Created by Roald Christesen on 27.03.14.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//

#ifndef __GrainAudioScoreSegment_h__
#define __GrainAudioScoreSegment_h__



#include "GrainRefOb.h"
#include "GrainTypes.h"
#include "GrainColor.h"
#include "GrainNote.h"
#include "GrainAudioScoreEvent.h"
#include "Grain.h"



class GrainNoteRect;
class GrainNoteMemPool;
class GrainAudioScoreEventRect;
class GrainAudioScoreEventMemPool;



class GrainAudioScoreSegmentViewport {

private:
	int64_t ivTimeStart;
	int64_t ivTimeEnd;
	real32_t ivPitchStart;
	real32_t ivPitchEnd;
	real64_t ivWidth;
	real64_t ivHeight;

public:
	GrainAudioScoreSegmentViewport() noexcept;
	GrainAudioScoreSegmentViewport(int64_t timeStart, int64_t timeEnd, real32_t pitchStart, real32_t pitchEnd) noexcept;

	
	int64_t getTimeStart() const noexcept { return ivTimeStart; }
	int64_t getTimeEnd() const noexcept { return ivTimeEnd; }
	int64_t getTimeRange() const noexcept { return ivTimeEnd - ivTimeStart; }
	int64_t getTimeCenter() const noexcept { return ivTimeStart + (ivTimeEnd - ivTimeStart) / 2; }

	real32_t getPitchStart() const noexcept { return ivPitchStart; }
	real32_t getPitchEnd() const noexcept { return ivPitchEnd; }
	real32_t getPitchRange() const noexcept { return ivPitchEnd - ivPitchStart; }
	real32_t getPitchCenter() const noexcept { return ivPitchStart + (ivPitchEnd - ivPitchStart) / 2.0f; }


	void set(int64_t timeStart, int64_t timeEnd, real32_t pitchStart, real32_t pitchEnd) noexcept;

	void setTimeStart(int64_t timeStart) noexcept { ivTimeStart = timeStart; }
	void setTimeEnd(int64_t timeEnd) noexcept { ivTimeEnd = timeEnd; }
	void setPitchStart(real32_t pitchStart) noexcept { ivPitchStart = pitchStart; }
	void setPitchEnd(real32_t pitchEnd) noexcept { ivPitchEnd = pitchEnd; }


	void setDimensions(real64_t width, real64_t height) noexcept;
	void setDimensions(const GrainRect *rect) noexcept;

	
	void scrollRight() noexcept;
	void scrollLeft() noexcept;
	void scrollUp() noexcept;
	void scrollDown() noexcept;
	void scrollByDelta(real32_t deltaX, real32_t deltaY) noexcept;
	void zoomIn() noexcept;
	void zoomInTime() noexcept;
	void zoomInPitch() noexcept;
	void zoomOut() noexcept;
	void zoomOutTime() noexcept;
	void zoomOutPitch() noexcept;

	int32_t firstVisibleBar(real64_t barDuration) const noexcept;
	int32_t lastVisibleBar(real64_t barDuration) const noexcept;
	int32_t firstVisibleBeat(real64_t beatDuration) const noexcept;
	int32_t lastVisibleBeat(real64_t beatDuration) const noexcept;
	
	real64_t timeToX(real64_t time) const noexcept;
	real64_t timeToNormalizedX(real64_t time) const noexcept;
	real64_t xToTime(real64_t x) const noexcept;
	real64_t durationToWidth(real64_t duration) const noexcept;
	void zoomTime(GrainAudioScoreSegmentViewport *prevViewport, real64_t pivotTime, real64_t zoomX) noexcept;

	real64_t pitchToY(real64_t pitch) const noexcept;
	real64_t pitchToNormalizedY(real64_t pitch) const noexcept;
	real64_t yToPitch(real64_t y) const noexcept;
	void zoomPitch(GrainAudioScoreSegmentViewport *prevViewport, real64_t pivotPitch, real64_t zoomFactor) noexcept;
	
	
	bool getNoteRect(const GrainNote *note, GrainNoteRect *outRect, real32_t verticalScale) const noexcept;
	bool getEventRect(const GrainAudioScoreEvent *event, GrainAudioScoreEventRect *outRect, real32_t verticalScale) const noexcept;
};



class GrainAudioScoreSegment : public GrainRefOb {

public:
	enum {
		MASK_LAYER_1 = 0x1 << 0,
		MASK_LAYER_2 = 0x1 << 1,
		MASK_LAYER_3 = 0x1 << 2,
		MASK_LAYER_4 = 0x1 << 3,
		MASK_LAYER_5 = 0x1 << 4,
		MASK_LAYER_6 = 0x1 << 5,
		MASK_LAYER_7 = 0x1 << 6,
		MASK_LAYER_8 = 0x1 << 7,
		MASK_LAYER_9 = 0x1 << 8,
		MASK_LAYER_10 = 0x1 << 9,
		MASK_LAYER_11 = 0x1 << 10,
		MASK_LAYER_12 = 0x1 << 11,
		MASK_LAYER_13 = 0x1 << 12,
		MASK_LAYER_14 = 0x1 << 13,
		MASK_LAYER_15 = 0x1 << 14,
		MASK_LAYER_16 = 0x1 << 15,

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
		DATA_FILE_KEY_NOTE_FORMAT = 0,
		DATA_FILE_KEY_EVENT_FORMAT,
		DATA_FILE_KEY_LAYER,
		DATA_FILE_KEY_NOTE_COUNT,
		DATA_FILE_KEY_EVENT_COUNT,
	};
	
	
private:
	int16_t ivActiveLayer = 0;
	uint16_t ivLayerVisibleMask = MASK_ALL_LAYERS;
	uint16_t ivLayerRenderMask = 0x1 | 0x4 | 0x8 | 0x10 | 0x20 | 0x40;
	
	GrainRGB ivColor = { 1.0f, 0.6f, 0.0f };	// Color for graphical representation in score etc.

	
	// Timing

	int32_t ivBeatCount;
	int32_t ivBeatUnit;
	int32_t ivBeatDivision;
	int32_t ivBPM;					// 1/1000 bpm (beats per minute)	// TODO: raus!
	real64_t _ivBeatDuration;			// Nanoseconds per beat, is calculated for internal usage


	// Note

	int32_t ivNoteCount[LAYER_COUNT];
	GrainNote *ivFirstNote[LAYER_COUNT];


	// Events

	int32_t ivEventCount[LAYER_COUNT];
	GrainAudioScoreEvent *ivFirstEvent[LAYER_COUNT];


	// Memory pools

	GrainNoteMemPool *ivNotePool = nullptr;
	GrainAudioScoreEventMemPool *ivEventPool = nullptr;
	
	
public:
	GrainAudioScoreSegment(int32_t beatCount, int32_t beatUnit, int32_t beatDivision, int32_t bpm, int64_t pos,
						   GrainNoteMemPool *notePool,
						   GrainAudioScoreEventMemPool *eventPool) noexcept;
	
	void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout) const noexcept;

	
	void addNote(GrainNote *note) noexcept;
	void addEvent(GrainAudioScoreEvent *event) noexcept;

	
	int16_t getActiveLayer() const noexcept { return ivActiveLayer; }
	void setActiveLayer(int16_t layer) noexcept { ivActiveLayer = layer; }
	uint16_t getActiveLayerMask() const noexcept { return (uint16_t)(0x1 << ivActiveLayer); }
	
	uint16_t getLayerVisibleMask() const noexcept { return ivLayerVisibleMask; }
	void setLayerVisibleMask(uint16_t mask) noexcept { ivLayerVisibleMask = mask; }
	bool isLayerVisible(int16_t layer) const noexcept { return ivLayerVisibleMask & (0x1 << layer); }
	bool isLayerActive(int16_t layer) const noexcept { return layer == ivActiveLayer; }
	void setLayerVisible(int16_t layer, bool state) noexcept;
	
	uint16_t getLayerRenderMask() const noexcept { return ivLayerRenderMask; }
	void setLayerRenderMask(uint16_t mask) noexcept { ivLayerRenderMask = mask; }
	bool isLayerRender(int16_t layer) const noexcept { return ivLayerRenderMask & (0x1 << layer); }
	void setLayerRender(int16_t layer, bool state) noexcept;

	
	const GrainRGB *getColorPtr() const noexcept { return &ivColor; }
	int32_t getBeatCount() const noexcept { return ivBeatCount; }
	int32_t getBeatUnit() const noexcept { return ivBeatUnit; }
	int32_t getBPM() const noexcept { return ivBPM; }
	int32_t getBeatDivision() const noexcept { return ivBeatDivision; }
	real64_t getBeatDuration() const noexcept { return _ivBeatDuration; }
	real64_t getSubBeatDuration() const noexcept { return _ivBeatDuration / ivBeatDivision; }
	real64_t getBarDuration() const noexcept { return _ivBeatDuration * ivBeatCount; }

	
	void setBeat(int32_t beatCount, int32_t beatUnit, int32_t bpm) noexcept;
	void setBeatDivision(int32_t beatDivision) noexcept { ivBeatDivision = beatDivision; }
	
	int64_t posFromMIDITime(int64_t midiTime, int16_t timePerBeat) noexcept;


	// Notes
	
	int32_t getNoteCountAllLayers() const noexcept { return getNoteCount(MASK_ALL_LAYERS); }
	int32_t getNoteCountActiveLayer() const noexcept { return getNoteCount(0x1 << ivActiveLayer); }

	int32_t getNoteCountOnLayer(int16_t layer) const noexcept;
	int32_t getNoteCount(uint16_t layerMask) const noexcept;
	int32_t getSelectedNotesCount() const noexcept;
	int32_t pushSelectedNotesToArray(GrainNote **array, int32_t maxLength) const noexcept;
	int32_t getMinMaxPosAllLayers(int64_t *outMin, int64_t *outMax, bool selectedOnly = false) const noexcept;
	int32_t getMinMaxPosActiveLayer(int64_t *outMin, int64_t *outMax, bool selectedOnly = false) const noexcept;
	int32_t getMinMaxPos(uint16_t layerMask, int64_t *outMin, int64_t *outMax, bool selectedOnly = false) const noexcept;
	GrainNote *getFirstNoteActiveLayer() const noexcept { return ivFirstNote[ivActiveLayer]; }
	GrainNote *getFirstNote(int16_t layer) const noexcept;
	void selectAllNotes() noexcept;
	void deselectAllNotes(GrainNote *excludeNote = nullptr) noexcept;
	
	int32_t connectSelectedNotes() noexcept;
	int32_t disconnectSelectedNotes() noexcept;
	int32_t disconnectSelectedNotesPreceding() noexcept;
	int32_t deleteSelectedNotes() noexcept;
	void deleteNote(GrainNote *note) noexcept;
	int32_t timeStepSelectedNotes(int64_t step) noexcept;
	int32_t pitchStepSelectedNotes(real32_t step) noexcept;

	int32_t setSpatialPos(GrainVec2 spatialPos, bool selectedOnly) noexcept;

	int32_t interpolateSelectedNotes() noexcept;
	
	GrainNote *getNoteByLayerAndUID(int16_t layer, int32_t uid) const noexcept;
	void clearAllNoteUIDs() noexcept;
	void updateAllNoteUIDs() noexcept;
	void updateAllNoteConnections() noexcept;

	
	// Events

	int32_t getEventCountAllLayers() const noexcept { return getEventCount(MASK_ALL_LAYERS); }
	int32_t getEventCountActiveLayers() const noexcept { return getEventCount(0x1 << ivActiveLayer); }

	int32_t getEventCountOnLayer(int16_t layer) const noexcept;
	int32_t getEventCount(uint16_t layerMask) const noexcept;
	int32_t getSustainPedalCountForLayer(int16_t layer) const noexcept;
	int32_t getSelectedEventsCount() const noexcept;
	GrainAudioScoreEvent *getFirstEventActiveLayer() const noexcept { return ivFirstEvent[ivActiveLayer]; }
	GrainAudioScoreEvent *getFirstEvent(int16_t layer) const noexcept;
	void deleteEvent(GrainAudioScoreEvent *event) noexcept;



	// Notes and Events
	
	int32_t getNoteAndEventCount(int16_t layer) const noexcept;
	int32_t clearAll() noexcept;

	

	GrainNoteMemPool *getNotePool() const noexcept { return ivNotePool; }
	GrainAudioScoreEventMemPool *getEventPool() const noexcept { return ivEventPool; }

	
	void fitInViewport(GrainAudioScoreSegmentViewport *viewport, uint16_t layerMask, uint16_t typeMask, bool selectedOnly) noexcept;
	

	//

	static int _comparePos(const void *notePtr0, const void *notePtr1) noexcept;

	
	// File
	
	grain_err_t saveDataFile(const char *path) noexcept;
	grain_err_t readDataFile(const char *path) noexcept;
};



#endif
