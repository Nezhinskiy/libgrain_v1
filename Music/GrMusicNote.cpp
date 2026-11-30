//
//  GrMusicNote.mm
//  GrLib
//
//  Created by Roald Christesen on 27.03.14.
//

#include "GrMusicNote.h"
#include "GrAudio.h"
#include "GrMusicSegment.h"
#include "GrFile.h"



/*
 *	GrMusicNoteMemPool
 *
 ********************************************************************************/


GrMusicNoteMemPool::GrMusicNoteMemPool(u32_t size) noexcept : GrMemFixedSizePool() {

	createPool(sizeof(GrMusicNote), size);
}



GrMusicNoteMemPool::~GrMusicNoteMemPool() noexcept {
}



GrMusicNote *GrMusicNoteMemPool::allocNote() noexcept {
	
	void *addr = alloc();
	return !addr ? nullptr : new (addr)GrMusicNote();
}



/*
 *	GrMusicNote
 *
 ********************************************************************************/


GrMusicNote::GrMusicNote() noexcept {
	
	reset();
}



void GrMusicNote::reset() noexcept {

	mLayer = 0;
	mStringIndex = 0;

	mPos = 0L;
	mLength = GR_NOTE_LENGTH_QUARTER;
	
	mFreq = 440.0f;
	mVelocity = 0.8f;
	mStringIndex = 0;

	mLocation.set(0.0f, 5.0f, 0.0f);	// Center/front


	Gr::clear(mVariables, VARIABLE_COUNT);
	
	mVariables[VARIABLE_RANDOM_VELOCITY] = 0.0f;
	mVariables[VARIABLE_RANDOM_PITCH] = 0.0f;
	mVariables[VARIABLE_RANDOM_OCCURRENCE] = 1.0f;
	mVariables[VARIABLE_RANDOM_DELAY] = 0.0f;
	
	mFlags = 0x0;
	mConnectionCount = 0;
	
	mSegment = nullptr;
	mFollowing = nullptr;
	mPrev = nullptr;
	mNext = nullptr;
	mRemembered = nullptr;
	
    mUid = -1;				// Undefined
    mUidFollowing = -1;
}



void GrMusicNote::remember() noexcept {
	
	if (!mRemembered) {		// Allready remembered?
		mRemembered = mSegment->getNotePool()->allocNote();
		if (!mRemembered) {
			// TODO: Error, no more memory
			return;
		}
	}

	*mRemembered = *this;
	mRemembered->mFollowing = nullptr;
	mRemembered->mPrev = nullptr;
	mRemembered->mNext = nullptr;
	mRemembered->mRemembered = nullptr;
}



void GrMusicNote::set(i32_t layer, i64_t pos, i64_t length, r32_t freq, r32_t velocity) noexcept {

	setLayer(layer);
	setPos(pos);
	setLength(length);
	setFreq(freq);
	setVelocity(velocity);
}



void GrMusicNote::snapPos(i32_t beatUnit, i32_t beatCount, i32_t beatDivision) noexcept {

	mPos = GrMusicSegment::snapPos(mPos, beatUnit, beatCount, beatDivision);
}



r32_t GrMusicNote::pitch() const noexcept {

	return GrAudio::pitchFromFreq(mFreq);
}



void GrMusicNote::setPitch(r32_t pitch) noexcept {

	mFreq = GrAudio::freqFromPitch(pitch);
    if (mFreq < 0.000000001f) {
        mFreq = 0.000000001f;
    }
}



void GrMusicNote::stepPitch(r32_t pitch) noexcept {
	
	mFreq = GrAudio::freqFromPitch(GrAudio::pitchFromFreq(mFreq) + pitch);
    if (mFreq < 0.000000001f) {
        mFreq = 0.000000001f;
    }
}



void GrMusicNote::setLengthByPos(i64_t pos) noexcept {
    
    mLength = pos - mPos;
    if (mLength < GR_NOTE_LENGTH_MIN) {
        mLength = GR_NOTE_LENGTH_MIN;
    }
}



void GrMusicNote::snapPitch() noexcept {

	mFreq = GrAudio::freqFromPitch(std::round(pitch()));
}



/*
 *	Helpers
 *
 ********************************************************************************/


