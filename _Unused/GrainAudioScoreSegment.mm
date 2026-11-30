//
//  GrainAudioScoreSegment.mm
//  Grain
//
//  Created by Roald Christesen on 27.03.14.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//

#include "GrainAudioScoreSegment.h"
#include "GrainAudio.h"
#include "Grain.h"
#include "GrainApp.h"
#include "GrainLog.h"
#include "GrainDataFile.h"



/*
 *	GrainAudioScoreSegmentViewport
 *
 ********************************************************************************/

#pragma mark -
#pragma mark GrainAudioScoreSegment



GrainAudioScoreSegmentViewport::GrainAudioScoreSegmentViewport() noexcept {

	set(0, 1000, GrainAudio::PITCH_A - 12, GrainAudio::PITCH_A +12);
	setDimensions(100.0, 100.0);
}



GrainAudioScoreSegmentViewport::GrainAudioScoreSegmentViewport(int64_t timeStart, int64_t timeEnd, real32_t pitchStart, real32_t pitchEnd) noexcept {

	set(timeStart, timeEnd, pitchStart, pitchEnd);
	setDimensions(100.0, 100.0);
}



void GrainAudioScoreSegmentViewport::set(int64_t timeStart, int64_t timeEnd, real32_t pitchStart, real32_t pitchEnd) noexcept {
	
	ivTimeStart = timeStart;
	ivTimeEnd = timeEnd;
	ivPitchStart = pitchStart;
	ivPitchEnd = pitchEnd;
}



void GrainAudioScoreSegmentViewport::setDimensions(real64_t width, real64_t height) noexcept {
	
	ivWidth = width;
	ivHeight = height;
}



void GrainAudioScoreSegmentViewport::setDimensions(const GrainRect *rect) noexcept {
	
	if (rect) {
		ivWidth = rect->ivWidth;
		ivHeight = rect->ivHeight;
	}
}



void GrainAudioScoreSegmentViewport::scrollRight() noexcept {
	
	int64_t range = getTimeRange();
	ivTimeStart += range / 2;
	ivTimeEnd += range / 2;
}



void GrainAudioScoreSegmentViewport::scrollLeft() noexcept {
	
	int64_t range = getTimeRange();
	ivTimeStart -= range / 2;
	ivTimeEnd -= range / 2;
}



void GrainAudioScoreSegmentViewport::scrollUp() noexcept {
	
	real32_t range = getPitchRange();
	ivPitchStart += range / 2;
	ivPitchEnd += range / 2;
}



void GrainAudioScoreSegmentViewport::scrollDown() noexcept {
	
	real32_t range = getPitchRange();
	ivPitchStart -= range / 2;
	ivPitchEnd -= range / 2;
}



void GrainAudioScoreSegmentViewport::scrollByDelta(real32_t deltaX, real32_t deltaY) noexcept {
	
	real64_t x = deltaX * getTimeRange() / ivWidth * GrainApp::getScrollWheelSpeed();
	real64_t y = deltaY * getPitchRange() / ivHeight * GrainApp::getScrollWheelSpeed();
	ivTimeStart -= x;
	ivTimeEnd -= x;
	ivPitchStart += y;
	ivPitchEnd += y;
}



void GrainAudioScoreSegmentViewport::zoomIn() noexcept {
	
	zoomInTime();
	zoomInPitch();
}



void GrainAudioScoreSegmentViewport::zoomInTime() noexcept {
	
	int64_t timeRange = getTimeRange();
	if (timeRange < GRAIN_AUDIO_TPS / 10)
		timeRange = GRAIN_AUDIO_TPS / 10;
	int64_t timeCenter = getTimeCenter();
	ivTimeEnd = timeCenter + timeRange / 4;
	ivTimeStart = timeCenter - timeRange / 4;
}



void GrainAudioScoreSegmentViewport::zoomInPitch() noexcept {
	
	real32_t pitchRange = getPitchRange();
	if (pitchRange < 0.25)
		pitchRange = 0.25;
	real32_t pitchCenter = getPitchCenter();
	ivPitchEnd = pitchCenter + pitchRange / 4.0f;
	ivPitchStart = pitchCenter - pitchRange / 4.0f;
}



void GrainAudioScoreSegmentViewport::zoomOut() noexcept {
	
	zoomOutTime();
	zoomOutPitch();
}



void GrainAudioScoreSegmentViewport::zoomOutTime() noexcept {
	
	int64_t timeRange = getTimeRange();
	if (timeRange > GRAIN_AUDIO_TICKS_PER_DAY)
		timeRange = GRAIN_AUDIO_TICKS_PER_DAY;
	int64_t timeCenter = getTimeCenter();
	ivTimeEnd = timeCenter + timeRange;
	ivTimeStart = timeCenter - timeRange;
}



void GrainAudioScoreSegmentViewport::zoomOutPitch() noexcept {
	
	real32_t pitchRange = getPitchRange();
	real32_t pitchCenter = getPitchCenter();
	ivPitchEnd = pitchCenter + pitchRange;
	ivPitchStart = pitchCenter - pitchRange;
}



