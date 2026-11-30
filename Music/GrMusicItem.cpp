//
//  GrMusicItem.cpp
//  GrLib
//
//  Created by Roald Christesen on 18.07.15.
//

#include "GrMusicItem.h"
#include "GrMusicScoreView.h"



GrMusicItem::GrMusicItem(i32_t trackIndex, r64_t pos, r64_t length) noexcept {

	mTrackIndex = trackIndex;
	mPos = pos;
	mLength = length;

	mColor.setInvalid();
}



GrMusicItem::~GrMusicItem() noexcept {
}



void GrMusicItem::remember() noexcept {

	mRememberedTrackIndex = mTrackIndex;
	mRememberedPos = mPos;
}



bool GrMusicItem::hit(const GrVec2d &pos) const noexcept {

	return mVisibleRect.hit(pos);
}



bool GrMusicItem::hit(const GrRectd &rect) const noexcept {
	
	return mVisibleRect.hit(rect);
}



GrMusicScoreHitDetail GrMusicItem::hitDetail(GrVec2d &pos, GrMusicScoreView *scoreView) noexcept {

	if (scoreView && mViewRect.mWidth > 2) {

		r64_t w = Gr::clampReal64(mViewRect.mWidth / 2, 1, 10);
		
		GrRectd headRect(mViewRect.mX, mViewRect.mY, w, mViewRect.mHeight);
		if (headRect.hit(pos))
			return GrMusicScoreHitDetail::Head;

		GrRectd tailRect(mViewRect.mX + mViewRect.mWidth - w, mViewRect.mY, w, mViewRect.mHeight);
		if (tailRect.hit(pos))
			return GrMusicScoreHitDetail::Tail;
	}

	return GrMusicScoreHitDetail::Nothing;
}



