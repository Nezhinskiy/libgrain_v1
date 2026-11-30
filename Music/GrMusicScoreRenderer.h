//
//  GrMusicScoreRenderer.h
//  GrLib
//
//  Created by Roald Christesen on 20.06.15.
//

#ifndef __GrMusicScoreRenderer_h__
#define __GrMusicScoreRenderer_h__

#include "GrRefOb.h"



class GrMusicScore;
class GrMusicPart;
class GrMusicSegment;
class GrMusicPart;
class GrMusicRenderSegment;
class GrMusicRenderNote;
class GrAudioInstrument;
class GrSignal;
class GrMemPool;
class GrAudioSpatSys;



class GrProgressBar;



class GrMusicScoreRenderer : public GrRefOb {

public:
	enum {
		ERR_NO_SCORE = Gr::ERR_SPECIFIC,
		ERR_NO_TRACK,
		ERR_NO_PART,
		ERR_NO_SEGMENT,
		ERR_RENDER_SEGMENT_FAILED,
		ERR_NO_INSTRUMENT,
		ERR_INSTRUMENT_CAN_NOT_RENDER,
		ERR_LAYER_OUT_OF_BOUNDS,
		ERR_REFERENCE_FREQ_OUT_OF_BOUNDS,
		ERR_NO_RENDER_SEGMENT,
		ERR_NO_NOTE_RENDER_BUFFER,
		ERR_NO_DESTINATION_BUFFER,
		ERR_NO_SPAT_SYS,
		ERR_CANT_SET_NOTE,
		ERR_INSTRUMENT_RENDER_FAILED,
        ERR_RENDERING_CANCELED = 100000
	};
    
    enum {
        RENDER_DESTINATION_MASTER = 0x1,        //!< Render to the score master, which is defined in the score.
        RENDER_DESTINATION_TRACKS = 0x1 << 1,   //!< Render to individual tracks.
        RENDER_DESTINATION_PARTS = 0x1 << 2,    //!< Render to individual parts.
        RENDER_DESTINATION_NOTES = 0x1 << 3     //!< Render to individual notes.
    };


private:
    u32_t mRenderDestinationFlags = RENDER_DESTINATION_MASTER;  //!< Where renderings will be stored.

    GrMusicScore *mScore = nullptr;
	GrMusicPart *mPart = nullptr;
	GrMusicSegment *mSegment = nullptr;

    i32_t mSampleRate = 44100;
	r32_t mReferenceFreq = 440.0f;				    //!< Reference frequency in Hz for musical note a, standard is 440 Hz.
	GrAudioInstrument *mInstrument = nullptr;
	GrAudioSpatSys *mSpatSys = nullptr;
	GrSignal *mMasterDestinationBuffer = nullptr;

	GrProgressBar *mProgressBar = nullptr;
	
	GrMusicRenderSegment *_mRenderSegment = nullptr;
	GrMusicRenderNote *_mRenderNote = nullptr;
	GrSignal *_mNoteRenderBuffer = nullptr;
	
	
	// Error codes
	gr_err_t _mErrCode_setNote = Gr::ERR_NONE;
	gr_err_t _mErrCode_part = Gr::ERR_NONE;
	gr_err_t _mErrCode_segment = Gr::ERR_NONE;
	gr_err_t _mErrCode_renderInstrument = Gr::ERR_NONE;

	i32_t _mRenderedNoteCount = 0;


public:
	GrMusicScoreRenderer(i32_t sampleRate) noexcept;
	~GrMusicScoreRenderer() noexcept;
	
	virtual const char *className() const noexcept { return "GrMusicScoreRenderer"; }


    u32_t renderDestinations() const noexcept { return mRenderDestinationFlags; }
    void setRenderDestinations(u32_t destinationFlags) noexcept { mRenderDestinationFlags = destinationFlags; }

    void setScore(GrMusicScore *score) noexcept;
    void setSegment(GrMusicSegment *segment) noexcept;
    
    
    GrSignal *masterDestinationBuffer() const noexcept { return mMasterDestinationBuffer; }

	gr_err_t errCode_setNote() const noexcept { return _mErrCode_setNote; }
	gr_err_t errCode_segment() const noexcept { return _mErrCode_segment; }
	gr_err_t errCode_part() const noexcept { return _mErrCode_part; }
    gr_err_t errCode_renderInstrument() const noexcept { return _mErrCode_renderInstrument; }
	
    i32_t renderedNoteCount() const noexcept { return _mRenderedNoteCount; }


	void setSampleRate(r32_t sampleRate) noexcept { mSampleRate = sampleRate; }
	void setReferenceFreq(r32_t referenceFreq) noexcept { mReferenceFreq = referenceFreq; }
	void setInstrument(GrAudioInstrument *instrument) noexcept;
	void setSpatSys(GrAudioSpatSys *spatSys) noexcept { mSpatSys = spatSys; }
	GrAudioSpatSys *getSpatSys() noexcept { return mSpatSys; }
	void setDestinationBuffer(GrSignal *destinationBuffer) noexcept;
	void setProgressBar(GrProgressBar *progressBar) noexcept { mProgressBar = progressBar; }

	gr_err_t renderScore(i64_t offset, i64_t length) noexcept;
	gr_err_t renderPart(GrMusicPart *part) noexcept;

	void _clearAllErrCodes() noexcept {
		_mErrCode_setNote = Gr::ERR_NONE;
		_mErrCode_part = Gr::ERR_NONE;
		_mErrCode_segment = Gr::ERR_NONE;
		_mErrCode_renderInstrument = Gr::ERR_NONE;
	}

	void progressStart(i32_t noteCount) noexcept;
	void progressStop() noexcept;
	void progress() noexcept;
};



#endif  /* __GrMusicScoreRenderer_h__ */