int32_t GrainAudioScoreSegmentViewport::firstVisibleBar(real64_t barDuration) const noexcept {
	
	if (ivTimeStart < 0)
		return (int32_t)((real64_t)ivTimeStart / barDuration) - 1;
	else
		return (int32_t)((real64_t)ivTimeStart / barDuration);
}



int32_t GrainAudioScoreSegmentViewport::lastVisibleBar(real64_t barDuration) const noexcept {
	
	if (ivTimeStart < 0)
		return (int32_t)((real64_t)ivTimeEnd / barDuration);
	else
		return (int32_t)((real64_t)ivTimeEnd / barDuration) + 1;
}



int32_t GrainAudioScoreSegmentViewport::firstVisibleBeat(real64_t beatDuration) const noexcept {
	
	if (ivTimeStart < 0)
		return (int32_t)((real64_t)ivTimeStart / beatDuration) - 1;
	else
		return (int32_t)((real64_t)ivTimeStart / beatDuration);
}



int32_t GrainAudioScoreSegmentViewport::lastVisibleBeat(real64_t beatDuration) const noexcept {
	
	if (ivTimeStart < 0)
		return (int32_t)((real64_t)ivTimeEnd / beatDuration);
	else
		return (int32_t)((real64_t)ivTimeEnd / beatDuration) + 1;
}



real64_t GrainAudioScoreSegmentViewport::timeToX(real64_t time) const noexcept {
	return (real64_t)(time - ivTimeStart) / (ivTimeEnd - ivTimeStart) * ivWidth;
}



real64_t GrainAudioScoreSegmentViewport::timeToNormalizedX(real64_t time) const noexcept {
	return (real64_t)(time - ivTimeStart) / (ivTimeEnd - ivTimeStart);
}



real64_t GrainAudioScoreSegmentViewport::xToTime(real64_t x) const noexcept {
	return (ivTimeEnd - ivTimeStart) * (x / ivWidth) + ivTimeStart;
}



real64_t GrainAudioScoreSegmentViewport::durationToWidth(real64_t duration) const noexcept {
	return (real32_t)duration / (ivTimeEnd - ivTimeStart) * ivWidth;
}



void GrainAudioScoreSegmentViewport::zoomTime(GrainAudioScoreSegmentViewport *prevViewport, real64_t pivotTime, real64_t zoomFactor) noexcept {
	
	int64_t newTimeStart = (int64_t)(pivotTime + (prevViewport->ivTimeStart - pivotTime) * zoomFactor);
	int64_t newTimeEnd = (int64_t)(pivotTime + (prevViewport->ivTimeEnd - pivotTime) * zoomFactor);

	if (newTimeEnd - newTimeStart > 1000) {
		ivTimeStart = newTimeStart;
		ivTimeEnd = newTimeEnd;
	}
}



real64_t GrainAudioScoreSegmentViewport::pitchToY(real64_t pitch) const noexcept {
	return ivHeight - (real64_t)(pitch - ivPitchStart) / (ivPitchEnd - ivPitchStart) * ivHeight;
}



real64_t GrainAudioScoreSegmentViewport::pitchToNormalizedY(real64_t pitch) const noexcept {
	return 1.0 - (real64_t)(pitch - ivPitchStart) / (ivPitchEnd - ivPitchStart);
}



real64_t GrainAudioScoreSegmentViewport::yToPitch(real64_t y) const noexcept {
	return (ivPitchEnd - ivPitchStart) * ((ivHeight - y) / ivHeight) + ivPitchStart;
}



void GrainAudioScoreSegmentViewport::zoomPitch(GrainAudioScoreSegmentViewport *prevViewport, real64_t pivotPitch, real64_t zoomFactor) noexcept {
	
	real32_t newPitchStart = (real32_t)(pivotPitch + (prevViewport->ivPitchStart - pivotPitch) * zoomFactor);
	real32_t newPitchEnd = (real32_t)(pivotPitch + (prevViewport->ivPitchEnd - pivotPitch) * zoomFactor);

	if (newPitchEnd - newPitchStart > 1.0f) {
		ivPitchStart = newPitchStart;
		ivPitchEnd = newPitchEnd;
	}
}



bool GrainAudioScoreSegmentViewport::getNoteRect(const GrainNote *note, GrainNoteRect *outRect, real32_t verticalScale) const noexcept {

	if (!outRect)
		return false;

	outRect->ivWidth = outRect->ivHeight = 0.0f;
	outRect->ivVisibility = true;
	
	if (!note) {
		outRect->ivVisibility = false;
		return false;
	}
	
	int64_t notePos, noteDuration;
	note->getPosAndDuration(&notePos, &noteDuration);
	int64_t noteRightPos = notePos + noteDuration;
	
	if (notePos > ivTimeEnd || noteRightPos < ivTimeStart)
		outRect->ivVisibility = false;
	
	outRect->ivX = (real32_t)timeToX(notePos);
	outRect->ivWidth = (real32_t)durationToWidth(noteDuration);
	
	if (outRect->ivWidth < 3)
		outRect->ivWidth = 3;
	
	outRect->ivHeight = (real32_t)(note->ivVelocity / getPitchRange() * ivHeight * verticalScale);
	if (outRect->ivHeight < 5)
		outRect->ivHeight = 5;

	outRect->ivY = (real32_t)pitchToY(note->getPitch());

	outRect->ivPosHandle.set(outRect->ivX, outRect->ivY);
	outRect->ivLengthHandle.set(outRect->getSecondX(), outRect->ivY);
	
	outRect->ivY -= outRect->ivHeight / 2.0f;
	
	return outRect->ivVisibility;
}