const GrMusicNote *GrMusicNote::lastFollowingNote() const noexcept {
	
	const GrMusicNote *lastNote = this;
	GrMusicNote *followingNote = mFollowing;
	while (followingNote) {
		lastNote = followingNote;
		followingNote = followingNote->mFollowing;
	}
	
	return lastNote;
}



void GrMusicNote::pitchString(i32_t strSize, char *outStr) const noexcept {

	GrAudio::getPitchString(pitch(), false, strSize, outStr);
}



r32_t GrMusicNote::tuningAsCent() const noexcept {
	
	r32_t pitch = GrAudio::pitchFromFreq(mFreq);
	i32_t iPitch = (i32_t)std::roundf(pitch);
	r32_t referenceFreq = GrAudio::freqFromPitch(iPitch);
	
	return GrAudio::freqIntervalAsCent(mFreq, referenceFreq);
}



void GrMusicNote::writeToDataFile(GrFile *file) const noexcept {

	if (!file)
		return;
    // TODO:!!!!
/*
 file->writeValueInt32("ID", mUid);
 file->writeValueInt32("Following", mUidFollowing);
 file->writeValueInt64("Pos", mPos);
 file->writeValueInt64("Len", mLength);
 file->writeValueReal64("Vel", mVelocity);
 file->writeValueReal32Hex("Freq", mFreq);
 file->writeValueInt32("GeneratorID", mStringIndex);	// TODO: XXXXX rename string -> generator


 file->writeValueVec3Hex("Loc", mLocation);
*/
/* XXXXX
	for (i32_t i = 0; i < VARIABLE_COUNT; i++) {
 file->writeTextReal32Hex(ivVariables[i], (i == VARIABLE_COUNT - 1) ? 0 : ',');
	}
*/
    file->writeNewLine();
}



bool GrMusicNote::readFromDataFile(GrFile *file, i16_t *propertyIDTable, i32_t propertyCount) noexcept {
    // TODO:!!!!
/* XXXXX
	if (!file || !propertyIDTable)
		return false;

	for (i32_t i = 0; i < propertyCount; i++) {

		switch (propertyIDTable[i]) {
			case PROPERTY_UID:							file->nextInt32(ivUID); break;
			case PROPERTY_UID_FOLLOWING:				file->nextInt32(ivUIDFollowing); break;
			case PROPERTY_POS:							file->nextInt64(ivPos); break;
			case PROPERTY_LENGTH:						file->nextInt64(ivLength); break;
			case PROPERTY_VELOCITY:						file->nextReal32(ivVelocity); break;
			case PROPERTY_FREQ:							file->nextReal32(ivFreq); break;
			case PROPERTY_STRING_INDEX:					file->nextUInt8(ivStringIndex); break;
			case PROPERTY_VIBRATO_DELAY:				file->nextReal32(ivVibratoDelay); break;
			case PROPERTY_VIBRATO_ATTACK:				file->nextReal32(ivVibratoFadeIn); break;
			case PROPERTY_VIBRATO_LEVEL:				file->nextReal32(ivVibratoLevel); break;
			case PROPERTY_VIBRATO_FREQ:					file->nextReal32(ivVibratoFreq); break;
			case PROPERTY_AUDIO_POS:					file->nextInt32(ivSpatialPos.ivX);
 file->nextInt32(ivSpatialPos.ivY);
 file->nextInt32(ivSpatialPos.ivZ);
														break;
			case PROPERTY_VARIABLE_A:					file->nextReal32(ivVariables[VARIABLE_A]); break;
			case PROPERTY_VARIABLE_B:					file->nextReal32(ivVariables[VARIABLE_B]); break;
			case PROPERTY_VARIABLE_C:					file->nextReal32(ivVariables[VARIABLE_C]); break;
			case PROPERTY_VARIABLE_D:					file->nextReal32(ivVariables[VARIABLE_D]); break;
			case PROPERTY_VARIABLE_RANDOM_VELOCITY:		file->nextReal32(ivVariables[VARIABLE_RANDOM_VELOCITY]); break;
			case PROPERTY_VARIABLE_RANDOM_PITCH:		file->nextReal32(ivVariables[VARIABLE_RANDOM_PITCH]); break;
			case PROPERTY_VARIABLE_RANDOM_OCCURRENCE:	file->nextReal32(ivVariables[VARIABLE_RANDOM_OCCURRENCE]); break;
		}
	}
*/
	return true;
}
