//
//  GrMusicRenderSegment.h
//  GrLib
//
//  Created by Roald Christesen on 16.05.14.
//

#ifndef __GrMusicRenderSegment_h__
#define __GrMusicRenderSegment_h__

#include "Gr.h"
#include "GrAudioTuning.h"



class GrMusicScore;
class GrMusicPart;
class GrMusicSegment;
class GrMusicNote;



class GrMusicRenderSegmentNote {

public:
	GrMusicNote *mNote = nullptr;
	i64_t mOffset = 0;
	i64_t mMaxEndPos = INT64_MAX;
	
public:
	i64_t getPos() const noexcept;
	i64_t getEndPos() const noexcept;
	GrVec3f getAudioLocation() const noexcept;

    r64_t getPosInScore(r64_t partPos) const noexcept;
};



class GrMusicRenderSegmentSustainPedal {
	
public:
	i64_t mPos;		// GR_AUDIO_TPS
	r32_t mValue;		// 0 = unpressed, 1 = fully pressed
};



class GrMusicRenderSegmentNoteGroup {

	friend class GrMusicRenderSegment;
	
private:
	r32_t mMinFreq = 0.0f;
	r32_t mMaxFreq = 0.0f;
	i32_t mCount = 0;
	i32_t mOffset = 0;
	i32_t mIndex = 0;


public:
	bool isFreqInGroup(r32_t freq) const noexcept { return freq >= mMinFreq && freq < mMaxFreq; }
	
	r32_t getMinFre() const noexcept { return mMinFreq; }
	r32_t getMaxFre() const noexcept { return mMaxFreq; }
	i32_t getCount() const noexcept { return mCount; }
	i32_t getOffset() const noexcept { return mOffset; }
	i32_t getIndex() const noexcept { return mIndex; }
};






class GrMusicRenderSegment : public GrRefOb {

	friend class GrMusicRenderNote;
	
public:
	enum {
		GROUP_ARRAY_MAX_SIZE = 512
	};
	
	
private:
	GrMusicScore *mScore = nullptr;
	GrMusicPart *mPart = nullptr;
	
	i32_t mNoteGroupCount = 0;
	i32_t mNoteGroupMaxCount = GROUP_ARRAY_MAX_SIZE;
	size_t mNoteGroupDataSize = 0;
	GrMusicRenderSegmentNoteGroup *mNoteGroupData = nullptr;

	i32_t mNoteArrayMaxSize = 0;
	size_t mNoteArrayDataSize = 0;
	GrMusicRenderSegmentNote *mNoteArray = nullptr;

	i32_t mSustainPedalCount = 0;
	i32_t mSustainPedalMaxCount = 0;
	size_t mSustainPedalDataSize = 0;
	GrMusicRenderSegmentSustainPedal *mSustainPedalData = nullptr;


public:
	GrMusicRenderSegment(i32_t initialSize) noexcept;
	virtual ~GrMusicRenderSegment() noexcept;

	virtual const char *className() const noexcept { return "GrMusicRenderSegment"; }


	i32_t getNoteGroupCount() const noexcept { return mNoteGroupCount; }
	GrMusicRenderSegmentNoteGroup *getNoteGroup(i32_t index) const noexcept;
	GrMusicRenderSegmentNote *getNote(i32_t groupIndex, i32_t noteIndex) const noexcept;

	
	gr_err_t _checkNoteArrayBuffer(i32_t size) noexcept;
	gr_err_t _checkSustainPedalDataBuffer(i32_t size) noexcept;

	void _adjustGroupOffsets() noexcept;
	static int _compareNotePos(const void *p1, const void *p2) noexcept;
	void _sortGroupNotes() noexcept;
	
	static int _compareSustainPedalPos(const void *p1, const void *p2) noexcept;
	void _sortSustainPedalData() noexcept;
	
	i32_t getSustainPedalReleaseSampleIndex(i32_t noteEndSampleIndex) noexcept;

	
	void setScore(GrMusicScore *score) noexcept { mScore = score; }
	void setPart(GrMusicPart *part) noexcept { mPart = part; }

	gr_err_t setUpGroupsFullPolyMode() noexcept;
	gr_err_t setUpGroupsPitchMode(r32_t referenceFreq) noexcept;
	gr_err_t setUpGroupsMonoMode() noexcept;
	gr_err_t addNotesFromPart(const GrMusicPart *part, i16_t layer) noexcept;
	
	
	i32_t getSampleIndexOfNoteInPart(i64_t notePos) const noexcept;
};



#endif  /* __GrMusicRenderSegment_h__ */
