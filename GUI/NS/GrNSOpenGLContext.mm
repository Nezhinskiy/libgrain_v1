//
//  GrNSOpenGLContext.mm
//  GrLib
//
//  Created by Roald Christesen on 03.01.2014.
//  Copyright 2014 Roald Christesen. All rights reserved.
//

#import "GrNSOpenGLContext.h"



@implementation GrNSOpenGLContext


- (id)initWithFormat:(NSOpenGLPixelFormat *)format shareContext:(NSOpenGLContext *)share {

	ivPixelFormat = [format copy];
	return [super initWithFormat:format shareContext:share];
}



- (id)initWithAttributes:(NSOpenGLPixelFormatAttribute *)attributes shareContext:(NSOpenGLContext *)share {

	ivPixelFormat = [[NSOpenGLPixelFormat alloc] initWithAttributes:attributes];
	return [super initWithFormat:ivPixelFormat shareContext:share];
}



- (NSOpenGLPixelFormat *)pixelFormat { return ivPixelFormat; }



@end