bool GrainAudioScoreSegmentViewport::getEventRect(const GrainAudioScoreEvent *event, GrainAudioScoreEventRect *outRect, real32_t verticalScale) const noexcept {
	
	if (!outRect)
		return false;

	outRect->ivWidth = outRect->ivHeight = 0.0f;
	outRect->ivVisibility = true;
	
	if (!event) {
		outRect->ivVisibility = false;
		return false;
	}
	
	int64_t pos, duration;
	event->getPosAndDuration(&pos, &duration);
	int64_t rightPos = pos + duration;
	
	if (pos > ivTimeEnd || rightPos < ivTimeStart)
		outRect->ivVisibility = false;
	
	outRect->ivX = (real32_t)timeToX(pos);
	outRect->ivWidth = (real32_t)durationToWidth(duration);
	
	// TODO: ...
	outRect->ivHeight = 10;	// (real32_t)(1.0 / getPitchRange() * height * verticalScale);
	outRect->ivY = 40;
	
	outRect->ivPosHandle.set(outRect->ivX, outRect->ivY);
	outRect->ivLengthHandle.set(outRect->getSecondX(), outRect->ivY);
	
	outRect->ivY -= outRect->ivHeight / 2.0f;
	
	return outRect->ivVisibility;

}



/*
 *	GrainAudioScoreSegment
 *
 ********************************************************************************/

#pragma mark -
#pragma mark GrainAudioScoreSegment



GrainAudioScoreSegment::GrainAudioScoreSegment(int32_t beatCount, int32_t beatUnit, int32_t beatDivision, int32_t bpm, int64_t pos, GrainNoteMemPool *notePool, GrainAudioScoreEventMemPool *eventPool)  noexcept : GrainRefOb() {

	setBeat(beatCount, beatUnit, bpm);
	ivBeatDivision = beatDivision;

	for (int32_t i = 0; i < LAYER_COUNT; i++) {
		ivNoteCount[i] = 0;
		ivFirstNote[i] = nullptr;
		ivEventCount[i] = 0;
		ivFirstEvent[i] = nullptr;
	}

	ivNotePool = notePool;
	ivEventPool = eventPool;
}



void GrainAudioScoreSegment::writeLog(const char *name, int16_t indent, FILE *stream) const noexcept {
	
	GrainRefOb::writeLog(name ? name : getClassName(), indent, stream);
	
	GrainLog log(stream, indent + 1);
	
	log.int32("ivBeatCount", ivBeatCount);
	log.int32("ivBeatUnit", ivBeatUnit);
	log.real64("bpm", (real32_t)ivBPM / 1000.0);
	log.int32("note count", getNoteCountAllLayers());
	log.int32("event count", getEventCountAllLayers());
}



void GrainAudioScoreSegment::addNote(GrainNote *note) noexcept {

	if (!note)
		return;

	if (note->ivLayer < LAYER_MIN || note->ivLayer > LAYER_MAX)
		return;

	GrainNote *newNote = ivNotePool->allocateNote();
	if (!newNote)
		return;	// TODO: Error code

	*newNote = *note;

	GrainNote *nextNote = ivFirstNote[note->ivLayer];
	if (nextNote)
		nextNote->ivPrev = newNote;
	ivFirstNote[note->ivLayer] = newNote;
	newNote->ivNext = nextNote;
	newNote->ivPrev = nullptr;
	newNote->ivSegment = this;

	ivNoteCount[note->ivLayer]++;
}



void GrainAudioScoreSegment::addEvent(GrainAudioScoreEvent *event) noexcept {

	if (!event)
		return;
	
	if (event->ivLayer < LAYER_MIN || event->ivLayer > LAYER_MAX)
		return;
	
	GrainAudioScoreEvent *newEvent = ivEventPool->allocateEvent();
	if (!newEvent)
		return;	// TODO: Error code
	
	*newEvent = *event;
	
	GrainAudioScoreEvent *nextEvent = ivFirstEvent[event->ivLayer];
	if (nextEvent)
		nextEvent->ivPrev = newEvent;
	ivFirstEvent[event->ivLayer] = newEvent;
	newEvent->ivNext = nextEvent;
	newEvent->ivPrev = nullptr;
	newEvent->ivSegment = this;

	ivEventCount[event->ivLayer]++;
}



