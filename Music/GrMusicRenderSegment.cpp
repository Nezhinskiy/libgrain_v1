//
//  GrMusicRenderSegment.cpp
//  GrLib
//
//  Created by Roald Christesen on 16.05.15.
//

#include "GrMusicRenderSegment.h"
#include "GrSignal.h"
#include "GrMusicNote.h"
#include "GrMusicPart.h"
#include "GrMusicScore.h"
#include "GrMusicSegment.h"
#include "GrAudio.h"

#include <algorithm>    // std::sort



i64_t GrMusicRenderSegmentNote::getPos() const noexcept {
	return mNote ? mOffset + mNote->mPos : mOffset;
}



i64_t GrMusicRenderSegmentNote::getEndPos() const noexcept {
	return mNote ? mOffset + mNote->mPos + mNote->mLength : mOffset;
}



GrVec3f GrMusicRenderSegmentNote::getAudioLocation() const noexcept {

	return mNote ? mNote->spatialLocation() : GrVec3f(0.0f, 1.0f, 0.0f);
}



r64_t GrMusicRenderSegmentNote::getPosInScore(r64_t partPos) const noexcept {
	return mNote ? partPos + (r64_t)(mOffset + mNote->mPos) * GR_NOTE_TO_SCORE_FACTOR : partPos;
}



GrMusicRenderSegment::GrMusicRenderSegment(i32_t initialSize) noexcept : GrRefOb() {

	mNoteGroupDataSize = mNoteGroupMaxCount * sizeof(GrMusicRenderSegmentNoteGroup);
	mNoteGroupData = (GrMusicRenderSegmentNoteGroup *)malloc(mNoteGroupDataSize);
	
	_checkNoteArrayBuffer(initialSize);
}



GrMusicRenderSegment::~GrMusicRenderSegment() noexcept {

	free(mNoteArray);
	free(mNoteGroupData);
}



GrMusicRenderSegmentNoteGroup *GrMusicRenderSegment::getNoteGroup(i32_t index) const noexcept {
	
	return index >= 0 && index < mNoteGroupCount &&  mNoteGroupData ? &mNoteGroupData[index] : nullptr;
}



GrMusicRenderSegmentNote *GrMusicRenderSegment::getNote(i32_t groupIndex, i32_t noteIndex) const noexcept {

	GrMusicRenderSegmentNoteGroup *group = getNoteGroup(groupIndex);
	if (group) {
		if (noteIndex >= 0 && noteIndex < group->getCount())
			return &mNoteArray[group->mOffset + noteIndex];
	}
	
	return nullptr;
}



gr_err_t GrMusicRenderSegment::_checkNoteArrayBuffer(i32_t size) noexcept {

	if (size <= mNoteArrayMaxSize)
		return Gr::SUCCESS;		// Buffer is big enough

	size += 1000;	// 1000 extra notes

	size_t newDataSize = size * sizeof(GrMusicRenderSegmentNote);
	void *newData = realloc(mNoteArray, newDataSize);
	if (!newData)
		return Gr::ERR_MEM_CANT_ALLOCATE;

	mNoteArrayMaxSize = size;
	mNoteArrayDataSize = newDataSize;
	mNoteArray = (GrMusicRenderSegmentNote*)newData;

	return Gr::SUCCESS;
}



gr_err_t GrMusicRenderSegment::_checkSustainPedalDataBuffer(i32_t count) noexcept {

	if (count <= mSustainPedalMaxCount)
		return Gr::SUCCESS;			// Buffer is big enough
	
	count += 100;	// 100 extra events
	
	size_t newDataSize = count * sizeof(GrMusicRenderSegmentSustainPedal);
	void *newData = realloc(mSustainPedalData, newDataSize);
	if (!newData)
		return Gr::ERR_MEM_CANT_ALLOCATE;
	
	mSustainPedalMaxCount = count;
	mSustainPedalDataSize = newDataSize;
	mSustainPedalData = (GrMusicRenderSegmentSustainPedal *)newData;
	
	return Gr::SUCCESS;
}



void GrMusicRenderSegment::_adjustGroupOffsets() noexcept {
	
	mNoteGroupData[0].mOffset = 0;
	for (i32_t i = 1; i < mNoteGroupCount; i++)
		mNoteGroupData[i].mOffset = mNoteGroupData[i - 1].mOffset + mNoteGroupData[i - 1].mCount;
}



int GrMusicRenderSegment::_compareNotePos(const void *p1, const void *p2) noexcept {

	GrMusicRenderSegmentNote *note1 = (GrMusicRenderSegmentNote *)p1;
	GrMusicRenderSegmentNote *note2 = (GrMusicRenderSegmentNote *)p2;
	
	i64_t pos1 = note1->getPos();
	i64_t pos2 = note2->getPos();
	
	return (pos1 > pos2) ? 1 : (pos1 < pos2) ? -1 : 0;
}



