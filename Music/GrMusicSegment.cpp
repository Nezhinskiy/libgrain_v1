//
//  GrMusicSegment.cpp
//  GrLib
//
//  Created by Roald Christesen on 27.03.14.
//

#include "GrMusicSegment.h"
#include "GrMusicSegmentViewport.h"
#include "GrAudio.h"
#include "GrScripting.h"
#include "GrApp.h"
#include "GrFile.h"
#include "GrMIDI.h"
#include "GrOpenPanel.h"
#include "GrSavePanel.h"



GrMusicSegment::GrMusicSegment(i32_t beatCount, i32_t beatUnit, i32_t beatDivision, GrMusicNoteMemPool *notePool, GrMusicEventMemPool *eventPool)  noexcept : GrRefOb() {

	mBeatCount = beatCount;
	mBeatUnit = beatUnit;
	mBeatDivision = beatDivision;

	for (i32_t i = 0; i < LAYER_COUNT; i++) {
		mNoteCount[i] = 0;
		mFirstNote[i] = nullptr;
		mEventCount[i] = 0;
		mFirstEvent[i] = nullptr;
	}

	mNotePool = notePool;
	mEventPool = eventPool;
}



GrMusicNote *GrMusicSegment::addNote(GrMusicNote *note) noexcept {

	gr_err_t errCode = Gr::ERR_NONE;
	GrMusicNote *newNote = nullptr;

	try {
        Gr::exc(!note, Gr::ERR_NULL_DATA);
        Gr::exc(note->mLayer < LAYER_MIN || note->mLayer > LAYER_MAX, Gr::ERR_BAD_ARGS);

		newNote = mNotePool->allocNote();
        Gr::exc(!newNote, Gr::ERR_MEM_CANT_ALLOCATE);

		*newNote = *note;
			
		GrMusicNote *nextNote = mFirstNote[note->mLayer];
        if (nextNote != nullptr) {
            nextNote->mPrev = newNote;
        }
		
		mFirstNote[note->mLayer] = newNote;
		newNote->mNext = nextNote;
		newNote->mPrev = nullptr;
		newNote->mSegment = this;
				
		mNoteCount[note->mLayer]++;
		mEditVersion++;
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
		mNotePool->free(newNote);
	}
	
	return newNote;
}



void GrMusicSegment::addEvent(GrMusicEvent *event) noexcept {

	if (!event)
		return;
	
	if (event->mLayer < LAYER_MIN || event->mLayer > LAYER_MAX)
		return;
	
	GrMusicEvent *newEvent = mEventPool->allocateEvent();
	if (!newEvent)
		return;	// TODO: Error code
	
	*newEvent = *event;
	
	GrMusicEvent *nextEvent = mFirstEvent[event->mLayer];
	if (nextEvent)
		nextEvent->mPrev = newEvent;
	mFirstEvent[event->mLayer] = newEvent;
	newEvent->mNext = nextEvent;
	newEvent->mPrev = nullptr;
	newEvent->mSegment = this;

	mEventCount[event->mLayer]++;
	mEditVersion++;
}



bool GrMusicSegment::setLayerVisible(i16_t layer, bool state) noexcept {
	
	u16_t mask = state ? mLayerVisibleMask | (0x1 << layer) : mLayerVisibleMask & ~(0x1 << layer);

	if (mask != mLayerVisibleMask) {
		mLayerVisibleMask = mask;
		mEditVersion++;
		return true;
	}
	
	return false;
}



bool GrMusicSegment::setLayerRender(i16_t layer, bool state) noexcept {

	u16_t mask = state ? mLayerRenderMask | (0x1 << layer) : mLayerRenderMask & ~(0x1 << layer);

	if (mask != mLayerRenderMask) {
		mLayerRenderMask = mask;
		mEditVersion++;
		return true;
	}
	
	return false;
}



bool GrMusicSegment::set(i32_t beatUnit, i32_t beatCount, i32_t beatDivision) noexcept {

	bool result = false;

	if (beatUnit != 4 && beatUnit != 8 && beatUnit != 16 && beatUnit != 32)
		beatUnit = 4;

	result |= Gr::setInt32(mBeatUnit, beatUnit);
	result |= Gr::setInt32(mBeatCount, Gr::clampInt32(beatCount, 1, 1000));
	result |= Gr::setInt32(mBeatDivision, Gr::clampInt32(beatDivision, 1, 1000));
	return result;
}



/*
 *	Notes
 *
 ********************************************************************************/


i32_t GrMusicSegment::getRenderNoteCount() const noexcept {

	i32_t n = 0;
	for (i32_t i = 0; i < LAYER_COUNT; i++) {
		if (isLayerRender(i)) {
			n += getNoteCountOnLayer(i);
		}
	}
	
	return n;
}



i32_t GrMusicSegment::getNoteCountOnLayer(i16_t layer) const noexcept {

	return layer < 0 || layer >= LAYER_COUNT ? 0 : mNoteCount[layer];
}