void GrainAudioScoreSegment::setLayerVisible(int16_t layer, bool state) noexcept {
	
	if (!state)
		ivLayerVisibleMask = ivLayerVisibleMask & ~(0x1 << layer);
	else
		ivLayerVisibleMask = ivLayerVisibleMask | (0x1 << layer);
}



void GrainAudioScoreSegment::setLayerRender(int16_t layer, bool state) noexcept {
	
	if (!state)
		ivLayerRenderMask = ivLayerRenderMask & ~(0x1 << layer);
	else
		ivLayerRenderMask = ivLayerRenderMask | (0x1 << layer);
}



void GrainAudioScoreSegment::setBeat(int32_t beatCount, int32_t beatUnit, int32_t bpm) noexcept {
	
	ivBeatCount = beatCount;
	ivBeatUnit = beatUnit;
	ivBPM = MAX(1, bpm);
	_ivBeatDuration = (real64_t)60.0 / bpm * 1000 * GRAIN_AUDIO_TPS;
}



int64_t GrainAudioScoreSegment::posFromMIDITime(int64_t midiTime, int16_t timePerBeat) noexcept {
	
	int64_t beat = midiTime / timePerBeat;
	int64_t rest = midiTime - (beat * timePerBeat);
	return  (int64_t)(beat * _ivBeatDuration + ((real64_t)rest / timePerBeat * _ivBeatDuration));
}




/*
 *	Notes
 *
 ********************************************************************************/

#pragma mark -
#pragma mark Notes



int32_t GrainAudioScoreSegment::getNoteCountOnLayer(int16_t layer) const noexcept {
	return layer < 0 || layer >= LAYER_COUNT ? 0 : getNoteCount((uint16)(0x1 << layer));
}



int32_t GrainAudioScoreSegment::getNoteCount(uint16_t layerMask) const noexcept {
	
	int32_t n = 0;
	for (int32_t i = 0; i < LAYER_COUNT; i++) {
		if (layerMask & (0x1 << i))
			n += ivNoteCount[i];
	}
		
	return n;
}



int32_t GrainAudioScoreSegment::getSelectedNotesCount() const noexcept {

	int32_t n = 0;
	GrainNote *note = getFirstNoteActiveLayer();
	while (note) {
		if (note->isSelected())
			n++;
		note = note->ivNext;
	}
	
	return n;
}



int32_t GrainAudioScoreSegment::pushSelectedNotesToArray(GrainNote **array, int32_t maxLength) const noexcept {

	if (maxLength < 1)
		return 0;

	int32_t index = 0;
	GrainNote *note = getFirstNote(ivActiveLayer);
	while (note) {
		if (note->isSelected()) {
			if (index >= maxLength)
				return -1;		// Error: Exceeds array

			array[index] = note;
			index++;
		}
		
		note = note->ivNext;
	}
	
	return index;
}



int32_t GrainAudioScoreSegment::getMinMaxPosAllLayers(int64_t *outMin, int64_t *outMax, bool selectedOnly) const noexcept {
	return getMinMaxPos(MASK_ALL_LAYERS, outMin, outMax, selectedOnly);
}



int32_t GrainAudioScoreSegment::getMinMaxPosActiveLayer(int64_t *outMin, int64_t *outMax, bool selectedOnly) const noexcept {
	return getMinMaxPos(0x1 << ivActiveLayer, outMin, outMax, selectedOnly);
}



int32_t GrainAudioScoreSegment::getMinMaxPos(uint16_t layerMask, int64_t *outMin, int64_t *outMax, bool selectedOnly) const noexcept {

	int32_t n = 0;
	int64_t min = INT64_MAX;
	int64_t max = INT64_MIN;

	
	for (int32_t i = 0; i < LAYER_COUNT; i++) {
		if (layerMask & (0x1 << i)) {
			GrainNote *note = ivFirstNote[i];
			while (note) {
				if (note->isSelected() || !selectedOnly) {
					int64_t startPos, endPos;
					note->getStartEndPos(&startPos, &endPos);
					if (startPos < min)
						min = startPos;
					if (endPos > max)
						max = endPos;
			
					n++;
				}

				note = note->ivNext;
			}
		}
	}
	
	if (outMin)
		*outMin = min;
	if (outMax)
		*outMax = max;

	return n;
}



GrainNote *GrainAudioScoreSegment::getFirstNote(int16_t layer) const noexcept {
	return (layer < LAYER_MIN || layer > LAYER_MAX) ? nullptr : ivFirstNote[layer];
}



void GrainAudioScoreSegment::selectAllNotes() noexcept {
	
	GrainNote *note = getFirstNoteActiveLayer();
	while (note) {
		note->select();
		note = note->ivNext;
	}
}



void GrainAudioScoreSegment::deselectAllNotes(GrainNote *excludeNote) noexcept {

	GrainNote *note = getFirstNoteActiveLayer();
	while (note) {
		if (note != excludeNote)
			note->deselect();
		note = note->ivNext;
	}
}



