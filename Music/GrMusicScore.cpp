//
//  GrMusicScore.cpp
//  GrLib
//
//  Created by Roald Christesen on 27.03.14.
//

#include "GrMusicScore.h"
#include "GrMusicTempo.h"
#include "GrMusicSection.h"
#include "GrMusicPart.h"
#include "GrMusicSegment.h"
#include "GrMusicTrack.h"
#include "GrSignal.h"
#include "GrAudioInstrument.h"
#include "GrModularSynth.h"



GrMusicScore::GrMusicScore(i32_t sampleRate) noexcept : GrRefOb() {
	
	mSampleRate = sampleRate;

    mSections.setCapacity(128);
    mItems.setCapacity(128);
    mTracks.setCapacity(16);
    mSegments.setCapacity(128);
    mInstruments.setCapacity(16);
	
	mNoteMemPool = new GrMusicNoteMemPool(100000);
	mEventMemPool = new GrMusicEventMemPool(100000);
}



GrMusicScore::~GrMusicScore() noexcept {

    _deleteItems();
    _deleteTracks();
    _deleteSegments();
    _deleteSections();
    _deleteInstruments();

	free(mTimingLUT);
}



void GrMusicScore::_deleteSections() noexcept {
	
    GrRefListIterator iter(mSections);
	while (auto section = (GrMusicSection *)iter.next()) {
		delete section;
	}
}



void GrMusicScore::_deleteItems() noexcept {
	
    GrRefListIterator iter(mItems);
	while (auto item = (GrMusicItem *)iter.next()) {
		delete item;
	}
}



void GrMusicScore::_deleteTracks() noexcept {
	
    GrRefListIterator iter(mTracks);
	while (auto track = (GrMusicTrack *)iter.next()) {
		delete track;
	}
}



void GrMusicScore::_deleteSegments() noexcept {
	
    GrRefListIterator iter(mSegments);
	while (auto segment = (GrMusicSegment *)iter.next()) {
		delete segment;
	}
}



void GrMusicScore::_deleteInstruments() noexcept {
	
    GrRefListIterator iter(mInstruments);
	while (auto instrument = (GrAudioInstrument *)iter.next()) {
		delete instrument;
	}
}



i32_t GrMusicScore::length() noexcept {
	
	GrMusicSection *section = lastSection();
    if (section != nullptr) {
        return section->pos() + section->length();
    }
	return 0;
}



/*
 *	Section
 *
 ********************************************************************************/



GrMusicSection *GrMusicScore::sectionAtIndex(i32_t index) noexcept {

    return (GrMusicSection *)mSections.refAtIndex(index);
}



GrMusicSection *GrMusicScore::lastSection() noexcept {

    mSections.lastRef();
    return (GrMusicSection *)mSections.lastRef();
}



void GrMusicScore::deselectAllSections() noexcept {

    GrRefListIterator iter(mSections);
	while (auto section = (GrMusicSection *)iter.next()) {
		section->deselect();
	}
}




GrMusicSection *GrMusicScore::addSection(i32_t barCount, i16_t barLength, i16_t barDivisions) noexcept {
	
    return insertSection((i32_t)mSections.length(), barCount, barLength, barDivisions);
}



GrMusicSection *GrMusicScore::insertSection(i32_t index, i32_t barCount, i16_t barLength, i16_t barDivisions) noexcept {
	
	GrMusicSection *section = section = new GrMusicSection(barCount, barLength, barDivisions);
    if (section != nullptr) {
        if (mSections.insertRef(section, index) != Gr::SUCCESS) {
            free(section);
            section = nullptr;
        }
		
        _updateSections();
	}
	
	return section;
}



void GrMusicScore::_updateSections() noexcept {

    i32_t pos = 0;
    i32_t n = sectionCount();
    for (i32_t i = 0; i < n; i++) {
        auto section = sectionAtIndex(i);
        if (section != nullptr) {
            section->setPos(pos);
            pos += section->length();
        }
    }
}




/*
 *	Item
 *
 ********************************************************************************/



i32_t GrMusicScore::selectedItemCount() const noexcept {
	
	i32_t count = 0;

    GrRefListIterator items(mItems);
    while (auto item = (GrMusicItem *)items.next()) {
        if (item->isSelected()) {
            count++;
        }
    }

	return count;
}



i32_t GrMusicScore::highlightedItemCount() const noexcept {
	
	i32_t count = 0;

    GrRefListIterator iter(mItems);
    while (auto item = (GrMusicItem *)iter.next()) {
        if (item->isEnabled() && (item->isTouched() || item->isSelected())) {
            count++;
        }
    }
	
	return count;
}



GrMusicItem *GrMusicScore::itemAtIndex(i32_t index) const noexcept {

    return (GrMusicItem *)mItems.refAtIndex(index);
}



