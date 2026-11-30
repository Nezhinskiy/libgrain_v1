//
//  GrainFileDirectory.mm
//  GrainLib
//
//  Created by Roald Christesen on 05.07.15.
//  Copyright (c) 2015 Grain. All rights reserved.
//

#include "GrainFileDirectory.h"

#include "GrainFileInfo.h"
#include "Grain.h"
#include "GrainLog.h"



GrainFileDirectory::GrainFileDirectory() noexcept {
}



GrainFileDirectory::~GrainFileDirectory() noexcept {

	for (int32_t i = 0; i < itemCount; i++)
		delete itemPtrTable[i];

	free(itemPtrTable);
}



bool GrainFileDirectory::_organizeItemPtrTable() {
	
	if (!itemPtrTable) {
		// First time initialization
		
		itemPtrTable = (GrainFileInfo **)malloc(sizeof(GrainFileInfo *) * 64);
		if (!itemPtrTable) {
			maxItemCount = 0;
			return false;
		}

		maxItemCount = 64;
	}
	else if (itemCount == maxItemCount) {
		GrainFileInfo **newItemPtrTable = (GrainFileInfo **)realloc(itemPtrTable, sizeof(GrainFileInfo *) * (maxItemCount + 64));
		if (!newItemPtrTable)
			return false;
		
		itemPtrTable = newItemPtrTable;
		maxItemCount += 64;
	}


	for (int32_t i = itemCount; i < maxItemCount; i++)
		itemPtrTable[i] = nullptr;
	
	
	return true;
}



bool GrainFileDirectory::isIndex(int32_t index) {
	return index >= 0 && index < itemCount;
}



bool GrainFileDirectory::selectItem(int32_t index) {
	if (isIndex(index))
		return itemPtrTable[index]->select();

	return false;
}



bool GrainFileDirectory::deselectItem(int32_t index) {
	if (isIndex(index))
		return itemPtrTable[index]->deselect();
	
	return false;
}



bool GrainFileDirectory::toggleItem(int32_t index) {

	if (isIndex(index)) {
		itemPtrTable[index]->toggleSelection();
		return true;
	}
	
	return false;
}



bool GrainFileDirectory::deselectAllItems() {

	bool changed = false;
	for (int32_t i = 0; i < itemCount; i++) {
		if (itemPtrTable[i]->deselect())
			changed = true;
	}
	
	return changed;
}



void GrainFileDirectory::clear() {

	for (int32_t i = 0; i < itemCount; i++)
		itemPtrTable[i]->clear();

	itemCount = 0;
}



GrainFileInfo *GrainFileDirectory::createFileInfo() {

	if (itemCount + 1 > maxItemCount) {
		if (!_organizeItemPtrTable())
			return nullptr;
	}
	

	GrainFileInfo *fileInfo = itemPtrTable[itemCount];
	if (!fileInfo) {
		fileInfo = new GrainFileInfo();
		if (!fileInfo)
			return nullptr;

		itemPtrTable[itemCount] = fileInfo;
	}

	itemCount++;
	
	return fileInfo;
}



bool GrainFileDirectory::releaseFileInfo(int32_t index) {

	if (!isIndex(index))
		return false;
	
	int32_t lastItemIndex = itemCount - 1;
	if (index < lastItemIndex) {
		GrainFileInfo *temp = itemPtrTable[index];
		itemPtrTable[index] = itemPtrTable[lastItemIndex];
		itemPtrTable[lastItemIndex] = temp;
	}

	itemPtrTable[index]->clear();
	itemCount--;
	
	return true;
}



bool GrainFileDirectory::releaseFileInfo(GrainFileInfo *fileInfo) {

	for (int32_t i = 0; i < itemCount; i++) {
		if (itemPtrTable[i] == fileInfo)
			return releaseFileInfo(i);
	}

	return false;
}



GrainFileInfo *GrainFileDirectory::getFileInfo(int32_t index) {
	return isIndex(index) ? itemPtrTable[index] : nullptr;
}



const char *GrainFileDirectory::getColumnName(int16_t type) {

	static const char *columnNames[VIEW_COLUMN_TYPE_COUNT] = {
		"Icon", "Name", "Size", "Mode", "Link", "Group", "Owner"
	};
	
	return (type < 0 || type >= VIEW_COLUMN_TYPE_COUNT) ? "" : columnNames[type];
}



void GrainFileDirectory::writeLog(const char *name, int16_t indent, FILE *stream) const noexcept {

	GrainLog log(stream, indent);
	
	log.startLabelRight(name, "GrainFileDirectory");

	log.int32("itemCount", itemCount);
	log.int32("maxItemCount", maxItemCount);
	
	if (itemPtrTable && itemCount > 0) {

		log.right();

		for (int32_t i = 0; i < itemCount; i++) {
			
			char buffer[500];
			GrainFileInfo *fileInfo = itemPtrTable[i];
			sprintf(buffer, "%d: %s - %llu bytes\n", i, fileInfo->getName(), fileInfo->getSize());
			log.str(buffer);
		}
	}
}