int32_t GrainAudioScoreSegment::connectSelectedNotes() noexcept {

	GrainNote *noteArray[1000];		// Pointers to the notes, TODO: 1000?
	int32_t n = pushSelectedNotesToArray(noteArray, 1000);

 	if (n < 0)
		return -1;	// Error

	if (n < 2)
		return 0;	// Nothing changed

	
	// Sort the array

	qsort((void *)noteArray, n, sizeof(GrainNote *), GrainAudioScoreSegment::_comparePos);
	
	if (n >= 2) {
		for (int32_t i = 0; i < n - 1; i++) {
			GrainNote *note1 = noteArray[i];
			if (!note1->ivFollowing) {
				GrainNote *note2 = noteArray[i + 1];
				note1->ivFollowing = note2;
				note2->ivConnectionCount++;
			}
		}
	}

	return n - 1;	// Number of new connections
}



int32_t GrainAudioScoreSegment::disconnectSelectedNotes() noexcept {

	int32_t n = 0;
	GrainNote *note = getFirstNoteActiveLayer();
	while (note) {
		if (note->isSelected() && note->ivFollowing) {
			note->ivFollowing->ivConnectionCount--;
			note->ivFollowing = nullptr;
			n++;
		}
		note = note->ivNext;
	}
	
	return n;
}



int32_t GrainAudioScoreSegment::disconnectSelectedNotesPreceding() noexcept {

	int32_t n = 0;
	GrainNote *note = getFirstNoteActiveLayer();
	while (note) {
		if (note->ivFollowing) {
			if (note->ivFollowing->isSelected()) {
				note->ivFollowing->ivConnectionCount--;
				note->ivFollowing = nullptr;
				n++;
			}
		}
		note = note->ivNext;
	}
	
	return n;
}



int32_t GrainAudioScoreSegment::deleteSelectedNotes() noexcept {

	disconnectSelectedNotesPreceding();

	int32_t n = 0;
	GrainNote *note = getFirstNoteActiveLayer();
	while (note) {
		GrainNote *next = note->ivNext;	// Get next note here because the note could be deleted

		if (note->isSelected()) {
			if (note->ivFollowing)
				note->ivFollowing->ivConnectionCount--;
			deleteNote(note);
			n++;
		}

		note = next;
	}
	
	return n;
}



void GrainAudioScoreSegment::deleteNote(GrainNote *note) noexcept {

	if (note->ivPrev)
		note->ivPrev->ivNext = note->ivNext;
	if (note->ivNext)
		note->ivNext->ivPrev = note->ivPrev;

	for (int32_t i = 0; i < LAYER_COUNT; i++) {
		if (note == ivFirstNote[i]) {
			ivFirstNote[i] = note->ivNext;
			break;
		}
	}

	if (note->ivRemembered)
		ivNotePool->deallocate(note->ivRemembered);
	
	ivNoteCount[note->ivLayer]--;
	ivNotePool->deallocate(note);
}



int32_t GrainAudioScoreSegment::timeStepSelectedNotes(int64_t step) noexcept {

	int32_t n = 0;
	GrainNote *note = getFirstNoteActiveLayer();
	while (note) {
		if (note->isSelected()) {
			note->stepPos(step);
			n++;
		}
		
		note = note->ivNext;
	}
	
	return n;
}



int32_t GrainAudioScoreSegment::pitchStepSelectedNotes(real32_t step) noexcept {

	printf("step: %f\n", step);
	int32_t n = 0;
	GrainNote *note = getFirstNoteActiveLayer();
	while (note) {
		if (note->isSelected()) {
			note->stepPitch(step);
			n++;
		}
		
		note = note->ivNext;
	}
	
	return n;
}



int32_t GrainAudioScoreSegment::setSpatialPos(GrainVec2 spatialPos, bool selectedOnly) noexcept {

	int32_t n = 0;
	GrainNote *note = getFirstNoteActiveLayer();
	while (note) {
		if (note->isSelected() || !selectedOnly) {
			note->ivSpatialPos = spatialPos;
			n++;
		}
		
		note = note->ivNext;
	}
	
	return n;
}



