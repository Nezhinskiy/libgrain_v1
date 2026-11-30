//
//  GrOpenPanel.cpp
//  GrLib
//
//  Created by Roald Christesen on 27.01.17.
//

#include "GrOpenPanel.h"

#include "Gr.h"
#include "GrApp.h"
#include "GrCSVString.h"



GrOpenPanel::GrOpenPanel() noexcept : GrRefOb() {

	mNSOpenPanel = NSOpenPanel.openPanel;
}



GrOpenPanel::GrOpenPanel(const char *dirKey) noexcept : GrRefOb() {
	
	mNSOpenPanel = NSOpenPanel.openPanel;

	if (dirKey) {
		mDirKey = strdup(dirKey);
		dirPathFromUserDefaults(dirKey);
	}
}



GrOpenPanel::~GrOpenPanel() noexcept {
	
	free(mDirKey);
	
	if (mNSFileTypes != nil)
		[mNSFileTypes release];
}



void GrOpenPanel::setDirPath(const char *dirPath) noexcept {

	if (mNSOpenPanel != nil) {
		
		if (dirPath) {
			[mNSOpenPanel setDirectoryURL:[NSURL fileURLWithPath:@(dirPath)]];
		}
		else {
			[mNSOpenPanel setDirectoryURL:[NSURL fileURLWithPath:@(GrApp::desktopDirPath().utf8())]];
		}
	}
	
}



void GrOpenPanel::dirPathFromUserDefaults(const char *key) noexcept {

	if (key && mNSOpenPanel) {
		NSString *nsStr = [[NSUserDefaults standardUserDefaults] stringForKey:@(key)];
		if (nsStr != nil) {
			[mNSOpenPanel setDirectoryURL:[NSURL fileURLWithPath:nsStr]];
		}
	}
}



void GrOpenPanel::dirPathToUserDefaults() noexcept {
	
	dirPathToUserDefaults(mDirKey);
}



void GrOpenPanel::dirPathToUserDefaults(const char *key) noexcept {

	if (key && mNSOpenPanel) {
		[[NSUserDefaults standardUserDefaults] setObject:[[mNSOpenPanel directoryURL] path] forKey:@(key)];
		[[NSUserDefaults standardUserDefaults] synchronize];
	}
}



void GrOpenPanel::setFileTypes(const char *fileTypes) noexcept {
	
	if (fileTypes) {

		mNSFileTypes = [[[NSMutableArray alloc] init] retain];

		GrCSVString csvString(fileTypes);
		
		while (csvString.next()) {
			NSString *nsStr = [[NSString alloc] initWithUTF8String:csvString.valueStr()];
			[mNSFileTypes addObject:nsStr];
			[nsStr release];
		}
        
        [mNSOpenPanel setAllowedFileTypes:mNSFileTypes];   // TODO: Deprecated
    }
}



void GrOpenPanel::setAudioTypes() noexcept {

	[mNSOpenPanel setAllowedFileTypes:[NSSound soundUnfilteredTypes]];  // TODO: Deprecated
}



bool GrOpenPanel::runModal() noexcept {
	
	[mNSOpenPanel setFloatingPanel:mFloating];
	[mNSOpenPanel setCanChooseFiles:mCanChooseFiles];
	[mNSOpenPanel setCanChooseDirectories:mCanChooseDirectories];
	[mNSOpenPanel setAllowsMultipleSelection:mAllowsMultipleSelection];

	NSInteger clicked = [mNSOpenPanel runModal];
	mClosedWithOK = clicked == NSModalResponseOK;
	
	return mClosedWithOK;
}



i32_t GrOpenPanel::getResultCount() noexcept {
	
	return (i32_t)[[mNSOpenPanel URLs] count];
}



GrString GrOpenPanel::getDirectoryPath() noexcept {
	
	return GrString([[[mNSOpenPanel directoryURL] path] UTF8String]);
}



GrString GrOpenPanel::getFilePathAtIndex(i32_t index) noexcept {
	
	NSURL *fileURL = [[mNSOpenPanel URLs] objectAtIndex:index];	// TODO: check index
	return GrString([[fileURL path] UTF8String]);
}



GrString GrOpenPanel::getFileNameAtIndex(i32_t index) noexcept {
	
	NSURL *fileURL = [[mNSOpenPanel URLs] objectAtIndex:index];	// TODO: check index
    return GrString([[[fileURL absoluteString] lastPathComponent] UTF8String]);
}



GrString GrOpenPanel::getDirPathAtIndex(i32_t index) noexcept {
	
	NSURL *fileURL = [[mNSOpenPanel URLs] objectAtIndex:index];
	NSString *dirPath = [[fileURL path] stringByDeletingLastPathComponent];
	return GrString([dirPath fileSystemRepresentation]);
}




