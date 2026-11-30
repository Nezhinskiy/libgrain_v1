//
//  GrainFileDirectory.h
//  GrainLib
//
//  Created by Roald Christesen on 05.07.15.
//  Copyright (c) 2015 Grain. All rights reserved.
//

#ifndef GrainFileDirectory_h
#define GrainFileDirectory_h



#include "GrainTypes.h"



class GrainFileInfo;



typedef struct {
	int16_t type;
	bool shouldDisplay;
	int32_t width;
	bool textRightAligned;
} GrainFileDirectoryView_ColumnInfo;



class GrainFileDirectory {

public:
	enum {
		VIEW_COLUMN_TYPE_ICON = 0,		// Must correspond with strings in 'GrainFileDirectory::getColumnName()'
		VIEW_COLUMN_TYPE_NAME,
		VIEW_COLUMN_TYPE_SIZE,
		VIEW_COLUMN_TYPE_MODE,
		VIEW_COLUMN_TYPE_LINK,
		VIEW_COLUMN_TYPE_GROUP,
		VIEW_COLUMN_TYPE_OWNER,
		
		VIEW_COLUMN_TYPE_COUNT
	};
	
	
private:
	int32_t itemCount = 0;
	int32_t maxItemCount = 0;

	GrainFileInfo **itemPtrTable = nullptr;
	
public:
	GrainFileDirectory() noexcept;
	~GrainFileDirectory() noexcept;

	bool _organizeItemPtrTable();
	
	int32_t getItemCount() { return itemCount; }

	bool isIndex(int32_t index);
	bool selectItem(int32_t index);
	bool deselectItem(int32_t index);
	bool toggleItem(int32_t index);
	bool deselectAllItems();
	
	void clear();
	
	GrainFileInfo *createFileInfo();
	bool releaseFileInfo(int32_t index);
	bool releaseFileInfo(GrainFileInfo *fileInfo);

	GrainFileInfo *getFileInfo(int32_t index);
	
	const char *getColumnName(int16_t type);
	
	virtual void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout) const noexcept;
};



#endif
