//
//  GrOSXUtils.cpp
//  GrLib
//
//  Created by Roald Christesen on 31.12.13.
//

#include "GrOSXUtils.h"



bool Gr_NSURLGetDirAndFile(NSURL *url, char **dir, char **file) noexcept {

	NSString *_path = [url path];

	if (_path != nil) {

		*file = strdup([[url lastPathComponent] UTF8String]);

		// 'dir' is only a part of 'path'

		char *_utf8Path = strdup([_path UTF8String]);
		size_t _dirSize = strlen(_utf8Path) - strlen(*file);
		*dir = (char *)malloc(_dirSize);
		memcpy(*dir, _utf8Path, _dirSize - 1);
		(*dir)[_dirSize - 1] = 0;
		free(_utf8Path);

		return  true;
	}
	
	return false;
}



// TODO:!!!
void Gr_openEachFileAt(const char *path, void (*fileCallback)(const char *filePath, bool dirFlag, void *refCon), void *refCon) noexcept {

	NSString *currPath = [NSString stringWithUTF8String:path];
	NSString *file;

	NSDirectoryEnumerator *enumerator = [[NSFileManager defaultManager] enumeratorAtPath:currPath];

	while (file = [enumerator nextObject]) {
		// Check if it's a directory

		NSString *filePath = [NSString stringWithFormat:@"%@/%@", currPath, file];
		
		BOOL dirFlag = NO;
		[[NSFileManager defaultManager] fileExistsAtPath:filePath isDirectory:&dirFlag];

		if (!dirFlag) {
			if (fileCallback)
				fileCallback([filePath UTF8String], dirFlag, refCon);
		}
		else {
			Gr_openEachFileAt([file UTF8String], fileCallback, refCon);
		}
	}
}

