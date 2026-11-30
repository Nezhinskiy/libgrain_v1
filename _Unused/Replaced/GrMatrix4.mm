//
//  GrMatrix.mm
//  GrLib
//
//  Created by Roald Christesen on 26.08.12.
//  Copyright 2012 __MyCompanyName__. All rights reserved.
//

#include "GrMatrix4.h"
#include "Gr.h"
#include "GrColor.h"
#include "GrCIEXYZ.h"
#include "GrCSVString.h"
#include "GrLog.h"



void GrMatrix4::writeLog(const char *name, int16_t indent, FILE *stream) const noexcept {
	
	GrLog log(stream, indent);
	
	log.startLabelRight(name, "GrMatrix4");

	const real64_t *ptr = getPtr();

	log.real64(nullptr, ptr, 4);
	log.real64(nullptr, &ptr[4], 4);
	log.real64(nullptr, &ptr[8], 4);
	log.real64(nullptr, &ptr[12], 4);
}



void GrMatrix4::getReal32Values(real32_t *outData) noexcept {

	if (outData) {
		real64_t *p = &ivValues[0][0];
		for (int32_t i = 0; i < 16; i++)
			*outData++ = *p++;
	}
}



void GrMatrix4::set(const real64_t *values, bool rowOrder) noexcept {
	
	if (values) {
		real64_t *m = getMutablePtr();
		if (rowOrder) {
			memcpy(m, values, sizeof(real64_t) * 16);
		}
		else {
			m[0] = values[0];  m[4] = values[1];  m[8]  = values[2];  m[12] = values[3];
			m[1] = values[4];  m[5] = values[5];  m[9]  = values[6];  m[13] = values[7];
			m[2] = values[8];  m[6] = values[9];  m[10] = values[10]; m[14] = values[11];
			m[3] = values[12]; m[7] = values[13]; m[11] = values[14]; m[15] = values[15];
		}
	}
}



void GrMatrix4::clear() noexcept {
	
	real64_t *d = getMutablePtr();
	*d++ = 0.0; *d++ = 0.0; *d++ = 0.0; *d++ = 0.0;
	*d++ = 0.0; *d++ = 0.0; *d++ = 0.0; *d++ = 0.0;
	*d++ = 0.0; *d++ = 0.0; *d++ = 0.0; *d++ = 0.0;
	*d++ = 0.0; *d++ = 0.0; *d++ = 0.0; *d++ = 0.0;
}



void GrMatrix4::identity() noexcept {

	real64_t *d = getMutablePtr();
	*d++ = 1.0; *d++ = 0.0; *d++ = 0.0; *d++ = 0.0;
	*d++ = 0.0; *d++ = 1.0; *d++ = 0.0; *d++ = 0.0;
	*d++ = 0.0; *d++ = 0.0; *d++ = 1.0; *d++ = 0.0;
	*d++ = 0.0; *d++ = 0.0; *d++ = 0.0; *d++ = 1.0;
}



void GrMatrix4::transpose() noexcept {
	
	real64_t *m = getMutablePtr();
	real64_t temp;

	temp = m[1];  m[1]  = m[4];  m[4]  = temp;
	temp = m[2];  m[2]  = m[8];  m[8]  = temp;
	temp = m[3];  m[3]  = m[12]; m[12] = temp;
	temp = m[6];  m[6]  = m[9];  m[9]  = temp;
	temp = m[7];  m[7]  = m[13]; m[13] = temp;
	temp = m[11]; m[11] = m[14]; m[14] = temp;
}



real64_t GrMatrix4::determinant() const noexcept {

	const real64_t *m = getPtr();

	return
		m[0]  * coFactor(m[5], m[9], m[13], m[6], m[10], m[14], m[7], m[11], m[15]) -
		m[4]  * coFactor(m[1], m[9], m[13], m[2], m[10], m[14], m[3], m[11], m[15]) +
		m[8]  * coFactor(m[1], m[5], m[13], m[2], m[6],  m[14], m[3], m[7],  m[15]) -
		m[12] * coFactor(m[1], m[5], m[9],  m[2], m[6],  m[10], m[3], m[7],  m[11]);
}



