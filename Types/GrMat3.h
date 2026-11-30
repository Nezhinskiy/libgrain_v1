//
//  GrMat3.h
//  GrLib
//
//  Created by Roald Christesen on 04.10.19.
//

/**
 *  @brief 3x3 Matrix Class.
 *
 *  GrMat3 represents 3x3 matrices, which are essential tools for various applications involving 3D transformations and computations.
 *  This templated class supports diverse data types, allowing versatility in numeric representation.
 *  Predefined specialized versions include datatypes r32_t, and r64_t, referred to as GrMat3f, and GrMat3d respectively.
 *
 *  GrMat3 is indispensable for tasks like 3D graphics transformations, coordinate rotations, and scaling operations.
 *  It finds applications in computer graphics, computer vision, robotics, and simulations.
 *  GrMat3 empowers you to efficiently perform complex spatial transformations, offering accuracy and flexibility in calculations.
 */

#ifndef __GrMat3_h__
#define __GrMat3_h__

#include "Gr.h"
#include "GrVec2.h"
#include "GrVec3.h"



template <class T> class GrMat3 {
	
public:
	T mData[3][3];
	
	
public:
	GrMat3() { identity(); }

	GrMat3(T v00, T v01, T v02, T v10, T v11, T v12, T v20, T v21, T v22) noexcept {
		T *d = dataPtr();
		d[0] = v00; d[1] = v01; d[2] = v02;
		d[3] = v10; d[4] = v11; d[5] = v12;
		d[6] = v20; d[7] = v21; d[8] = v22;
	}

	GrMat3(T *v, bool rowOrder = true) noexcept { set(v, rowOrder); }

	GrMat3(const char *csv) noexcept {}

	
	GrMat3& operator *= (GrMat3 m) { mul(m, *this); return *this; }

	
	// Get

	T *dataPtr() noexcept { return &mData[0][0]; }
	const T *immutableDataPtr() const noexcept { return &mData[0][0]; }

	T valueAtRowColumn(i32_t row, i32_t column) const noexcept {
		if (row >= 0 && row < 3 && column >= 0 && column < 3)
			return mData[row][column];
		return 0;
	}

	
	// Set
	
	void set(T v00, T v01, T v02, T v10, T v11, T v12, T v20, T v21, T v22) noexcept {
		T *d = dataPtr();
		d[0] = v00; d[1] = v01; d[2] = v02;
		d[3] = v10; d[4] = v11; d[5] = v12;
		d[6] = v20; d[7] = v21; d[8] = v22;
	}
	
	void set(T *v, bool rowOrder = true) noexcept {
		if (v) {
			T *d = dataPtr();
			if (rowOrder) {
				d[0] = v[0]; d[1] = v[1]; d[2] = v[2];
				d[3] = v[3]; d[4] = v[4]; d[5] = v[5];
				d[6] = v[6]; d[7] = v[7]; d[8] = v[8];
			}
			else {
				d[0] = v[0]; d[3] = v[1]; d[6] = v[2];
				d[1] = v[3]; d[4] = v[4]; d[7] = v[5];
				d[2] = v[6]; d[5] = v[7]; d[8] = v[8];
			}
		}
	}
	
	void set(const char *csv) noexcept {}

	void clear() noexcept {
		T *d = dataPtr();
		for (int i = 0; i < 9; i++)
			*d++ = 0;
	}
	
	void identity() noexcept {
		T *d = dataPtr();
		d[0] = 1; d[1] = 0; d[2] = 0;
		d[3] = 0; d[4] = 1; d[5] = 0;
		d[6] = 0; d[7] = 0; d[8] = 1;
	}


	// Modify

	void translateX(T t) noexcept { translate(t, 0); }
	void translateY(T t) noexcept { translate(0, t); }

	void translate(T tx, T ty) noexcept {
		GrMat3<T> m(1, 0, tx, 0, 1, ty, 0, 0, 1);
		mul(m);
	}
	
	void rotateRad(T rad) noexcept {
		T c = std::cos(rad);
		T s = std::sin(rad);
		GrMat3<T> m(c, -s, 0, s, c, 0, 0, 0, 1);
		mul(m);
	}
	
	void rotate(T deg) noexcept {
		rotateRad(deg * M_PI / 180.0);
	}

	void scale(T s) noexcept {
		GrMat3<T> m(s, 0, 0, 0, s, 0, 0, 0, 1);
		mul(m);
	}

	void scale(T sx, T sy) noexcept {
		GrMat3<T> m(sx, 0, 0, 0, sy, 0, 0, 0, 1);
		mul(m);
	}

	void transpose() noexcept {
		T *d = dataPtr();
		T temp;
		temp = d[1]; d[1] = d[3]; d[3] = temp;
		temp = d[2]; d[2] = d[6]; d[6] = temp;
		temp = d[5]; d[5] = d[7]; d[7] = temp;
	}
	
	
	// Compute

	T determinant() noexcept {
		T *d = dataPtr();
		return
			d[0] * (d[4] * d[8] - d[5] * d[7]) -
			d[1] * (d[3] * d[8] - d[5] * d[6]) +
			d[2] * (d[3] * d[7] - d[4] * d[6]);
	}

	bool invert() noexcept { return invert(*this); }

	bool invert(GrMat3 &outMatrix) const noexcept {
		
		const T *s = immutableDataPtr();
		T *d = outMatrix.dataPtr();
		T temp[9];
		
		temp[0] = s[4] * s[8] - s[5] * s[7];
		temp[1] = s[2] * s[7] - s[1] * s[8];
		temp[2] = s[1] * s[5] - s[2] * s[4];
		temp[3] = s[5] * s[6] - s[3] * s[8];
		temp[4] = s[0] * s[8] - s[2] * s[6];
		temp[5] = s[2] * s[3] - s[0] * s[5];
		temp[6] = s[3] * s[7] - s[4] * s[6];
		temp[7] = s[1] * s[6] - s[0] * s[7];
		temp[8] = s[0] * s[4] - s[1] * s[3];
		
		// Check determinant if it is 0
		
		T det = s[0] * temp[0] + s[1] * temp[3] + s[2] * temp[6];
		if (std::fabs(det) < DBL_EPSILON) {
			outMatrix.identity();
			return false;
		}
		
		// Divide by the determinant
		
		T invDet = 1.0 / det;
		d[0] = invDet * temp[0];
		d[1] = invDet * temp[1];
		d[2] = invDet * temp[2];
		d[3] = invDet * temp[3];
		d[4] = invDet * temp[4];
		d[5] = invDet * temp[5];
		d[6] = invDet * temp[6];
		d[7] = invDet * temp[7];
		d[8] = invDet * temp[8];
		
		return true;
	}

	void mul(const GrMat3 &m) noexcept {
		T *a = dataPtr();
		const T *b = m.immutablePtr();
		T temp[9];
		temp[0] = a[0] * b[0] + a[1] * b[3] + a[2] * b[6];
		temp[1] = a[0] * b[1] + a[1] * b[4] + a[2] * b[7];
		temp[2] = a[0] * b[2] + a[1] * b[5] + a[2] * b[8];
		temp[3] = a[3] * b[0] + a[4] * b[3] + a[5] * b[6];
		temp[4] = a[3] * b[1] + a[4] * b[4] + a[5] * b[7];
		temp[5] = a[3] * b[2] + a[4] * b[5] + a[5] * b[8];
		temp[6] = a[6] * b[0] + a[7] * b[3] + a[8] * b[6];
		temp[7] = a[6] * b[1] + a[7] * b[4] + a[8] * b[7];
		temp[8] = a[6] * b[2] + a[7] * b[5] + a[8] * b[8];
		memcpy(a, temp, 9 * sizeof(T));
	}

	void mul(const GrMat3 &m, GrMat3 &outMatrix) const noexcept {
		const T *a = immutableDataPtr();
		const T *b = m.immutablePtr();
		T temp[9];
		temp[0] = a[0] * b[0] + a[1] * b[3] + a[2] * b[6];
		temp[1] = a[0] * b[1] + a[1] * b[4] + a[2] * b[7];
		temp[2] = a[0] * b[2] + a[1] * b[5] + a[2] * b[8];
		temp[3] = a[3] * b[0] + a[4] * b[3] + a[5] * b[6];
		temp[4] = a[3] * b[1] + a[4] * b[4] + a[5] * b[7];
		temp[5] = a[3] * b[2] + a[4] * b[5] + a[5] * b[8];
		temp[6] = a[6] * b[0] + a[7] * b[3] + a[8] * b[6];
		temp[7] = a[6] * b[1] + a[7] * b[4] + a[8] * b[7];
		temp[8] = a[6] * b[2] + a[7] * b[5] + a[8] * b[8];
		memcpy(outMatrix.dataPtr(), temp, 9 * sizeof(T));
	}

	void transformVec2(GrVec2<T> &v) const noexcept {
		const T *s = immutableDataPtr();
		T x = s[0] * v.mX + s[1] * v.mY + s[2];
		T y = s[3] * v.mX + s[4] * v.mY + s[5];
		v.mX = x;
		v.mY = y;
	}

	void transform2(T *values) const noexcept {
		if (values) {
			const T *s = immutableDataPtr();
			T x = s[0] * values[0] + s[1] * values[1] + s[2];
			T y = s[3] * values[0] + s[4] * values[1] + s[5];
			values[0] = x;
			values[1] = y;
		}
	}

	void transform2(T *values, T *outValues) const noexcept {
		if (values && outValues) {
			const T *s = immutableDataPtr();
			T x = s[0] * values[0] + s[1] * values[1] + s[2];
			T y = s[3] * values[0] + s[4] * values[1] + s[5];
			outValues[0] = x;
			outValues[1] = y;
		}
	}

	void transformVec3(GrVec3<T> &v) const noexcept {
		const T *s = immutableDataPtr();
		T x = s[0] * v.mX + s[1] * v.mY + s[2] * v.mZ;
		T y = s[3] * v.mX + s[4] * v.mY + s[5] * v.mZ;
		T z = s[6] * v.mX + s[7] * v.mY + s[8] * v.mZ;
		v.mX = x;
		v.mY = y;
		v.mZ = z;
	}

	void transform3(T *values) const noexcept {
		if (values) {
			const T *s = immutableDataPtr();
			T v1 = s[0] * values[0] + s[1] * values[1] + s[2] * values[2];
			T v2 = s[3] * values[0] + s[4] * values[1] + s[5] * values[2];
			T v3 = s[6] * values[0] + s[7] * values[1] + s[8] * values[2];
			values[0] = v1;
			values[1] = v2;
			values[2] = v3;
		}
	}

	void transform3(const T *values, T *outValues) const noexcept {
		if (values && outValues) {
			const T *s = immutableDataPtr();
			T v1 = s[0] * values[0] + s[1] * values[1] + s[2] * values[2];
			T v2 = s[3] * values[0] + s[4] * values[1] + s[5] * values[2];
			T v3 = s[6] * values[0] + s[7] * values[1] + s[8] * values[2];
			outValues[0] = v1;
			outValues[1] = v2;
			outValues[2] = v3;
		}
	}

/*
 TODO:!!!!!!
 
	void colorSaturation(r64_t saturation) noexcept;
	bool whiteBalance(const GrRGB &color) noexcept;
	bool buildCIEXYZColorMatrix(GrColorSpace colorSpace, GrColorCalibrationReference calibrationReference, const GrRGB &r, const GrRGB &g, const GrRGB &b, const GrRGB &w) noexcept;
	bool buildCIEXYZColorMatrix(const GrVec2 &rv, const GrVec2 &gv, const GrVec2 &bv, const GrVec2 &wv) noexcept;
	void multiplyWithColor(const GrRGB &color) noexcept;
	bool divideByColor(const GrRGB &color) noexcept;
*/
};


typedef GrMat3<r32_t> GrMat3f;
typedef GrMat3<r64_t> GrMat3d;


#endif  /* __GrMat3_h__ */
