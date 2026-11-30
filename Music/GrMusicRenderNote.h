//
//  GrMusicRenderNote.h
//  GrLib
//
//  Created by Roald Christesen on 13.04.14.
//

#ifndef __GrMusicRenderNote_h__
#define __GrMusicRenderNote_h__

#include "GrRefOb.h"
#include "GrVec3.h"
#include "GrLUT1.h"



class GrSignal;
class GrMusicPart;
class GrMusicNote;
class GrAudioInstrument;
class GrMusicRenderSegment;
class GrMusicRenderSegmentNote;



class GrMusicRenderNote : public GrRefOb {

public:
	enum {
		ERR_UNABLE_TO_ALLOCATE_PITCH_LUT = Gr::ERR_SPECIFIC,
		ERR_UNABLE_TO_SET_PITCH_LUT_RESOLUTION,
		ERR_UNABLE_TO_ALLOCATE_AMPLITUDE_LUT,
		ERR_UNABLE_TO_SET_AMPLITUDE_LUT_RESOLUTION,
	};

private:
	GrMusicRenderSegmentNote *mRenderSegmentNote = nullptr;		//!< Pointer to the render segment note to render.
	GrMusicNote *mNote = nullptr;			                    //!< Pointer to the original note.

	i32_t mMaxSampleCount = 0;			                    	//!< Max number of samples in the current buffer.
	r32_t mExtraSamplesSeconds = 2;                             //!< Extra seconds to render.

	bool mShouldRender = false;				                    //!< Note should render or not.
	
	i32_t mStartSampleIndex = 0;
	i32_t mEndSampleIndex = 0;
	i32_t mSampleCount = 0;
	i32_t mNextNoteStartSampleIndex = 0;
	i32_t mSamplesNeededToNextNote;
	
	r32_t mFreqScale = 1.0f;

	GrLUT1 *mPitchLUT = nullptr;
	GrLUT1 *mAmplitudeLUT = nullptr;
	GrSignal *mRenderBuffer = nullptr;      // Must be mono, r32_t


	i32_t mRBSampleRate = 0;                // Comes from renderBuffer
	i32_t mRBSamplesNeeded;
	i32_t mRBExtraSampleCount = 0;
	i32_t mRBEndSampleIndex;                // Sample index at "note off"
	
	r32_t mRBMinPitch;
	r32_t mRBMaxPitch;
	r32_t mRBMinFreq;
	r32_t mRBMaxFreq;


public:
	GrMusicRenderNote(i32_t initialSize) noexcept;
	virtual ~GrMusicRenderNote() noexcept;
	
	
	virtual const char *className() const noexcept override { return "GrMusicRenderNote"; }


	// Get
	
	GrMusicNote *getNote() const noexcept { return mNote; }
	i32_t getSampleCount() const noexcept { return mSampleCount; }
	
	r32_t getFreqScale() const noexcept { return mFreqScale; }

	GrMusicRenderSegmentNote *getRenderSegmentNote() const noexcept { return mRenderSegmentNote; }
	i32_t getSamplesNeeded() const noexcept { return mRBSamplesNeeded; }
	i32_t getSamplesNeededToNextNote() const noexcept { return mSamplesNeededToNextNote; }
	r32_t getMinPitch() const noexcept { return mRBMinPitch; }
	r32_t getMinFreq() const noexcept { return mRBMinFreq; }
	GrLUT1 *getPitchLUT() const noexcept { return mPitchLUT; };
	
	r32_t getFreq() const noexcept;
	r32_t getPitch() const noexcept;
	r32_t getVelocity() const noexcept;
	GrVec3f getAudioLocation() const noexcept;
	r32_t getAmplitude() const noexcept;
	
	i32_t getStartSampleIndex() const noexcept { return mStartSampleIndex; }
	
	GrSignal *getRenderBuffer() const noexcept { return mRenderBuffer; }
	i32_t getNoteOffEndSampleIndex() const noexcept { return mRBEndSampleIndex; }
	

	bool hasNextNote() const noexcept { return mNextNoteStartSampleIndex < INT32_MAX; }

	
	// Set

	void setFreqScale(r32_t scale) noexcept { mFreqScale = GR_MAX(scale, 0.0001f); }

	gr_err_t setRenderBuffer(GrSignal *renderBuffer) noexcept;
	gr_err_t setNote(GrMusicRenderSegment *renderSegment, GrAudioInstrument *instrument, GrMusicRenderSegmentNote *note, GrMusicRenderSegmentNote *nextNote, i32_t partEndSampleIndex) noexcept;


	gr_err_t _checkBuffers(i32_t neededSampleCount) noexcept;
};



#endif  /* __GrMusicRenderNote_h__ */
