//
//  GrMusicPart.cpp
//  GrLib
//
//  Created by Roald Christesen on 18.07.15.
//

#include "GrMusicPart.h"
#include "GrMusicSegment.h"
#include "GrMusicScore.h"
#include "GrMusicTrack.h"
#include "GrMusicScoreView.h"
#include "GrAudioInstrument.h"



GrMusicPart::GrMusicPart(i32_t trackIndex, r64_t pos, r32_t length) noexcept : GrMusicItem(trackIndex, pos, length) {
}



GrMusicPart::~GrMusicPart() noexcept {

	GR_RELEASE(mSegment);
}



r32_t GrMusicPart::getLoopViewX(GrMusicScoreView *scoreView) const noexcept {
	
	if (scoreView) {
		return scoreView->posToViewX(mPos + mLoopPos);
	}
	
	return 0;
}



i32_t GrMusicPart::getNoteCount() const noexcept {
	
	i32_t n = 0;
	if (mSegment) {
		n = mSegment->getRenderNoteCount();
	}
	
	return n;
}


bool GrMusicPart::isOnUnmutedTrack() const noexcept {

	if (mScore) {
		GrMusicTrack *track = mScore->trackAtIndex(mTrackIndex);
		if (track) {
			return !track->isMuted();
		}
	}
	return false;
}



i32_t GrMusicPart::getRenderNoteCount() const noexcept {

	i32_t n = 0;

	if (isOnUnmutedTrack()) {
		GrMusicSegment *segment = getSegment();
		if (segment) {
			n = segment->getRenderNoteCount();
		}
	}

	return n;
}



void GrMusicPart::setSegment(GrMusicSegment *segment) noexcept {

	mSegment = segment;
}



GrMusicScoreHitDetail GrMusicPart::hitDetail(GrVec2d &pos, GrMusicScoreView *scoreView) noexcept {

	if (scoreView) {
		
		if (pos.mY < mViewRect.mY + mViewRect.mHeight / 3)
			return GrMusicScoreHitDetail::Nothing;
		
		bool hasLoop = mLoopPos > 0.0;
		
		r32_t handleWidth = Gr::clampReal32(mViewRect.mWidth / 2, 1, MAX_HANDLE_WIDTH);

		GrRectd headRect = mViewRect;
		headRect.mWidth = handleWidth;
		if (headRect.hit(pos))
			return GrMusicScoreHitDetail::Head;

		
		GrRectd tailRect = mViewRect;
		tailRect.mX += mViewRect.mWidth - handleWidth;
		tailRect.mWidth = handleWidth;
		if (tailRect.hit(pos)) {

			if (pos.mY > mViewRect.mY + mViewRect.mHeight * 2 / 3)
				return GrMusicScoreHitDetail::PartNewLoop;
			return GrMusicScoreHitDetail::Tail;
		}

		if (hasLoop) {
			GrRectd loopRect = mViewRect;
			loopRect.mX = getLoopViewX(scoreView) - MAX_HANDLE_WIDTH / 2;
			loopRect.mWidth = MAX_HANDLE_WIDTH;
			if (loopRect.hit(pos))
				return GrMusicScoreHitDetail::PartLoop;
		}
	}

	return GrMusicScoreHitDetail::Nothing;
}



void GrMusicPart::remember() noexcept {

	mRememberedLoopPos = mLoopPos;
	GrMusicItem::remember();
}



bool GrMusicPart::mustRender(const GrAudioInstrument *instrument) noexcept {
	
	if (isMuted())
		return false;

	if (!mSegment)
		return false;

	if (!instrument)
		return false;

	if (mRenderState.mEditVersion != mEditVersion ||
		mRenderState.mSegmentUID != mSegment->getUid() ||
		mRenderState.mSegmentEditVersion != mSegment->getEditVersion() ||
		mRenderState.mSegmentLayerRenderMask != mSegment->getLayerRenderMask() ||
		mRenderState.mInstrumentUID != instrument->getUid() ||
		mRenderState.mInstrumentEditVersion != instrument->getEditVersion()) {
		return true;
	}
	
	return true;
}



void GrMusicPart::renderDone() noexcept {
	
	mRenderState.mEditVersion = mEditVersion;
	
	if (mSegment) {
		mRenderState.mSegmentUID = mSegment->getUid();
		mRenderState.mSegmentEditVersion = mSegment->getEditVersion();
		mRenderState.mSegmentLayerRenderMask = mSegment->getLayerRenderMask();
	}
	else {
		mRenderState.mSegmentUID = -1;
		mRenderState.mSegmentEditVersion = -1;
		mRenderState.mSegmentLayerRenderMask = 0x0;
	}
}



