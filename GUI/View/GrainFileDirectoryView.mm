//
//  GrainFileDirectoryView.mm
//  Grain
//
//  Created by Roald Christesen on 06.07.15.
//  Copyright (c) 2015 Grain. All rights reserved.
//



#import "GrainFileDirectoryView.h"

#include "GrainApp.h"



@implementation GrainFileDirectoryView



- (id)initForUI:(GrainRect)rect
{
	_fileDirectory = nullptr;

	_textAttr = nil;				// Not initialized
	_lastUsedTextColor.set(-1.0f);	// Undefined
	
	_titleHeight = 21;
	_scrollBarWidth = 14;
	_itemHeight = 21;
	_itemSeparatorHeight = 1;
	_itemCount = 0;
	_itemOffs = 0;
	_itemRealOffs = 0.0f;
	_itemMaxOffs = 0;

	_indexOflastItemClicked = -1;
	
	_verticalScrollBarHelper = [[[GrainScrollBarHelper alloc] init] retain];


	real32_t restWidth = rect.width - 20;
	for (int32_t i = 0; i < GrainFileDirectory::VIEW_COLUMN_TYPE_COUNT; i++)
	{
		columnInfoTable[i].type = i;
		columnInfoTable[i].shouldDisplay = false;
		columnInfoTable[i].width = 50;
		columnInfoTable[i].textRightAligned = false;
		
		if (i == GrainFileDirectory::VIEW_COLUMN_TYPE_NAME)
		{
			columnInfoTable[i].shouldDisplay = true;
			columnInfoTable[i].width = (int32_t)round(restWidth / 3 * 2);
			restWidth -= columnInfoTable[i].width;
		}
		else if (i == GrainFileDirectory::VIEW_COLUMN_TYPE_SIZE)
		{
			columnInfoTable[i].shouldDisplay = true;
			columnInfoTable[i].width = (int32_t)round(restWidth);
			columnInfoTable[i].textRightAligned = true;
		}
		else if (i == GrainFileDirectory::VIEW_COLUMN_TYPE_ICON)
		{
			columnInfoTable[i].shouldDisplay = true;
			columnInfoTable[i].width = 32;
			restWidth -= 32;
		}
	}
	
	
	return [super initForUI:rect];
}



- (void)dealloc
{
	[_verticalScrollBarHelper release];

	if (_textAttr != nil)
		[_textAttr release];

	[super dealloc];
}



