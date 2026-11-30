//
//  GrAudioSampleMap.cpp
//	grainlib
//
//  Created by Roald Christesen on 06.04.16.
//

#include "GrAudioSampleMap.h"
#include "GrAudioSampleSound.h"
#include "GrFile.h"



GrAudioSampleItem::GrAudioSampleItem(i32_t groupIndex, i32_t pitch, i32_t loPitch, i32_t hiPitch, i32_t loVelocity, i32_t hiVelocity) noexcept {

	mGroupIndex = groupIndex;
	mPitch = pitch;
	mLoPitch = loPitch;
	mHiPitch = hiPitch;
	mLoVelocity = loVelocity;
	mHiVelocity = hiVelocity;
}



GrAudioSampleItem::~GrAudioSampleItem() noexcept {
	
    GrRefListIterator iter(mSounds);
	while (auto sound = (GrAudioSampleSound *)iter.next()) {
		delete sound;
	}
}



bool GrAudioSampleItem::hit(i32_t pitch, i8_t velocity) const noexcept {

	return pitch >= mLoPitch && pitch <= mHiVelocity && velocity >= mLoVelocity && velocity <= mHiVelocity;
}



bool GrAudioSampleItem::setPitch(i32_t value) noexcept {
	
	return Gr::setUInt8(mPitch, GR_IN_RANGE(value, mLoPitch, mHiPitch));
}



bool GrAudioSampleItem::setLoPitch(i32_t value) noexcept {
	
	return Gr::setUInt8(mLoPitch, GR_IN_RANGE(value, 0, mPitch));
}



bool GrAudioSampleItem::setHiPitch(i32_t value) noexcept {
	
	return Gr::setUInt8(mHiPitch, GR_IN_RANGE(value, mPitch, 127));
}



bool GrAudioSampleItem::setLoVelocity(i32_t value) noexcept {
	
	return Gr::setUInt8(mLoVelocity, GR_IN_RANGE(value, 0, mHiVelocity));
}



bool GrAudioSampleItem::setHiVelocity(i32_t value) noexcept {

	return Gr::setUInt8(mHiVelocity, GR_IN_RANGE(value, mLoVelocity, 127));
}



bool GrAudioSampleItem::intersect(const GrAudioSampleItem *item, GrRectd &outRect) const noexcept {

	bool result = false;

	if (item) {

		i32_t x1 = mLoPitch;
		i32_t x2 = mHiPitch;
		i32_t y1 = mLoVelocity;
		i32_t y2 = mHiVelocity;

		if (item->mLoPitch > x1)
			x1 = item->mLoPitch;
		if (item->mHiPitch < x2)
			x2 = item->mHiPitch;
		if (item->mLoVelocity > y1)
			y1 = item->mLoVelocity;
		if (item->mHiVelocity < y2)
			y2 = item->mHiVelocity;
						
		i32_t width = x2 - x1 + 1;
		i32_t height = y2 - y1 + 1;
						
		result = width > 0 && height > 0;
			
		outRect.mX = x1;
		outRect.mY = y1;
		outRect.mWidth = width;
		outRect.mHeight = height;
	}
	
	return result;
}



bool GrAudioSampleItem::move(i32_t pitch, i32_t velocity) noexcept {

	if (pitch != 0) {
		mPitch = Gr::clampInt32(mPitch + pitch, 0, 127);
		mLoPitch = Gr::clampInt32(mLoPitch + pitch, 0, mPitch);
		mHiPitch = Gr::clampInt32(mHiPitch + pitch, mPitch, 127);
	}

	if (velocity != 0) {
		mLoVelocity = Gr::clampInt32(mLoVelocity + velocity, 0, 126);
		mHiVelocity = Gr::clampInt32(mHiVelocity + velocity, mLoVelocity + 1, 127);
	}
	
	return pitch != 0 || velocity != 0;
}



