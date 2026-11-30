//
//  GrVec2.h
//  GrLib
//
//  Created by Roald Christesen on 21.03.14.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//

#ifndef __GrVec2_h__
#define __GrVec2_h__



#import <Cocoa/Cocoa.h>
#include "Gr.h"
#include "GrTypes.h"
#include <math.h>



class GrLine;
class GrRect;
class GrRGB;
class GrQuadrilateral;



class GrVec2_i32 {

public:
	int32_t ivX = 0, ivY = 0;
	
public:
	GrVec2_i32() noexcept {}
	GrVec2_i32(int32_t x, int32_t y) noexcept : ivX(x), ivY(y) {}
	GrVec2_i32(GrVec2_i32 &v) noexcept { *this = v; }
	
	void set(int32_t x, int32_t y) noexcept { ivX = x; ivY = y; }

	NSPoint getNSPoint() const noexcept { return NSMakePoint(ivX, ivY); }
};



class GrVec2 {

public:
	real64_t ivX = 0.0, ivY = 0.0;
	
public:
	GrVec2() noexcept {}
	GrVec2(real64_t x, real64_t y) noexcept : ivX(x), ivY(y) {}
	GrVec2(NSSize size) { ivX = (real64_t)size.width; ivY = (real64_t)size.height; }
	GrVec2(NSPoint point) noexcept : ivX((real64_t)point.x), ivY((real64_t)point.y) {}
	GrVec2(const char *csv) noexcept { set(csv); }