bool GrMatrix4::invert(GrMatrix4 &outMatrix) const noexcept {

	const real64_t *m = getPtr();
	real64_t *d = outMatrix.getMutablePtr();
	
	
	// Get cofactors of minor matrices
	
	real64_t cf0 = coFactor(m[5], m[6], m[7], m[9], m[10], m[11], m[13], m[14], m[15]);
	real64_t cf1 = coFactor(m[4], m[6], m[7], m[8], m[10], m[11], m[12], m[14], m[15]);
	real64_t cf2 = coFactor(m[4], m[5], m[7], m[8], m[9],  m[11], m[12], m[13], m[15]);
	real64_t cf3 = coFactor(m[4], m[5], m[6], m[8], m[9],  m[10], m[12], m[13], m[14]);
	
	
	// Get determinant

	real64_t det = m[0] * cf0 - m[1] * cf1 + m[2] * cf2 - m[3] * cf3;
	if (fabs(det) < DBL_EPSILON) {
		outMatrix.identity();
		return false;
	}

    
	// Get rest of cofactors for adj(M)

	real64_t cf4  = coFactor(m[1], m[2], m[3], m[9], m[10], m[11], m[13], m[14], m[15]);
	real64_t cf5  = coFactor(m[0], m[2], m[3], m[8], m[10], m[11], m[12], m[14], m[15]);
	real64_t cf6  = coFactor(m[0], m[1], m[3], m[8], m[9],  m[11], m[12], m[13], m[15]);
	real64_t cf7  = coFactor(m[0], m[1], m[2], m[8], m[9],  m[10], m[12], m[13], m[14]);
	
	real64_t cf8  = coFactor(m[1], m[2], m[3], m[5], m[6],  m[7],  m[13], m[14], m[15]);
	real64_t cf9  = coFactor(m[0], m[2], m[3], m[4], m[6],  m[7],  m[12], m[14], m[15]);
	real64_t cf10 = coFactor(m[0], m[1], m[3], m[4], m[5],  m[7],  m[12], m[13], m[15]);
	real64_t cf11 = coFactor(m[0], m[1], m[2], m[4], m[5],  m[6],  m[12], m[13], m[14]);
	
	real64_t cf12 = coFactor(m[1], m[2], m[3], m[5], m[6],  m[7],  m[9],  m[10], m[11]);
	real64_t cf13 = coFactor(m[0], m[2], m[3], m[4], m[6],  m[7],  m[8],  m[10], m[11]);
	real64_t cf14 = coFactor(m[0], m[1], m[3], m[4], m[5],  m[7],  m[8],  m[9],  m[11]);
	real64_t cf15 = coFactor(m[0], m[1], m[2], m[4], m[5],  m[6],  m[8],  m[9],  m[10]);
	
    
	// Build inverse matrix = adj(M) / det(M)
	// Adjugate of M is the transpose of the cofactor matrix of M
	
	real64_t invDet = 1.0 / det;
	
	d[0]  =  invDet * cf0;
	d[1]  = -invDet * cf4;
	d[2]  =  invDet * cf8;
	d[3]  = -invDet * cf12;
	
	d[4]  = -invDet * cf1;
	d[5]  =  invDet * cf5;
	d[6]  = -invDet * cf9;
	d[7]  =  invDet * cf13;
	
	d[8]  =  invDet * cf2;
	d[9]  = -invDet * cf6;
	d[10] =  invDet * cf10;
	d[11] = -invDet * cf14;
	
	d[12] = -invDet * cf3;
	d[13] =  invDet * cf7;
	d[14] = -invDet * cf11;
	d[15] =  invDet * cf15;
	
	return true;
}