gr_err_t GrAudioSampleItem::addSound(i32_t pitch, r32_t tune, const GrString &dirPath, const GrString &fileName) noexcept {

	gr_err_t errCode = Gr::ERR_NONE;
	
	GrAudioSampleSound *sound = nullptr;

	try {
		sound = new GrAudioSampleSound(pitch, tune, dirPath, fileName);
        Gr::exc(!sound, Gr::ERR_MEM_CANT_ALLOCATE);
			
		mSounds.addRef(sound);
		mSoundCount = (i32_t)mSounds.length();
	}
	catch (gr_err_t excValue) {
		mAddSoundErrCount++;
		errCode = excValue;
		delete sound;
	}

	return errCode;
}



gr_err_t GrAudioSampleItem::addSound(i32_t pitch, r32_t tune, const GrString &filePath) noexcept {

    GrString baseName = filePath.fileBaseName();
    GrString dirName = filePath.fileDirPath();
    
	if (baseName.isNotEmpty() && dirName.isNotEmpty()) {
		return addSound(pitch, tune, dirName, baseName);
	}

	return Gr::ERR_UNKNOWN;
}



GrAudioSampleSound *GrAudioSampleItem::getSound() noexcept {

	GrAudioSampleSound *sound = nullptr;

    i32_t index = Gr::randomInt32(mSoundCount - 1);
    if (index == mRoundRobinSoundIndex) {
        if (Gr::chance()) {
            index++;
            if (index >= mSoundCount)
                index = 0;
        }
        else {
            index--;
            if (index < 0)
                index = mSoundCount - 1;
        }
    }

    sound = (GrAudioSampleSound *)mSounds.refAtIndex(index);
    mRoundRobinSoundIndex = index;
	
	return sound;
}



GrAudioSampleSound *GrAudioSampleItem::getSound(i32_t index) const noexcept {

	return (GrAudioSampleSound *)mSounds.refAtIndex(index);
}



bool GrAudioSampleItem::_removeSelectedCallback(void *ref, void *refCon) noexcept {

	bool result = false;

	if (ref != nullptr && refCon != nullptr) {
		auto item = (GrAudioSampleItem *)ref;
		i32_t groupIndex = *((i32_t *)refCon);
		if (item->isSelected() && item->mGroupIndex == groupIndex) {
			delete item;
			result = true;
		}
	}
	
	return result;
}



GrAudioSampleMap::GrAudioSampleMap() noexcept : GrRefOb() {

    mItems.setCapacity(64);

	mCells = (GrAudioSampleMapCell *)malloc(sizeof(GrAudioSampleMapCell) * CELL_COUNT);
	initAllCells();
}



GrAudioSampleMap::~GrAudioSampleMap() noexcept{
	
    GrRefListIterator iter(mItems);
	while (auto item = (GrAudioSampleItem *)iter.next()) {
		delete item;
	}
	
	free(mCells);
}



GrAudioSampleItem *GrAudioSampleMap::addItem(i32_t groupIndex, i32_t pitch, i32_t loPitch, i32_t hiPitch, i32_t loVelocity, i32_t hiVelocity) noexcept {

	GrAudioSampleItem *item = nullptr;

	GR_CLAMP_MIN(loPitch, 0);
	GR_CLAMP_MAX(hiPitch, 127);
	GR_CLAMP_MIN(loVelocity, 0);
	GR_CLAMP_MAX(hiVelocity, 127);
	
	try {
		if (!isGroupIndex(groupIndex) ||
			loPitch > 127 || hiPitch < 0 || hiPitch < loPitch ||
			loVelocity > 127 || hiVelocity < 0 || hiVelocity < loVelocity ||
			pitch < loPitch || pitch > hiPitch)
            Gr::exc(ERR_PARAM_OUT_OF_RANGE);

		item = new GrAudioSampleItem(groupIndex, pitch, loPitch, hiPitch, loVelocity, hiVelocity);
        Gr::exc(!item, Gr::ERR_MEM_CANT_ALLOCATE);

        Gr::exc(mItems.addRef(item) != Gr::SUCCESS, ERR_UNABLE_TO_ADD_ITEM);

		mMustUpdateCells = true;
	}
	catch (gr_err_t excErrCode) {
		
		if (item) {
			delete item;
			item = nullptr;
		}
	}
	
	return item;
}



