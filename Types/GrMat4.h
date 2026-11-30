//
//  GrMat4.h
//  GrLib
//
//  Created by Roald Christesen on 04.10.19.
//

/**
 *  @brief 4x4 Matrix Class.
 *
 *  GrMat4 represents 4x4 matrices, a foundational tool for a wide array of applications involving
 *  3D transformations and computations.
 *  This templated class offers versatility in numeric representation by supporting various data types.
 *  Predefined specialized versions include datatypes r32_t, and r64_t, referred to as GrMat4f,
 *  and GrMat4d respectively.
 *
 *  GrMat4 plays an integral role in numerous tasks such as 3D graphics transformations, camera
 *  transformations, and homogeneous coordinate transformations. It is vital in computer graphics,
 *  computer vision, game development, robotics, and simulations.
 *
 *  GrMat4 empowers you to handle complex spatial transformations with precision and efficiency,
 *  facilitating accurate computations in a 3D environment.
 */

#ifndef __GrMat4_h__
#define __GrMat4_h__

#include "Gr.h"
#include "GrVec3.h"



template <class T> class GrMat4 {
	
public:
	T mData[4][4];
	
	
public:
	GrMat4() noexcept { identity(); }

	GrMat4(T v00, T v01, T v02, T v03, T v10, T v11, T v12, T v13, T v20, T v21, T v22, T v23, T v30, T v31, T v32, T v33) noexcept {
		T *d = dataPtr();
		d[0]  = v00; d[1]  = v10; d[2]  = v20; d[3]  = v30;
		d[4]  = v01; d[5]  = v11; d[6]  = v21; d[7]  = v31;
		d[8]  = v02; d[9]  = v12; d[10] = v22; d[11] = v32;
		d[12] = v03; d[13] = v13; d[14] = v23; d[15] = v33;
	}

	GrMat4(T *v, bool rowOrder = true) noexcept { set(v, rowOrder); }

	GrMat4(const char *csv) noexcept {}

    void print(FILE *stream = stdout) {
        fprintf(stream, "GrMat4:\n");
        for (i32_t i = 0; i < 4; i++) {
            fprintf(stream, "   %d: %f, %f, %f, %f\n", i + 1,
                   mData[i][0], mData[i][1] , mData[i][2] , mData[i][3]);
        }
    }
    
	//  mulSwapped(m)
	GrMat4& operator *= (GrMat4<T> m) { m.mul(*this, *this); return *this; }
	GrMat4 operator * (GrMat4<T> m) { GrMat4<T> result; m.mul(*this, result); return result; }

	
	// Get

	T *dataPtr() noexcept { return &mData[0][0]; }
	const T *immutableDataPtr() const noexcept { return &mData[0][0]; }

	T valueAtRowColumn(i32_t row, i32_t column) const noexcept {
		if (row >= 0 && row < 4 && column >= 0 && column < 4)
			return mData[row][column];
		return 0;
	}


	
	// Set
	
	void set(T v00, T v01, T v02, T v03, T v10, T v11, T v12, T v13, T v20, T v21, T v22, T v23, T v30, T v31, T v32, T v33) noexcept {
		T *d = dataPtr();
		d[0]  = v00; d[1]  = v10; d[2]  = v20; d[3]  = v30;
		d[4]  = v01; d[5]  = v11; d[6]  = v21; d[7]  = v31;
		d[8]  = v02; d[9]  = v12; d[10] = v22; d[11] = v32;
		d[12] = v03; d[13] = v13; d[14] = v23; d[15] = v33;
	}

	
	void set(const T *v, bool rowOrder = true) noexcept {
		if (v) {
			T *d = dataPtr();
			if (rowOrder) {
				for (int i = 0; i < 16; i++)
					*d++ = *v++;
			}
			else {
				d[0] = v[0];  d[4] = v[1];  d[8]  = v[2];  d[12] = v[3];
				d[1] = v[4];  d[5] = v[5];  d[9]  = v[6];  d[13] = v[7];
				d[2] = v[8];  d[6] = v[9];  d[10] = v[10]; d[14] = v[11];
				d[3] = v[12]; d[7] = v[13]; d[11] = v[14]; d[15] = v[15];
			}
		}
	}
	
	void set(const char *csv) noexcept {}	// TODO: Implement

	void clear() noexcept {
		T *d = dataPtr();
		for (int i = 0; i < 16; i++)
			*d++ = 0;
	}

	void identity() noexcept {
		T *d = dataPtr();
		d[0]  = 1; d[1]  = 0; d[2]  = 0; d[3]  = 0;
		d[4]  = 0; d[5]  = 1; d[6]  = 0; d[7]  = 0;
		d[8]  = 0; d[9]  = 0; d[10] = 1; d[11] = 0;
		d[12] = 0; d[13] = 0; d[14] = 0; d[15] = 1;
	}


	// Modify

	
	void translateX(T t) noexcept { translate(t, 0, 0); }
	void translateY(T t) noexcept { translate(0, t, 0); }
	void translateZ(T t) noexcept { translate(0, 0, t); }

	void translate(T tx, T ty, T tz) noexcept {
		GrMat4<T> m(1, 0, 0, tx, 0, 1, 0, ty, 0, 0, 1, tz, 0, 0, 0, 1);
		mul(m);
	}
	
	void scale(T s) noexcept { scale(s, s, s); }
	void scaleX(T s) noexcept { scale(s, 1, 1); }
	void scaleY(T s) noexcept { scale(1, s, 1); }
	void scaleZ(T s) noexcept { scale(1, 1, s); }

	void scale(T sx, T sy, T sz) noexcept {
		GrMat4<T> m(sx, 0, 0, 0, 0, sy, 0, 0, 0, 0, sz, 0, 0, 0, 0, 1);
		mul(m);
	}
	
	void rotateX(T angle) noexcept {
		T rad = angle * M_PI / 180.0;
		T c = std::cos(rad);
		T s = std::sin(rad);
		GrMat4<T> m(1, 0, 0, 0, 0, c, s, 0, 0, -s, c, 0, 0, 0, 0, 1);
		mul(m);
	}

	void rotateY(T angle) noexcept {
		T rad = angle * M_PI / 180.0;
		T c = std::cos(rad);
		T s = std::sin(rad);
		GrMat4<T> m(c, 0, -s, 0, 0, 1, 0, 0, s, 0, c, 0, 0, 0, 0, 1);
		mul(m);
	}
	
	void rotateZ(T angle) noexcept {
		T rad = angle * M_PI / 180.0;
		T c = std::cos(rad);
		T s = std::sin(rad);
		GrMat4<T> m(c, s, 0, 0, -s, c, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1);
		mul(m);
	}

	void rotate(T angle, GrVec3<T> &axis) noexcept {
		rotate(angle, axis.mX, axis.mY, axis.mZ);
	}

	void rotate(T angle, T x, T y, T z) noexcept {

		T rad = angle * M_PI / 180.0;
		T c = std::cos(rad);
		T cc = 1.0 - c;
		T s = std::sin(rad);
		T len = std::sqrt(x * x + y * y + z * z);
		x /= len;
		y /= len;
		z /= len;
		
		GrMat4<T> m;
		
		m.mData[0][0] = x * x + (1.0 - x * x) * c;
		m.mData[0][1] = x * y * cc + z * s;
		m.mData[0][2] = x * z * cc - y * s;
		m.mData[0][3] = 0.0;
		
		m.mData[1][0] = x * y * cc - z * s;
		m.mData[1][1] = y * y + (1.0 - y * y) * c;
		m.mData[1][2] = y * z * cc + x * s;
		m.mData[1][3] = 0.0;
		
		m.mData[2][0] = x * z * cc + y * s;
		m.mData[2][1] = y * z * cc - x * s;
		m.mData[2][2] = z * z + (1.0 - z * z) * c;
		m.mData[2][3] = 0.0;
		
		m.mData[3][0] = 0.0;
		m.mData[3][1] = 0.0;
		m.mData[3][2] = 0.0;
		m.mData[3][3] = 1.0;

		mul(m);
	}


	// Compute
	
	T determinant() noexcept {
	// TODO: Check!
		T *m = dataPtr();
		return
			m[0]  * coFactor(m[5], m[9], m[13], m[6], m[10], m[14], m[7], m[11], m[15]) -
			m[4]  * coFactor(m[1], m[9], m[13], m[2], m[10], m[14], m[3], m[11], m[15]) +
			m[8]  * coFactor(m[1], m[5], m[13], m[2], m[6],  m[14], m[3], m[7],  m[15]) -
			m[12] * coFactor(m[1], m[5], m[9],  m[2], m[6],  m[10], m[3], m[7],  m[11]);
	}
	
	void transpose() noexcept {
	// TODO: Check!
		T *m = dataPtr();
		T temp;
		temp = m[1];  m[1]  = m[4];  m[4]  = temp;
		temp = m[2];  m[2]  = m[8];  m[8]  = temp;
		temp = m[3];  m[3]  = m[12]; m[12] = temp;
		temp = m[6];  m[6]  = m[9];  m[9]  = temp;
		temp = m[7];  m[7]  = m[13]; m[13] = temp;
		temp = m[11]; m[11] = m[14]; m[14] = temp;
	}
	
	bool invert() noexcept { return invert(*this); }

	bool invert(GrMat4<T> &outMatrix) const noexcept {
	// TODO: Check!

		const T *m = immutableDataPtr();
		T *d = outMatrix.dataPtr();
		
		
		// Get cofactors of minor matrices
		
		T cf0 = coFactor(m[5], m[6], m[7], m[9], m[10], m[11], m[13], m[14], m[15]);
		T cf1 = coFactor(m[4], m[6], m[7], m[8], m[10], m[11], m[12], m[14], m[15]);
		T cf2 = coFactor(m[4], m[5], m[7], m[8], m[9],  m[11], m[12], m[13], m[15]);
		T cf3 = coFactor(m[4], m[5], m[6], m[8], m[9],  m[10], m[12], m[13], m[14]);
		
		
		// Get determinant
		
		T det = m[0] * cf0 - m[1] * cf1 + m[2] * cf2 - m[3] * cf3;
		if (std::fabs(det) < DBL_EPSILON) {
			outMatrix.identity();
			return false;
		}
		
		
		// Get rest of cofactors for adj(M)
		
		T cf4  = coFactor(m[1], m[2], m[3], m[9], m[10], m[11], m[13], m[14], m[15]);
		T cf5  = coFactor(m[0], m[2], m[3], m[8], m[10], m[11], m[12], m[14], m[15]);
		T cf6  = coFactor(m[0], m[1], m[3], m[8], m[9],  m[11], m[12], m[13], m[15]);
		T cf7  = coFactor(m[0], m[1], m[2], m[8], m[9],  m[10], m[12], m[13], m[14]);
		
		T cf8  = coFactor(m[1], m[2], m[3], m[5], m[6],  m[7],  m[13], m[14], m[15]);
		T cf9  = coFactor(m[0], m[2], m[3], m[4], m[6],  m[7],  m[12], m[14], m[15]);
		T cf10 = coFactor(m[0], m[1], m[3], m[4], m[5],  m[7],  m[12], m[13], m[15]);
		T cf11 = coFactor(m[0], m[1], m[2], m[4], m[5],  m[6],  m[12], m[13], m[14]);
		
		T cf12 = coFactor(m[1], m[2], m[3], m[5], m[6],  m[7],  m[9],  m[10], m[11]);
		T cf13 = coFactor(m[0], m[2], m[3], m[4], m[6],  m[7],  m[8],  m[10], m[11]);
		T cf14 = coFactor(m[0], m[1], m[3], m[4], m[5],  m[7],  m[8],  m[9],  m[11]);
		T cf15 = coFactor(m[0], m[1], m[2], m[4], m[5],  m[6],  m[8],  m[9],  m[10]);
		
		
		// Build inverse matrix = adj(M) / det(M)
		// Adjugate of M is the transpose of the cofactor matrix of M
		
		T invDet = 1.0 / det;
		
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


	void mul(const GrMat4<T> &m) noexcept {

		const T *a = immutableDataPtr();
		const T *b = m.immutableDataPtr();
		T temp[16];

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

		memcpy(dataPtr(), temp, sizeof(T) * 16);
	}

	void mulSwapped(const GrMat4<T> &m) noexcept {

		const T *a = m.immutableDataPtr();
		const T *b = immutableDataPtr();
		T temp[16];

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

		memcpy(dataPtr(), temp, sizeof(T) * 16);
	}
	
	void mul(const GrMat4<T> &m, GrMat4<T> &outMatrix) const noexcept {
		
		const T *a = immutableDataPtr();
		const T *b = m.immutableDataPtr();
		T temp[16];
		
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

		memcpy(outMatrix.dataPtr(), temp, sizeof(T) * 16);
	}

	
	void transformVec3(GrVec3<T> &v) const noexcept {
		T x = v.mX * mData[0][0] + v.mY * mData[1][0] + v.mZ * mData[2][0] + mData[3][0];
		T y = v.mX * mData[0][1] + v.mY * mData[1][1] + v.mZ * mData[2][1] + mData[3][1];
		T z = v.mX * mData[0][2] + v.mY * mData[1][2] + v.mZ * mData[2][2] + mData[3][2];
		T w = v.mX * mData[0][3] + v.mY * mData[1][3] + v.mZ * mData[2][3] + mData[3][3];
		if (w != 0.0) {
			v.mX = x / w;
			v.mY = y / w;
			v.mZ = z / w;
		}
		else {
			v.mX = x;
			v.mY = y;
			v.mZ = z;
		}
	}

	void transform3Array(T *data, i32_t n) const noexcept {
		if (data && n > 0) {
			T *d = data;
			for (i32_t i = 0; i < n; i++) {
				T x = mData[0][0] * d[0] + mData[1][0] * d[1] + mData[2][0] * d[2] + mData[3][0];
				T y = mData[0][1] * d[0] + mData[1][1] * d[1] + mData[2][1] * d[2] + mData[3][1];
				T z = mData[0][2] * d[0] + mData[1][2] * d[1] + mData[2][2] * d[2] + mData[3][2];
				T w = mData[0][3] * d[0] + mData[1][3] * d[1] + mData[2][3] * d[2] + mData[3][3];
				if (w != 0.0) {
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
	
	void transformVec3Dir(GrVec3<T> &dir) const noexcept {
		T x = mData[0][0] * dir.mX + mData[1][0] * dir.mY + mData[2][0] * dir.mZ;
		T y = mData[0][1] * dir.mX + mData[1][1] * dir.mY + mData[2][1] * dir.mZ;
		T z = mData[0][2] * dir.mX + mData[1][2] * dir.mY + mData[2][2] * dir.mZ;
		T w = mData[0][3] * dir.mX + mData[1][3] * dir.mY + mData[2][3] * dir.mZ;
		if (w != 0.0) {
			dir.mX = x / w;
			dir.mY = y / w;
			dir.mZ = z / w;
		}
		else {
			dir.mX = x;
			dir.mY = y;
			dir.mZ = z;
		}
	}
	
	void transform3DirArray(T *data, i32_t n) const noexcept {
		if (data && n > 0) {
			T *d = data;
			for (i32_t i = 0; i < n; i++) {
				T x = mData[0][0] * d[0] + mData[1][0] * d[1] + mData[2][0] * d[2];
				T y = mData[0][1] * d[0] + mData[1][1] * d[1] + mData[2][1] * d[2];
				T z = mData[0][2] * d[0] + mData[1][2] * d[1] + mData[2][2] * d[2];
				T w = mData[0][3] * d[0] + mData[1][3] * d[1] + mData[2][3] * d[2];
				if (w != 0.0) {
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


	// 3D projections
	
	void lookAtLeftHand(const GrVec3<T> &eye, const GrVec3<T> &target, const GrVec3<T> &up) noexcept {
		
		GrVec3<T> z = target - eye; z.normalize();
		GrVec3<T> x = up.cross(z); x.normalize();
		GrVec3<T> y = z.cross(x);
		GrVec3<T> t(-x.dot(eye), -y.dot(eye), -z.dot(eye));

		set(x.mX, x.mY, x.mZ, t.mX, y.mX, y.mY, y.mZ, t.mY, z.mX, z.mY, z.mZ, t.mZ, 0, 0, 0, 1);
	}


	void orthoLeftHand(T left, T right, T bottom, T top, T near, T far) noexcept {

		set(2.0 / (right - left), 0, 0, (left + right) / (left - right),
			0, 2.0 / (top - bottom), 0, (top + bottom) / (bottom - top),
			0, 0, 1.0 / (far - near), near / (near - far),
			0, 0, 0, 1);
	}


	void perspectiveLeftHand(T viewAngle, T aspect, T near, T far) noexcept {

		r64_t xScale = 1.0 / std::tan((r64_t)viewAngle / 180.0 * M_PI * 0.5);
		r64_t yScale = xScale / aspect;
		r64_t zScale = far / (far - near);

		mData[0][0] = xScale;
		mData[0][1] = 0;
		mData[0][2] = 0;
		mData[0][3] = 0;

		mData[1][0] = 0;
		mData[1][1] = yScale;
		mData[1][2] = 0;
		mData[1][3] = 0;

		mData[2][0] = 0;
		mData[2][1] = 0;
		mData[2][2] = zScale;
		mData[2][3] = 1;

		mData[3][0] = 0;
		mData[3][1] = 0;
		mData[3][2] = -near * zScale;
		mData[3][3] = 0;
	}

    

    void trackball(r64_t dx, r64_t dy) noexcept {

        GR_CLAMP(dx, -1.0, 1.0);
        GR_CLAMP(dy, -1.0, 1.0);

        // Calculate the angle of rotation (in radians) based on dx and dy

        r64_t angle = std::sqrt(dx * dx + dy * dy) * M_PI;

        // Calculate the axis of rotation

        GrVec3d axis(dy, dx, 0);
        r64_t viewSpaceMagnitude = std::sqrt(axis.mX * axis.mX + axis.mY * axis.mY + axis.mZ * axis.mZ);
        if (viewSpaceMagnitude > 0.0001) {
            axis /= viewSpaceMagnitude;     // Normalize the axis
        }

        // Calculate the trackball transformation matrix

        r64_t c = std::cos(angle);
        r64_t s = std::sin(angle);
        r64_t t = 1.0 - c;
        r64_t x = axis.mX;
        r64_t y = axis.mY;
        r64_t z = axis.mZ;

        set(
            t * x * x + c, t * x * y - s * z, t * x * z + s * y, 0.0,
            t * x * y + s * z, t * y * y + c, t * y * z - s * x, 0.0,
            t * x * z - s * y, t * y * z + s * x, t * z * z + c, 0.0,
            0.0, 0.0, 0.0, 1.0);
    }

    
    
	// Helper
	
	inline T coFactor(T m0, T m1, T m2, T m3, T m4, T m5, T m6, T m7, T m8) const noexcept {
		return m0 * (m4 * m8 - m5 * m7) - m1 * (m3 * m8 - m5 * m6) + m2 * (m3 * m7 - m4 * m6);
	}

};


typedef GrMat4<r32_t> GrMat4f;
typedef GrMat4<r64_t> GrMat4d;


#endif  /* __GrMat4_h__ */
