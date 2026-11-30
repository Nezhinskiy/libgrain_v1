//
//  GrAudioSampleMap.h
//	grainlib
//
//  Created by Roald Christesen on 06.04.16.
//

#ifndef __GrAudioSampleMap_h__
#define __GrAudioSampleMap_h__

#include "GrRefOb.h"
#include "GrString.h"
#include "GrArray.h"
#include "GrRefList.h"
#include "GrVec2.h"
#include "GrRect.h"
#include "GrFlags.h"
#include "GrAudio.h"



class GrSignal;
class GrAudioSampleSound;



/*
 *	GrAudioSampleItem
 *
 *	An item in a sample map.
 *
 ********************************************************************************/

class GrAudioSampleItem {
	
	friend class GrAudioSampleMap;
	friend class GrAudioSampleMapView;
	
public:
	enum {
		FLAG_SELECTED = 0x1 << 0,
		FLAG_HIGHLIGHTED = 0x1 << 1,
		FLAG_TEMP_SELECTED = 0x1 << 2,
		FLAG_ONE_SHOT = 0x1 << 3,
		FLAG_FIXED_PITCH = 0x1 << 4,
		FLAG_REVERSE = 0x1 << 5,

		MAX_SOUNDS = 16
	};

protected:
	u8_t mGroupIndex = 0;					// Used for articulation etc.
	u8_t mPitch = GrAudio::PITCH_C4;		// Pitch, must be greater than 0
	u8_t mLoPitch = GrAudio::PITCH_C4;
	u8_t mHiPitch = GrAudio::PITCH_C4;
	u8_t mLoVelocity = 0;
	u8_t mHiVelocity = 127;

	GrVec2f mSpatialPos = { 0.0f, 1.0f };

	GrFlags mFlags;
    GrRefList mSounds;			// One or more sounds (Round Robin)

	i32_t mSoundCount = 0;
	i32_t mRoundRobinSoundIndex = 0;
	i32_t mAddSoundErrCount = 0;

	
public:
	GrAudioSampleItem(i32_t groupIndex, i32_t pitch, i32_t loPitch, i32_t hiPitch, i32_t loVelocity, i32_t hiVelocity) noexcept;
	~GrAudioSampleItem() noexcept;
	
	
	bool hit(i32_t pitch, i8_t velocity) const noexcept;
	
	// Flags
	
	bool isSelected() const noexcept { return mFlags.hasFlag(FLAG_SELECTED | FLAG_TEMP_SELECTED); }
	void select() noexcept { mFlags.setFlags(FLAG_SELECTED); }
	void deselect() noexcept { mFlags.removeFlags(FLAG_SELECTED); }
	void toggleSelect() noexcept { mFlags.toggleFlags(FLAG_SELECTED); }
	void setSelected(bool flag) noexcept { flag ? select() : deselect(); }
		
	bool isHighlighted() const noexcept { return mFlags.hasFlag(FLAG_HIGHLIGHTED); }
	void highlight() noexcept { mFlags.setFlags(FLAG_HIGHLIGHTED); }
	void dehighlight() noexcept { mFlags.removeFlags(FLAG_HIGHLIGHTED); }
	void setHighlighted(bool flag) noexcept { flag ? highlight() : dehighlight(); }
			
	bool isTempSelected() const noexcept { return mFlags.hasFlag(FLAG_TEMP_SELECTED); }
	void tempSelect() noexcept { mFlags.setFlags(FLAG_TEMP_SELECTED); }
	void tempDeselect() noexcept { mFlags.removeFlags(FLAG_TEMP_SELECTED); }
	void setTempSelected(bool flag) noexcept { flag ? tempSelect() : tempDeselect(); }
		

	//
		
	i32_t getPitchSpan() const noexcept { return mHiPitch - mLoPitch + 1; }
	i32_t getVelocitySpan() const noexcept { return mHiVelocity - mLoVelocity + 1; }

		
	//

	bool move(i32_t pitch, i32_t velocity) noexcept;

	bool setPitch(i32_t value) noexcept;
	bool setLoPitch(i32_t value) noexcept;
	bool setHiPitch(i32_t value) noexcept;
	bool setLoVelocity(i32_t value) noexcept;
	bool setHiVelocity(i32_t value) noexcept;

		
	//