GrAudioSampleItem *GrAudioSampleMap::addItem(i32_t groupIndex, i32_t pitch, i32_t velocity) noexcept {
	
	GrAudioSampleItem *item = addItem(groupIndex, pitch, pitch, pitch, velocity, velocity);
	
	if (item ) {
		fillItemVelocity(item);
//		fillItemPitch(item);	// TODO: !!!!!
		deselectAllItems();
		item->select();
	}
	
	return item;
}



i32_t GrAudioSampleMap::removeSelectedItems(i32_t groupIndex) noexcept {
	
	i32_t n = 0;

	if (isGroupIndex(groupIndex)) {
		n = (i32_t)mItems.removeItems(GrAudioSampleItem::_removeSelectedCallback, &groupIndex);
        if (n > 0) {
            mMustUpdateCells = true;
        }
	}
	
	return n;
}



void GrAudioSampleMap::fillItemPitch(GrAudioSampleItem *item) noexcept {
	
	if (item) {
		
		i32_t loPitch = 0;
		i32_t hiPitch= 127;
		
        GrRefListIterator itemIter(mItems);
		while (auto loopItem = (GrAudioSampleItem *)itemIter.next()) {
			
			if (loopItem != item &&
				loopItem->mGroupIndex == item->mGroupIndex &&
				loopItem->mLoVelocity <= item->mHiVelocity &&
				loopItem->mHiVelocity >= item->mLoVelocity) {
				
				if (loopItem->mLoPitch < item->mLoPitch && loopItem->mHiPitch >= loPitch)
					loPitch = loopItem->mHiPitch + 1;
				if (loopItem->mHiPitch > item->mHiPitch && loopItem->mLoPitch <= hiPitch)
					hiPitch = loopItem->mLoPitch - 1;
			}
		}
		
		if (loPitch != item->mLoPitch || hiPitch != item->mHiPitch) {
			item->mLoPitch = loPitch;
			item->mHiPitch = hiPitch;
			mMustUpdateCells = true;
		}
	}
}



void GrAudioSampleMap::fillItemVelocity(GrAudioSampleItem *item) noexcept {

	if (item) {
		
		i32_t loVelocity = 0;
		i32_t hiVelocity = 127;
		
        GrRefListIterator itemIter(mItems);
		while (auto loopItem = (GrAudioSampleItem *)itemIter.next()) {
			
			if (loopItem != item &&
				loopItem->mGroupIndex == item->mGroupIndex &&
				loopItem->mLoPitch <= item->mHiPitch &&
				loopItem->mHiPitch >= item->mLoPitch) {
				
				if (loopItem->mLoVelocity < item->mLoVelocity && loopItem->mHiVelocity >= loVelocity)
					loVelocity = loopItem->mHiVelocity + 1;
				if (loopItem->mHiVelocity > item->mHiVelocity && loopItem->mLoVelocity <= hiVelocity)
					hiVelocity = loopItem->mLoVelocity - 1;
				}
		}

		if (loVelocity != item->mLoVelocity || hiVelocity != item->mHiVelocity) {
			item->mLoVelocity = loVelocity;
			item->mHiVelocity = hiVelocity;
			mMustUpdateCells = true;
		}
	}
}



bool GrAudioSampleMap::updateCells() noexcept {

	bool result = false;

	if (mMustUpdateCells && mCells) {

		initAllCells();

        GrRefListIterator itemIter(mItems);
		while (auto item = (GrAudioSampleItem *)itemIter.next()) {
			addItemToCells(item);
		}

		mMustUpdateCells = false;
		result = true;
	}
	
		
	return result;
}



