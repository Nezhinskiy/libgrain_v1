//
//  GrRangeCube.h
//  GrLib
//
//  Created by Roald Christesen on 17.11.23.
//

#ifndef __GrRangeCube_h__
#define __GrRangeCube_h__

#include "Gr.h"
#include "GrVec3.h"
#include "GrCube.h"
#include "GrRect.h"



template <class T> class GrRangeCube {
	
public:
	T mMinX = 0;
	T mMaxX = 0;
	T mMinY = 0;
	T mMaxY = 0;
    T mMinZ = 0;
    T mMaxZ = 0;

	
public:
    GrRangeCube() noexcept {}
    GrRangeCube(T minX, T maxX, T minY, T maxY, T minZ, T maxZ) noexcept : mMinX(minX), mMinY(minY), mMinZ(minZ), mMaxX(maxX), mMaxY(maxY), mMaxZ(maxZ) {}
	
    virtual const char *className() const noexcept { return "GrRangeCube"; }

    virtual void print(FILE *stream = stdout) const {
        if (std::is_same<T, i32_t>::value) {
            fprintf(stream, "GrRangeCubei: %d, %d, %d - %d, %d, %d\n", mMinX, mMinY, mMinZ, mMaxX, mMaxY, mMaxZ);
            fprintf(stream, "   width: %d, height: %d, depth: %d\n", width(), height(), depth());
        }
        else if (std::is_same<T, i64_t>::value) {
            fprintf(stream, "GrRangeCubel: %ld, %ld, %ld - %ld, %ld, %ld\n", mMinX, mMinY, mMinZ, mMaxX, mMaxY, mMaxZ);
            fprintf(stream, "   width: %ld, height: %ld, depth: %ld\n", width(), height(), depth());
        }
        else if (std::is_same<T, r32_t>::value) {
            fprintf(stream, "GrRangeCubef: %f, %f, %f - %f, %f, %f\n", mMinX, mMinY, mMinZ, mMaxX, mMaxY, mMaxZ);
            fprintf(stream, "   width: %f, height: %f, depth: %f\n", width(), height(), depth());
        }
        else if (std::is_same<T, r64_t>::value) {
            fprintf(stream, "GrRangeCubed: %f, %f, %f - %f, %f, %f\n", mMinX, mMinY, mMinZ, mMaxX, mMaxY, mMaxZ);
            fprintf(stream, "   width: %f, height: %f, depth: %f\n", width(), height(), depth());
        }
        else {
            fprintf(stream, "GrRangeCube of type: %s\n", typeid(T).name());
        }
    }

    

    GrRangeCube& operator = (const GrVec3<T> &v) {
        mMinX = mMaxX = v.mX;
        mMinY = mMaxY = v.mY;
        mMinZ = mMaxZ = v.mZ;
        return *this;
    }


    GrRangeCube& operator = (const GrCube<T> &r) {
        mMinX = r.mWidth > 0 ? r.mX : r.mX + r.mWidth;
        mMaxX = r.mWidth > 0 ? r.mX + r.mWidth : r.mX;
        mMinY = r.mHeight > 0 ? r.mY : r.mY + r.mHeight;
        mMaxY = r.mHeight > 0 ? r.mY + r.mHeight : r.mY;
        mMinZ = r.mDepth > 0 ? r.mZ : r.mZ + r.mDepth;
        mMaxZ = r.mDepth > 0 ? r.mZ + r.mDepth : r.mZ;
        return *this;
    }

    
	bool operator == (const GrRangeCube &v) const {
		return mMinX == v.mMinX && mMaxX == v.mMaxX && mMinY == v.mMinY && mMaxY == v.mMaxY && mMinZ == v.mMinZ && mMaxZ == v.mMaxZ;
	}

	bool operator != (const GrRangeCube &v) const {
		return mMinX != v.mMinX || mMaxX != v.mMaxX || mMinY != v.mMinY || mMaxY != v.mMaxY || mMinZ != v.mMinZ || mMaxZ != v.mMaxZ;
	}

    GrRangeCube operator + (const GrRangeCube<T> &r) const {
        GrRangeCube result;
        result.mMinX = mMinX < r.mMinX ? mMinX : r.mMinX;
        result.mMinY = mMinY < r.mMinY ? mMinY : r.mMinY;
        result.mMinZ = mMinZ < r.mMinZ ? mMinZ : r.mMinZ;
        result.mMaxX = mMaxX > r.mMaxX ? mMaxX : r.mMaxX;
        result.mMaxY = mMaxY > r.mMaxY ? mMaxY : r.mMaxY;
        result.mMaxZ = mMaxZ > r.mMaxZ ? mMaxZ : r.mMaxZ;
        return result;
    }

    GrRangeCube operator + (const GrVec3<T> &v) const {
        GrRangeCube result = *this;
        if (v.mX < mMinX) { result.mMinX = v.mX; }
        if (v.mX > mMaxX) { result.mMaxX = v.mX; }
        if (v.mY < mMinY) { result.mMinY = v.mY; }
        if (v.mY > mMaxY) { result.mMaxY = v.mY; }
        if (v.mZ < mMinZ) { result.mMinZ = v.mZ; }
        if (v.mZ > mMaxZ) { result.mMaxZ = v.mZ; }
        return result;
    }

    GrRangeCube operator + (const GrCube<T> &r) const {
        GrRangeCube result;
        T rMinX = r.mWidth > 0 ? r.mX : r.mX + r.mWidth;
        T rMaxX = r.mWidth > 0 ? r.mX + r.mWidth : r.mX;
        T rMinY = r.mHeight > 0 ? r.mY : r.mY + r.mHeight;
        T rMaxY = r.mHeight > 0 ? r.mY + r.mHeight : r.mY;
        T rMinZ = r.mDepth > 0 ? r.mZ : r.mZ + r.mDepth;
        T rMaxZ = r.mDepth > 0 ? r.mZ + r.mDepth : r.mZ;
        result.mMinX = mMinX < rMinX ? mMinX : rMinX;
        result.mMinY = mMinY < rMinY ? mMinY : rMinY;
        result.mMinZ = mMinZ < rMinZ ? mMinZ : rMinZ;
        result.mMaxX = mMaxX > rMaxX ? mMaxX : rMaxX;
        result.mMaxY = mMaxY > rMaxY ? mMaxY : rMaxY;
        result.mMaxZ = mMaxZ > rMaxZ ? mMaxZ : rMaxZ;
        return result;
    }

    GrRangeCube& operator += (const GrRangeCube<T> &r) {
        mMinX = mMinX < r.mMinX ? mMinX : r.mMinX;
        mMinY = mMinY < r.mMinY ? mMinY : r.mMinY;
        mMinZ = mMinZ < r.mMinZ ? mMinZ : r.mMinZ;
        mMaxX = mMaxX > r.mMaxX ? mMaxX : r.mMaxX;
        mMaxY = mMaxY > r.mMaxY ? mMaxY : r.mMaxY;
        mMaxZ = mMaxZ > r.mMaxZ ? mMaxZ : r.mMaxZ;
        return *this;
    }

    GrRangeCube& operator += (const GrVec3<T> &v) {
        if (v.mX < mMinX) { mMinX = v.mX; }
        if (v.mX > mMaxX) { mMaxX = v.mX; }
        if (v.mY < mMinY) { mMinY = v.mY; }
        if (v.mY > mMaxY) { mMaxY = v.mY; }
        if (v.mZ < mMinZ) { mMinZ = v.mZ; }
        if (v.mZ > mMaxZ) { mMaxZ = v.mZ; }
        return *this;
    }

    GrRangeCube& operator += (const GrCube<T> &r) {
        T rMinX = r.mWidth > 0 ? r.mX : r.mX + r.mWidth;
        T rMaxX = r.mWidth > 0 ? r.mX + r.mWidth : r.mX;
        T rMinY = r.mHeight > 0 ? r.mY : r.mY + r.mHeight;
        T rMaxY = r.mHeight > 0 ? r.mY + r.mHeight : r.mY;
        T rMinZ = r.mDepth > 0 ? r.mZ : r.mZ + r.mDepth;
        T rMaxZ = r.mDepth > 0 ? r.mZ + r.mDepth : r.mZ;
        mMinX = mMinX < rMinX ? mMinX : rMinX;
        mMinY = mMinY < rMinY ? mMinY : rMinY;
        mMinZ = mMinZ < rMinZ ? mMinZ : rMinZ;
        mMaxX = mMaxX > rMaxX ? mMaxX : rMaxX;
        mMaxY = mMaxY > rMaxY ? mMaxY : rMaxY;
        mMaxZ = mMaxZ > rMaxZ ? mMaxZ : rMaxZ;
        return *this;
    }

    T minX() const noexcept { return mMinX; }
    T maxX() const noexcept { return mMaxX; }
    T minY() const noexcept { return mMinY; }
    T maxY() const noexcept { return mMaxY; }
    T minZ() const noexcept { return mMinZ; }
    T maxZ() const noexcept { return mMaxZ; }
	T centerX() const noexcept { return mMinX + (mMaxX - mMinX) / 2; }
	T centerY() const noexcept { return mMinY + (mMaxY - mMinY) / 2; }
    T centerZ() const noexcept { return mMinZ + (mMaxZ - mMinZ) / 2; }
	T width() const noexcept { return std::fabs(mMaxX - mMinX); }
	T height() const noexcept { return std::fabs(mMaxY - mMinY); }
    T depth() const noexcept { return std::fabs(mMaxZ - mMinZ); }


	GrCube<T> toCube() const noexcept {
		return GrCube<T>(mMinX, mMinY, mMinZ, mMaxX - mMinX, mMaxY - mMinY, mMaxZ - mMinZ);
	}

    GrRect<T> toRectXY() const noexcept {
        return GrRect<T>(mMinX, mMinY, mMaxX - mMinX, mMaxY - mMinY);
    }

    GrRect<T> toRectXZ() const noexcept {
        return GrRect<T>(mMinX, mMinZ, mMaxX - mMinX, mMaxZ - mMinZ);
    }

    GrRect<T> toRectYZ() const noexcept {
        return GrRect<T>(mMinY, mMinZ, mMaxY - mMinY, mMaxY - mMinY);
    }

    
    void set(T x, T y, T z) noexcept { mMinX = mMaxX = x; mMinY = mMaxY = y; mMinZ = mMaxZ = z; }
    void set(GrVec3<T> &v) noexcept { mMinX = mMaxX = v.mX; mMinY = mMaxY = v.mY; mMinZ = mMaxZ = v.mZ; }
    void set(GrVec3<T> *v) noexcept { if (v) { mMinX = mMaxX = v->mX; mMinY = mMaxY = v->mY; mMinZ = mMaxZ = v->mZ; } }

    void set(T minX, T maxX, T minY, T maxY, T minZ, T maxZ) noexcept {
		mMinX = minX; mMaxX = maxX;
        mMinY = minY; mMaxY = maxY;
        mMinZ = minZ; mMaxZ = maxZ;
	}

	bool add(const GrVec3<T> &v) noexcept {
        bool result = false;
        if (v.mX < mMinX) { mMinX = v.mX; result = true; }
        if (v.mX > mMaxX) { mMaxX = v.mX; result = true; }
        if (v.mY < mMinY) { mMinY = v.mY; result = true; }
        if (v.mY > mMaxY) { mMaxY = v.mY; result = true; }
        if (v.mZ < mMinZ) { mMinZ = v.mZ; result = true; }
        if (v.mZ > mMaxZ) { mMaxZ = v.mZ; result = true; }
        return result;
	}

    bool add(const GrVec3<T> *v) noexcept { if (v) { return add(*v); } return false; }

    bool addX(T x) noexcept {
        bool result = false;
        if (x < mMinX) { mMinX = x; result = true; }
        if (x > mMaxX) { mMaxX = x; result = true; }
        return result;
    }

    bool addY(T y) noexcept {
        bool result = false;
        if (y < mMinY) { mMinY = y; result = true; }
        if (y > mMaxY) { mMaxY = y; result = true; }
        return result;
    }

    bool addZ(T z) noexcept {
        bool result = false;
        if (z < mMinZ) { mMinZ = z; result = true; }
        if (z > mMaxZ) { mMaxZ = z; result = true; }
        return result;
    }

    bool add(T x, T y, T z) noexcept {
        bool result = false;
        if (x < mMinX) { mMinX = x; result = true; }
        if (x > mMaxX) { mMaxX = x; result = true; }
        if (y < mMinY) { mMinY = y; result = true; }
        if (y > mMaxY) { mMaxY = y; result = true; }
        if (z < mMinZ) { mMinZ = z; result = true; }
        if (z > mMaxZ) { mMaxZ = z; result = true; }
        return result;
    }

	void add(const GrCube<T> &cube) noexcept {
		if (cube.mX < mMinX) mMinX = cube.mX;
		if (cube.x2() > mMaxX) mMaxX = cube.x2();
		if (cube.mY < mMinY) mMinY = cube.mY;
		if (cube.y2() > mMaxY) mMaxY = cube.y2();
        if (cube.mZ < mMinZ) mMinZ = cube.mZ;
        if (cube.z2() > mMaxZ) mMaxZ = cube.z2();
	}

    void add(const GrRangeCube<T> &r) noexcept {
        this += r;
    }

    void limit(const GrRangeCube &maxCube) noexcept {
        if (mMinX < maxCube.mMinX) mMinX = maxCube.mMinX;
        if (mMaxX > maxCube.mMaxX) mMaxX = maxCube.mMaxX;
        if (mMinY < maxCube.mMinY) mMinY = maxCube.mMinY;
        if (mMaxY > maxCube.mMaxY) mMaxY = maxCube.mMaxY;
    }
    
    
    void lerp(const GrRangeCube<T> r, r64_t t) noexcept {
        GrRangeCube<T> result;
        result.mMinX = mMinX + t * (r.mMinX - mMinX);
        result.mMinY = mMinY + t * (r.mMinY - mMinY);
        result.mMinZ = mMinZ + t * (r.mMinZ - mMinZ);
        result.mMaxX = mMaxX + t * (r.mMaxX - mMaxX);
        result.mMaxY = mMaxY + t * (r.mMaxY - mMaxY);
        result.mMaxZ = mMaxZ + t * (r.mMaxZ - mMaxZ);
        return result;
    }

    static GrRangeCube<T> lerp(const GrRangeCube<T> a, const GrRangeCube<T> b, r64_t t) noexcept {
        GrRangeCube<T> result;
        result.mMinX = a.mMinX + t * (b.mMinX - a.mMinX);
        result.mMinY = a.mMinY + t * (b.mMinY - a.mMinY);
        result.mMinZ = a.mMinZ + t * (b.mMinZ - a.mMinZ);
        result.mMaxX = a.mMaxX + t * (b.mMaxX - a.mMaxX);
        result.mMaxY = a.mMaxY + t * (b.mMaxY - a.mMaxY);
        result.mMaxZ = a.mMaxZ + t * (b.mMaxZ - a.mMaxZ);
        return result;
    }
};



// Standard types

typedef GrRangeCube<i32_t> GrRangeCubei;		// 32 bit integer
typedef GrRangeCube<i64_t> GrRangeCubel;		// 64 bit integer
typedef GrRangeCube<r32_t> GrRangeCubef;		// 32 bit floating point
typedef GrRangeCube<r64_t> GrRangeCubed;		// 64 bit floating point



#endif  /* __GrRangeCube_h__ */
