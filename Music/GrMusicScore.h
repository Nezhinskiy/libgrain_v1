//
//  GrMusicScore.h
//  GrLib
//
//  Created by Roald Christesen on 27.03.14.
//

#ifndef __GrMusicScore_h__
#define __GrMusicScore_h__

#include "GrRefOb.h"
#include "GrRefList.h"
#include "GrFix.h"
#include "GrLUT1.h"
#include "GrAudioInstrument.h"



class GrMusicSection;
class GrMusicItem;
class GrMusicTempo;
class GrMusicPart;
class GrMusicSegment;
class GrMusicTrack;
class GrMusicNoteMemPool;
class GrMusicEventMemPool;



/**
 *  @brief A Music Score assembles all information of a piece of music.
 *
 *  The building blocks of a score include:
 *  - Global settings
 *  - Sections
 *  - Tracks
 *  - Instruments
 *
 *  Each track may contain:
 *  - Parts (with connected Segments)
 *  - Tempos
 */
class GrMusicScore : public GrRefOb {

public:
	enum {
		ERR_NEED_A_TRACK = Gr::ERR_SPECIFIC,
		ERR_NO_MORE_TRACKS_AVAILABLE
	};
	
	
	enum {
		MAX_TRACK_COUNT = 128
	};
	

private:
    GrString mName = "Untitled";        //!< Name of score.
	i32_t mSampleRate = 44100;          //!< Audio sample rate, at which the score should be rendered.
	GrFix mBPM = 120;                   //!< Default bpm (beats per minute).
	
    i32_t mSelectedTrackIndex = -1;     //!< Todo:
	r64_t mPlayheadPos = 0.0;           //!< Time position of the playhead.

    GrRefList mSections;                //!< Pointers to all sections.
    GrRefList mTracks;                  //!< Pointers to all tracks.
    GrRefList mItems;                   //!< Pointers to all items (parts and tempos).
    GrRefObList mSegments;              //!< Pointers to all segments (used in parts).
    GrRefObList mInstruments;           //!< Pointers to all instruments (assignable to tracks).


    i32_t mTimingLUTResolution = 8;     //!< Todo: Doc
	size_t mTimingLUTDataSize = 0;      //!< Todo: Doc
	i32_t mTimingLUTLength = 0;         //!< Todo: Doc
	i32_t *mTimingLUT = nullptr;        //!< Todo: Doc

	
	GrMusicNoteMemPool *mNoteMemPool = nullptr;         //!< The memory pool for all note data.
	GrMusicEventMemPool *mEventMemPool = nullptr;       //!< The memory pool for all event data.
	
	bool _mMustSortItems = false;       //!< If true, items mus be sorted before using them.

	i32_t _mNextPartUID = 1;            //!< Generic uid for parts.
	i32_t _mNextSegmentUID = 1;         //!< Generic uid for segments.
	i32_t _mNextInstrumentUID = 1;      //!< Generic uid for instruments.


public:
	GrMusicScore(i32_t sampleRate) noexcept;
	~GrMusicScore() noexcept;
	
    virtual const char *className() const noexcept { return "GrMusicScore"; }

    
    void _deleteItems() noexcept;
	void _deleteTracks() noexcept;
	void _deleteSegments() noexcept;
	void _deleteSections() noexcept;
	void _deleteInstruments() noexcept;


    // Set, get

    const char *name() noexcept { return mName.utf8(); }
	i32_t sampleRate() const noexcept { return mSampleRate; }
	GrFix bpm() const noexcept { return mBPM; }
	r64_t playheadPos() const noexcept { return mPlayheadPos; }
	i32_t length() noexcept;

    void setName(const char *name) noexcept { mName = name; }
	void setSampleRate(i32_t sampleRate) noexcept { mSampleRate = GR_IN_RANGE(sampleRate, 1, GrAudio::MAX_SAMPLE_RATE); }
	void setBPM(GrFix bpm) noexcept { mBPM = bpm; }
	void setPlayheadPos(r64_t pos) noexcept { pos < 0.0 ? mPlayheadPos = 0.0 : mPlayheadPos = pos; }

	
	// Section