	bool intersect(const GrAudioSampleItem *item, GrRectd &outRect) const noexcept;

	//
		
	gr_err_t addSound(i32_t pitch, r32_t tune, const GrString &dirPath, const GrString &fileName) noexcept;
	gr_err_t addSound(i32_t pitch, r32_t tune, const GrString &filePath) noexcept;
	i32_t getSoundCount() const noexcept { return mSoundCount; }
	GrAudioSampleSound *getSound() noexcept;
	GrAudioSampleSound *getSound(i32_t index) const noexcept;

	static bool _removeSelectedCallback(void *ref, void *refCon) noexcept;
};



class GrAudioSampleMapCell {

	friend class GrAudioSampleMapView;

protected:
	GrAudioSampleItem *mItem = nullptr;

public:
	GrAudioSampleMapCell() noexcept {}
	
	void init() noexcept { mItem = nullptr; }
	void setItem(GrAudioSampleItem *item) noexcept { mItem = item; }
	GrAudioSampleSound *getSound() const noexcept { return mItem ? mItem->getSound() : nullptr; }
};

		
		
class GrAudioSampleMap : public GrRefOb {

public:

	enum {
		PITCH_FIRST = 0,
		PITCH_LAST = 127,
		PITCH_COUNT = 128,
		VELOCITY_FIRST = 0,
		VELOCITY_LAST = 127,
		VELOCITY_COUNT = 128,
		GROUP_COUNT = 8,
		CELLS_PER_GROUP = PITCH_COUNT * VELOCITY_COUNT,
		CELL_COUNT = CELLS_PER_GROUP * GROUP_COUNT,
	};

	enum {
		ERR_UNABLE_TO_ADD_ITEM = Gr::ERR_SPECIFIC,
		ERR_NO_ITEM_ARRAY,
		ERR_PARAM_OUT_OF_RANGE
	};
	

protected:
    GrRefList mItems;
	GrAudioSampleMapCell *mCells = nullptr;
	bool mMustUpdateCells = false;
	
	
public:
	GrAudioSampleMap() noexcept;
	~GrAudioSampleMap() noexcept;

	virtual const char *className() const noexcept override { return "GrAudioSampleMap"; }


	GrAudioSampleItem *addItem(i32_t groupIndex, i32_t pitch, i32_t loPitch, i32_t hiPitch, i32_t loVelocity, i32_t hiVelocity) noexcept;
	GrAudioSampleItem *addItem(i32_t groupIndex, i32_t pitch, i32_t velocity) noexcept;
	
	i32_t removeSelectedItems(i32_t groupIndex) noexcept;
	
	void fillItemPitch(GrAudioSampleItem *item) noexcept;
	void fillItemVelocity(GrAudioSampleItem *item) noexcept;
	

	void mustUpdateCells() noexcept { mMustUpdateCells = true; }
	bool updateCells() noexcept;

	static bool isGroupIndex(i32_t groupIndex) noexcept { return groupIndex >= 0 && groupIndex < GROUP_COUNT; }
	static bool isPitch(i32_t pitch) noexcept { return  pitch >= PITCH_FIRST && pitch <= PITCH_LAST; }
	static bool isVelocity(i32_t velocity) noexcept { return velocity >= VELOCITY_FIRST && velocity <= VELOCITY_LAST; }


	i32_t getItemCount() const noexcept { return (i32_t)mItems.length(); }
	GrAudioSampleItem *getItem(i32_t index) const noexcept;
	GrAudioSampleSound *getSound(i32_t groupIndex, r32_t pitch, r32_t velocity) noexcept;

	void selectItems(i32_t groupIndex, bool flag) noexcept;
	void deselectAllItems() noexcept;
	void fixTempSelect() noexcept;
	void moveItems(u32_t groupIndex, i32_t pitch, i32_t velocity, bool selectedOnly) noexcept;
	
	GrAudioSampleMapCell *getCell(i32_t groupIndex, i32_t pitch, i32_t velocity) noexcept;
	GrAudioSampleMapCell *getFirstCellOfGroup(i32_t groupIndex) noexcept;
	void initCell(i32_t groupIndex, i32_t pitch, i32_t velocity) noexcept;
	void initAllCells() noexcept;
	void addItemToCells(GrAudioSampleItem *item) noexcept;
};



#endif  /* __GrAudioSampleMap_h__ */