GrAudioSampleItem *GrAudioSampleMap::getItem(i32_t index) const noexcept {
	
	return (GrAudioSampleItem *)mItems.refAtIndex(index);
}



GrAudioSampleSound *GrAudioSampleMap::getSound(i32_t groupIndex, r32_t pitch, r32_t velocity) noexcept {
	
	GrAudioSampleSound *sound = nullptr;
	
	if (mCells) {
		GrAudioSampleMapCell *cell = getCell(groupIndex, std::roundf(pitch), (i32_t)(Gr::clampReal32(velocity) * 127));
		if (cell)
			sound = cell->getSound();
	}
	
	return sound;
}



void GrAudioSampleMap::selectItems(i32_t groupIndex, bool selected) noexcept {

    GrRefListIterator itemIter(mItems);
	while (auto item = (GrAudioSampleItem *)itemIter.next()) {
		if (item->mGroupIndex == groupIndex)
			item->setSelected(selected);
	}
}



void GrAudioSampleMap::deselectAllItems() noexcept {
	
    GrRefListIterator itemIter(mItems);
	while (auto item = (GrAudioSampleItem *)itemIter.next()) {
		item->deselect();
	}
}



void GrAudioSampleMap::fixTempSelect() noexcept {
	
    GrRefListIterator itemIter(mItems);
	while (auto item = (GrAudioSampleItem *)itemIter.next()) {
		if (item->isTempSelected()) {
			item->tempDeselect();
			item->select();
		}
	}
}



void GrAudioSampleMap::moveItems(u32_t groupIndex, i32_t pitch, i32_t velocity, bool selectedOnly) noexcept {
	
	if (isGroupIndex(groupIndex)) {
        GrRefListIterator itemIter(mItems);
		while (auto item = (GrAudioSampleItem *)itemIter.next()) {
            if (selectedOnly == false || item->isSelected()) {
                if (item->mGroupIndex == groupIndex) {
                    if (item->move(pitch, velocity) == true) {
                        mMustUpdateCells = true;
                    }
                }
			}
		}
	}
}



GrAudioSampleMapCell *GrAudioSampleMap::getCell(i32_t groupIndex, i32_t pitch, i32_t velocity) noexcept {
	
	GrAudioSampleMapCell *cell = nullptr;
	
	if (mCells) {
		if (isGroupIndex(groupIndex) && isPitch(pitch) && isVelocity(velocity))
			cell = &mCells[groupIndex * CELLS_PER_GROUP + (pitch - PITCH_FIRST) * VELOCITY_COUNT + velocity];
	}

	return cell;
}



GrAudioSampleMapCell *GrAudioSampleMap::getFirstCellOfGroup(i32_t groupIndex) noexcept {

	return getCell(groupIndex, PITCH_FIRST, VELOCITY_FIRST);
}



void GrAudioSampleMap::initCell(i32_t groupIndex, i32_t pitch, i32_t velocity) noexcept {
	
	if (GrAudioSampleMapCell *cell = getCell(groupIndex, pitch, velocity)) {
		cell->init();
	}
}



void GrAudioSampleMap::initAllCells() noexcept {
	
	if (GrAudioSampleMapCell *cell = mCells) {
		for (i32_t i = 0; i < CELL_COUNT; i++) {
			cell->init();
			cell++;
		}
	}
}



void GrAudioSampleMap::addItemToCells(GrAudioSampleItem *item) noexcept {

	if (item && mCells) {
		for (i32_t pitch = item->mLoPitch; pitch <= item->mHiPitch; pitch++) {
			if (GrAudioSampleMapCell *cell = getCell(item->mGroupIndex, pitch, item->mLoVelocity)) {
				for (i32_t velocity = item->mLoVelocity; velocity <= item->mHiVelocity; velocity++) {
					cell->setItem(item);
					cell++;
				}
			}
		}
	}
}