int32_t GrainAudioScoreSegment::interpolateSelectedNotes() noexcept {

	int64_t minPos = INT64_MAX;
	int64_t maxPos = INT64_MIN;
	GrainNote *startNote = nullptr;
	GrainNote *endNote = nullptr;

	int32_t n = 0;
	GrainNote *note = getFirstNoteActiveLayer();
	while (note) {
		if (note->isSelected() && note->ivConnectionCount == 0) {
			int64_t pos = note->getPos();
			if (pos < minPos) {
				minPos = pos;
				startNote = note;
			}
			if (pos > maxPos) {
				maxPos = pos;
				endNote = note;
			}
			n++;
		}
		
		note = note->ivNext;
	}

	if (n < 1 || !startNote || !endNote)
		return 0;

	int32_t index = 1;
	note = getFirstNoteActiveLayer();
	while (note) {
		if (note->isSelected() && note->ivConnectionCount == 0 && note != startNote && note != endNote) {
			note->setPos((real64_t)index / (n - 1) * (maxPos - minPos) + minPos);
			int64_t pos = note->getPos();
				
			real64_t f = (real64_t)(pos - minPos) / (real64_t)(maxPos - minPos);
			real64_t fInv = 1.0 - f;
			note->ivVelocity = (real32_t)(startNote->ivVelocity * (1.0 - f) + endNote->ivVelocity * f);
			note->ivFreq = (real32_t)(startNote->ivFreq * fInv + endNote->ivFreq * f);
			note->ivLength = (real32_t)(startNote->ivLength * fInv + endNote->ivLength * f);
			note->ivSpatialPos.ivX = (real32_t)(startNote->ivSpatialPos.ivX * fInv + endNote->ivSpatialPos.ivX * f);
			note->ivSpatialPos.ivY = (real32_t)(startNote->ivSpatialPos.ivY * fInv + endNote->ivSpatialPos.ivY * f);
			index++;
		}
		
		note = note->ivNext;
	}

	return n;
}



GrainNote *GrainAudioScoreSegment::getNoteByLayerAndUID(int16_t layer, int32_t uid) const noexcept {

	if (layer >= LAYER_MIN && layer <= LAYER_MAX) {
		GrainNote *note = getFirstNote(layer);
		while (note) {
			if (note->ivUID == uid)
				return note;
			
			note = note->ivNext;
		}
	}
	
	return nullptr;
}



void GrainAudioScoreSegment::clearAllNoteUIDs() noexcept {

	for (int32_t layer = 0; layer < LAYER_COUNT; layer++) {
		GrainNote *note = getFirstNote(layer);
		while (note) {
			note->ivUID = -1;
			note->ivUIDFollowing = -1;
			note = note->ivNext;
		}
	}
}



void GrainAudioScoreSegment::updateAllNoteUIDs() noexcept {

	// Set uid´s for all notes in all layers
	
	for (int32_t layer = 0; layer < LAYER_COUNT; layer++) {
		int32_t uid = 0;
		GrainNote *note = getFirstNote(layer);
		while (note) {
			note->ivUID = uid;
			note->ivUIDFollowing = -1;
			uid++;
			note = note->ivNext;
		}
	}

	for (int32_t layer = 0; layer < LAYER_COUNT; layer++) {
		GrainNote *note = getFirstNote(layer);
		while (note) {
			if (note->ivFollowing)
				note->ivUIDFollowing = note->ivFollowing->ivUID;
			note = note->ivNext;
		}
	}
}



void GrainAudioScoreSegment::updateAllNoteConnections() noexcept {

	for(int32_t layer = 0; layer < LAYER_COUNT; layer++) {
		GrainNote *note = getFirstNote(layer);
		while (note) {
			note->ivConnectionCount = 0;
			note = note->ivNext;
		}

		note = getFirstNote(layer);
		while (note) {
			if (note->ivUIDFollowing >= 0) {
				GrainNote *followingNote = getNoteByLayerAndUID(layer, note->ivUIDFollowing);
				if (followingNote) {
					note->ivFollowing = followingNote;
					followingNote->ivConnectionCount++;
				}
			}
			
			note = note->ivNext;
		}
	}
}



/*
 *	Events
 *
 ********************************************************************************/

#pragma mark -
#pragma mark Events



int32_t GrainAudioScoreSegment::getEventCountOnLayer(int16_t layer) const noexcept {
	return layer < 0 || layer >= LAYER_COUNT ? 0 : ivEventCount[layer];
}



int32_t GrainAudioScoreSegment::getEventCount(uint16_t layerMask) const noexcept {

	int32_t n = 0;
	for (int32_t i = 0; i < LAYER_COUNT; i++) {
		if (layerMask & (0x1 << i))
			n += ivEventCount[i];
	}
	
	return n;
}



int32_t GrainAudioScoreSegment::getSustainPedalCountForLayer(int16_t layer) const noexcept {

	int32_t n = 0;
	GrainAudioScoreEvent *event = getFirstEvent(layer);
	while (event) {
		if (event->ivEventType == GrainAudioScoreEvent::EventType::SustainPedal)
			n++;

		event = event->ivNext;
	}

	return n;
}



int32_t GrainAudioScoreSegment::getSelectedEventsCount() const noexcept {

	int32_t n = 0;
	GrainAudioScoreEvent *event = getFirstEventActiveLayer();
	while (event) {
		if (event->ivSelected)
			n++;
		event = event->ivNext;
	}
	
	return n;
}



GrainAudioScoreEvent *GrainAudioScoreSegment::getFirstEvent(int16_t layer) const noexcept {
	return (layer < LAYER_MIN || layer > LAYER_MAX) ? nullptr : ivFirstEvent[layer];
}