void GrMusicRenderSegment::_sortGroupNotes() noexcept {

	for (i32_t i = 0; i < mNoteGroupCount; i++) {
		GrMusicRenderSegmentNoteGroup *group = &mNoteGroupData[i];
		if (group->mCount > 1) {
			qsort((void *)&mNoteArray[group->mOffset],
				  group->mCount,
				  sizeof(GrMusicRenderSegmentNote),
				  GrMusicRenderSegment::_compareNotePos);
		}
	}
}



int GrMusicRenderSegment::_compareSustainPedalPos(const void *p1, const void *p2) noexcept {

	GrMusicRenderSegmentSustainPedal *pedal1 = (GrMusicRenderSegmentSustainPedal *)p1;
	GrMusicRenderSegmentSustainPedal *pedal2 = (GrMusicRenderSegmentSustainPedal *)p2;
	
	i64_t pos1 = pedal1->mPos;
	i64_t pos2 = pedal2->mPos;

	return (pos1 > pos2) ? 1 : (pos1 < pos2) ? -1 : 0;
}



void GrMusicRenderSegment::_sortSustainPedalData() noexcept {

	if (mSustainPedalCount > 1) {
		qsort((void *)mSustainPedalData,
			  mSustainPedalCount,
			  sizeof(GrMusicRenderSegmentSustainPedal),
			  GrMusicRenderSegment::_compareSustainPedalPos);
	}
}



i32_t GrMusicRenderSegment::getSustainPedalReleaseSampleIndex(i32_t noteEndSampleIndex) noexcept {

	if (mSustainPedalCount < 1)
		return 0;
	
	// Find sustain pedal level before note end

	r32_t preValue = 0.0f;
	r32_t postValue = 0.0f;
	for (i32_t i = 0; i < mSustainPedalCount; i++) {

		i32_t sustainPedalSampleIndex = getSampleIndexOfNoteInPart(mSustainPedalData[i].mPos);
		
		if (sustainPedalSampleIndex > noteEndSampleIndex) {
			if (i > 0)
				preValue = mSustainPedalData[i - 1].mValue;
			
			if (preValue < 0.5f)
				return 0;		// Pedal was not pressed

			postValue = mSustainPedalData[i].mValue;
			if (postValue < 0.5f)
				return sustainPedalSampleIndex;
		}
	}

	return INT32_MAX;	// Pedal will never be released
}



gr_err_t GrMusicRenderSegment::setUpGroupsFullPolyMode() noexcept {
	
	mNoteGroupData[0].mMinFreq = FLT_MIN;
	mNoteGroupData[0].mMaxFreq = FLT_MAX;
	mNoteGroupData[0].mCount = 0;
	mNoteGroupData[0].mOffset = 0;
	mNoteGroupData[0].mIndex = 0;
	mNoteGroupCount = 1;
	
	return Gr::SUCCESS;
}



gr_err_t GrMusicRenderSegment::setUpGroupsPitchMode(r32_t referenceFreq) noexcept {

	mNoteGroupCount = 0;

	i32_t last = GrAudio::MIDI_PITCH_COUNT - 1;
	for (i32_t i = 0; i < GrAudio::MIDI_PITCH_COUNT; i++) {
		r32_t freq = GrAudio::freqFromPitch(i, referenceFreq);
		
		mNoteGroupData[i].mMinFreq = i < 1 ? 0.001f : mNoteGroupData[i - 1].mMaxFreq;
		mNoteGroupData[i].mMaxFreq = i >= last ? 20000.0f : GrAudio::shiftetFreqByCent(freq, 50);
		mNoteGroupData[i].mCount = 0;
		mNoteGroupData[i].mOffset = 0;
		mNoteGroupData[i].mIndex = 0;

		mNoteGroupCount++;
	}

	return Gr::SUCCESS;
}



gr_err_t GrMusicRenderSegment::setUpGroupsMonoMode() noexcept {
	
	mNoteGroupData[0].mMinFreq = FLT_MIN;
	mNoteGroupData[0].mMaxFreq = FLT_MAX;
	mNoteGroupData[0].mCount = 0;
	mNoteGroupData[0].mOffset = 0;
	mNoteGroupData[0].mIndex = 0;
	mNoteGroupCount = 1;

	return Gr::SUCCESS;
}



