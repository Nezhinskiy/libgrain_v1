//
//  GrMusicSegmentViewport.h
//  GrLib
//
//  Created by Roald Christesen on 27.03.14.
//

#ifndef __GrMusicSegmentViewport_h__
#define __GrMusicSegmentViewport_h__

#include "Gr.h"



class GrMusicNote;
class GrMusicNoteRect;
class GrMusicEvent;
class GrMusicEventRect;
class GrMusicSegmentView;


class GrMusicSegmentViewport {

	friend class GrMusicSegmentView;

private:
	i64_t mPosStart = -GR_NOTE_LENGTH_QUARTER;
	i64_t mPosEnd = GR_NOTE_LENGTH_WHOLE * 4 + GR_NOTE_LENGTH_QUARTER;
	r32_t mPitchStart = 69 - 48;	// Four octaves below A = 440 Hz
	r32_t mPitchEnd = 69 + 48;		// Four octaves above A = 440 Hz

	
public:
	GrMusicSegmentViewport() noexcept;
	GrMusicSegmentViewport(i64_t posStart, i64_t posEnd, r32_t pitchStart, r32_t pitchEnd) noexcept;

	
	i64_t getPosStart() const noexcept { return mPosStart; }
	i64_t getPosEnd() const noexcept { return mPosEnd; }
	i64_t getPosRange() const noexcept { return mPosEnd - mPosStart; }
	i64_t getPosCenter() const noexcept { return mPosStart + (mPosEnd - mPosStart) / 2; }

	r32_t getPitchStart() const noexcept { return mPitchStart; }
	r32_t getPitchEnd() const noexcept { return mPitchEnd; }
	r32_t getPitchRange() const noexcept { return mPitchEnd - mPitchStart; }
	r32_t getPitchCenter() const noexcept { return mPitchStart + (mPitchEnd - mPitchStart) / 2.0f; }


	void set(i64_t posStart, i64_t posEnd, r32_t pitchStart, r32_t pitchEnd) noexcept;

	void setPosStart(i64_t posStart) noexcept { mPosEnd = posStart; }
	void setPosEnd(i64_t posEnd) noexcept { mPosEnd = posEnd; }
	void setPitchStart(r32_t pitchStart) noexcept { mPitchStart = pitchStart; }
	void setPitchEnd(r32_t pitchEnd) noexcept { mPitchEnd = pitchEnd; }

	
	void scrollRight() noexcept;
	void scrollLeft() noexcept;
	void scrollUp() noexcept;
	void scrollDown() noexcept;
	void scroll(i64_t x, r32_t y) noexcept;
	void zoomIn() noexcept;
	void zoomInPos() noexcept;
	void zoomInPitch() noexcept;
	void zoomOut() noexcept;
	void zoomOutPos() noexcept;
	void zoomOutPitch() noexcept;

	i32_t firstVisibleBar(r64_t barLength) const noexcept;
	i32_t lastVisibleBar(r64_t barLength) const noexcept;
	i32_t firstVisibleBeat(r64_t beatLength) const noexcept;
	i32_t lastVisibleBeat(r64_t beatLength) const noexcept;
	
	void zoomPos(GrMusicSegmentViewport *prevViewport, i64_t pivotPos, r64_t zoomX) noexcept;
	void zoomPitch(GrMusicSegmentViewport *prevViewport, r64_t pivotPitch, r64_t zoomFactor) noexcept;
};



#endif  /* __GrMusicSegmentViewport_h__ */
