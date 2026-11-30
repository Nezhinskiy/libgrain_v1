//
//  GrNSOpenGLContext.h
//  GrLib
//
//  Created by Roald Christesen on 02.01.2014.
//  Copyright 2014 Roald Christesen. All rights reserved.
//

#ifndef __GrNSOpenGLContext_h__
#define __GrNSOpenGLContext_h__



#import "GrGL.h"
#import <Foundation/Foundation.h>
#import <Cocoa/Cocoa.h>



@interface GrNSOpenGLContext : NSOpenGLContext {
	NSOpenGLPixelFormat *ivPixelFormat;
}


- (id)initWithFormat:(NSOpenGLPixelFormat *)format shareContext:(NSOpenGLContext *)share;
- (id)initWithAttributes:(NSOpenGLPixelFormatAttribute *)attributes shareContext:(NSOpenGLContext *)share;

- (NSOpenGLPixelFormat *)pixelFormat;


@end



#endif
