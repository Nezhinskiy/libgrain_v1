//
//  GrOSXUtils.h
//  GrLib
//
//  Created by Roald Christesen on 31.12.13.
//

#ifndef __GrOSXUtils_h__
#define __GrOSXUtils_h__

#import <Cocoa/Cocoa.h>



bool Gr_NSURLGetDirAndFile(NSURL *url, char **dir, char **file) noexcept;

void Gr_openEachFileAt(const char *path, void (*fileCallback)(const char *filePath, bool dirFlag, void *refCon), void *refCon) noexcept;



#endif  /* __GrOSXUtils_h__ */
