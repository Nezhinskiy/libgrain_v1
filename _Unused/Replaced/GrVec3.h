//
//  GrVec3.h
//	GrLib
//
//  Created by Roald Christesen on 23.09.13.
//
//

#ifndef __GrVec3_h__
#define __GrVec3_h__



#include "GrTypes.h"
#include "GrVec2.h"
#include "GrRefOb.h"
#include "Gr.h"
#include <vector>



class GrMatrix3;



class GrVec3 {

public:
	real64_t ivX = 0.0;
	real64_t ivY = 0.0;
	real64_t ivZ = 0.0;
	
public:
	GrVec3() noexcept { }
	GrVec3(real64_t x, real64_t y, real64_t z) noexcept : ivX(x), ivY(y), ivZ(z) {}

	virtual void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout) const noexcept;


	// Operator overloading

	bool operator == (const GrVec3 &v) const { return ivX == v.ivX && ivY == v.ivY && ivZ == v.ivZ; }
	bool operator != (const GrVec3 &v) const { return ivX != v.ivX || ivY != v.ivY || ivZ != v.ivZ; }

	GrVec3 operator + (const GrVec3 &v) const { return GrVec3(ivX + v.ivX, ivY + v.ivY, ivZ + v.ivZ); }
	GrVec3 operator - (const GrVec3 &v) const { return GrVec3(ivX - v.ivX, ivY - v.ivY, ivZ - v.ivZ); }
	GrVec3 operator * (const GrVec3 &v) const { return GrVec3(ivX * v.ivX, ivY * v.ivY, ivZ * v.ivZ); }
	GrVec3 operator * (const real64_t v) const { return GrVec3(ivX * v, ivY * v, ivZ * v); }
	GrVec3 operator / (const GrVec3 &v) const { return GrVec3(ivX / v.ivX, ivY / v.ivY, ivZ / v.ivZ); }
	GrVec3 operator / (const real64_t v) const { return GrVec3(ivX / v, ivY / v, ivZ / v); }
	GrVec3 operator % (const GrVec3 &v) const { return GrVec3(ivY * v.ivZ - ivZ * v.ivY, ivZ * v.ivX - ivX * v.ivZ, ivX * v.ivY - ivY * v.ivX); }
	
	GrVec3& operator += (const GrVec3 &v) { ivX += v.ivX; ivY += v.ivY; ivZ += v.ivZ; return *this; }
	GrVec3& operator -= (const GrVec3 &v) { ivX -= v.ivX; ivY -= v.ivY; ivZ -= v.ivZ; return *this; }
	GrVec3& operator *= (const GrVec3 &v) { ivX *= v.ivX; ivY *= v.ivY; ivZ *= v.ivZ; return *this; }
	GrVec3& operator *= (const real64_t v) { ivX *= v; ivY *= v; ivZ *= v; return *this; }
	GrVec3& operator /= (const GrVec3 &v) { ivX /= v.ivX; ivY /= v.ivY; ivZ /= v.ivZ; return *this; }
	GrVec3& operator /= (const real64_t v) { ivX /= v; ivY /= v; ivZ /= v; return *this; }
	
	

	
	// Get
	
	real64_t getLength() const noexcept { return sqrtf(ivX * ivX + ivY * ivY + ivZ * ivZ); }
	real64_t getDot(const GrVec3 &v) const noexcept;
	GrVec3 getCross(const GrVec3 &v) const noexcept;
	real64_t getDistance(const GrVec3 &v) const noexcept;
	real64_t getAngle(const GrVec3 &v) const noexcept;

	// Set

	void set(real64_t x, real64_t y, real64_t z) noexcept { ivX = x; ivY = y; ivZ = z; }


	// Modify
	
	real64_t normalize() noexcept;

	void flip() noexcept { ivX = -ivX; ivY = -ivY; ; ivZ = -ivZ; }

	void rotateX(real64_t angle) noexcept;
	void rotateY(real64_t angle) noexcept;
	void rotateZ(real64_t angle) noexcept;

	
	void transform(const GrMatrix3 &matrix) noexcept;
};



#endif