void GrMatrix4::mul(const GrMatrix4 &matrix, GrMatrix4 &outMatrix) const noexcept {

	const real64_t *a = getPtr();
	const real64_t *b = matrix.getPtr();
	
	real64_t temp[16];

	temp[0]  = a[0]  * b[0] + a[1]  * b[4] + a[2]  * b[8]  + a[3]  * b[12];
	temp[1]  = a[0]  * b[1] + a[1]  * b[5] + a[2]  * b[9]  + a[3]  * b[13];
	temp[2]  = a[0]  * b[2] + a[1]  * b[6] + a[2]  * b[10] + a[3]  * b[14];
	temp[3]  = a[0]  * b[3] + a[1]  * b[7] + a[2]  * b[11] + a[3]  * b[15];
	temp[4]  = a[4]  * b[0] + a[5]  * b[4] + a[6]  * b[8]  + a[7]  * b[12];
	temp[5]  = a[4]  * b[1] + a[5]  * b[5] + a[6]  * b[9]  + a[7]  * b[13];
	temp[6]  = a[4]  * b[2] + a[5]  * b[6] + a[6]  * b[10] + a[7]  * b[14];
	temp[7]  = a[4]  * b[3] + a[5]  * b[7] + a[6]  * b[11] + a[7]  * b[15];
	temp[8]  = a[8]  * b[0] + a[9]  * b[4] + a[10] * b[8]  + a[11] * b[12];
	temp[9]  = a[8]  * b[1] + a[9]  * b[5] + a[10] * b[9]  + a[11] * b[13];
	temp[10] = a[8]  * b[2] + a[9]  * b[6] + a[10] * b[10] + a[11] * b[14];
	temp[11] = a[8]  * b[3] + a[9]  * b[7] + a[10] * b[11] + a[11] * b[15];
	temp[12] = a[12] * b[0] + a[13] * b[4] + a[14] * b[8]  + a[15] * b[12];
	temp[13] = a[12] * b[1] + a[13] * b[5] + a[14] * b[9]  + a[15] * b[13];
	temp[14] = a[12] * b[2] + a[13] * b[6] + a[14] * b[10] + a[15] * b[14];
	temp[15] = a[12] * b[3] + a[13] * b[7] + a[14] * b[11] + a[15] * b[15];

	memcpy(outMatrix.getMutablePtr(), temp, 16 * sizeof(real64_t));
}



void GrMatrix4::translate(real64_t tx, real64_t ty, real64_t tz) noexcept {
	
	GrMatrix4 m;

	m.ivValues[0][3] = tx;
	m.ivValues[1][3] = ty;
	m.ivValues[2][3] = tz;

	*this *= m;
}



void GrMatrix4::scale(real64_t sx, real64_t sy, real64_t sz) noexcept {

	GrMatrix4 m;

	m.ivValues[0][0] = sx;
	m.ivValues[1][1] = sy;
	m.ivValues[2][2] = sz;
	
	*this *= m;
}



void GrMatrix4::rotate(real64_t angle, real64_t x, real64_t y, real64_t z) noexcept {

	real64_t rad = angle * GR_DEG2RAD;
	real64_t c = cos(rad);
	real64_t cc = 1.0 - c;
	real64_t s = sin(rad);
	real64_t len = sqrt(x * x + y * y + z * z);
	x /= len;
	y /= len;
	z /= len;


	GrMatrix4 m;

	m.ivValues[0][0] = x * x + (1.0 - x * x) * c;
	m.ivValues[0][1] = x * y * cc + z * s;
	m.ivValues[0][2] = x * z * cc - y * s;
	m.ivValues[0][3] = 0.0;
	
	m.ivValues[1][0] = x * y * cc - z * s;
	m.ivValues[1][1] = y * y + (1.0 - y * y) * c;
	m.ivValues[1][2] = y * z * cc + x * s;
	m.ivValues[1][3] = 0.0;
	
	m.ivValues[2][0] = x * z * cc + y * s;
	m.ivValues[2][1] = y * z * cc - x * s;
	m.ivValues[2][2] = z * z + (1.0 - z * z) * c;
	m.ivValues[2][3] = 0.0;
	
	m.ivValues[3][0] = 0.0;
	m.ivValues[3][1] = 0.0;
	m.ivValues[3][2] = 0.0;
	m.ivValues[3][3] = 1.0;

	*this *= m;
}



void GrMatrix4::rotate(real64_t angle, const GrVec3 &axis) noexcept {
	
	rotate(angle, axis.ivX, axis.ivY, axis.ivZ);
}



void GrMatrix4::rotateX(real64_t angle) noexcept {
	
    real64_t c = cos(angle * GR_DEG2RAD);
    real64_t s = sin(angle * GR_DEG2RAD);

	GrMatrix4 m;
	m.ivValues[1][1] = c;
	m.ivValues[1][2] = -s;
	m.ivValues[2][1] = s;
	m.ivValues[2][2] = c;
	
	*this *= m;
}



