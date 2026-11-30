//
//  GrMusicTrack.cpp
//  GrLib
//
//  Created by Roald Christesen on 27.03.14.
//

#include "GrMusicTrack.h"
#include "GrMusicSegment.h"
#include "GrAudioInstrument.h"



GrMusicTrack::GrMusicTrack() noexcept {

    mColor.setInvalid();
}



GrMusicTrack::~GrMusicTrack() noexcept {

	free(mName);
}



GrAudioInstrument *GrMusicTrack::getInstrument() const noexcept {
	return mInstrument;
}



void GrMusicTrack::setName(const char *name) noexcept {

	free(mName);
	mName = name ? strdup(name) : nullptr;
}



void GrMusicTrack::setInstrument(GrAudioInstrument *instrument) noexcept {
	
	if (instrument != mInstrument) {
		GR_RELEASE(mInstrument);
		GR_RETAIN(instrument);
		mInstrument = instrument;
	}
}


