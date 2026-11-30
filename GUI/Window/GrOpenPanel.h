//
//  GrOpenPanel.h
//  GrLib
//
//  Created by Roald Christesen on 27.01.17.
//

#ifndef __GrOpenPanel_h__
#define __GrOpenPanel_h__

#include "GrRefOb.h"
#include "GrString.h"



class GrOpenPanel : public GrRefOb  {
	
protected:
	
	bool mFloating = true;
	bool mCanChooseFiles = true;
	bool mCanChooseDirectories = false;
	bool mAllowsMultipleSelection = false;
	
	bool mClosedWithOK = false;

	char *mDirKey = nullptr;		// User Defaults Directory Key
	
	NSOpenPanel *mNSOpenPanel = nil;
	NSMutableArray *mNSFileTypes = nil;

public:
	GrOpenPanel() noexcept;
	GrOpenPanel(const char *dirKey) noexcept;
	~GrOpenPanel() noexcept;
	
	void setDirPath(const char *dirPath) noexcept;
	void dirPathFromUserDefaults(const char *key) noexcept;
	void dirPathToUserDefaults(const char *key) noexcept;
	void dirPathToUserDefaults() noexcept;
	
	void setFloating(bool value) noexcept { mFloating = value; }
	void setCanChooseFiles(bool value) noexcept { mCanChooseFiles = value; }
	void setCanChooseDirectories(bool value) noexcept { mCanChooseDirectories = value; }
	void setAllowsMultipleSelection(bool value) noexcept { mAllowsMultipleSelection = value; }

	void setFileTypes(const char *fileTypes) noexcept;
	void setAudioTypes() noexcept;
	
	bool runModal() noexcept;
	
	i32_t getResultCount() noexcept;
	GrString getDirectoryPath() noexcept;
    GrString getFilePathAtIndex(i32_t index) noexcept;
    GrString getFileNameAtIndex(i32_t index) noexcept;
    GrString getDirPathAtIndex(i32_t index) noexcept;
};



#endif  /* __GrOpenPanel_h__ */