i32_t GrMusicSegment::getNoteCount(u16_t layerMask) const noexcept {
	
	i32_t n = 0;
	for (i32_t i = 0; i < LAYER_COUNT; i++) {
		if (layerMask & (0x1 << i))
			n += mNoteCount[i];
	}
		
	return n;
}



i32_t GrMusicSegment::getSelectedNotesCount() const noexcept {

	i32_t n = 0;
	GrMusicNote *note = getFirstNoteActiveLayer();
	while (note) {
		if (note->isSelected())
			n++;
		note = note->mNext;
	}
	
	return n;
}



i32_t GrMusicSegment::pushSelectedNotesToArray(GrMusicNote **array, i32_t maxLength) const noexcept {

	if (maxLength < 1)
		return 0;

	i32_t index = 0;
	GrMusicNote *note = getFirstNote(mActiveLayer);
	while (note) {
		if (note->isSelected()) {
			if (index >= maxLength)
				return -1;		// Error: Exceeds array

			array[index] = note;
			index++;
		}
		
		note = note->mNext;
	}
	
	return index;
}



i32_t GrMusicSegment::getMinMaxPosAllLayers(i64_t *outMin, i64_t *outMax, bool selectedOnly) const noexcept {
	
	return getMinMaxPos(MASK_ALL_LAYERS, outMin, outMax, selectedOnly);
}



i32_t GrMusicSegment::getMinMaxPosActiveLayer(i64_t *outMin, i64_t *outMax, bool selectedOnly) const noexcept {
	
	return getMinMaxPos(0x1 << mActiveLayer, outMin, outMax, selectedOnly);
}



i32_t GrMusicSegment::getMinMaxPos(u16_t layerMask, i64_t *outMin, i64_t *outMax, bool selectedOnly) const noexcept {

	i32_t n = 0;
	i64_t min = INT64_MAX;
	i64_t max = INT64_MIN;

	
	for (i32_t i = 0; i < LAYER_COUNT; i++) {
		if (layerMask & (0x1 << i)) {
			GrMusicNote *note = mFirstNote[i];
			while (note) {
				if (note->isSelected() || !selectedOnly) {
                    i64_t startPos = note->pos();
                    i64_t endPos = note->endPos();
					if (startPos < min)
						min = startPos;
					if (endPos > max)
						max = endPos;
			
					n++;
				}

				note = note->mNext;
			}
		}
	}
	
	if (outMin)
		*outMin = min;
	if (outMax)
		*outMax = max;

	return n;
}



GrMusicNote *GrMusicSegment::getFirstNote(i16_t layer) const noexcept {
	return (layer < LAYER_MIN || layer > LAYER_MAX) ? nullptr : mFirstNote[layer];
}



void GrMusicSegment::selectAllNotes() noexcept {
	
	GrMusicNote *note = getFirstNoteActiveLayer();
	while (note) {
		note->select();
		note = note->mNext;
	}
}



void GrMusicSegment::deselectAllNotes(GrMusicNote *excludeNote) noexcept {

	GrMusicNote *note = getFirstNoteActiveLayer();
	while (note) {
		if (note != excludeNote)
			note->deselect();
		note = note->mNext;
	}
}



i32_t GrMusicSegment::connectSelectedNotes() noexcept {

	GrMusicNote *noteArray[1000];		// Pointers to the notes, TODO: 1000?
	i32_t n = pushSelectedNotesToArray(noteArray, 1000);

 	if (n < 0)
		return -1;	// Error

	if (n < 2)
		return 0;	// Nothing changed

	
	// Sort the array

	qsort((void *)noteArray, n, sizeof(GrMusicNote *), GrMusicSegment::_comparePos);
	
	if (n >= 2) {
		for (i32_t i = 0; i < n - 1; i++) {
			GrMusicNote *note1 = noteArray[i];
			if (!note1->mFollowing) {
				GrMusicNote *note2 = noteArray[i + 1];
				if (note2->mFollowing != note1) {
					note1->mFollowing = note2;
					note2->mConnectionCount++;
				}
			}
		}
	}

	return n - 1;	// Number of new connections
}



i32_t GrMusicSegment::disconnectSelectedNotes() noexcept {

	i32_t n = 0;
	GrMusicNote *note = getFirstNoteActiveLayer();
	while (note) {
		if (note->isSelected() && note->mFollowing) {
			note->mFollowing->mConnectionCount--;
			note->mFollowing = nullptr;
			n++;
		}
		note = note->mNext;
	}
	
	return n;
}



i32_t GrMusicSegment::disconnectSelectedNotesPreceding() noexcept {

	i32_t n = 0;
	GrMusicNote *note = getFirstNoteActiveLayer();
	while (note) {
		if (note->mFollowing) {
			if (note->mFollowing->isSelected()) {
				note->mFollowing->mConnectionCount--;
				note->mFollowing = nullptr;
				n++;
			}
		}
		note = note->mNext;
	}
	
	return n;
}



