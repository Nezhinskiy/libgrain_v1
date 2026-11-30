//
//  GrainOSXOffscreenCanvas.mm
//  GrainLib
//
//  Created by Roald Christesen on 25.01.13.
//  Copyright 2012 __MyCompanyName__. All rights reserved.
//

#include "GrainOSXOffscreenCanvas.h"



GrainOSXOffscreenCanvas::GrainOSXOffscreenCanvas(int32_t width, int32_t height) {

	colorSpace = CGColorSpaceCreateWithName(kCGColorSpaceGenericRGB);
	context = nullptr;

	_init(width, height);
}



GrainOSXOffscreenCanvas::~GrainOSXOffscreenCanvas() {
	
	free(buffer);
	
	if (context)
		CGContextRelease(context);

	CGColorSpaceRelease(colorSpace);
}



void GrainOSXOffscreenCanvas::_init(int32_t width, int32_t height) {

	this->width = MAX(width, 1);
	this->height = MAX(height, 1);
	
	bufferSize = (size_t)this->width * (size_t)this->height * 4;	// Todo!!!! Warum 4?, alpha???
	buffer = (uint8_t *)malloc(bufferSize);
	
	updateCGContext();
}



void GrainOSXOffscreenCanvas::setSize(int32_t width, int32_t height) {

	if (width < 1 || height < 1)
		return;

	if ((size_t)(width * height) > bufferSize) {
		free(buffer);
		_init(width, height);
	}
	else {
		this->width = width;
		this->height = height;
	}
	
	updateCGContext();
}



void GrainOSXOffscreenCanvas::updateCGContext() {

	if (context)
		CGContextRelease(context);

	context = CGBitmapContextCreate(buffer, (size_t)width, (size_t)height, 8, (size_t)width * 4, colorSpace, kCGImageAlphaPremultipliedLast);
}



CGContextRef GrainOSXOffscreenCanvas::getCGContext() { return context;	}

int32_t GrainOSXOffscreenCanvas::getWidth() { return width; }
int32_t GrainOSXOffscreenCanvas::getHeight() { return height; }
uint8_t *GrainOSXOffscreenCanvas::getBuffer() { return buffer; }