void GrMusicScore::setAllItemsSelected(bool selected) noexcept {

    GrRefListIterator iter(mItems);
    while (auto item = (GrMusicItem *)iter.next()) {
        item->setSelected(selected);
    }
}



void GrMusicScore::rememberAllItems() noexcept {

    GrRefListIterator iter(mItems);
    while (auto item = (GrMusicItem *)iter.next()) {
        item->remember();
    }
}



void GrMusicScore::untouchAllItems() noexcept {

    GrRefListIterator iter(mItems);
    while (auto item = (GrMusicItem *)iter.next()) {
        item->untouch();
    }
}



void GrMusicScore::selectTouchedItems() noexcept {

    GrRefListIterator iter(mItems);
    while (auto item = (GrMusicItem *)iter.next()) {
        if (item->isTouched()) {
            item->select();
            item->untouch();
        }
    }
}



void GrMusicScore::setLockedOfSelectedItems(bool locked) noexcept {

    GrRefListIterator iter(mItems);
    while (auto item = (GrMusicItem *)iter.next()) {
        if (item->isSelected()) {
            item->setLocked(locked);
        }
    }
}



void GrMusicScore::toggleLockedSelectedItems() noexcept {

    GrRefListIterator iter(mItems);
    while (auto item = (GrMusicItem *)iter.next()) {
        if (item->isSelected()) {
            item->toggleLocked();
        }
    }
}



void GrMusicScore::setColorOfSelectedItems(const GrRGB &color) noexcept {

    GrRefListIterator iter(mItems);
    while (auto item = (GrMusicItem *)iter.next()) {
        if (item->isSelected() && item->isLocked() == false) {
            item->mColor = color;
        }
    }
}



int GrMusicScore::_compareItemPosValue(const void *itemPtr1, const void *itemPtr2) noexcept {

	GrMusicItem *item1 = *((GrMusicItem **)itemPtr1);
	GrMusicItem *item2 = *((GrMusicItem **)itemPtr2);
	
	r64_t posValue1 = item1->getPos();
	r64_t posValue2 = item2->getPos();
	
	if (posValue1 > posValue2) return 1;
	if (posValue1 < posValue2) return -1;
	if (!item1->isLocked() && item2->isLocked()) return 1;
	if (!item2->isLocked() && item1->isLocked()) return -1;
	if (item1->mLength < item2->mLength) return 1;
	if (item2->mLength < item1->mLength) return -1;
	if (item1->isSelected() && !item2->isSelected()) return 1;
	if (item2->isSelected() && !item1->isSelected()) return -1;
	
	return 0;
}



void GrMusicScore::sortItems() noexcept {

    if (_mMustSortItems) {
        mItems.sort(GrMusicScore::_compareItemPosValue);
        _mMustSortItems = false;
    }
}



gr_err_t GrMusicScore::addItem(GrMusicItem *item) noexcept {

    if (item == nullptr) {
        return Gr::ERR_BAD_ARGS;
    }
			
	gr_err_t errCode = mItems.addRef(item);
    _mMustSortItems = true;

	return errCode;
}



bool GrMusicScore::removeItem(GrMusicItem *item) noexcept {

    if (item == nullptr) {
        return false;
    }

	auto index = mItems.indexOfRef(item);
	if (index >= 0) {
		if (mItems.removeRefAtIndex(index) == Gr::SUCCESS) {
			delete item;
			return true;
		}
	}
	
	return false;
}



bool GrMusicScore::removeSelectedItems() noexcept {
    
	auto n = mItems.length();
	for (auto i = n - 1; i >= 0; i--) {
		auto item = (GrMusicItem *)mItems.refAtIndex(i);
        if (item != nullptr) {
            if (item->isSelected() && !item->isLocked()) {
                if (mItems.removeRefAtIndex(i) == Gr::SUCCESS) {
                    delete item;
                }
            }
		}
	}
	
	return false;
}



/*
 *    Segment
 *
 ********************************************************************************/


/**
 *  @brief Create a tempo and adds it to the score.
 *
 *  The parts memory will be managed by the score.
 */
GrMusicTempo *GrMusicScore::addTempo(r64_t pos, r32_t length, GrFix bpm) noexcept {

    GrMusicTempo *tempo = new GrMusicTempo(pos, length, bpm);
    if (tempo != nullptr) {
        if (addItem(tempo) != Gr::SUCCESS) {
            delete tempo;
            tempo = nullptr;
        }
    }

    return tempo;
}



/**
 *  @brief Create a part and adds it to the score.
 *
 *  A part must be connected to a segment to be valid.
 *  The parts memory will be managed by the score.
 */