i32_t GrMusicSegment::deleteSelectedNotes() noexcept {

	disconnectSelectedNotesPreceding();

	i32_t n = 0;
	GrMusicNote *note = getFirstNoteActiveLayer();
	while (note) {
		GrMusicNote *next = note->mNext;	// Get next note here because the note could be deleted

		if (note->isSelected()) {
			if (note->mFollowing)
				note->mFollowing->mConnectionCount--;
			deleteNote(note);
			n++;
		}

		note = next;
	}
	
	return n;
}



void GrMusicSegment::deleteNote(GrMusicNote *note) noexcept {

	if (note) {
		if (note->mPrev)
			note->mPrev->mNext = note->mNext;
		if (note->mNext)
			note->mNext->mPrev = note->mPrev;

		for (i32_t i = 0; i < LAYER_COUNT; i++) {
			if (note == mFirstNote[i]) {
				mFirstNote[i] = note->mNext;
				break;
			}
		}

		if (note->mRemembered)
			mNotePool->free(note->mRemembered);
	
		mNoteCount[note->mLayer]--;
		mNotePool->free(note);
	}
}



i32_t GrMusicSegment::posStepSelectedNotes(i64_t step) noexcept {

	i32_t n = 0;
	GrMusicNote *note = getFirstNoteActiveLayer();
	while (note) {
		if (note->isSelected()) {
			note->stepPos(step);
			n++;
		}
		
		note = note->mNext;
	}
	
	return n;
}



i32_t GrMusicSegment::pitchStepSelectedNotes(r32_t step) noexcept {

    i32_t n = 0;
	GrMusicNote *note = getFirstNoteActiveLayer();
	while (note) {
		if (note->isSelected()) {
			note->stepPitch(step);
			n++;
		}
		
		note = note->mNext;
	}
	
	return n;
}



i32_t GrMusicSegment::setAudioPos(const GrVec3f &audioPos, bool selectedOnly) noexcept {

	i32_t n = 0;
	GrMusicNote *note = getFirstNoteActiveLayer();
	while (note) {
		if (note->isSelected() || !selectedOnly) {
			note->mLocation = audioPos;
			n++;
		}
		
		note = note->mNext;
	}
	
	return n;
}



i32_t GrMusicSegment::transform(bool selectedOnly) noexcept {
	
	// TODO:!!!!
	
	i32_t n = 0;
	GrMusicNote *note = getFirstNoteActiveLayer();
	while (note) {
		if (note->isSelected() || !selectedOnly) {
			
			r32_t pitch = GrAudio::pitchFromFreq(note->mFreq);
			i32_t noteClass = GrAudio::noteClassFromPitch(pitch);
			i32_t newNoteClass = noteClass;
			switch (noteClass) {
				case GrAudio::C: newNoteClass = GrAudio::G; break;
				case GrAudio::C_SHARP: newNoteClass = GrAudio::F_SHARP; break;
				case GrAudio::D: newNoteClass = GrAudio::F; break;
				case GrAudio::D_SHARP: newNoteClass = GrAudio::E; break;
				case GrAudio::E: newNoteClass = GrAudio::D_SHARP; break;
				case GrAudio::F: newNoteClass = GrAudio::D; break;
				case GrAudio::F_SHARP: newNoteClass = GrAudio::C_SHARP; break;
				case GrAudio::G: newNoteClass = GrAudio::C; break;
				case GrAudio::G_SHARP: newNoteClass = GrAudio::B; break;
				case GrAudio::A: newNoteClass = GrAudio::B_FLAT; break;
				case GrAudio::B_FLAT: newNoteClass = GrAudio::A; break;
				case GrAudio::B: newNoteClass = GrAudio::G_SHARP; break;
			}
			
			r32_t diff = newNoteClass - noteClass;
//			printf("noteClass: %d, newNoteClass: %d, pitch: %.2f, diff: %.2f\n", noteClass, newNoteClass, pitch, diff); Todo

			note->mFreq = GrAudio::freqFromPitch(pitch + diff);
			n++;
		}
		
		note = note->mNext;
	}
	
	return n;
}




