//
//  GrSavePanel.cpp
//  GrLib
//
//  Created by Roald Christesen on 09.08.17.
//

#include "GrSavePanel.h"

#include "Gr.h"
#include "GrApp.h"
#include "GrCSVString.h"



GrSavePanel::GrSavePanel() noexcept : GrRefOb() {

	mNSSavePanel = NSSavePanel.savePanel;
}



GrSavePanel::GrSavePanel(const GrString &dirKey) noexcept : GrRefOb() {
	
	mNSSavePanel = NSSavePanel.savePanel;

    mDirKey = dirKey;
    dirPathFromUserDefaults(dirKey);
}



GrSavePanel::~GrSavePanel() noexcept {
	
	if (mNSFileTypes != nil)
		[mNSFileTypes release];
}



void GrSavePanel::setNameFieldLabel(const GrString &label) noexcept {
	
	if (mNSSavePanel != nil) {
		[mNSSavePanel setNameFieldLabel:[NSString stringWithUTF8String:label.utf8()]];
	}
}



void GrSavePanel::setNameField(const GrString &fileName) noexcept {
	
	if (mNSSavePanel != nil) {
		[mNSSavePanel setNameFieldStringValue:[NSString stringWithUTF8String:fileName.utf8()]];
	}
}



void GrSavePanel::setNameFieldFromFilePath(const GrString &filePath) noexcept {
	
	if (mNSSavePanel != nil && filePath.isNotEmpty()) {
        NSURL *nsURL = [NSURL fileURLWithPath:@(filePath.utf8())];
		NSString *fileName = [[nsURL absoluteString] lastPathComponent];
		[mNSSavePanel setNameFieldStringValue:[fileName stringByRemovingPercentEncoding]];
	}
}



void GrSavePanel::setDirPath(const GrString &dirPath) noexcept {

	if (mNSSavePanel != nil) {
        [mNSSavePanel setDirectoryURL:[NSURL fileURLWithPath:@(dirPath.utf8())]];
	}
}



void GrSavePanel::dirPathFromUserDefaults(const GrString &key) noexcept {

	if (mNSSavePanel) {
		NSString *nsStr = [[NSUserDefaults standardUserDefaults] stringForKey:@(key.utf8())];
		if (nsStr != nil) {
			[mNSSavePanel setDirectoryURL:[NSURL fileURLWithPath:nsStr]];
		}
	}
}



void GrSavePanel::dirPathToUserDefaults() noexcept {
	
	dirPathToUserDefaults(mDirKey);
}



void GrSavePanel::dirPathToUserDefaults(const GrString &key) noexcept {

	if (mNSSavePanel) {
		[[NSUserDefaults standardUserDefaults] setObject:[[mNSSavePanel directoryURL] path] forKey:@(key.utf8())];
		[[NSUserDefaults standardUserDefaults] synchronize];
	}
}



void GrSavePanel::setFileTypes(const GrString &fileTypes) noexcept {
	
    mNSFileTypes = [[[NSMutableArray alloc] init] retain];

    GrCSVString csvString(fileTypes.utf8());
		
    while (csvString.next()) {
        NSString *nsStr = [[NSString alloc] initWithUTF8String:csvString.valueStr()];
        [mNSFileTypes addObject:nsStr];
        [nsStr release];
    }
		
    [mNSSavePanel setAllowedFileTypes:mNSFileTypes];
}



void GrSavePanel::setAudioTypes() noexcept {

	[mNSSavePanel setAllowedFileTypes:[NSSound soundUnfilteredTypes]];
}



bool GrSavePanel::runModal() noexcept {
	
	[mNSSavePanel setFloatingPanel:mFloating];
	[mNSSavePanel setCanCreateDirectories:mCanCreateDirectories];

	NSInteger clicked = [mNSSavePanel runModal];
	mClosedWithOK = clicked == NSModalResponseOK;

	return mClosedWithOK;
}



GrString GrSavePanel::getDirectoryPath() noexcept {
	
	return [[[mNSSavePanel directoryURL] path] UTF8String];
}



GrString GrSavePanel::getFilePath() noexcept {
	
	return GrString([[[mNSSavePanel URL] path] UTF8String]);
}




