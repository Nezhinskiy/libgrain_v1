//
//  GrCube.h
//  GrLib
//
//  Created by Roald Christesen on 23.11.15.
//

#ifndef __GrCube_h__
#define __GrCube_h__

#include "Gr.h"
#include "GrVec3.h"
#include "GrBorder.h"
#include "GrFix.h"



/**
 *  @brief Cube.
 *
 *  The `GrCube` class represents a three-dimensional cube.
 */
template <class T> class GrCube {
    
public:
    T mX = 0;
    T mY = 0;
    T mZ = 0;
    T mWidth = 1;
    T mHeight = 1;
    T mDepth = 1;

public:
    GrCube() noexcept {}
    GrCube(T size) noexcept : mWidth(size), mHeight(size) {}
    GrCube(T width, T height, T depth) noexcept : mWidth(width), mHeight(height), mDepth(depth) {}
    GrCube(T x, T y, T z, T width, T height, T depth) noexcept : mX(x), mY(y), mZ(z), mWidth(width), mHeight(height), mDepth(depth) {}
    GrCube(const GrCube<i32_t> &r) noexcept { mX = r.mX; mY = r.mY; mZ = r.mZ; mWidth = r.mWidth; mHeight = r.mHeight; mDepth = r.mDepth; }
    GrCube(const GrCube<i64_t> &r) noexcept { mX = r.mX; mY = r.mY; mZ = r.mZ; mWidth = r.mWidth; mHeight = r.mHeight; mDepth = r.mDepth; }
    GrCube(const GrCube<r32_t> &r) noexcept { mX = r.mX; mY = r.mY; mZ = r.mZ; mWidth = r.mWidth; mHeight = r.mHeight; mDepth = r.mDepth; }
    GrCube(const GrCube<r64_t> &r) noexcept { mX = r.mX; mY = r.mY; mZ = r.mZ; mWidth = r.mWidth; mHeight = r.mHeight; mDepth = r.mDepth; }
    GrCube(const GrCube &r, T insetSize) noexcept { *this = r; inset(insetSize); }
    
    virtual const char *className() const noexcept { return "GrCube"; }

    virtual void print(FILE *stream = stdout) const {
        if (std::is_same<T, i32_t>::value) { fprintf(stream, "GrCubei: %d, %d, %d - %d x %d x %d\n", mX, mY, mZ, mWidth, mHeight, mDepth); }
        else if (std::is_same<T, i64_t>::value) { fprintf(stream, "GrCubel: %ld, %ld, %ld - %ld x %ld x %ld\n", mX, mY, mZ, mWidth, mHeight, mDepth); }
        else if (std::is_same<T, r32_t>::value) { fprintf(stream, "GrCubef: %f, %f, %f - %f x %f x %f\n", mX, mY, mZ, mWidth, mHeight, mDepth); }
        else if (std::is_same<T, r64_t>::value) { fprintf(stream, "GrCubed: %f, %f, %f - %f x %f x %f\n", mX, mY, mZ, mWidth, mHeight, mDepth); }
        else { fprintf(stream, "GrCube of type: %s\n", typeid(T).name()); }
    }    
    
    // Operator overloading
    
    GrCube& operator = (const GrCube<i32_t> &r) {
        mX = r.mX; mY = r.mY; mZ = r.mZ; mWidth = r.mWidth; mHeight = r.mHeight; mDepth = r.mDepth; return *this;
    }
    
    GrCube& operator = (const GrCube<i64_t> &r) {
        mX = r.mX; mY = r.mY; mZ = r.mZ; mWidth = r.mWidth; mHeight = r.mHeight; mDepth = r.mDepth; return *this;
    }
    
    GrCube& operator = (const GrCube<r32_t> &r) {
        mX = r.mX; mY = r.mY; mZ = r.mZ; mWidth = r.mWidth; mHeight = r.mHeight; mDepth = r.mDepth; return *this;
    }
    
    GrCube& operator = (const GrCube<r64_t> &r) {
        mX = r.mX; mY = r.mY; mZ = r.mZ; mWidth = r.mWidth; mHeight = r.mHeight; mDepth = r.mDepth; return *this;
    }
    
    
    bool operator == (const GrCube &r) const {
        return mX == r.mX && mY == r.mY && mZ == r.mZ && mWidth == r.mWidth && mHeight == r.mHeight && mDepth == r.mDepth;
    }
    
    bool operator != (const GrCube &r) const {
        return mX != r.mX || mY != r.mY || mZ != r.mZ || mWidth != r.mWidth || mHeight != r.mHeight || mDepth != r.mDepth;
    }
    
    GrCube operator + (const GrVec3<T> &v) const { return GrCube(mX + v.mX, mY + v.mY, mZ + v.mZ, mWidth, mHeight, mDepth); }
    GrCube operator - (const GrVec3<T> &v) const { return GrCube(mX - v.mX, mY - v.mY, mZ - v.mZ, mWidth, mHeight, mDepth); }
    GrCube operator * (const GrVec3<T> &v) const { return GrCube(mX * v.mX, mY * v.mY, mZ * v.mZ, mWidth, mHeight, mDepth); }
    
    GrCube& operator += (const GrVec3<T> &v) { mX += v.mX; mY += v.mY; mZ += v.mZ; return *this; }
    GrCube& operator -= (const GrVec3<T> &v) { mX -= v.mX; mY -= v.mY; mZ -= v.mZ; return *this; }
    GrCube& operator *= (const GrVec3<T> &v) { mX *= v.mX; mY *= v.mY; mZ *= v.mZ; return *this; }
    
    GrCube& operator += (const GrCube<T> &r) {
        GrCube<T> result;
        T minX = mX < r.mX ? mX : r.mX;
        T minY = mY < r.mY ? mY : r.mY;
        T minZ = mZ < r.mZ ? mZ : r.mZ;
        T maxX = x2() > r.x2() ? x2() : r.x2();
        T maxY = y2() > r.y2() ? y2() : r.y2();
        T maxZ = z2() > r.z2() ? z2() : r.z2();
        mX = minX;
        mY = minY;
        mZ = minZ;
        mWidth = maxX - minX;
        mHeight = maxY - minY;
        mDepth = maxZ - minZ;
        return *this;
    }

    
    // Get
    
    T x() const noexcept { return mX; }
    T y() const noexcept { return mY; }
    T z() const noexcept { return mZ; }
    T x2() const noexcept { return mX + mWidth; }
    T y2() const noexcept { return mY + mHeight; }
    T z2() const noexcept { return mZ + mDepth; }
    T mapX(r64_t t) const noexcept { return mX + mWidth * t; }
    T mapY(r64_t t) const noexcept { return mY + mHeight * t; }
    T mapZ(r64_t t) const noexcept { return mZ + mDepth * t; }
    T width() const noexcept { return mWidth; }
    T height() const noexcept { return mHeight; }
    T depth() const noexcept { return mDepth; }
    T shortSide() const noexcept {
        T min = mWidth;
        if (mHeight < min) min = mHeight;
        if (mDepth < min) min = mDepth;
        return min;
    }
    T longSide() const noexcept {
        T max = mWidth;
        if (mHeight > max) max = mHeight;
        if (mDepth < max) max = mDepth;
        return max;
    }

    bool usable() const noexcept { return mWidth > 0 && mHeight > 0 && mDepth > 0; }
    
    T centerX() const noexcept { return mX + mWidth / 2; }
    T centerY() const noexcept { return mY + mHeight / 2; }
    T centerZ() const noexcept { return mZ + mDepth / 2; }
    GrVec3<T> center() const noexcept { return GrVec3<T>(mX + mWidth / 2, mY + mHeight / 2, mZ + mDepth / 2); }
    GrVec3<T> sizeCenter() const noexcept { return GrVec3<T>(mWidth / 2, mHeight / 2, mDepth / 2); }
    T radius() const noexcept { return shortSide() / 2; }
    T circumcircleRadius() {
        return std::sqrt(mWidth * mWidth + mHeight * mHeight + mDepth * mDepth) / 2;
    }

    GrVec3<T> randomPos() const noexcept { return GrVec3<T>(mX + Gr::random(mWidth), mY + Gr::random(mHeight), mZ + Gr::random(mDepth)); }

    
    
    // Set
    
    void zero() noexcept { mX = mY = mZ = mWidth = mHeight = mDepth = 0; }
    
    void set(T x, T y, T z, T width, T height, T depth) noexcept { mX = x; mY = y; mZ = z; mWidth = width; mHeight = height; mDepth = depth; }
    void set(T x, T y, T z, T size) noexcept { mX = x; mY = y; mZ = z; mWidth = mHeight = mDepth = size;}
    void set(const GrCube &r) noexcept { mX = r.mX; mY = r.mY; mZ = r.mZ; mWidth = r.mWidth; mHeight = r.mHeight; mDepth = r.mDepth; }
    void set(T width, T height, T depth) noexcept { mX = mY = 0; mWidth = width; mHeight = height; mDepth = depth; }
    
    void set(const GrVec3<T> &center, T radius) noexcept {
        mX = center.mX - radius;
        mY = center.mY - radius;
        mZ = center.mZ - radius;
        mWidth = mHeight = mDepth = radius * 2;
    }
    
    void setWidth(T width) noexcept { mWidth = width; }
    void setWidthFromCenter(T width) noexcept { mX += (mWidth - width) * 0.5; mWidth = width; }
    void setWidthFromMax(T width) noexcept { mX += mWidth - width; mWidth = width; }
    
    void setHeight(T height) noexcept { mHeight = height; }
    void setHeightFromCenter(T height) noexcept { mY += (mHeight - height) * 0.5; mHeight = height; }
    void setHeightFromMax(T height) noexcept { mY += mHeight - height; mHeight = height; }

    void setDepth(T depth) noexcept { mDepth = depth; }
    void setDepthFromCenter(T depth) noexcept { mZ += (mDepth - depth) * 0.5; mDepth = depth; }
    void setDepthFromMax(T depth) noexcept { mZ += mDepth - depth; mDepth = depth; }

    void setPos(const GrVec3<T> &pos) noexcept { mX = pos.mX; mY = pos.mY; mZ = pos.mZ; }
    void setPos(T x, T y, T z) noexcept { mX = x; mY = y; mZ = z; }
    void setPos2(const GrVec3<T> &pos) { mWidth = pos.mX - mX; mHeight = pos.mY - mY; mWidth = pos.mZ - mZ; }
    void setPos2(T x, T y) noexcept { mWidth = x - mX; mHeight = y - mY; }
    
    void setSize(T size) noexcept { mWidth = mHeight = mWidth = size; }
    void setSize(T width, T height, T depth) noexcept { mWidth = width; mHeight = height; mDepth = depth; }
    void setSizeFromCenter(T width, T height, T depth) noexcept {
        setWidthFromCenter(width);
        setHeightFromCenter(height);
        setDepthFromCenter(depth);
    }
    
    
    // Modify
    
    void moveLeft() noexcept { mX -= mWidth; }
    void moveRight() noexcept { mX += mWidth; }
    void moveUp() noexcept { mY -= mHeight; }
    void moveDown() noexcept { mY += mHeight; }
    void moveNear() noexcept { mZ -= mDepth; }
    void moveFar() noexcept { mZ += mDepth; }

    void inset(T size) noexcept {
        mX += size;
        mY += size;
        mZ += size;
        mWidth -= size * 2;
        mHeight -= size * 2;
        mDepth -= size * 2;
    }
    
    void inset(T top, T right, T bottom, T left, T near, T far) noexcept {
        mX += left;
        mY += top;
        mY += near;
        mWidth -= left + right;
        mHeight -= top + bottom;
        mDepth -= near + far;
    }
    
    void insetLeft(T size) noexcept { mX += size; mWidth -= size; }
    void insetRight(T size) noexcept { mWidth -= size; }
    void insetTop(T size) noexcept { mY += size; mHeight -= size; }
    void insetBottom(T size) noexcept { mHeight -= size; }
    void insetNear(T size) noexcept { mZ += size; mDepth -= size; }
    void insetFar(T size) noexcept { mDepth -= size; }

    void insetFromCenter(T xSize, T ySize, T zSize) noexcept {
        mX += xSize; mWidth -= xSize * 2;
        mY += ySize; mHeight -= ySize * 2;
        mZ += zSize; mDepth -= zSize * 2;
    }

    void insetHorizontalFromCenter(T size) noexcept { mX += size; mWidth -= size * 2; }
    void insetVerticalFromCenter(T size) noexcept { mY += size; mHeight -= size * 2; }
    void insetDepthFromCenter(T size) noexcept { mZ += size; mDepth -= size * 2; }

    void expand(T size) noexcept {
        mX -= size;
        mY -= size;
        mZ -= size;
        mWidth += size * 2;
        mHeight += size * 2;
        mDepth += size * 2;
    }
    
    void roundValues() noexcept {
        mX = std::round(mX);
        mY = std::round(mY);
        mZ = std::round(mY);
        mWidth = std::round(mWidth);
        mHeight = std::round(mHeight);
        mDepth = std::round(mDepth);
    }
    
    void translateX(T tx) noexcept { mX += tx; }
    void translateY(T ty) noexcept { mY += ty; }
    void translateZ(T tz) noexcept { mZ += tz; }
    void translate(T tx, T ty, T tz) noexcept { mX += tx; mY += ty; mZ += tz; }
    void translate(GrVec3<T> t) noexcept { mX += t.mX; mY += t.mY; mZ += t.mZ; }

    void scale(T scale) noexcept { mWidth *= scale; mHeight *= scale; mDepth *= scale; }
    void scaleWidth(T scale) noexcept { mWidth *= scale; }
    void scaleHeight(T scale) noexcept { mHeight *= scale; }
    void scaleDepth(T scale) noexcept { mDepth *= scale; }

    void scaleCentered(T scale) noexcept {
        r64_t newWidth = mWidth * scale;
        r64_t newHeight = mHeight * scale;
        r64_t newDepth = mDepth * scale;
        mX -= (newWidth - mWidth) / 2;
        mY -= (newHeight - mHeight) / 2;
        mZ -= (newDepth - mDepth) / 2;
        mWidth = newWidth;
        mHeight = newHeight;
        mDepth = newDepth;
    }
    
    void makePositiveSize() noexcept {
        if (mWidth < 0) {
            mX += mWidth;
            mWidth = -mWidth;
        }
        if (mHeight < 0) {
            mY += mHeight;
            mHeight = -mHeight;
        }
        if (mDepth < 0) {
            mZ += mDepth;
            mDepth = -mDepth;
        }
    }
    
    void avoidNegativeSize() noexcept {
        if (mWidth < 0) mWidth = 0;
        if (mHeight < 0) mHeight = 0;
        if (mDepth < 0) mDepth = 0;
    }
    
    
    //
    
    bool hit(const GrVec3<T> &pos) const noexcept {
        return (pos.mX >= mX && pos.mX < mX + mWidth &&
                pos.mY >= mY && pos.mY < mY + mHeight &&
                pos.mZ >= mZ && pos.mZ < mZ + mHeight );
    }
    
    bool intersect(const GrCube &cube) noexcept {
        
        T x2 = this->x2();
        T y2 = this->y2();
        T z2 = this->z2();
        T cx2 = cube.x2();
        T cy2 = cube.y2();
        T cz2 = cube.z2();

        if (cube.mX > mX)
            mX = cube.mX;
        if (cx2 < x2)
            x2 = cx2;
        if (cube.mY > mY)
            mY = cube.mY;
        if (cy2 < y2)
            y2 = cy2;
        if (cube.mZ > mZ)
            mZ = cube.mZ;
        if (cz2 < z2)
            z2 = cz2;

        mWidth = x2 - mX;
        mHeight = y2 - mY;
        mDepth = z2 - mZ;

        return mWidth > 0 && mHeight > 0 && mDepth > 0;
    }
};


// Standard types

typedef GrCube<i32_t> GrCubei;		// 32 bit integer
typedef GrCube<i64_t> GrCubel;		// 64 bit integer
typedef GrCube<r32_t> GrCubef;		// 32 bit floating point
typedef GrCube<r64_t> GrCubed;		// 64 bit floating point



#endif  /* __GrCube_h__ */
