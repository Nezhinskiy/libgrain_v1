//
//  GrMusicEvent.h
//  GrLib
//
//  Created by Roald Christesen on 12.05.15.
//

#ifndef __GrMusicEvent_h__
#define __GrMusicEvent_h__

#include "Gr.h"
#include "GrVec2.h"
#include "GrRect.h"
#include "GrMemFixedSizePool.h"



class GrMusicEvent;
class GrMusicSegment;
class GrFile;



class GrMusicEventRect : public GrRectd {

public:
	bool mVisible = false;
	GrVec2d mPosHandle;
	GrVec2d mLengthHandle;

public:
	GrMusicEventRect() noexcept;
	
};



class GrMusicEventMemPool : public GrMemFixedSizePool {

public:
	GrMusicEventMemPool(u32_t size) noexcept;
	~GrMusicEventMemPool() noexcept;
	
	GrMusicEvent *allocateEvent() noexcept;
};



class GrMusicEvent {

public:
	enum class EventType : i16_t {
		Undefined = 0,
		SustainPedal
	};
	
	enum {
		FLAG_SELECTED = 0x1 << 0
	};

	enum {
		PROPERTY_UNKNOWN = -1,
		
		PROPERTY_POS = 0,
		PROPERTY_LENGTH,
		PROPERTY_TYPE,
		PROPERTY_VALUE,
		
		PROPERTY_COUNT
	};
	
	

	
public:
	u8_t mLayer = 0;			// 0 - 15
	
	// Position and length

	i64_t mPos = 0;
	i64_t mLength = 1;


	// Properties
	
	EventType mEventType = EventType::Undefined;
	r32_t mValue = 0.0f;


	// State

	u16_t mFlags = 0x0;

	
	//

	GrMusicSegment *mSegment = nullptr;

	GrMusicEvent *mPrev = nullptr;
	GrMusicEvent *mNext = nullptr;
	
	GrMusicEvent *mRemembered = nullptr;		// When event is beeing edited, then 'remembered' points to an event which contains the original event before editing

	
public:
	GrMusicEvent() noexcept;
	

	void reset() noexcept;
	void remember() noexcept;


	// Get

	i64_t getPos() const noexcept { return mPos; }
	i64_t getLength() const noexcept { return mLength; }
	i64_t getEndPos() const noexcept { return mPos + mLength; }
	
	bool isSelected() const noexcept { return mFlags & FLAG_SELECTED; }

	
	// Set
	
	void set(i16_t layer, i64_t pos, i64_t length, r32_t value) noexcept;
	void setPos(i64_t pos) noexcept { mPos = pos; }
	void stepPos(i64_t step) noexcept { mPos += step; }
	void setLengthByPos(i64_t pos) noexcept;

	void select() { mFlags |= FLAG_SELECTED; }
	void deselect() noexcept { mFlags &= ~FLAG_SELECTED; }
	void toggleSelection() noexcept { mFlags ^= FLAG_SELECTED; }
	void setSelected(bool flag) noexcept { flag ? mFlags |= FLAG_SELECTED : mFlags &= ~FLAG_SELECTED; }


	// Data file

	void writeToDataFile(GrFile *file) const noexcept;
	bool readFromDataFile(GrFile *file, i16_t *propertyIDTable, i32_t propertyCount) noexcept;
};



#endif  /* __GrMusicEvent_h__ */
