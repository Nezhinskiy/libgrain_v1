//
//  GrainFileDirectoryView.h
//  Grain
//
//  Created by Roald Christesen on 06.07.15.
//  Copyright (c) 2015 Grain. All rights reserved.
//



#include "GrainNSView.h"
#include "GrainFileDirectory.h"
#include "GrainFileInfo.h"
#include "GrainScrollBarHelper.h"



@interface GrainFileDirectoryView : GrainNSView
{
@protected
	GrainFileDirectory *_fileDirectory;
	
	NSDictionary *_textAttr;
	GrainRGB _lastUsedTextColor;
	
	
	int32_t _titleHeight;
	int32_t _scrollBarWidth;
	int32_t _itemHeight;
	int32_t _itemSeparatorHeight;
	int32_t _itemCount;
	real32_t _itemRealOffs;
	int32_t _itemOffs;
	int32_t _itemMaxOffs;
	int32_t _itemCountInView;
	int32_t _contentHeight;
	
	int32_t _indexOflastItemClicked;

	GrainScrollBarHelper *_verticalScrollBarHelper;


	GrainFileDirectoryView_ColumnInfo columnInfoTable[GrainFileDirectory::VIEW_COLUMN_TYPE_COUNT];
}




- (void)setFileDirectory:(GrainFileDirectory *)fileDirectory;
- (void)fileDirectoryUpdated;


@end
