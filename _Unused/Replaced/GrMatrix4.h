//
//  GrMatrix4.h
//  GrLib
//
//  Created by Roald Christesen on 26.08.12.
//  Copyright 2013 __MyCompanyName__. All rights reserved.
//

#ifndef __GrMatrix4_h__
#define __GrMatrix4_h__



#include "GrTypes.h"
#include "GrVec3.h"



class GrMatrix4 {
	
protected:
	real64_t ivValues[4][4];
	
public:
	GrMatrix4() noexcept { identity(); }
	GrMatrix4(const real64_t *values) noexcept { set(values); }
	~GrMatrix4() noexcept {}

	void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout) const noexcept;

	
	// Operator overloading
	
	GrMatrix4& operator *= (const GrMatrix4 &m) { mul(m, *this); return *this; }
	GrMatrix4 operator * (const GrMatrix4 &v) const { GrMatrix4 result; mul(v, result); return result; }


	// Access
	
	const real64_t *getPtr() const noexcept { return &ivValues[0][0]; }
	real64_t *getMutablePtr() noexcept { return &ivValues[0][0]; }
	void getReal32Values(real32_t *outData) noexcept;
	

	// Set

	void set(const real64_t *values, bool rowOrder = true) noexcept;
	
	
	// Modify

	void clear() noexcept;
	void identity() noexcept;
	void transpose() noexcept;
	bool invert() noexcept { return invert(*this); }

	
	// Compute
	
	real64_t determinant() const noexcept;
	bool invert(GrMatrix4 &outMatrix) const noexcept;
	void mul(const GrMatrix4 &matrix, GrMatrix4 &outMatrix) const noexcept;


	// 3D Transformations
	
	void translateX(real64_t t) noexcept { translate(t, 0.0, 0.0); }
	void translateY(real64_t t) noexcept { translate(0.0, t, 0.0); }
	void translateZ(real64_t t) noexcept { translate(0.0, 0.0, t); }
	void translate(real64_t tx, real64_t ty, real64_t tz) noexcept;
	void scale(real64_t s) noexcept { scale(s, s, s); }
	void scaleX(real64_t t) noexcept { scale(t, 1.0, 1.0); }
	void scaleY(real64_t t) noexcept { scale(1.0, t, 1.0); }
	void scaleZ(real64_t t) noexcept { scale(1.0, 1.0, t); }
	void scale(real64_t sx, real64_t sy, real64_t sz) noexcept;
	void rotate(real64_t angle, real64_t x, real64_t y, real64_t z) noexcept;
	void rotate(real64_t angle, const GrVec3 &axis) noexcept;
	void rotateX(real64_t angle) noexcept;
	void rotateY(real64_t angle) noexcept;
	void rotateZ(real64_t angle) noexcept;
	
	void transformPos(GrVec3 &pos) noexcept;
	void transformPos(real64_t *data, int32_t n) noexcept;
	void transformDir(GrVec3 &dir) noexcept;
	void transformDir(real64_t *data, int32_t n) noexcept;


	// Projection

	void ortho(real64_t left, real64_t right, real64_t bottom, real64_t top, real64_t back, real64_t front) noexcept;
	void lookAt(const GrVec3 &eye, const GrVec3 &target, const GrVec3 &up) noexcept;
	void perspective(real64_t fov, real64_t aspect, real64_t near, real64_t far) noexcept;

	
	// Helpers

	real64_t coFactor(real64_t m0, real64_t m1, real64_t m2, real64_t m3, real64_t m4, real64_t m5, real64_t m6, real64_t m7, real64_t m8) const noexcept;
};



#endif