gr_err_t GrMusicRenderSegment::addNotesFromPart(const GrMusicPart *part, i16_t layer) noexcept {

	gr_err_t errCode = Gr::ERR_NONE;
	
	if (!part)
		return Gr::ERR_NULL_DATA;
	

	GrMusicSegment *segment = part->getSegment();
	if (!segment)
		return Gr::ERR_NULL_DATA;

	if (layer < 0 || layer > GrMusicSegment::LAYER_MAX)
		return Gr::ERR_BAD_ARGS;
	
	
	//
	
	bool loopMode = part->mLoopPos > 0.0;

	i64_t noteMaxPos = 0;
	if (!loopMode)
		noteMaxPos = (i64_t)std::round(part->mLength * GR_SCORE_TO_NOTE_FACTOR) - GR_NOTE_LENGTH_MIN;
	else
		noteMaxPos = (i64_t)std::round(part->mLoopPos * GR_SCORE_TO_NOTE_FACTOR) - GR_NOTE_LENGTH_MIN;



	// Notes
	
	// 1. Count notes in note groups

	for (i32_t i = 0; i < mNoteGroupCount; i++) {
		mNoteGroupData[i].mCount = 0;
		mNoteGroupData[i].mIndex = 0;
	}
	
	i32_t noteCount = 0;
	

	for (r64_t loopRunOffset = 0.0; loopRunOffset < part->mLength; loopRunOffset += part->mLoopPos) {

		GrMusicNote *note = segment->getFirstNote(layer);
		while (note) {
			if (note->mConnectionCount < 1) {	// Don´t add connected notes
				if (note->mPos < noteMaxPos) {
					for (i32_t groupIndex = 0; groupIndex < mNoteGroupCount; groupIndex++) {
						GrMusicRenderSegmentNoteGroup *group = &mNoteGroupData[groupIndex];
						if (group->isFreqInGroup(note->mFreq)) {
							group->mCount++;
							noteCount++;
							break;
						}
					}
				}
			}
				
			note = note->mNext;
		}
		
		if (!loopMode)
			break;
	}


	errCode = _checkNoteArrayBuffer(noteCount);	// TODO: Check errors!
	if (errCode)
		return Gr::ERR_MEM_CANT_ALLOCATE;

	
	// 2. Adjust offsets in groups
	
	_adjustGroupOffsets();


	// 3. Add notes

	for (r64_t loopRunOffset = 0.0; loopRunOffset < part->mLength; loopRunOffset += part->mLoopPos) {
		
		i64_t noteOffset = (i64_t)std::round(loopRunOffset * GR_SCORE_TO_NOTE_FACTOR);

		GrMusicNote *note = segment->getFirstNote(layer);
		while (note) {
			if (note->mConnectionCount < 1) {	// Don´t add connected notes
				if (note->mPos < noteMaxPos) {
					for (i32_t groupIndex = 0; groupIndex < mNoteGroupCount; groupIndex++) {
						GrMusicRenderSegmentNoteGroup *group = &mNoteGroupData[groupIndex];
						if (group->isFreqInGroup(note->mFreq)) {
							
							if (group->mIndex >= group->mCount)
								return Gr::ERR_FATAL;		// Fatal error
							
							GrMusicRenderSegmentNote *renderSegmentNote = &mNoteArray[group->mOffset + group->mIndex];
							renderSegmentNote->mNote = note;
							renderSegmentNote->mOffset = noteOffset;
							renderSegmentNote->mMaxEndPos = INT64_MAX;
							
							if (loopMode) {
								renderSegmentNote->mMaxEndPos = (i64_t)std::round((loopRunOffset + part->mLoopPos) * GR_SCORE_TO_NOTE_FACTOR);
							}

							group->mIndex++;
							break;
						}
					}
				}
			}
			
			note = note->mNext;
		}
		
		if (!loopMode)
			break;
	}
	
	
	// 4. Sort notes in each group

	_sortGroupNotes();

	
	
	// Events, sustain pedal
	
	
	// 1. Count sustain pedal events and organize buffer

	i32_t n = segment->getSustainPedalCountForLayer(layer);
	_checkSustainPedalDataBuffer(n);
	

	// 2. Add all sustain pedal events

	mSustainPedalCount = 0;
	GrMusicEvent *event = segment->getFirstEvent(layer);
	while (event) {
		if (event->mEventType == GrMusicEvent::EventType::SustainPedal) {
			if (mSustainPedalCount >= mSustainPedalMaxCount)
				return Gr::ERR_FATAL;		// Fatal error

			mSustainPedalData[mSustainPedalCount].mPos = event->getPos();
			mSustainPedalData[mSustainPedalCount].mValue = event->mValue;
			
			mSustainPedalCount++;
		}

		event = event->mNext;
	}

	
	// 3. Sort

	_sortSustainPedalData();

	
	return Gr::SUCCESS;
}



i32_t GrMusicRenderSegment::getSampleIndexOfNoteInPart(i64_t notePos) const noexcept {

	if (notePos > GR_NOTE_LENGTH_WHOLE * 100000L)	// TODO:!!!!!
		notePos = GR_NOTE_LENGTH_WHOLE * 100000L;

	return mScore->lookUpTimingLUT((r64_t)mPart->getPos() + (r64_t)notePos * GR_NOTE_TO_SCORE_FACTOR);
}



