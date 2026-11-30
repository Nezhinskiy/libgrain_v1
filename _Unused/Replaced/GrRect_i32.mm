//
//  GrRect_i32.mm
//  GrLib
//
//  Created by Roald Christesen on 23.11.15.
//  Copyright (c) 2015 Roald Christesen. All rights reserved.
//

#include "GrRect_i32.h"
#include "Gr.h"
#include "GrLog.h"



void GrRect_i32::writeLog(const char *name, int16_t indent, FILE *stream) const noexcept {
	
	GrLog log(stream, indent);
	
	log.startLabel(name, "GrRect_i32");
	log.putReal32(ivX, ivY);
	log.putComma();
	log.putReal32(ivWidth, ivHeight);
	log.newLine();
}



/*
 *	Get
 *
 ********************************************************************************/



void GrRect_i32::getPoints(GrVec2i *outPoints) const noexcept {
	
	if (outPoints) {
		outPoints[0].set(ivX, ivY);
		outPoints[1].set(ivX + ivWidth, ivY);
		outPoints[2].set(ivX + ivWidth, ivY + ivHeight);
		outPoints[3].set(ivX, ivY + ivHeight);
	}
}



void GrRect_i32::glVertices(GLfloat *vertices) const noexcept {
	
	if (vertices) {
		vertices[0] = vertices[6] = ivX;
		vertices[1] = vertices[3] = ivY;
		vertices[2] = vertices[4] = ivX + ivWidth;
		vertices[5] = vertices[7] = ivY + ivHeight;
	}
}



NSRect GrRect_i32::getNSRect() const noexcept {
	
	return NSMakeRect((CGFloat)ivX, (CGFloat)ivY, (CGFloat)ivWidth, (CGFloat)ivHeight);
}



/*
 *	Set
 *
 ********************************************************************************/



void GrRect_i32::set(const GrRect_i32 &rect, int32_t insetSize) noexcept {

	ivX = rect.ivX + insetSize;
	ivY = rect.ivY + insetSize;
	ivWidth = rect.ivWidth - 2 * insetSize;
	ivHeight = rect.ivHeight - 2 * insetSize;
}



void GrRect_i32::set(const GrVec2i &center, int32_t radius) noexcept {

	ivX = center.ivX - radius;
	ivY = center.ivY - radius;
	ivWidth = ivHeight = 2 * radius;
}



/*
 *	Modify
 *
 ********************************************************************************/



void GrRect_i32::makeValidForArea(int32_t width, int32_t height) noexcept {
	
	if (ivX < 0) {
		width += ivX;
		ivX = 0;
	}

	if (ivY < 0) {
		height += ivY;
		ivY = 0;
	}
	
	if (ivX >= width)
		width = 0;

	if (ivY >= height)
		height = 0;
	
	if (ivX + width > width)
		width = width - ivX;
	
	if (ivY + height > height)
		height = height - ivY;
}



/*
 *	Set
 *
 ********************************************************************************/



bool GrRect_i32::hit(const GrVec2d &pos) const noexcept {
	
	return (pos.ivX >= ivX && pos.ivX < ivX + ivWidth && pos.ivY >= ivY && pos.ivY < ivY + ivHeight);
}