i32_t GrMusicSegment::interpolateSelectedNotes() noexcept {

	i64_t minPos = INT64_MAX;
	i64_t maxPos = INT64_MIN;
	GrMusicNote *startNote = nullptr;
	GrMusicNote *endNote = nullptr;

	i32_t n = 0;
	GrMusicNote *note = getFirstNoteActiveLayer();
	while (note) {
		if (note->isSelected() && note->mConnectionCount == 0) {
			i64_t pos = note->pos();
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
		
		note = note->mNext;
	}

	if (n < 1 || !startNote || !endNote)
		return 0;

	i32_t index = 1;
	note = getFirstNoteActiveLayer();
	while (note) {
		if (note->isSelected() && note->mConnectionCount == 0 && note != startNote && note != endNote) {

			note->mPos = ((r64_t)index / (n - 1) * (maxPos - minPos) + minPos);
			r64_t f = (r64_t)(note->mPos - minPos) / (r64_t)(maxPos - minPos);
			r64_t fInv = 1.0 - f;
			note->mVelocity = (r32_t)(startNote->mVelocity * (1.0 - f) + endNote->mVelocity * f);
			note->mFreq = (r32_t)(startNote->mFreq * fInv + endNote->mFreq * f);
			note->mLength = (r32_t)(startNote->mLength * fInv + endNote->mLength * f);
			note->mLocation = startNote->mLocation * fInv + endNote->mLocation * f;

			index++;
		}
		
		note = note->mNext;
	}

	return n;
}



GrMusicNote *GrMusicSegment::getNoteByLayerAndUID(i16_t layer, i32_t uid) const noexcept {

	if (layer >= LAYER_MIN && layer <= LAYER_MAX) {
		GrMusicNote *note = getFirstNote(layer);
		while (note) {
			if (note->mUid == uid)
				return note;
			
			note = note->mNext;
		}
	}
	
	return nullptr;
}



void GrMusicSegment::clearAllNoteUIDs() noexcept {

	for (i32_t layer = 0; layer < LAYER_COUNT; layer++) {
		GrMusicNote *note = getFirstNote(layer);
		while (note) {
			note->mUid = -1;
			note->mUidFollowing = -1;
			note = note->mNext;
		}
	}
}



void GrMusicSegment::updateAllNoteUIDs() noexcept {

	// Set uid´s for all notes in all layers
	
	for (i32_t layer = 0; layer < LAYER_COUNT; layer++) {
		i32_t uid = 0;
		GrMusicNote *note = getFirstNote(layer);
		while (note) {
			note->mUid = uid;
			note->mUidFollowing = -1;
			uid++;
			note = note->mNext;
		}
	}

	for (i32_t layer = 0; layer < LAYER_COUNT; layer++) {
		GrMusicNote *note = getFirstNote(layer);
		while (note) {
			if (note->mFollowing)
				note->mUidFollowing = note->mFollowing->mUid;
			note = note->mNext;
		}
	}
}



void GrMusicSegment::updateAllNoteConnections() noexcept {

	for(i32_t layer = 0; layer < LAYER_COUNT; layer++) {
		GrMusicNote *note = getFirstNote(layer);
		while (note) {
			note->mConnectionCount = 0;
			note = note->mNext;
		}

		note = getFirstNote(layer);
		while (note) {
			if (note->mUidFollowing >= 0) {
				GrMusicNote *followingNote = getNoteByLayerAndUID(layer, note->mUidFollowing);
				if (followingNote) {
					note->mFollowing = followingNote;
					followingNote->mConnectionCount++;
				}
			}
			
			note = note->mNext;
		}
	}
}



/*
 *	Events
 *
 ********************************************************************************/


i32_t GrMusicSegment::getEventCountOnLayer(i16_t layer) const noexcept {
	return layer < 0 || layer >= LAYER_COUNT ? 0 : mEventCount[layer];
}



i32_t GrMusicSegment::getEventCount(u16_t layerMask) const noexcept {

	i32_t n = 0;
	for (i32_t i = 0; i < LAYER_COUNT; i++) {
		if (layerMask & (0x1 << i))
			n += mEventCount[i];
	}
	
	return n;
}



i32_t GrMusicSegment::getSustainPedalCountForLayer(i16_t layer) const noexcept {

	i32_t n = 0;
	GrMusicEvent *event = getFirstEvent(layer);
	while (event) {
		if (event->mEventType == GrMusicEvent::EventType::SustainPedal)
			n++;

		event = event->mNext;
	}

	return n;
}



i32_t GrMusicSegment::getSelectedEventsCount() const noexcept {

	i32_t n = 0;
	GrMusicEvent *event = getFirstEventActiveLayer();
	while (event) {
		if (event->isSelected())
			n++;
		event = event->mNext;
	}
	
	return n;
}



GrMusicEvent *GrMusicSegment::getFirstEvent(i16_t layer) const noexcept {
	return (layer < LAYER_MIN || layer > LAYER_MAX) ? nullptr : mFirstEvent[layer];
}



void GrMusicSegment::deleteEvent(GrMusicEvent *event) noexcept {

	if (event->mPrev)
		event->mPrev->mNext = event->mNext;
	if (event->mNext)
		event->mNext->mPrev = event->mPrev;
	
	for (i32_t i = 0; i < LAYER_COUNT; i++) {
		if (event == mFirstEvent[i]) {
			mFirstEvent[i] = event->mNext;
			break;
		}
	}
	
	mEventCount[event->mLayer]--;
	mEventPool->free(event);
}



/*
 *	Notes and Events
 *
 ********************************************************************************/


i32_t GrMusicSegment::getNoteAndEventCount(i16_t layer) const noexcept {

    return (layer < LAYER_MIN || layer > LAYER_MAX) ? 0 : mNoteCount[layer] + mEventCount[layer];
}



i32_t GrMusicSegment::clearAll() noexcept {

	i32_t n = 0;
	
	for (i32_t i = 0; i < LAYER_COUNT; i++) {
		
		GrMusicNote *note = mFirstNote[i];
		while (note) {
			GrMusicNote *next = note->mNext;
			deleteNote(note);
			note = next;
			n++;
		}

		GrMusicEvent *event = mFirstEvent[i];
		while (event) {
			GrMusicEvent *next = event->mNext;
			deleteEvent(event);
			event = next;
			n++;
		}
	}

	return n;
}



i64_t GrMusicSegment::snapPos(i64_t pos, i32_t beatUnit, i32_t beatCount, i32_t beatDivision) noexcept {
	
	if (beatUnit > 0 && beatDivision > 0) {
		i64_t beatLength = GR_NOTE_LENGTH_WHOLE / beatUnit;
		if (beatLength > 0) {
			r64_t stepLength = beatLength / beatDivision;
			i64_t beatIndex = pos / beatLength;
			pos = std::round((r64_t)(pos - beatIndex * beatLength) / stepLength) * stepLength + beatIndex * beatLength;
		}
	}
	
	return pos;
}



i64_t GrMusicSegment::snapPos(i64_t pos) const noexcept {
	
	pos = snapPos(pos, mBeatUnit, mBeatCount, mBeatDivision);
	return pos < 0 ? 0 : pos;
}


	
/*
 *	MIDI
 *
 ********************************************************************************/


i64_t GrMusicSegment::posFromMIDITime(i64_t midiTime, i16_t timePerBeat) noexcept {

	i64_t pos = 0;

	if (timePerBeat > 0) {

		i64_t beat = midiTime / timePerBeat;
		i64_t rest = midiTime - (beat * timePerBeat);
	
		pos = beat * GR_NOTE_LENGTH_WHOLE / mBeatUnit + (i64_t)((r64_t)rest / timePerBeat * GR_NOTE_LENGTH_WHOLE / mBeatUnit);
	}

	return pos;
}


void _gr_segmentAddNoteCallbackFunction(GrMIDITrack *track, void *data) noexcept {
	
	if (!data)
		return;
		
	GrMusicSegment *musicSegment = (GrMusicSegment *)track->getCallbackRefCon();
	if (!musicSegment)
		return;
		
	GrMIDIFile *midiFile = track->getMIDIFile();
	if (!midiFile)
		return;
		
		
	GrMIDIEventData *eventData = (GrMIDIEventData *)data;
		
	if (eventData->mDataType == GrMIDIEventData::DATA_TYPE_CONTROLLER) {		// Event
			
		switch (eventData->mType) {
					
			case GrMIDIEvent::TYPE_POLY_PRESSURE:
				break;
					
			case GrMIDIEvent::TYPE_CONTROLLER:
					
				if (eventData->mValue1 == 64) {
					GrMusicEvent audioScoreEvent;
						
					audioScoreEvent.mEventType = GrMusicEvent::EventType::SustainPedal;
					audioScoreEvent.mLayer = eventData->mChannel;
					audioScoreEvent.mSegment = musicSegment;
						
					i64_t pos = musicSegment->posFromMIDITime(eventData->mTime, midiFile->getTimePerBeat());
						
					audioScoreEvent.mPos = pos;
					audioScoreEvent.setPos(pos);
					audioScoreEvent.mLength = 1.0f;
					audioScoreEvent.mValue = eventData->mValue2 / 127.0;
					audioScoreEvent.deselect();
						
					musicSegment->addEvent(&audioScoreEvent);
				}
				break;
					
			case GrMIDIEvent::TYPE_PROGRAM_CHANGE:
				break;
					
			case GrMIDIEvent::TYPE_CHANNEL_PRESSURE:
				break;
					
			case GrMIDIEvent::TYPE_PITCH_BEND:
				break;
		}
	}
	else if (eventData->mDataType == GrMIDIEventData::DATA_TYPE_NOTE) { // Note
			
		GrMIDINoteData *noteData = (GrMIDINoteData *)data;
			
		if (noteData->mChannel != 10) {	// Avoid drums and percussion
				
			GrMusicNote note;
				
			note.mLayer = noteData->mChannel;
			note.mSegment = musicSegment;
				
			i64_t onPos = musicSegment->posFromMIDITime(noteData->mOnTime, midiFile->getTimePerBeat());
			i64_t offPos = musicSegment->posFromMIDITime(noteData->mOffTime, midiFile->getTimePerBeat());
				
			note.mPos = onPos;
			note.mLength = (offPos - onPos);
			note.setPitch(noteData->mPitch);
			note.mVelocity = (r32_t)noteData->mOnVelocity / 127.0f;
			note.deselect();
				
			musicSegment->addNote(&note);
		}
	}
}



gr_err_t GrMusicSegment::loadMIDIFile() noexcept {

	gr_err_t errCode = Gr::ERR_NONE;
	GrMIDIFile *midiFile = nullptr;

	
	GrOpenPanel *openPanel = new GrOpenPanel("MidiDirPath");
	if (openPanel) {
		
		openPanel->setFileTypes("mid,MID");
		if (openPanel->runModal()) {
			
			GrString filePath = openPanel->getFilePathAtIndex(0);
            try {

                midiFile = new GrMIDIFile(filePath);
                midiFile->openForReading();
                midiFile->readData();

                clearAll();
                
                for (int i = 0; i < midiFile->getTrackCount(); i++) {
                    
                    GrMIDITrack *midiTrack = midiFile->getTrack(i);
                    
                    midiTrack->setAddNoteCallbackFunction(_gr_segmentAddNoteCallbackFunction, (void *)this);
                    midiTrack->read();
                }
            }
            catch (gr_err_t excValue) {
                    
                printf("Unable to load Midi file: errCode:%d\n", excValue);
                errCode = excValue;
            }
            catch (...) {
                printf("Unable to load Midi file: Unknown error\n");
            }
                
            if (midiFile)
                midiFile->close();
            delete midiFile;

			openPanel->dirPathToUserDefaults();
		}
	}
	
	return errCode;
}





gr_err_t GrMusicSegment::loadCSVFile() noexcept {

    gr_err_t errCode = Gr::ERR_NONE;
    GrFile *file = nullptr;
    GrString line;
    
    GrOpenPanel *openPanel = new GrOpenPanel("SegmentCSVDirPath");
    if (openPanel) {
        
        openPanel->setFileTypes("csv,CSV");
        if (openPanel->runModal()) {
            
            GrString filePath = openPanel->getFilePathAtIndex(0);
            try {

                file = new GrFile(filePath);
                Gr::exc(file == nullptr, Gr::ERR_CLASS_INSTANTIATION_FAILED);
                
                file->startReadAscii();

                while (true) {

                    file->readLine(2560, line);
                    
                    i32_t valueIndex = 0;
                    r64_t values[20];
                    i32_t offset = 0;
                    
                    char buffer[200];

                    while (true) {

                        i32_t newOffset = line.find(',', offset);
                        if (newOffset < 0) {
                            line.utf8SubStr(offset, line.length(), 200, buffer);
                            values[valueIndex] = atof(buffer);
                            valueIndex++;

                            for (i32_t i = 0; i < valueIndex; i++) {
                                printf("%d: %f\n", i, values[i]);
                            }

                            if (valueIndex >= 8) {
                                GrMusicNote note;
                                note.mLayer = 0;
                                note.mSegment = this;
                                
                                note.mPos = (i64_t)std::round(values[0] * 1048576 / 4);
                                note.mLength = (i64_t)std::round(values[1] * 1048576 / 4 * Gr::random(0.1, 4));
                                note.setPitch((i64_t)std::round(values[2]));
                                note.mVelocity = values[3];
                                note.mLocation.mX = values[7];
                                note.mLocation.mY = 1.0;
                                note.mLocation.mZ = 0.0;
                                note.deselect();
                                addNote(&note);
                            }

                            break;
                        }
                        else {
                            line.utf8SubStr(offset, newOffset - offset, 200, buffer);
                            values[valueIndex] = atof(buffer);
                            valueIndex++;
                        }

                        offset = newOffset + 1;
                    }
                    
                    
                    line.print();
                }
            }
            catch (gr_err_t excValue) {
                errCode = excValue;
            }
            catch (...) {
                errCode = Gr::ERR_UNKNOWN;
            }
                
            if (file)
                file->close();
            delete file;

            openPanel->dirPathToUserDefaults();
        }
    }
    
    return errCode;
}

	
	
/*
 *	File
 *
 ********************************************************************************/

	
gr_err_t GrMusicSegment::loadFile() noexcept {

	gr_err_t errCode = Gr::ERR_NONE;
	
	GrOpenPanel *openPanel = new GrOpenPanel("MusicSegmentDirPath");
	if (openPanel) {
			
		openPanel->setFileTypes("data,DATA");
		if (openPanel->runModal()) {
				
			GrString filePath = openPanel->getFilePathAtIndex(0);
                
            try {
                clearAll();
                readDataFile(filePath);
            }

            catch (gr_err_t excValue) {
                    
                printf("Unable to load Midi file: errCode:%d\n", excValue);
                errCode = excValue;
            }
            catch (...) {
                printf("Unable to load Midi file: Unknown error\n");
            }

			openPanel->dirPathToUserDefaults();
		}
	}

	return errCode;
}
	
	

void GrMusicSegment::saveFileAs() noexcept {
		
	GrSavePanel *savePanel = new GrSavePanel("MusicSegmentDirPath");
	if (savePanel) {
			
		savePanel->setFileTypes("data,DATA");
//		savePanel->setNameFieldFromFilePath(mFilePath);	//	TODO: ????
			
		if (savePanel->runModal()) {
				
			GrString filePath = savePanel->getFilePath();
//            saveDataFile(filePath, true);	// TODO: Check for errors
//			setFilePath(filePath);

			savePanel->dirPathToUserDefaults();
		}
	}
}


	
/*
 *	Viewport
 *
 ********************************************************************************/


void GrMusicSegment::fitInViewport(GrMusicSegmentViewport *viewport, u16_t layerMask, u16_t typeMask, bool selectedOnly) noexcept {

	i64_t minPos = INT64_MAX;
	i64_t maxPos = INT64_MIN;
	r32_t minPitch = FLT_MAX;
	r32_t maxPitch = FLT_MIN;

	i32_t n = 0;

	for (i32_t i = 0; i < LAYER_COUNT; i++) {

		if (layerMask & (0x1 << i)) {
		
			if (typeMask & MASK_TYPE_NOTES) {
				
				GrMusicNote *note = getFirstNote(i);
			
				while (note) {

					if ((note->isSelected() && selectedOnly) || !selectedOnly) {

						i64_t pos = note->mPos;
						i64_t endPos = note->endPos();
						if (pos < minPos)
							minPos = pos;
						if (endPos > maxPos)
							maxPos = endPos;
						
						r32_t pitch = note->pitch();
						if (pitch < minPitch)
							minPitch = pitch;
						if (pitch > maxPitch)
							maxPitch = pitch;
						
						n++;
					}

					note = note->mNext;
				}
			}
			

			if (typeMask & MASK_TYPE_EVENTS) {
			
				GrMusicEvent *event = getFirstEvent(i);
				
				while (event) {
					if ((event->isSelected() && selectedOnly) || !selectedOnly) {
						i64_t pos = event->mPos;
						i64_t endPos = event->getEndPos();
						if (pos < minPos)
							minPos = pos;
						if (endPos > maxPos)
							maxPos = endPos;
						
						n++;
					}
					
					event = event->mNext;
				}
			}
		}
	}
		
	if (n > 0) {
		i64_t range = maxPos - minPos;
		if (range < GR_NOTE_LENGTH_SIXTY_FOURTH)
			range = GR_NOTE_LENGTH_SIXTY_FOURTH;
		viewport->set(minPos - range / 100, maxPos + range / 100, minPitch - 12, maxPitch + 12);
	}
}



int GrMusicSegment::_comparePos(const void *notePtr0, const void *notePtr1) noexcept {

	GrMusicNote *note0 = *(GrMusicNote **)notePtr0;
	GrMusicNote *note1 = *(GrMusicNote **)notePtr1;

	i64_t pos0 = note0->pos();
	i64_t pos1 = note1->pos();
	
	if (pos0 > pos1) return 1;
	if (pos0 < pos1) return -1;
	

	// If note positions are equal, use pitch as the secont information

	r32_t pitch0 = note0->pitch();
	r32_t pitch1 = note1->pitch();
	
	if (pitch0 > pitch1) return 1;
	if (pitch0 < pitch1) return -1;
	
	return 0;
}

	
	
/*
 *	Script
 *
 ****************************************************************************************/



gr_err_t GrMusicSegment::execScript() noexcept {
		
	gr_err_t errCode = Gr::ERR_NONE;

	GrOpenPanel *openPanel = new GrOpenPanel("MusicSegmentScriptDirPath");
	if (openPanel) {
			
		openPanel->setFileTypes("lua");
		if (openPanel->runModal()) {

			GrString dirPath = openPanel->getDirPathAtIndex(0);
            GrString fileName = openPanel->getFileNameAtIndex(0);

            if (GrScripting *gs = new GrScripting()) {
                printf("dirPath: %s\n", dirPath.utf8());
                printf("fileName: %s\n", fileName.utf8());
                gs->musicSetSegment(this);
                gs->luaRun(dirPath, fileName);
                delete gs;
            }
            
            // Remember the file path
            
            size_t scriptFilePathLength = strlen(dirPath.utf8()) + strlen(fileName.utf8()) + 10;
            char scriptFilePath[scriptFilePathLength];
            snprintf(scriptFilePath, scriptFilePathLength, "%s/%s", dirPath.utf8(), fileName.utf8());
            printf("%s\n", scriptFilePath);
            GrApp::userDefaultSetStr("MusicSegmentScriptFilePath", scriptFilePath);

			openPanel->dirPathToUserDefaults();
		}
	}

	return errCode;
}

	

gr_err_t GrMusicSegment::execLastScript() noexcept {

	gr_err_t errCode = Gr::ERR_NONE;


    GrString lastScriptPath;
    GrApp::userDefaultGetString("MusicSegmentScriptFilePath", lastScriptPath);
    if (GrScripting *gs = new GrScripting()) {  // TODO: try/catch
        gs->musicSetSegment(this);
        gs->luaRun(lastScriptPath);
        delete gs;
    }
	
	return errCode;
}



gr_err_t GrMusicSegment::saveDataFile(const GrString &filePath, bool canOverwrite) noexcept {
/* XXXXX
	gr_err_t errCode = Gr::SUCCESS;
 GrFile *file = nullptr;

	updateAllNoteUIDs();	// Neccessary for references between notes

	
	try {
 file = GrFile::createWriteableFile(filePath, canOverwrite);

 file->writeLine("#GrainFile", "GrainMusicSegment");
		GrMusicNote::writeFormatToDataFile(file);
		GrMusicEvent::writeFormatToDataFile(file);

		for (i32_t layer = 0; layer < LAYER_COUNT; layer++) {
 i32_t noteCount = getNoteCountOnLayer(layer);
 i32_t eventCount = getEventCountOnLayer(layer);
			if (noteCount > 0 || eventCount > 0) {
 file->writeLineInt32("Layer", layer + 1);

				// Write notes

 file->writeLineInt32("NoteCount", noteCount);
				
				GrMusicNote *note = getFirstNote(layer);
				while (note) {
					note->writeToDataFile(file);
					note = note->mNext;
				}
				
				// Write events

 file->writeLineInt32("EventCount", eventCount);

				GrMusicEvent *event = getFirstEvent(layer);
				while (event) {
					event->writeToDataFile(file);
					event = event->mNext;
				}
			}
		}
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}
	
	delete file;
	return errCode;
 */
	return 0;
}



gr_err_t GrMusicSegment::readDataFile(const GrString &filePath) noexcept {
/* TODO:!!!!!
	static const i32_t keyTableSize = 5;
	static const GrKeyValue keyTable[keyTableSize] = {
		{ (char *)"NoteFormat", PROPERTY_KEY_NOTE_FORMAT },
		{ (char *)"EventFormat", PROPERTY_KEY_EVENT_FORMAT },
		{ (char *)"Layer", PROPERTY_KEY_LAYER },
		{ (char *)"NoteCount", PROPERTY_KEY_NOTE_COUNT },
		{ (char *)"EventCount", PROPERTY_KEY_EVENT_COUNT },
	};


 i16_t notePropertyTable[GrFile::MAX_PROPERTIES_COUNT];
 i32_t notePropertyCount = 0;
 i32_t noteKnownPropertyCount = 0;

 i16_t eventPropertyTable[GrFile::MAX_PROPERTIES_COUNT];
 i32_t eventPropertyCount = 0;
 i32_t eventKnownPropertyCount = 0;

	
 i16_t layer = -1;
 i32_t noteCount = 0;
 i32_t eventCount = 0;

	bool noteFormatKnown = false;
	bool eventFormatKnown = false;

	
	gr_err_t errCode = Gr::SUCCESS;
 i32_t unknownKeyCount = 0;
	
 GrFile *file = nullptr;
	
	try {
 file = GrFile::openReadableFile(filePath);

 i32_t version = 0;
		if (!file->checkFileType("#GrainFile", "GrainMusicSegment", version))
            Gr::exc(Gr::ERR_FILE_BAD_CONTENT);
		
		clearAllNoteUIDs();

		while (file->readLine()) {

			printf("%s\n", file->getCurrentLine());

			if (noteCount > 0) {
				GrMusicNote note;
				note.mLayer = layer;
				note.readFromDataFile(file, notePropertyTable, noteKnownPropertyCount);
				addNote(&note);
				noteCount--;
			}
			else if (eventCount > 0) {
				GrMusicEvent event;
				event.mLayer = layer;
				event.readFromDataFile(file, eventPropertyTable, eventKnownPropertyCount);
				addEvent(&event);
				eventCount--;
			}
			else {
 i32_t keyID = file->getKeyID(keyTable, keyTableSize);
				switch (keyID) {
					case PROPERTY_KEY_NOTE_FORMAT:
						{
							gr_err_t errCode =
								GrMusicNote::buildPropertyTable(
 file,
									notePropertyCount,
									noteKnownPropertyCount,
									notePropertyTable);
							printf("errCode = %d, notePropertyCount = %d, noteKnownPropertyCount: %d\n",
								   errCode, notePropertyCount, noteKnownPropertyCount);
							for (i32_t i = 0; i < noteKnownPropertyCount; i++) {
								printf("%d: %d\n", i, notePropertyTable[i]);

							}
							if (errCode)
								throw errCode;
							noteFormatKnown = true;
						}
						break;

					case PROPERTY_KEY_EVENT_FORMAT:
						{
							gr_err_t errCode =
								GrMusicEvent::buildPropertyTable(
 file,
									eventPropertyCount,
									eventKnownPropertyCount,
									eventPropertyTable);
								eventFormatKnown = true;
							if (errCode)
								throw errCode;
						}
						break;
						
					case PROPERTY_KEY_LAYER:
						layer = -1;
 file->nextInt16(layer);
						layer -= 1;
						if (layer < 0 || layer >= LAYER_COUNT)
                            Gr::exc(Gr::ERR_FILE_BAD_CONTENT);
						break;

					case PROPERTY_KEY_NOTE_COUNT:
						noteCount = 0;
 file->nextInt32(noteCount);
						break;

					case PROPERTY_KEY_EVENT_COUNT:
						eventCount = 0;
 file->nextInt32(eventCount);
						break;

					default:
						unknownKeyCount++;	// TODO: ...
						break;
				}
			}
		}
	}
	catch (gr_err_t excValue) {
		if (excValue != Gr::ERR_FILE_NO_MORE_DATA_TO_READ)
			errCode = excValue;
	}
	

	updateAllNoteConnections();		// Neccessary for references between notes

	
	delete file;
	return errCode;
 */
	return 0;
}