- (void)drawRect:(NSRect)dirtyRect
{/*
//	[super drawRect:dirtyRect];

	
	NSGraphicsContext *gc = [NSGraphicsContext currentContext];
	[gc saveGraphicsState];
	

	// Clear background
	
//	[self getColor:Grain::UI_COLOR_VIEW_BG].nsColorSet();
	NSRectFill(dirtyRect);



	// Set '_textAttr' if neccessary, this is when color has changed or at first call of 'drawRect'

	GrainRGB color = [self getColor:Grain::UI_COLOR_FG];
	if (!color.equal(_lastUsedTextColor) || _textAttr == nil)
	{
		if (_textAttr != nil)
			[_textAttr release];

		_textAttr = [[NSDictionary alloc] initWithObjectsAndKeys:
			GrainApp::getDefaultUIFont(), NSFontAttributeName,
			color.getNSColor(), NSForegroundColorAttributeName,
			nil];
		[_textAttr retain];
		
		_lastUsedTextColor = color;
	}


	// Define colors to be used
	
	GrainRGB bgColor = [self getCellBGColorEnabled:_enabled selected:false highlighted:false];
	GrainRGB selectedBGColor = [self getCellBGColorEnabled:_enabled selected:true highlighted:false];

	GrainRGB fgColor = [self getCellFGColorEnabled:_enabled selected:false highlighted:false];
	GrainRGB selectedFGColor = [self getCellFGColorEnabled:_enabled selected:true highlighted:false];

	GrainRGB lineColor = [self getLineColorEnabled:_enabled];
	GrainRGB scrollBarColor(0.5f);

	GrainRGB titleBGColor = [self getTitleBGColorEnabled:_enabled selected:false highlighted:false];
	GrainRGB titleFGColor = [self getTitleFGColorEnabled:_enabled selected:false highlighted:false];

	
	real32_t padding = 6;
	
	
	// Title area
	
	GrainRect titleRect(0, 0, _bounds.size.width, _titleHeight);
	titleBGColor.nsColorSet();
	[self fillRect:&titleRect];
	
	real32_t titleX = 0.0f;
	for (int32_t columnIndex = 0; columnIndex < GrainFileDirectory::VIEW_COLUMN_TYPE_COUNT; columnIndex++)
	{
		GrainFileDirectoryView_ColumnInfo *columnInfo = &columnInfoTable[columnIndex];
		if (columnInfo->shouldDisplay)
		{
			GrainRect rect(titleX, titleRect.y, columnInfo->width, titleRect.height);
			const char *textStr = _fileDirectory->getColumnName(columnInfo->type);
			if (textStr != nullptr)
			{
				GrainRect textRect;
				GrainAlignment textAlign = GrainAlignment::Left;

				if (columnInfo->textRightAligned)
				{
					textAlign = GrainAlignment::Right;
					textRect.set(rect.x, rect.y, rect.width - padding, rect.height);
				}
				else
				{
					textAlign = GrainAlignment::Left;
					textRect.set(rect.x + padding, rect.y, rect.width - padding, rect.height);
				}
				
				[self drawUTF8StringInRect:textStr rect:&textRect attributes:_textAttr align:textAlign];
			}
			
			titleX += rect.width;
		}
	}
	
	
	if (_fileDirectory != nullptr)
	{
		_itemCount =  _fileDirectory->getItemCount();
		_contentHeight = (_bounds.size.height - _titleHeight);
		_itemCountInView = (int32_t)((real32_t)_contentHeight / _itemHeight);
		_itemMaxOffs = _itemCount <= _itemCountInView ? 0 : _itemCount - _itemCountInView;
		_itemOffs = (int32_t)round(_itemRealOffs);
		Grain::clampInt32(&_itemOffs, 0, _itemMaxOffs);

		
		[_verticalScrollBarHelper setByNeededSize:_itemCount disposalSize:_itemCountInView offset:_itemOffs];


		int32_t strBufferSize = 256;
		char strBuffer[strBufferSize];
		
		if (_itemCount > 0)
		{
			real32_t y = _titleHeight;
			GrainRect textRect;
			GrainAlignment textAlign = GrainAlignment::Left;


			for (int32_t itemIndex = _itemOffs; itemIndex < _itemCount; itemIndex++)
			{
				GrainFileInfo *fileInfo = _fileDirectory->getFileInfo(itemIndex);
				if (fileInfo != nullptr)
				{
					real32_t x = 0;
					GrainRect itemRect(0, y, _bounds.size.width, _itemHeight);

					
					// Fill background

					if (fileInfo->isSelected())
						selectedBGColor.nsColorSet();
					else
						bgColor.nsColorSet();
					[self fillRect:&itemRect];


					for (int32_t columnIndex = 0; columnIndex < GrainFileDirectory::VIEW_COLUMN_TYPE_COUNT; columnIndex++)
					{
						GrainFileDirectoryView_ColumnInfo *columnInfo = &columnInfoTable[columnIndex];
						if (columnInfo->shouldDisplay)
						{
							real32_t width = columnInfo->width;
							GrainRect rect(x, y, width, _itemHeight);

							if (columnInfo->textRightAligned)
							{
								textAlign = GrainAlignment::Right;
								textRect.set(x, y, width - padding, _itemHeight - _itemSeparatorHeight);
							}
							else
							{
								textAlign = GrainAlignment::Left;
								textRect.set(x + padding, y, width - padding, _itemHeight - _itemSeparatorHeight);
							}


							// Draw text or icon
							
							[gc saveGraphicsState];
							[self addClipRect:&rect];
							
							char *textStr = nullptr;
							switch (columnInfo->type)
							{
								case GrainFileDirectory::VIEW_COLUMN_TYPE_ICON:
									break;

								case GrainFileDirectory::VIEW_COLUMN_TYPE_NAME:
									textStr = fileInfo->getName();
									break;
								
								case GrainFileDirectory::VIEW_COLUMN_TYPE_SIZE:
									fileInfo->getSizeString(strBufferSize, strBuffer);
									textStr = strBuffer;
									break;

								case GrainFileDirectory::VIEW_COLUMN_TYPE_MODE:
								case GrainFileDirectory::VIEW_COLUMN_TYPE_LINK:
								case GrainFileDirectory::VIEW_COLUMN_TYPE_GROUP:
								case GrainFileDirectory::VIEW_COLUMN_TYPE_OWNER:
									break;
							}

							if (textStr != nullptr)
								[self drawUTF8StringInRect:textStr rect:&textRect attributes:_textAttr align:textAlign];

							[gc restoreGraphicsState];

							x += width;
						}
					}
				}

				y += _itemHeight;
				if (y > _bounds.size.height)
					break;
				
				lineColor.nsColorSetStroke();
				[self drawHorizontalLineAtY:y lineWidth:1.0f];
			}
		}

		[_verticalScrollBarHelper draw:self];
	}
	
	
	[gc restoreGraphicsState];*/
}



