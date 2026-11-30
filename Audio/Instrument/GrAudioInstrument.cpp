//
//  GrAudioInstrument.cpp
//  GrLib
//
//  Created by Roald Christesen on 26.03.14.
//

#include "GrAudioInstrument.h"
#include "GrAudio.h"
#include "GrAudioTuning.h"
#include "GrMusicRenderNote.h"
#include "GrMusicNote.h"
#include "GrSignal.h"
#include "GrPartials.h"
#include "GrBezier.h"



GrAudioInstrument::GrAudioInstrument(i32_t sampleRate) noexcept : GrRefOb() {

	mSampleRate = sampleRate;
}



GrAudioInstrument::~GrAudioInstrument() noexcept {

	GR_RELEASE(mTuning);
}



const char *GrAudioInstrument::getPolyModeName() const noexcept {
	
	static const char *names[] = { "Full", "Piano", "Mono last note" };
	
	return mPolyMode >= 0 && mPolyMode < PolyMode::Count ? names[mPolyMode] : "";
}



void GrAudioInstrument::tunePitch(r32_t &pitch) const noexcept {
	
	if (mTuning) {
		pitch = mTuning->getTunedPitch(pitch);
	}
}



void GrAudioInstrument::tuneJustIntonationOctave() noexcept {
	
	if (!mTuning) {
		mTuning = new GrAudioTuning();	// TODO:!!!!! Count error, if it orrcurs
	}
	
	if (mTuning)
		mTuning->justIntonationOctave();
}



gr_err_t GrAudioInstrument::render(const GrMusicRenderNote *renderNote, i32_t &outSampleCount) noexcept {

	if (!renderNote)
		return Gr::ERR_NULL_DATA;
	
	mRenderBuffer = renderNote->getRenderBuffer();
	if (!mRenderBuffer)
		return ERR_NO_RENDER_BUFFER;
	
	mSampleRate = mRenderBuffer->sampleRate();

	return Gr::SUCCESS;
}