void GrMatrix4::rotateY(real64_t angle) noexcept {
	
	real64_t c = cos(angle * GR_DEG2RAD);
	real64_t s = sin(angle * GR_DEG2RAD);
	
	GrMatrix4 m;
	m.ivValues[0][0] = c;
	m.ivValues[0][2] = s;
	m.ivValues[2][0] = -s;
	m.ivValues[2][2] = c;
	
	*this *= m;
}



void GrMatrix4::rotateZ(real64_t angle) noexcept {
	
	real64_t c = cos(angle * GR_DEG2RAD);
	real64_t s = sin(angle * GR_DEG2RAD);
	
	GrMatrix4 m;
	m.ivValues[0][0] = c;
	m.ivValues[0][1] = -s;
	m.ivValues[1][0] = s;
	m.ivValues[1][1] = c;
	
	*this *= m;
}



void GrMatrix4::transformPos(GrVec3 &pos) noexcept {
	
	real64_t x = ivValues[0][0] * pos.ivX + ivValues[0][1] * pos.ivY + ivValues[0][2] * pos.ivZ + ivValues[0][3];
	real64_t y = ivValues[1][0] * pos.ivX + ivValues[1][1] * pos.ivY + ivValues[1][2] * pos.ivZ + ivValues[1][3];
	real64_t z = ivValues[2][0] * pos.ivX + ivValues[2][1] * pos.ivY + ivValues[2][2] * pos.ivZ + ivValues[2][3];
	real64_t w = ivValues[3][0] * pos.ivX + ivValues[3][1] * pos.ivY + ivValues[3][2] * pos.ivZ + ivValues[3][3];
	
	if (w != 0.0 && w != 1.0) {

		pos.ivX = x / w;
		pos.ivY = y / w;
		pos.ivZ = z / w;
	}
	else {
		
		pos.ivX = x;
		pos.ivY = y;
		pos.ivZ = z;
	}
}



void GrMatrix4::transformPos(real64_t *data, int32_t n) noexcept {
	
	if (data) {

		real64_t *d = data;
		for (int32_t i = 0; i < n; i++) {
		
			real64_t x = ivValues[0][0] * d[0] + ivValues[0][1] * d[1] + ivValues[0][2] * d[2] + ivValues[0][3];
			real64_t y = ivValues[1][0] * d[0] + ivValues[1][1] * d[1] + ivValues[1][2] * d[2] + ivValues[1][3];
			real64_t z = ivValues[2][0] * d[0] + ivValues[2][1] * d[1] + ivValues[2][2] * d[2] + ivValues[2][3];
			real64_t w = ivValues[3][0] * d[0] + ivValues[3][1] * d[1] + ivValues[3][2] * d[2] + ivValues[3][3];
	
			if (w != 0.0 && w != 1.0) {

				d[0] = x / w;
				d[1] = y / w;
				d[2] = z / w;
			}
			else {

				d[0] = x;
				d[1] = y;
				d[2] = z;
			}
			
			d += 3;
		}
	}
}



void GrMatrix4::transformDir(GrVec3 &dir) noexcept {
	
	real64_t x = ivValues[0][0] * dir.ivX + ivValues[0][1] * dir.ivY + ivValues[0][2] * dir.ivZ;
	real64_t y = ivValues[1][0] * dir.ivX + ivValues[1][1] * dir.ivY + ivValues[1][2] * dir.ivZ;
	real64_t z = ivValues[2][0] * dir.ivX + ivValues[2][1] * dir.ivY + ivValues[2][2] * dir.ivZ;
	real64_t w = ivValues[3][0] * dir.ivX + ivValues[3][1] * dir.ivY + ivValues[3][2] * dir.ivZ;
	
	if (w != 0.0 && w != 1.0) {
		
		dir.ivX = x / w;
		dir.ivY = y / w;
		dir.ivZ = z / w;
	}
	else {
		
		dir.ivX = x;
		dir.ivY = y;
		dir.ivZ = z;
	}
}