    GrRefList *sectionsPtr() noexcept { return &mSections; }
	i32_t sectionCount() const noexcept { return (i32_t)mSections.length(); }
	GrMusicSection *sectionAtIndex(i32_t index) noexcept;
	GrMusicSection *lastSection() noexcept;
	void deselectAllSections() noexcept;
		
	GrMusicSection *addSection(i32_t barCount, i16_t barLength, i16_t barDivisions) noexcept;
	GrMusicSection *insertSection(i32_t index, i32_t barCount, i16_t barLength, i16_t barDivisions) noexcept;

	void _updateSections() noexcept;
	
	
	// Item
	
    GrRefList *itemsPtr() noexcept { return &mItems; }
	i32_t itemCount() const noexcept { return (i32_t)mItems.length(); }
	i32_t selectedItemCount() const noexcept;
	i32_t highlightedItemCount() const noexcept;
	GrMusicItem *itemAtIndex(i32_t index) const noexcept;
	

	void selectAllItems() noexcept { setAllItemsSelected(true); }
	void deselectAllItems() noexcept { setAllItemsSelected(false); }
	void setAllItemsSelected(bool selected) noexcept;

	void rememberAllItems() noexcept;
	void untouchAllItems() noexcept;
	void selectTouchedItems() noexcept;
	void setLockedOfSelectedItems(bool locked) noexcept;
	void toggleLockedSelectedItems() noexcept;
	void setColorOfSelectedItems(const GrRGB &color) noexcept;
	
	static int _compareItemPosValue(const void *itemPtr1, const void *itemPtr2) noexcept;
	void sortItems() noexcept;
	void setMustSortItems() noexcept { _mMustSortItems = true; }

	gr_err_t addItem(GrMusicItem *item) noexcept;
	bool removeItem(GrMusicItem *item) noexcept;
	bool removeSelectedItems() noexcept;


    GrMusicTempo *addTempo(r64_t pos, r32_t length, GrFix bpm) noexcept;
    GrMusicPart *addPart(i32_t trackIndex, r64_t pos, r32_t length) noexcept;
    GrMusicSegment *addSegment(i32_t beatCount, i32_t beatUnit, i32_t beatDivision) noexcept;
    GrMusicPart *addPartWithSegment(i32_t trackIndex, r64_t pos, r32_t length, i32_t beatCount, i32_t beatUnit, i32_t beatDivision) noexcept;
	

	// Track

    GrRefList *tracksPtr() noexcept { return &mTracks; }
	i32_t trackCount() const noexcept { return (i32_t)mTracks.length(); }
	i32_t selectedTrackIndex() const noexcept { return mSelectedTrackIndex; }
	GrMusicTrack *trackAtIndex(i32_t trackIndex) const noexcept ;
	i32_t nextTrackIndex() const noexcept;
	bool isTrackIndex(i32_t index) const noexcept;
	bool setSelectedTrackIndex(i32_t index) noexcept;
		

	gr_err_t addTrack(GrMusicTrack *track) noexcept;
	GrMusicTrack *addTrack() noexcept;
	bool removeTrack(i32_t index) noexcept;
		
		

	// Instrument

	GrAudioInstrument *addInstrument(GrAudioInstrument::InstrumentType type) noexcept;

	
	
	// Timing

	gr_err_t updateTimingLUT() noexcept;
	i32_t lookUpTimingLUT(r64_t pos) noexcept;
	i32_t lookUpTimingLUT(r64_t partPos, i64_t notePos) noexcept;
		
		
	// Utilities
	
	i32_t countAllRenderNotes() const noexcept;
};

		

#endif  /* __GrMusicScore_h__ */