- (void)handleMouseDown:(NSEvent *)event
{/*
	if ([_verticalScrollBarHelper hit:&_mouseDownPos])
		return;

	if (_mouseDownPos.y > _titleHeight)
	{
		if (_fileDirectory != nullptr)
		{
			int32_t itemIndex = ((_mouseDownPos.y - _titleHeight) / _itemHeight) + _itemOffs;

			if (_fileDirectory->isIndex(itemIndex))
			{
				if (_mouseShiftPressed)
				{
					_fileDirectory->toggleItem((itemIndex));
					[self setNeedsDisplay:YES];
				}
				else
				{
					if (_mouseDoubleClicked && (itemIndex == _indexOflastItemClicked))
					{
						GrainFileInfo *fileInfo = _fileDirectory->getFileInfo(itemIndex);
						if (fileInfo->isDirectory())
						{
							[self fireCustomAction:1 mousePressed:false data:fileInfo];
						}
					}
					else
					{
						_indexOflastItemClicked = itemIndex;
						_fileDirectory->deselectAllItems();
						_fileDirectory->toggleItem(itemIndex);
					}

					[self setNeedsDisplay:YES];
				}
			}
		}
	}*/
}



- (void)handleMouseDragged:(NSEvent *)event
{/*
	if ([_verticalScrollBarHelper drag:&_mouseDragPos])
	{
		_itemOffs = Grain::clampInt32(round([_verticalScrollBarHelper getOffset] * _itemMaxOffs), 0, _itemMaxOffs);
		_itemRealOffs = _itemOffs;
		[self setNeedsDisplay:YES];
		return;
	}*/
}



- (void)handleMouseUp:(NSEvent *)event
{
	[_verticalScrollBarHelper dragEnd];
}



- (void)scrollWheel:(NSEvent *)event
{
	_itemRealOffs = Grain::clampReal32(_itemRealOffs - [event deltaY] / _itemHeight, 0.0f, _itemMaxOffs);
	int32_t newItemOffs = Grain::clampInt32((int32_t)round(_itemRealOffs), 0, _itemMaxOffs);
	if (newItemOffs != _itemOffs)
		[self setNeedsDisplay:YES];
}



- (void)setFileDirectory:(GrainFileDirectory *)fileDirectory
{
	if (fileDirectory != _fileDirectory)
	{
		_fileDirectory = fileDirectory;
		[self setNeedsDisplay:YES];
	}
}



- (void)fileDirectoryUpdated
{
	_itemOffs = 0;
	_itemRealOffs = 0.0f;
	[self setNeedsDisplay:YES];
}



- (void)deselectAllItems
{
	if (_fileDirectory != nullptr)
	{
		_fileDirectory->deselectAllItems();
		[self setNeedsDisplay:YES];
	}
}



@end