GrMusicPart *GrMusicScore::addPart(i32_t trackIndex, r64_t pos, r32_t length) noexcept {

    GrMusicPart *part = nullptr;

    if (isTrackIndex(trackIndex)) {
        
        part = new GrMusicPart(trackIndex, pos, length);
        if (part != nullptr) {
            if (addItem(part) != Gr::SUCCESS) {
                delete part;
                part = nullptr;
            }
            else {
                part->mScore = this;
                part->mUid = _mNextPartUID;
                _mNextPartUID++;
            }
        }
    }

    return part;
}



/**
 *  @brief Create a segment and adds it to the score.
 *
 *  A segment must be connected to a part to be used.
 *  The segments memory will be managed by the score.
 */
GrMusicSegment *GrMusicScore::addSegment(i32_t beatCount, i32_t beatUnit, i32_t beatDivision) noexcept {
    
    GrMusicSegment *segment = new GrMusicSegment(beatCount, beatUnit, beatDivision, mNoteMemPool, mEventMemPool);
    if (segment != nullptr) {
        if (mSegments.addRef(segment) != Gr::SUCCESS) {
            delete segment;
            segment = nullptr;
        }
        else {
            segment->mUid = _mNextSegmentUID;
            _mNextSegmentUID++;
        }
    }
    
    return segment;
}



/**
 *  @brief Create and add a part to a score.
 *
 *  @notice The parts memory will be managed by the score.
 */
GrMusicPart *GrMusicScore::addPartWithSegment(i32_t trackIndex, r64_t pos, r32_t length, i32_t beatCount, i32_t beatUnit, i32_t beatDivision) noexcept {

	GrMusicPart *part = addPart(trackIndex, pos, length);
	if (part != nullptr) {
		GrMusicSegment *segment = addSegment(beatCount, beatUnit, beatDivision);
        if (segment != nullptr) {
            part->setSegment(segment);
        }
	}

	return part;
}



/*
 *	Track
 *
 ********************************************************************************/



GrMusicTrack *GrMusicScore::trackAtIndex(i32_t index) const noexcept {
    
	return (GrMusicTrack *)mTracks.refAtIndex(index);
}



i32_t GrMusicScore::nextTrackIndex() const noexcept {
	
	i32_t maxIndex = -1;

    GrRefListIterator iter(mTracks);
    while (auto track = (GrMusicTrack *)iter.next()) {
        if (track->mIndex > maxIndex) {
            maxIndex = track->mIndex;
        }
	}
	
	return maxIndex + 1;
}



bool GrMusicScore::isTrackIndex(i32_t index) const noexcept {
	
    GrRefListIterator iter(mTracks);
    while (auto track = (GrMusicTrack *)iter.next()) {
        if (track->mIndex == index) {
            return true;
        }
    }

	return false;
}



bool GrMusicScore::setSelectedTrackIndex(i32_t index) noexcept {

    if (index < 0 || index == mSelectedTrackIndex || index >= trackCount()) {
		return false;
    }
    else {
        mSelectedTrackIndex = index;
        return true;
    }
}



gr_err_t GrMusicScore::addTrack(GrMusicTrack *track) noexcept {

    if (track == nullptr) {
        return Gr::ERR_BAD_ARGS;
    }
	
    if (trackCount() >= MAX_TRACK_COUNT) {
        return ERR_NO_MORE_TRACKS_AVAILABLE;
    }
	
	gr_err_t errCode = mTracks.addRef(track);
    if (errCode == Gr::SUCCESS) {
        track->mIndex = nextTrackIndex();
    }

    if (mSelectedTrackIndex < 0) {
        mSelectedTrackIndex = 0;
    }
	
	return errCode;
}



GrMusicTrack *GrMusicScore::addTrack() noexcept {

	GrMusicTrack *track = new GrMusicTrack();
	if (track) {
		if (addTrack(track) != Gr::SUCCESS) {
			delete track;
			track = nullptr;
		}
	}
	
	return track;
}



bool GrMusicScore::removeTrack(i32_t trackIndex) noexcept {

    GrRefListIterator iter(mTracks);

    while (auto track = (GrMusicTrack *)iter.next()) {
        if (track->mIndex == trackIndex) {
            mTracks.removeRefAtIndex(iter.index());
            delete track;
            return true;
        }
    }

    return false;
}



/*
 *	Instrument
 *
 ********************************************************************************/



GrAudioInstrument *GrMusicScore::addInstrument(GrAudioInstrument::InstrumentType type) noexcept {
	
	GrAudioInstrument *instrument = nullptr;

	switch (type) {
		case GrAudioInstrument::InstrumentType::Modular:
			instrument = (GrAudioInstrument *)new GrModularSynth(mSampleRate);
			break;
	}

	if (instrument != nullptr) {
		mInstruments.addRef(instrument);
		instrument->setUID(_mNextInstrumentUID);
		_mNextInstrumentUID++;
	}
	
	return instrument;
}



