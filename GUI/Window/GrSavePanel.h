//
//  GrSavePanel.h
//  GrLib
//
//  Created by Roald Christesen on 09.08.17.
//

#ifndef __GrSavePanel_h__
#define __GrSavePanel_h__

#include "GrRefOb.h"
#include "GrString.h"



class GrSavePanel : public GrRefOb  {
	
protected:
	
	bool mFloating = true;
	bool mCanCreateDirectories = true;
	
	bool mClosedWithOK = false;

	GrString mDirKey;		// User Defaults Directory Key
	
	NSSavePanel *mNSSavePanel = nil;
	NSMutableArray *mNSFileTypes = nil;

public:
	GrSavePanel() noexcept;
	GrSavePanel(const GrString &dirKey) noexcept;
	~GrSavePanel() noexcept;
	
	void setNameFieldLabel(const GrString &label) noexcept;
	void setNameField(const GrString &fileName) noexcept;
	void setNameFieldFromFilePath(const GrString &filePath) noexcept;
	void setDirPath(const GrString &dirPath) noexcept;
	void dirPathFromUserDefaults(const GrString &key) noexcept;
	void dirPathToUserDefaults(const GrString &key) noexcept;
	void dirPathToUserDefaults() noexcept;
	
	void setFloating(bool value) noexcept { mFloating = value; }
	void canCreateDirectories(bool value) noexcept { mCanCreateDirectories = value; }

	void setFileTypes(const GrString &fileTypes) noexcept;
	void setAudioTypes() noexcept;
	
	bool runModal() noexcept;
	
    GrString getDirectoryPath() noexcept;
	GrString getFilePath() noexcept;
	
};



#endif  /* __GrSavePanel_h__ */
