//
//  GrRect_i32.h
//  GrLib
//
//  Created by Roald Christesen on 23.11.15.
//  Copyright (c) 2015 Roald Christesen. All rights reserved.
//

#ifndef __GrRect_i32_h__
#define __GrRect_i32_h__



#include "GrTypes.h"
#import <Cocoa/Cocoa.h>



class GrVec2;



class GrRect_i32 {
	
public:
	int32_t ivX = 0;
	int32_t ivY = 0;
	int32_t ivWidth = 0;
	int32_t ivHeight = 0;
	
public:
	GrRect_i32() noexcept {}
	GrRect_i32(int32_t x, int32_t y, int32_t width, int32_t height) noexcept : ivX(x), ivY(y), ivWidth(width), ivHeight(height) {}

	
	virtual void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout) const noexcept;

	
	// Operator overloading

	bool operator == (const GrRect_i32 &v) const {
		return ivX == v.ivX && ivY == v.ivY && ivWidth == v.ivWidth && ivHeight == v.ivHeight;
	}
	
	bool operator != (const GrRect_i32 &v) const {
		return ivX != v.ivX || ivY != v.ivY || ivWidth != v.ivWidth || ivHeight != v.ivHeight;
	}

	
	// Get

	void getPoints(GrVec2i *outPoints) const noexcept;
	void glVertices(GLfloat *vertices) const noexcept;
	NSRect getNSRect() const noexcept;

	bool usable() { return ivWidth > 0 && ivHeight > 0; }

	
	// Set
	
	void set(int32_t x, int32_t y, int32_t width, int32_t height) noexcept { ivX = x; ivY = y; ivWidth = width; ivHeight = height;}
	void set(int32_t width, int32_t height) noexcept { ivWidth = width; ivHeight = height; }
	void set(const GrRect_i32 &rect, int32_t insetSize) noexcept;
	void set(const GrVec2i &center, int32_t radius) noexcept;

	void zero() noexcept {  ivX = ivY = ivWidth = ivHeight = 0; }

	
	// Modify

	void makeValidForArea(int32_t width, int32_t height) noexcept;
	
	
	//

	bool hit(const GrVec2d &pos) const noexcept;;
	
};



#endif
