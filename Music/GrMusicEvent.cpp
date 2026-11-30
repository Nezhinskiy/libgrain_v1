//
//  GrMusicEvent.cpp
//  GrLib
//
//  Created by Roald Christesen on 12.05.14.
//

#include "GrMusicEvent.h"
#include "GrAudio.h"
#include "GrMusicSegment.h"
#include "GrFile.h"



/*
 *	GrMusicEventRect
 *
 ********************************************************************************/


GrMusicEventRect::GrMusicEventRect() noexcept : GrRect() {

}



/*
 *	GrMusicEventMemPool
 *
 ********************************************************************************/


GrMusicEventMemPool::GrMusicEventMemPool(u32_t size) noexcept : GrMemFixedSizePool() {

	createPool(sizeof(GrMusicEvent), size);
}



GrMusicEventMemPool::~GrMusicEventMemPool() noexcept {

	destroyPool();
}



GrMusicEvent *GrMusicEventMemPool::allocateEvent() noexcept {

	void *addr = alloc();
	return !addr ? nullptr : new (addr)GrMusicEvent();
}



/*
 *	GrMusicEvent
 *
 ********************************************************************************/


GrMusicEvent::GrMusicEvent() noexcept {
	
	reset();
}



void GrMusicEvent::reset() noexcept {

	mLayer = 0;

	mPos = 0;
	mLength = 1;
	
	mEventType = EventType::Undefined;
	mValue = 0.0f;
	
	mFlags = 0x0;
	
	mSegment = nullptr;
	mPrev = nullptr;
	mNext = nullptr;
	mRemembered = nullptr;
}



void GrMusicEvent::remember() noexcept {
	
	if (!mRemembered) {		// Allready remembered?
		mRemembered = mSegment->getEventPool()->allocateEvent();
		if (!mRemembered) {
			// TODO: Error, no more memory
			return;
		}
	}
	
	mRemembered->mLayer = mLayer;
	mRemembered->mPos = mPos;
	mRemembered->mLength = mLength;
	mRemembered->mValue = mValue;
	
	mRemembered->mFlags = mFlags;
	
	mRemembered->mSegment = mSegment;
	
	// TODO: ...... other values to remember
	
	mRemembered->mPrev = nullptr;
	mRemembered->mNext = nullptr;
	mRemembered->mRemembered = nullptr;
}



/*
 *	Set
 *
 ********************************************************************************/


void GrMusicEvent::set(i16_t layer, i64_t pos, i64_t length, r32_t value) noexcept {

	mLayer = layer;
	mPos = pos;
	mLength = length;
	mValue = value;
}



/*
 *	Data file
 *
 ********************************************************************************/


void GrMusicEvent::writeToDataFile(GrFile *file) const noexcept {

	if (file) {
//		file->writeTextInt64(mPos, ',');
//		file->writeTextInt64(mLength, ',');
//		file->writeTextInt32((i32_t)mEventType, ',');
//		file->writeTextReal32(mValue, 4, '\n');
	}
}



bool GrMusicEvent::readFromDataFile(GrFile *file, i16_t *propertyIDTable, i32_t propertyCount) noexcept {
/* XXXXXX
	if (!file || !propertyIDTable)
		return false;

 mEventType = EventType::SustainPedal;
	for (i32_t i = 0; i < propertyCount; i++) {
		switch (propertyIDTable[i]) {
			case PROPERTY_POS:		file->nextInt64(mPos); break;
			case PROPERTY_LENGTH:	file->nextInt64(mLength); break;
			case PROPERTY_TYPE:		file->nextInt16((i16_t &)mEventType); break;
			case PROPERTY_VALUE:	file->nextReal32(mValue); break;
		}
	}
*/
	return true;
}



