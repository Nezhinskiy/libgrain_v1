//
//  GrMusicSegmentViewport.cpp
//  GrLib
//
//  Created by Roald Christesen on 27.03.14.
//

#include "GrMusicSegmentViewport.h"
#include "GrMusicSegmentView.h"
#include "GrAudio.h"
#include "GrRect.h"
#include "GrApp.h"
#include "GrMusicNote.h"
#include "GrMusicEvent.h"



GrMusicSegmentViewport::GrMusicSegmentViewport() noexcept {
}



GrMusicSegmentViewport::GrMusicSegmentViewport(i64_t posStart, i64_t posEnd, r32_t pitchStart, r32_t pitchEnd) noexcept {

	set(posStart, posEnd, pitchStart, pitchEnd);
}



void GrMusicSegmentViewport::set(i64_t posStart, i64_t posEnd, r32_t pitchStart, r32_t pitchEnd) noexcept {
	
	mPosStart = posStart;
	mPosEnd = posEnd;
	mPitchStart = pitchStart;
	mPitchEnd = pitchEnd;
}



void GrMusicSegmentViewport::scrollRight() noexcept {
	
	i64_t step = getPosRange() / 2;
	mPosStart += step;
	mPosEnd += step;
}



void GrMusicSegmentViewport::scrollLeft() noexcept {
	
	i64_t step = getPosRange() / 2;
	mPosStart -= step;
	mPosEnd -= step;
}



void GrMusicSegmentViewport::scrollUp() noexcept {
	
	r32_t range = getPitchRange();
	mPitchStart += range / 2;
	mPitchEnd += range / 2;
}



void GrMusicSegmentViewport::scrollDown() noexcept {
	
	r32_t range = getPitchRange();
	mPitchStart -= range / 2;
	mPitchEnd -= range / 2;
}



void GrMusicSegmentViewport::scroll(i64_t x, r32_t y) noexcept {
	
	mPosStart -= x;
	mPosEnd -= x;
	mPitchStart += y;
	mPitchEnd += y;
}



void GrMusicSegmentViewport::zoomIn() noexcept {
	
	zoomInPos();
	zoomInPitch();
}



void GrMusicSegmentViewport::zoomInPos() noexcept {
	
	i64_t posRange = getPosRange();
	if (posRange < GR_NOTE_LENGTH_MIN)
		posRange = GR_NOTE_LENGTH_MIN;
	i64_t posCenter = getPosCenter();
	mPosEnd = posCenter + posRange / 4;
	mPosStart = posCenter - posRange / 4;
}



void GrMusicSegmentViewport::zoomInPitch() noexcept {
	
	r32_t pitchRange = getPitchRange();
	if (pitchRange < 0.25)
		pitchRange = 0.25;
	r32_t pitchCenter = getPitchCenter();
	mPitchEnd = pitchCenter + pitchRange / 4.0f;
	mPitchStart = pitchCenter - pitchRange / 4.0f;
}



void GrMusicSegmentViewport::zoomOut() noexcept {
	
	zoomOutPos();
	zoomOutPitch();
}



void GrMusicSegmentViewport::zoomOutPos() noexcept {
	
	i64_t posRange = getPosRange();
	if (posRange > GR_NOTE_LENGTH_WHOLE * 1000)
		posRange = GR_NOTE_LENGTH_WHOLE * 1000;
	i64_t posCenter = getPosCenter();
	mPosEnd = posCenter + posRange;
	mPosStart = posCenter - posRange;
}



void GrMusicSegmentViewport::zoomOutPitch() noexcept {
	
	r32_t pitchRange = getPitchRange();
	r32_t pitchCenter = getPitchCenter();
	mPitchEnd = pitchCenter + pitchRange;
	mPitchStart = pitchCenter - pitchRange;
}



i32_t GrMusicSegmentViewport::firstVisibleBar(r64_t barLength) const noexcept {
	
	if (mPosStart < 0)
		return (i32_t)((r64_t)mPosStart / barLength) - 1;
	else
		return (i32_t)((r64_t)mPosStart / barLength);
}



i32_t GrMusicSegmentViewport::lastVisibleBar(r64_t barLength) const noexcept {
	
	if (mPosStart < 0)
		return (i32_t)((r64_t)mPosEnd / barLength);
	else
		return (i32_t)((r64_t)mPosEnd / barLength) + 1;
}



i32_t GrMusicSegmentViewport::firstVisibleBeat(r64_t beatLength) const noexcept {
	
	if (mPosStart < 0)
		return (i32_t)((r64_t)mPosStart / beatLength) - 1;
	else
		return (i32_t)((r64_t)mPosStart / beatLength);
}



i32_t GrMusicSegmentViewport::lastVisibleBeat(r64_t beatLength) const noexcept {
	
	if (mPosStart < 0)
		return (i32_t)((r64_t)mPosEnd / beatLength);
	else
		return (i32_t)((r64_t)mPosEnd / beatLength) + 1;
}



void GrMusicSegmentViewport::zoomPos(GrMusicSegmentViewport *prevViewport, i64_t pivotPos, r64_t zoomFactor) noexcept {
	
	i64_t newPosStart = (i64_t)(pivotPos + (prevViewport->mPosStart - pivotPos) * zoomFactor);
	i64_t newPosEnd = (i64_t)(pivotPos + (prevViewport->mPosEnd - pivotPos) * zoomFactor);

	if (newPosEnd - newPosStart > 1000) {
		mPosStart = newPosStart;
		mPosEnd = newPosEnd;
	}
}



void GrMusicSegmentViewport::zoomPitch(GrMusicSegmentViewport *prevViewport, r64_t pivotPitch, r64_t zoomFactor) noexcept {
	
	r32_t newPitchStart = (r32_t)(pivotPitch + (prevViewport->mPitchStart - pivotPitch) * zoomFactor);
	r32_t newPitchEnd = (r32_t)(pivotPitch + (prevViewport->mPitchEnd - pivotPitch) * zoomFactor);

	if (newPitchEnd - newPitchStart > 1.0f) {
		mPitchStart = newPitchStart;
		mPitchEnd = newPitchEnd;
	}
}

