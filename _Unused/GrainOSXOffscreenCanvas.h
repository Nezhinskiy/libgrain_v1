//
//  GrainOSXOffscreenCanvas.h
//  GrainLib
//
//  Created by Roald Christesen on 25.01.13.
//  Copyright 2012 __MyCompanyName__. All rights reserved.
//

#ifndef GrainOSXOffscreenCanvas_h
#define GrainOSXOffscreenCanvas_h



#import <Cocoa/Cocoa.h>
#include "GrainTypes.h"



class GrainOSXOffscreenCanvas {

private:
	int32_t width;
	int32_t height;
	size_t bufferSize;
	uint8_t *buffer;

	CGColorSpaceRef colorSpace;
	CGContextRef context;

public:
	GrainOSXOffscreenCanvas(int32_t width, int32_t height);
	~GrainOSXOffscreenCanvas();
	
	void _init(int32_t width, int32_t height);
	void setSize(int32_t width, int32_t height);
	void updateCGContext();
	CGContextRef getCGContext();
	int32_t getWidth();
	int32_t getHeight();
	uint8_t *getBuffer();
};


#endif