/*
 *	Timing
 *
 ********************************************************************************/


gr_err_t GrMusicScore::updateTimingLUT() noexcept {

	i32_t scoreLength = length();
    if (scoreLength < 1) {
        return Gr::ERR_SPECIFIC;
    }


	// Memory management

	i32_t newLength = scoreLength * mTimingLUTResolution;
	size_t newDataSize = sizeof(i32_t) * newLength;

	if (newDataSize > mTimingLUTDataSize) {

		i32_t *newLUT = (i32_t *)realloc(mTimingLUT, newDataSize);
        if (newLUT == nullptr) {
            return Gr::ERR_MEM_CANT_ALLOCATE;
        }
		
		mTimingLUTDataSize = newDataSize;
		mTimingLUT = newLUT;
	}

	mTimingLUTLength = newLength;


	// Build the timing LUT
	
	sortItems();	// Items must be in the right order


	r32_t currBPM = mBPM.real32();
	i32_t currLUTIndex = 0;
	


	GrPos samplePos;
	samplePos.setStep((r64_t)mSampleRate * 60 / currBPM / mTimingLUTResolution / 64 * 4);

	i32_t itemCount = this->itemCount();
	for (i32_t itemIndex = 0; itemIndex < itemCount; itemIndex++) {

		GrMusicItem *item = (GrMusicItem *)mItems.refAtIndex(itemIndex);
		if (item != nullptr && item->isTempo()) {

			GrMusicTempo *tempo = (GrMusicTempo *)item;

			tempo->updateTimingLUTValues(mTimingLUTResolution);


			// Fill the gap

			i32_t nextLUTIndex = tempo->mTimingLUTStartIndex;
			for (i32_t lutIndex = currLUTIndex; lutIndex < nextLUTIndex; lutIndex++) {
				if (lutIndex >= mTimingLUTLength)
					break;
				mTimingLUT[lutIndex] = samplePos.mI;
				samplePos.stepForward();
			}

			currLUTIndex = nextLUTIndex;


			// Tempo change
			
			r32_t nextBPM = tempo->mBPM.real32();
			i32_t lastTimingIndex = tempo->mTimingLUTEndIndex;
			for (i32_t lutIndex = currLUTIndex; lutIndex < lastTimingIndex; lutIndex++) {
				if (lutIndex >= mTimingLUTLength)
					break;

				mTimingLUT[lutIndex] = samplePos.mI;

				r32_t f = tempo->getItemRelativePosFromTimingLUTIndex(lutIndex);
				r32_t interpolatedBPM = GR_LERP(currBPM, nextBPM, f);
				
				samplePos.setStep((r64_t)mSampleRate * 60.0 / interpolatedBPM / mTimingLUTResolution / 64.0 * 4.0);
				samplePos.stepForward();

				// TODO: Spline interpolation?
			}
			
			samplePos.setStep((r64_t)mSampleRate * 60.0 / nextBPM / mTimingLUTResolution / 64.0 * 4.0);
			currBPM = nextBPM;
			currLUTIndex = lastTimingIndex;
		}
	}


	// Fill the rest
	
	for (i32_t lutIndex = currLUTIndex; lutIndex < mTimingLUTLength; lutIndex++) {
		mTimingLUT[lutIndex] = samplePos.mI;
		samplePos.stepForward();
	}

	
	return Gr::SUCCESS;
}



i32_t GrMusicScore::lookUpTimingLUT(r64_t pos) noexcept {

	if (!mTimingLUT || pos < 0.0)
		return 0;

	r64_t p = pos * mTimingLUTResolution;

    i32_t index = p;
    if (index < 0) {
        return mTimingLUT[0];
    }

    if (index >= mTimingLUTLength - 1) {
        return mTimingLUT[mTimingLUTLength - 1];
    }

	r64_t t = p - index;
	r64_t a = mTimingLUT[index];
	r64_t b = mTimingLUT[index + 1];

	return (i32_t)(a + (b - a) * t);
}



i32_t GrMusicScore::lookUpTimingLUT(r64_t partPos, i64_t notePos) noexcept {

	return lookUpTimingLUT((r64_t)partPos + (r64_t)notePos * GR_NOTE_TO_SCORE_FACTOR);
}



/*
 *	Utilities
 *
 ********************************************************************************/


i32_t GrMusicScore::countAllRenderNotes() const noexcept {
	
	// TODO: This is wrong! Must call loops etc.
		
	i32_t n = 0;
    GrRefListIterator iter(mItems);
	while (auto item = (GrMusicItem *)iter.next()) {
        if (item->isPart()) {
            n += ((GrMusicPart *)item)->getRenderNoteCount();
        }
	}

	return n;
}
