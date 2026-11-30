//
//  GrainColor_r32.mm
//
//  Created by Roald Christesen on 18.11.15.
//
//


#include "GrainColor_r32.h"
#include "GrainLog.h"
#include "Grain.h"
#include <math.h>

#import <OpenGL/gl.h>



GrainColor_r32::GrainColor_r32() {
	colorModel = GrainColorModel::RGB;
	components[0] = components[1] = components[2] = components[3] = 0.0f;
}



GrainColor_r32::GrainColor_r32(GrainColorModel colorModel) {
	this->colorModel = colorModel;
	components[0] = components[1] = components[2] = components[3] = 0.0f;
}



GrainColor_r32::GrainColor_r32(GrainColor_r32 *color) {
	if (color)
		*this = *color;
	else
		setRGB(0.0f, 0.0f, 0.0f);
}



void GrainColor_r32::set(GrainColorModel colorModel, real32_t c0, real32_t c1, real32_t c2, real32_t c3) {
	this->colorModel = colorModel;
	components[0] = c0;
	components[1] = c1;
	components[2] = c2;
	components[3] = c3;
}



void GrainColor_r32::set(real32_t c0, real32_t c1, real32_t c2) {
	components[0] = c0;
	components[1] = c1;
	components[2] = c2;
}



void GrainColor_r32::set(real32_t c0, real32_t c1, real32_t c2, real32_t c3) {
	components[0] = c0;
	components[1] = c1;
	components[2] = c2;
	components[3] = c3;
}



void GrainColor_r32::setRGB(real32_t r, real32_t g, real32_t b) {
	this->colorModel = GrainColorModel::RGB;
	components[0] = r;
	components[1] = g;
	components[2] = b;
}



void GrainColor_r32::convertToModel(GrainColorModel colorModel) {
// TODO: ...
}



void GrainColor_r32::read3(real32_t *out) {
	*out++ = components[0];
	*out++ = components[1];
	*out = components[2];
}



void GrainColor_r32::read4(real32_t *out) {
	*out++ = components[0];
	*out++ = components[1];
	*out++ = components[2];
	*out = components[3];
}



void GrainColor_r32::writeLog(const char *name, int16_t indent, FILE *stream) {
	GrainLogString(stream, indent, name ? name : "GrainColor_r32");

	indent++;
	GrainLog(stream, indent, "colorModel %d\n", colorModel);

	int32_t componentCount = Grain::colorModelComponentsPerPixel(colorModel);
	for (int32_t i = 0; i < componentCount; i++)
		GrainLog(stream, indent, "component %d: %f\n", i, components[i]);
}