void GrainAudioScoreSegment::deleteEvent(GrainAudioScoreEvent *event) noexcept {

	if (event->ivPrev)
		event->ivPrev->ivNext = event->ivNext;
	if (event->ivNext)
		event->ivNext->ivPrev = event->ivPrev;
	
	for (int32_t i = 0; i < LAYER_COUNT; i++) {
		if (event == ivFirstEvent[i]) {
			ivFirstEvent[i] = event->ivNext;
			break;
		}
	}
	
	ivEventCount[event->ivLayer]--;
	ivEventPool->deallocate(event);
}



/*
 *	Notes and Events
 *
 ********************************************************************************/

#pragma mark -
#pragma mark Notes and Events



int32_t GrainAudioScoreSegment::getNoteAndEventCount(int16_t layer) const noexcept {
	return (layer < LAYER_MIN || layer > LAYER_MAX) ? 0 : ivNoteCount[layer] + ivEventCount[layer];
}



int32_t GrainAudioScoreSegment::clearAll() noexcept {

	int32_t n = 0;
	
	for (int32_t i = 0; i < LAYER_COUNT; i++) {
		GrainNote *note = ivFirstNote[i];
		while (note) {
			GrainNote *next = note->ivNext;
			deleteNote(note);
			note = next;
			n++;
		}

		GrainAudioScoreEvent *event = ivFirstEvent[i];
		while (event) {
			GrainAudioScoreEvent *next = event->ivNext;
			deleteEvent(event);
			event = next;
			n++;
		}
	}

	return n;
}



void GrainAudioScoreSegment::fitInViewport(GrainAudioScoreSegmentViewport *viewport, uint16_t layerMask, uint16_t typeMask, bool selectedOnly) noexcept {

	int64_t minTime = INT64_MAX;
	int64_t maxTime = INT64_MIN;
	real32_t minPitch = FLT_MAX;
	real32_t maxPitch = FLT_MIN;

	int32_t n = 0;

	for (int32_t i = 0; i < LAYER_COUNT; i++) {
		if (layerMask & (0x1 << i)) {
			if (typeMask & MASK_TYPE_NOTES) {
				GrainNote *note = getFirstNote(i);
				while (note) {
					if ((note->isSelected() && selectedOnly) || !selectedOnly) {
						int64_t startPos, endPos;
						note->getStartEndPos(&startPos, &endPos);
						
						if (startPos < minTime)
							minTime = startPos;
						if (endPos > maxTime)
							maxTime = endPos;
						
						real32_t pitch = note->getPitch();
						if (pitch < minPitch)
							minPitch = pitch;
						if (pitch > maxPitch)
							maxPitch = pitch;
						
						n++;
					}

					note = note->ivNext;
				}
			}

			if (typeMask & MASK_TYPE_EVENTS) {
				GrainAudioScoreEvent *event = getFirstEvent(i);
				while (event) {
					if ((event->ivSelected && selectedOnly) || !selectedOnly) {
						int64_t startPos, endPos;
						event->getStartEndPos(&startPos, &endPos);
						
						if (startPos < minTime)
							minTime = startPos;
						if (endPos > maxTime)
							maxTime = endPos;
						
						n++;
					}
					
					event = event->ivNext;
				}
			}
		}
	}
		
	if (n > 0) {
		int64_t borderX = (int64_t)(getBeatDuration() * 2.0);
		viewport->set(minTime - borderX, maxTime + borderX, minPitch - 8, maxPitch + 8);
	}
}



int GrainAudioScoreSegment::_comparePos(const void *notePtr0, const void *notePtr1) noexcept {

	GrainNote *note0 = *(GrainNote **)notePtr0;
	GrainNote *note1 = *(GrainNote **)notePtr1;

	int64_t pos0 = note0->getPos();
	int64_t pos1 = note1->getPos();
	
	if (pos0 > pos1) return 1;
	if (pos0 < pos1) return -1;
	

	// If note positions are equal, use pitch as the secont information

	real32_t pitch0 = note0->getPitch();
	real32_t pitch1 = note1->getPitch();
	
	if (pitch0 > pitch1) return 1;
	if (pitch0 < pitch1) return -1;
	
	return 0;
}



/*
 *	dataFile
 *
 ****************************************************************************************/



grain_err_t GrainAudioScoreSegment::saveDataFile(const char *path) noexcept {

	grain_err_t err = Grain::SUCCESS;
	GrainDataFile *dataFile = nullptr;

	updateAllNoteUIDs();	// Neccessary for references between notes

	
	try {
		dataFile = new GrainDataFile(path);
		if (!dataFile)
			throw (grain_err_t)Grain::ERR_MEM_CANT_ALLOCATE;
		
		dataFile->openForWriting();
		
		dataFile->textWriteLine("#GrainFile", "GrainAudioScoreSegment");
		GrainNote::writeFormatToDataFile(dataFile);
		GrainAudioScoreEvent::writeFormatToDataFile(dataFile);

		for (int32_t layer = 0; layer < LAYER_COUNT; layer++) {
			int32_t noteCount = getNoteCountOnLayer(layer);
			int32_t eventCount = getEventCountOnLayer(layer);
			if (noteCount > 0 || eventCount > 0) {
				dataFile->textWriteLineInt32("Layer", layer + 1);
				dataFile->textWriteLineInt32("NoteCount", noteCount);
				
				GrainNote *note = getFirstNote(layer);
				while (note) {
					note->writeToDataFile(dataFile);
					note = note->ivNext;
				}
				
				dataFile->textWriteLineInt32("EventCount", eventCount);

				GrainAudioScoreEvent *event = getFirstEvent(layer);
				while (event) {
					event->writeToDataFile(dataFile);
					event = event->ivNext;
				}
			}
		}
	}
	catch (grain_err_t excValue) {
		err = excValue;
	}
	
	delete dataFile;
	return err;
}