	virtual void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout) const noexcept;

	
	// Operator overloading

	GrVec2& operator = (const GrVec2_i32 &v) { ivX = v.ivX; ivY = v.ivY; return *this; }
	GrVec2& operator = (const NSSize size) { ivX = (real64_t)size.width; ivY = (real64_t)size.height; return *this; }
	GrVec2& operator = (const NSPoint point) { ivX = (real64_t)point.x; ivY = (real64_t)point.y; return *this; }


	bool operator == (const GrVec2 &v) const { return ivX == v.ivX && ivY == v.ivY; }
	bool operator != (const GrVec2 &v) const { return ivX != v.ivX || ivY != v.ivY; }

	GrVec2 operator + (const GrVec2 &v) const { return GrVec2(ivX + v.ivX, ivY + v.ivY); }
	GrVec2 operator + (const GrVec2_i32 &v) const { return GrVec2(ivX + v.ivX, ivY + v.ivY); }
	GrVec2 operator - (const GrVec2 &v) const { return GrVec2(ivX - v.ivX, ivY - v.ivY); }
	GrVec2 operator - (const GrVec2_i32 &v) const { return GrVec2(ivX - v.ivX, ivY - v.ivY); }
	GrVec2 operator * (const GrVec2 &v) const { return GrVec2(ivX * v.ivX, ivY * v.ivY); }
	GrVec2 operator * (const GrVec2_i32 &v) const { return GrVec2(ivX * v.ivX, ivY * v.ivY); }
	GrVec2 operator * (const real64_t v) const { return GrVec2(ivX * v, ivY * v); }
	GrVec2 operator / (const GrVec2 &v) const { return GrVec2(ivX / v.ivX, ivY / v.ivY); }
	GrVec2 operator / (const GrVec2_i32 &v) const { return GrVec2(ivX / v.ivX, ivY / v.ivY); }
	GrVec2 operator / (const real64_t v) const { return GrVec2(ivX / v, ivY / v); }

	GrVec2& operator += (const GrVec2 &v) { ivX += v.ivX; ivY += v.ivY; return *this; }
	GrVec2& operator += (const GrVec2_i32 &v) { ivX += v.ivX; ivY += v.ivY; return *this; }
	GrVec2& operator -= (const GrVec2 &v) { ivX -= v.ivX; ivY -= v.ivY; return *this; }
	GrVec2& operator -= (const GrVec2_i32 &v) { ivX -= v.ivX; ivY -= v.ivY; return *this; }
	GrVec2& operator *= (const GrVec2 &v) { ivX *= v.ivX; ivY *= v.ivY; return *this; }
	GrVec2& operator *= (const GrVec2_i32 &v) { ivX *= v.ivX; ivY *= v.ivY; return *this; }
	GrVec2& operator *= (const real64_t v) { ivX *= v; ivY *= v; return *this; }
	GrVec2& operator /= (const GrVec2 &v) { ivX /= v.ivX; ivY /= v.ivY; return *this; }
	GrVec2& operator /= (const GrVec2_i32 &v) { ivX /= v.ivX; ivY /= v.ivY; return *this; }
	GrVec2& operator /= (const real64_t v) { ivX /= v; ivY /= v; return *this; }

	
	// Get
	
	real64_t *getPtr() const noexcept { return (real64_t *)&ivX; }
	GLfloat *glPtr() const noexcept { return (GLfloat *)&ivX; }	// TODO:!!!!!! WRONG!
	
	NSPoint getNSPoint() const noexcept { return NSMakePoint(ivX, ivY); }
	NSPoint getNSPoint(const GrQuadrilateral &quadrilateral) const noexcept;
	CGPoint getCGPoint() const noexcept { return CGPointMake(ivX, ivY); }

	GrVec2 getOpposite() const noexcept { return GrVec2(-ivX, -ivY); }
	GrVec2 getNormalized() const noexcept;

	real64_t getLength() const noexcept { return sqrt(ivX * ivX + ivY * ivY); }
	real64_t getDistance(const GrVec2 &v) const noexcept;
	real64_t getDot(const GrVec2 &v) const noexcept;
	real64_t getAngle(const GrVec2 &v) const noexcept;
	real64_t getAngle(const GrVec2 &a, const GrVec2 &b) const noexcept;
	real64_t getSign(const GrVec2 &a, const GrVec2 &b) const noexcept;

	bool isNumber() const noexcept { return ivX == ivX && ivY == ivY; }
	bool isHorizontal() const noexcept { return fabs(ivX) > fabs(ivY); }
	bool isVertical() const noexcept { return fabs(ivY) > fabs(ivX); }
	

	// Set
	
	void zero() noexcept { ivX = ivY = 0.0; }
	void right() noexcept { ivX = 1.0; ivY = 0.0; }
	void left() noexcept { ivX = -1.0; ivY = 0.0; }
	void up() noexcept { ivX = 0.0; ivY = 1.0; }
	void down() noexcept { ivX = 0.0; ivY = -1.0; }

	void set(real64_t x, real64_t y) noexcept { ivX = x; ivY = y; }
	void set(const char *csv) noexcept;

	void set(const GrVec2 &a, const GrVec2 &b, real64_t t) noexcept;
	void set(const GrLine &line, real64_t t) noexcept;

	
	// Modify

	real64_t normalize() noexcept;

	void flip() noexcept { ivX = -ivX; ivY = -ivY; }
	void flipX() noexcept { ivX = -ivX; }
	void flipY() noexcept { ivY = -ivY; }
	
	void add(real64_t x, real64_t y) noexcept { ivX += x; ivY += y; }
	void addX(real64_t x) noexcept { ivX += x; }
	void addY(real64_t y) noexcept { ivY += y; }

	void scale(real64_t sx, real64_t sy) noexcept { ivX *= sx; ivY *= sy; }
	void scaleCentered(const GrVec2 &center, real64_t scale) noexcept;
	void setLength(real64_t length) noexcept;

	void rotateRad(real64_t rad) noexcept;
	void rotate(real64_t angle) noexcept;
	void rotate(real64_t angle, const GrVec2 &pivot) noexcept;

	void clampLength(real64_t max) noexcept;
	void clampLength(real64_t min, real64_t max) noexcept;
	
	void clampToRect(const GrRect &rect) noexcept;
	void clampToRect(real64_t width, real64_t height) noexcept;
	
	void lerp(GrVec2 &v, real64_t f) noexcept;

	
	// Hit
	
	bool hitTriangle(const GrVec2 &p1, const GrVec2 &p2, const GrVec2 &p3) const noexcept;
	bool hit(const GrRect &rect) const noexcept;
	bool hit(NSRect nsRect) const noexcept;

	
	// Utilities

	void setBySpatialPos(const GrVec2 &spatialPos) noexcept;
	GrVec2 getSpatialPos() const noexcept;
	GrRGB getAudioPositionColor(real32_t value = 0.8f) const noexcept;
	void getAudioPositionColor(real32_t *outRGB, real32_t value = 0.65f) const noexcept;
};



#endif