void GrMatrix4::transformDir(real64_t *data, int32_t n) noexcept {
	
	if (data) {
		
		real64_t *d = data;
		for (int32_t i = 0; i < n; i++) {
			
			real64_t x = ivValues[0][0] * d[0] + ivValues[0][1] * d[1] + ivValues[0][2] * d[2];
			real64_t y = ivValues[1][0] * d[0] + ivValues[1][1] * d[1] + ivValues[1][2] * d[2];
			real64_t z = ivValues[2][0] * d[0] + ivValues[2][1] * d[1] + ivValues[2][2] * d[2];
			real64_t w = ivValues[3][0] * d[0] + ivValues[3][1] * d[1] + ivValues[3][2] * d[2];
			
			if (w != 0.0 && w != 1.0) {
				
				d[0] = x / w;
				d[1] = y / w;
				d[2] = z / w;
			}
			else {
				
				d[0] = x;
				d[1] = y;
				d[2] = z;
			}
			
			d += 3;
		}
	}
}



void GrMatrix4::ortho(real64_t left, real64_t right, real64_t bottom, real64_t top, real64_t back, real64_t front) noexcept {

	//	Right hand coordinate system

	real64_t tx = -(right + left) / (right - left);
	real64_t ty = -(top + bottom) / (top - bottom);
	real64_t tz = -(back + front) / (back - front);
	
	ivValues[0][0] = 2.0 / (right - left);
	ivValues[1][0] = 0.0;
	ivValues[2][0] = 0.0;
	ivValues[3][0] = tx;

	ivValues[0][1] = 0.0;
	ivValues[1][1] = 2.0 / (top - bottom);
	ivValues[2][1] = 0.0;
	ivValues[3][1] = ty;

	ivValues[0][2] = 0.0;
	ivValues[1][2] = 0.0;
	ivValues[2][2] = 2.0 / (back - front);
	ivValues[3][2] = tz;
	
	ivValues[0][3] = 0.0;
	ivValues[1][3] = 0.0;
	ivValues[2][3] = 0.0;
	ivValues[3][3] = 1.0;
}



void GrMatrix4::lookAt(const GrVec3 &eye, const GrVec3 &target, const GrVec3 &up) noexcept {

	//	Right hand coordinate system
	
	GrVec3 forward = eye - target;
	forward.normalize();
	GrVec3 right = up.getCross(forward);
	right.normalize();
	GrVec3 up2 = forward.getCross(right);


	ivValues[0][0] = right.ivX;
	ivValues[1][0] = up2.ivX;
	ivValues[2][0] = forward.ivX;
	ivValues[3][0] = 0.0;

	ivValues[0][1] = right.ivY;
	ivValues[1][1] = up2.ivY;
	ivValues[2][1] = forward.ivY;
	ivValues[3][0] = 0.0;

	ivValues[0][2] = right.ivZ;
	ivValues[1][2] = up2.ivZ;
	ivValues[2][2] = forward.ivZ;
	ivValues[3][0] = 0.0;

	ivValues[0][3] = -right.getDot(eye);
	ivValues[1][3] = -up2.getDot(eye);
	ivValues[2][3] = -forward.getDot(eye);
	ivValues[3][3] = 1.0;
}



void GrMatrix4::perspective(real64_t fov, real64_t aspect, real64_t near, real64_t far) noexcept {

	//	Right hand coordinate system
	//	near > 0
	//	far > near

	real64_t f = 1.0 / tanf(fov / 180 * M_PI / 2.0);

	ivValues[0][0] = f / aspect;
	ivValues[1][0] = 0.0;
	ivValues[2][0] = 0.0;
	ivValues[3][0] = 0.0;
	
	ivValues[0][1] = 0.0;
	ivValues[1][1] = f;
	ivValues[2][1] = 0.0;
	ivValues[3][1] = 0.0;
	
	ivValues[0][2] = 0.0;
	ivValues[1][2] = 0.0;
	ivValues[2][2] = (far + near) / (near - far);
	ivValues[3][2] = -1.0;
	
	ivValues[0][3] = 0.0;
	ivValues[1][3] = 0.0;
	ivValues[2][3] = (2 * far * near) / (near - far);
	ivValues[3][3] = 0.0;
}



inline real64_t GrMatrix4::coFactor(real64_t m0, real64_t m1, real64_t m2, real64_t m3, real64_t m4, real64_t m5, real64_t m6, real64_t m7, real64_t m8) const noexcept {
	
    return m0 * (m4 * m8 - m5 * m7) - m1 * (m3 * m8 - m5 * m6) + m2 * (m3 * m7 - m4 * m6);
}