grain_err_t GrainAudioScoreSegment::readDataFile(const char *path) noexcept {

	static const int32_t keyTableSize = 5;
	static const GrainKeyValue keyTable[keyTableSize] = {
		{ (char *)"NoteFormat", DATA_FILE_KEY_NOTE_FORMAT },
		{ (char *)"EventFormat", DATA_FILE_KEY_EVENT_FORMAT },
		{ (char *)"Layer", DATA_FILE_KEY_LAYER },
		{ (char *)"NoteCount", DATA_FILE_KEY_NOTE_COUNT},
		{ (char *)"EventCount", DATA_FILE_KEY_EVENT_COUNT},
	};


	int16_t notePropertyTable[GrainNote::PROPERTY_COUNT];
	int32_t noteTotalPropertyCount = 0;
	int32_t noteKnownPropertyCount = 0;

	int16_t eventPropertyTable[GrainAudioScoreEvent::PROPERTY_COUNT];
	int32_t eventTotalPropertyCount = 0;
	int32_t eventKnownPropertyCount = 0;

	
	int16_t layer = -1;
	int32_t noteCount = 0;
	int32_t eventCount = 0;

	bool noteFormatKnown = false;
	bool eventFormatKnown = false;

	
	grain_err_t err = Grain::SUCCESS;
	GrainDataFile *dataFile = nullptr;
	
	try {
		dataFile = new GrainDataFile(path);
		if (!dataFile)
			throw (grain_err_t)Grain::ERR_MEM_CANT_ALLOCATE;
		
		dataFile->openForReading();

		int32_t version = 0;
		if (!dataFile->checkFileType("#GrainFile", "GrainAudioScoreSegment", &version))
			throw (grain_err_t)Grain::ERR_FILE_BAD_CONTENT;
		
		
		clearAllNoteUIDs();


		bool run = true;
		do {
			dataFile->readLine();
			
			if (noteCount > 0) {
				GrainNote note;
				note.ivLayer = layer;
				note.readFromDataFile(dataFile, notePropertyTable, noteKnownPropertyCount);
				addNote(&note);

				noteCount--;
			}
			else if (eventCount > 0) {
				GrainAudioScoreEvent event;
				event.ivLayer = layer;
				event.readFromDataFile(dataFile, eventPropertyTable, eventKnownPropertyCount);
				addEvent(&event);

				eventCount--;
			}
			else {
				int32_t keyID = dataFile->getKeyID(keyTable, keyTableSize);
				switch (keyID) {
					case DATA_FILE_KEY_NOTE_FORMAT:
						{
							grain_err_t errCode =
								GrainNote::buildPropertyTable(
									dataFile,
									&noteTotalPropertyCount,
									&noteKnownPropertyCount,
									notePropertyTable);
							if (errCode)
								throw errCode;
							noteFormatKnown = true;
						}
						break;

					case DATA_FILE_KEY_EVENT_FORMAT:
						{
							grain_err_t errCode =
								GrainAudioScoreEvent::buildPropertyTable(
									dataFile,
									&eventTotalPropertyCount,
									&eventKnownPropertyCount,
									eventPropertyTable);
								eventFormatKnown = true;
							if (errCode)
								throw errCode;
						}
						break;
						
					case DATA_FILE_KEY_LAYER:
						layer = -1;
						dataFile->getInt16(&layer);
						layer -= 1;
						if (layer < 0 || layer >= LAYER_COUNT)
							throw (grain_err_t)Grain::ERR_FILE_BAD_CONTENT;
						printf("#### layer: %d\n", layer);
						break;

					case DATA_FILE_KEY_NOTE_COUNT:
						noteCount = 0;
						dataFile->getInt32(&noteCount);
						printf("#### noteCount: %d\n", noteCount);
						break;

					case DATA_FILE_KEY_EVENT_COUNT:
						eventCount = 0;
						dataFile->getInt32(&eventCount);
						printf("#### eventCount: %d\n", eventCount);
						break;

					default:
						printf("Error: unknown keyID: %d\n", keyID);
						run = false;
				}
			}
		} while (run);
	}
	catch (grain_err_t excValue) {
		if (excValue != Grain::ERR_FILE_NO_MORE_DATA_TO_READ)
			err = excValue;
	}
	

	updateAllNoteConnections();		// Neccessary for references between notes

	
	delete dataFile;
	return err;
}
