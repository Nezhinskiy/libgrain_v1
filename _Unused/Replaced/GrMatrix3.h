//
//  GrMatrix3.h
//  GrLib
//
//  Created by Roald Christesen on 23.11.15.
//  Copyright (c) 2015 Roald Christesen. All rights reserved.
//

#ifndef __GrMatrix3_h__
#define __GrMatrix3_h__



#include "GrTypes.h"



class GrRGB;
class GrVec2;



class GrMatrix3 {

	friend class GrRGB;
	friend class GrCIEXYZ;
	friend class GrColor;

	
protected:
	real64_t ivValues[3][3];

	
public:
	// Constructors/Destructor
	
	GrMatrix3() noexcept { identity(); }
	GrMatrix3(real64_t v00, real64_t v01, real64_t v02, real64_t v10, real64_t v11, real64_t v12, real64_t v20, real64_t v21, real64_t v22) noexcept;
	GrMatrix3(const real64_t *values) noexcept;
	GrMatrix3(const char *csv) noexcept;
	
	~GrMatrix3() noexcept {}
	
	
	void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout) const noexcept;
	

	// Operator overloading
	
	GrMatrix3& operator *= (const GrMatrix3 &m) { mul(m, *this); return *this; }


	
	// Access

	const real64_t *getPtr() const noexcept { return &ivValues[0][0]; }
	real64_t *getMutablePtr() noexcept { return &ivValues[0][0]; }

	
	// Set
	
	void set(real64_t v00, real64_t v01, real64_t v02, real64_t v10, real64_t v11, real64_t v12, real64_t v20, real64_t v21, real64_t v22) noexcept;
	void set(const real64_t *values, bool rowOrder = true) noexcept;
	void set(const char *csv) noexcept;
	
	
	// Modify
	
	void clear() noexcept;
	void identity() noexcept;
	void transpose() noexcept;
	bool invert() noexcept { return invert(*this); }

	
	// Compute
	
	real64_t determinant() const noexcept;
	bool invert(GrMatrix3 &outMatrix) const noexcept;
	void mul(const GrMatrix3 &matrix, GrMatrix3 &outMatrix) const noexcept;
	
	
	//
	
	void transformTriple(const real32_t *values, real32_t *outValues) const noexcept;
	void transformTriple(const real64_t *values, real64_t *outValues) const noexcept;
	
	
	// Methods for working with RGB colors
	
	void colorSaturation(real64_t saturation) noexcept;
	bool whiteBalance(const GrRGB &color) noexcept;
	bool buildCIEXYZColorMatrix(GrColorSpace colorSpace, GrColorCalibrationReference calibrationReference, const GrRGB &r, const GrRGB &g, const GrRGB &b, const GrRGB &w) noexcept;
	bool buildCIEXYZColorMatrix(const GrVec2 &rv, const GrVec2 &gv, const GrVec2 &bv, const GrVec2 &wv) noexcept;
	void multiplyWithColor(const GrRGB &color) noexcept;
	bool divideByColor(const GrRGB &color) noexcept;
};



#endif
