//
//  GrVec3.mm
//	GrLib
//
//  Created by Roald Christesen on 23.09.13.
//
//


#include "GrVec3.h"
#include "GrMatrix3.h"
#include "GrLog.h"
#include <math.h>

#import <OpenGL/gl3.h>



/*
 *	GrVec3
 *
 ********************************************************************************/



void GrVec3::writeLog(const char *name, int16_t indent, FILE *stream) const noexcept {
	
	GrLog log(stream, indent);
	log.real64(name ? name : "GrVec3", ivX, ivY, ivZ);
}



real64_t GrVec3::getDot(const GrVec3 &v) const noexcept {
	
	return ivX * v.ivX + ivY * v.ivY + ivZ * v.ivZ;
}



GrVec3 GrVec3::getCross(const GrVec3 &v) const noexcept {
	
	return GrVec3(ivY * v.ivZ - ivZ * v.ivY, ivZ * v.ivX - ivX * v.ivZ, ivX * v.ivY - ivY * v.ivX);
}



real64_t GrVec3::getDistance(const GrVec3 &v) const noexcept {
	
	real64_t dx = v.ivX - ivX;
	real64_t dy = v.ivY - ivY;
	real64_t dz = v.ivZ - ivZ;
	return sqrt(dx * dx + dy * dy + dz * dz);
}



real64_t GrVec3::getAngle(const GrVec3 &v) const noexcept {

	real64_t dot = ivX * v.ivX + ivY * v.ivY + ivZ * v.ivZ;
	real64_t lenSq1 = ivX * ivX + ivY * ivY + ivZ * ivZ;
	real64_t lenSq2 = v.ivX * v.ivX + v.ivY * v.ivY + v.ivZ * v.ivZ;
	return acos(dot / sqrt(lenSq1 * lenSq2)) * GR_RAD2DEG;
}



real64_t GrVec3::normalize() noexcept {

	real64_t l = getLength();
	
	if (l != 0.0) {
		ivX /= l;
		ivY /= l;
		ivZ /= l;
	}
	
	return l;
}



void GrVec3::rotateX(real64_t angle) noexcept {

	real64_t c = cos(angle * GR_DEG2RAD);
	real64_t s = sin(angle * GR_DEG2RAD);
	real64_t y = c * ivY - s * ivZ;
	real64_t z = s * ivY + c * ivZ;

	ivY = y;
	ivZ = z;
}



void GrVec3::rotateY(real64_t angle) noexcept {
	
	real64_t c = cos(angle * GR_DEG2RAD);
	real64_t s = sin(angle * GR_DEG2RAD);
	real64_t x = c * ivX + s * ivZ;
	real64_t z = s * -ivX + c * ivZ;
	
	ivX = x;
	ivZ = z;
}



void GrVec3::rotateZ(real64_t angle) noexcept {
	
	real64_t c = cos(angle * GR_DEG2RAD);
	real64_t s = sin(angle * GR_DEG2RAD);
	real64_t x = c * ivX - s * ivY;
	real64_t y = s * ivX + c * ivY;

	ivX = x;
	ivY = y;
}



void GrVec3::transform(const GrMatrix3 &matrix) noexcept {

	const real64_t *m = matrix.getPtr();
		
	real64_t x = m[0] * ivX + m[1] * ivY + m[2] * ivZ;
	real64_t y = m[3] * ivX + m[4] * ivY + m[5] * ivZ;
	real64_t z = m[6] * ivX + m[7] * ivY + m[8] * ivZ;
		
	ivX = x;
	ivY = y;
	ivZ = z;
}
