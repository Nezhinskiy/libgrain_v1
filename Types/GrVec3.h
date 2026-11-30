//
//  GrVec3.h
//  GrLib
//
//  Created by Roald Christesen on 30.09.19.
//

/**
 *  @brief 3D Vector.
 *
 *  GrVec3 represents three-dimensional vectors with components for the x, y, and z axes.
 *  This templated class supports various data types, enabling flexible use with different numerical representations.
 *  Predefined specialized versions include datatypes u8_t, i32_t, r32_t, and r64_t, named as GrVec3u8, GrVec3i, GrVec3l, GrVec3f, and GrVec3d respectively.
 *
 *  GrVec3 is a fundamental tool for tasks involving spatial calculations, graphics programming, and simulations.
 *  It allows you to represent and manipulate spatial positions, directions, velocities, and other 3D attributes with ease and precision.
 */

#ifndef __GrVec3_h__
#define __GrVec3_h__

#include "Gr.h"



template <class T> class GrVec3 {
    
public:
    T mX, mY, mZ;
    
public:
    GrVec3() noexcept : mX(0), mY(0), mZ(0) {}
    GrVec3(T x, T y, T z) noexcept : mX(x), mY(y), mZ(z) {}

    GrVec3(const GrVec3<i32_t> &v) noexcept : mX(static_cast<T>(v.mX)), mY(static_cast<T>(v.mY)), mZ(static_cast<T>(v.mZ)) {}
    GrVec3(const GrVec3<i64_t> &v) noexcept : mX(static_cast<T>(v.mX)), mY(static_cast<T>(v.mY)), mZ(static_cast<T>(v.mZ)) {}
    GrVec3(const GrVec3<r32_t> &v) noexcept : mX(static_cast<T>(v.mX)), mY(static_cast<T>(v.mY)), mZ(static_cast<T>(v.mZ)) {}
    GrVec3(const GrVec3<r64_t> &v) noexcept : mX(static_cast<T>(v.mX)), mY(static_cast<T>(v.mY)), mZ(static_cast<T>(v.mZ)) {}

    GrVec3(const char *csv) noexcept { setCSV(csv); }
    
    virtual const char *className() const noexcept { return "GrVec3"; }

    virtual void print(FILE *stream = stdout) const {
        if (std::is_same<T, i32_t>::value) {
            fprintf(stream, "GrVec3i: %d, %d, %d\n", mX, mY, mZ);
        }
        else if (std::is_same<T, i64_t>::value) {
            fprintf(stream, "GrVec3l: %ld, %ld, %ld\n", mX, mY, mZ);
        }
        else if (std::is_same<T, r32_t>::value) {
            fprintf(stream, "GrVec3f: %f, %f, %f\n", mX, mY, mZ);
        }
        else if (std::is_same<T, r64_t>::value) {
            fprintf(stream, "GrVec3d: %f, %f, %f\n", mX, mY, mZ);
        }
        else {
            fprintf(stream, "GrVec3 of type: %s\n", typeid(T).name());
        }
    }
    
    static void _memFunc(void *mem, GrMemAllocMode mode) {
        if (mode == GrMemAllocMode::Init) {
            new (mem)GrVec3<T>();
        }
        else if (mode == GrMemAllocMode::Clean) {
        }
    }
    
    // Copy assignment operator
    GrVec3& operator = (const GrVec3 &v) {
        if (this == &v) return *this;
        mX = v.mX; mY = v.mY; mZ = v.mZ; return *this;
    }
        
    // Template specialization for assigning from GrVec3 of type U to GrVec3 of type T
    template <typename U>
    GrVec3& operator = (const GrVec3<U> &v);

    // Move constructor (default provided by the compiler)
    GrVec3(GrVec3&&) = default;

    // Move assignment operator (default provided by the compiler)
    GrVec3& operator = (GrVec3&&) = default;

    
    bool operator == (const GrVec3 &v) const { return mX == v.mX && mY == v.mY && mZ == v.mZ; }
    bool operator != (const GrVec3 &v) const { return mX != v.mX || mY != v.mY || mZ != v.mZ; }
    
    GrVec3 operator + (const GrVec3 &v) const { return GrVec3(mX + v.mX, mY + v.mY, mZ + v.mZ); }
    GrVec3 operator - (const GrVec3 &v) const { return GrVec3(mX - v.mX, mY - v.mY, mZ - v.mZ); }
    GrVec3 operator * (const GrVec3 &v) const { return GrVec3(mX * v.mX, mY * v.mY, mZ * v.mZ); }
    GrVec3 operator * (const T v) const { return GrVec3(mX * v, mY * v, mZ * v); }
    GrVec3 operator / (const GrVec3 &v) const { return GrVec3(mX / v.mX, mY / v.mY, mZ / v.mZ); }
    GrVec3 operator / (const T v) const { return GrVec3(mX / v, mY / v, mZ / v); }
    GrVec3 operator % (const GrVec3 &v) const { return GrVec3(mY * v.mZ - mZ * v.mY, mZ * v.mX - mX * v.mZ, mX * v.mY - mY * v.mX); }
    
    GrVec3& operator += (const GrVec3 &v) { mX += v.mX; mY += v.mY; mZ += v.mZ; return *this; }
    GrVec3& operator -= (const GrVec3 &v) { mX -= v.mX; mY -= v.mY; mZ -= v.mZ; return *this; }
    GrVec3& operator *= (const GrVec3 &v) { mX *= v.mX; mY *= v.mY; mZ *= v.mZ; return *this; }
    GrVec3& operator *= (const T v) { mX *= v; mY *= v; mZ *= v; return *this; }
    GrVec3& operator /= (const GrVec3 &v) { mX /= v.mX; mY /= v.mY; mZ /= v.mZ; return *this; }
    GrVec3& operator /= (const T v) { mX /= v; mY /= v; mZ /= v; return *this; }
    
    
    T x() const noexcept { return mX; }
    T y() const noexcept { return mY; }
    T z() const noexcept { return mZ; }

    T *data() const noexcept { return (T *)&mX; }

    // Values for using a GrVec3 for a location. i. e. an audio location.
    T locAngle() const noexcept { return mX; }
    T locDistance() const noexcept { return mY; }
    T locElevation() const noexcept { return mZ; }

    
    r64_t length() const { return std::sqrt(mX * mX + mY * mY + mZ * mZ); }
    
    r64_t distance(const GrVec3 &v) const noexcept {
        T dx = v.mX - mX;
        T dy = v.mY - mY;
        T dz = v.mZ - mZ;
        return std::sqrt(dx * dx + dy * dy + dz * dz);
    }
    
    r64_t angle(const GrVec3 &v) const noexcept {
        T dot = mX * v.mX + mY * v.mY + mZ * v.mZ;
        T l1 = mX * mX + mY * mY + mZ * mZ;
        T l2 = v.mX * v.mX + v.mY * v.mY + v.mZ * v.mZ;
        return std::acos(dot / std::sqrt(l1 * l2)) * 180.0 / M_PI;
    }
    
    
    void set(T x, T y, T z) noexcept { mX = x; mY = y; mZ = z; }
    
    void setLerp(const GrVec3 &a, const GrVec3 &b, r64_t t) noexcept {
        mX = a.mX + t * (b.mX - a.mX);
        mY = a.mY + t * (b.mY - a.mY);
        mZ = a.mZ + t * (b.mZ - a.mZ);
    }
    
    
    void setCSV(const char *csv) {
        std::cout << "dummy\n";	// TODO: Implement!
    }
    
    
    void normalize() noexcept {
        r64_t l = length();
        if (l != 0.0) {
            r64_t s = 1.0 / l;
            mX *= s;
            mY *= s;
            mZ *= s;
        }
    }
    
    void setLength(T length) noexcept {
        T l = length();
        if (l != 0) {
            mX = mX / l * length;
            mY = mY / l * length;
            mZ = mZ / l * length;
        }
    }
    
    
    void flip() noexcept { mX = -mX; mY = -mY; mZ = -mZ; }
    
    void translateX(T tx) noexcept { mX += tx; }
    void translateY(T ty) noexcept { mY += ty; }
    void translateZ(T tz) noexcept { mZ += tz; }
    void translate(T tx, T ty, T tz) noexcept { mX += tx; mY += ty; mZ += tz; }
    
    void scaleX(T sx) noexcept { mX *= sx; }
    void scaleY(T sy) noexcept { mY *= sy; }
    void scaleZ(T sz) noexcept { mZ *= sz; }
    void scale(T s) noexcept { mX *= s; mY *= s; mZ *= s; }
    void scale(T sx, T sy, T sz) noexcept { mX *= sx; mY *= sy; mZ *= sz; }
    
    void rotateX(T angle) noexcept { rotateXRad(angle * M_PI / 180.0); }
    void rotateY(T angle) noexcept { rotateYRad(angle * M_PI / 180.0); }
    void rotateZ(T angle) noexcept { rotateZRad(angle * M_PI / 180.0); }
    
    
    void rotateXRad(T rad) noexcept {
        r64_t c = std::cos(rad);
        r64_t s = std::sin(rad);
        r64_t y = c * mY - s * mZ;
        r64_t z = s * mY + c * mZ;
        mY = y;
        mZ = z;
    }
    
    void rotateYRad(T rad) noexcept {
        r64_t c = std::cos(rad);
        r64_t s = std::sin(rad);
        r64_t x = c * mX + s * mZ;
        r64_t z = s * -mX + c * mZ;
        mX = x;
        mZ = z;
    }
    
    void rotateZRad(T rad) noexcept {
        r64_t c = std::cos(rad);
        r64_t s = std::sin(rad);
        r64_t x = c * mX - s * mY;
        r64_t y = s * mX + c * mY;
        mX = x;
        mY = y;
    }
    
    
    
    r64_t dot(const GrVec3 &v) const noexcept {
        return mX * v.mX + mY * v.mY + mZ * v.mZ;
    }
    
    GrVec3 cross(const GrVec3 &v) const noexcept {
        return GrVec3(mY * v.mZ - mZ * v.mY, mZ * v.mX - mX * v.mZ, mX * v.mY - mY * v.mX);
    }
    
    
    void setTriangleNormal(GrVec3 *v1, GrVec3 *v2, GrVec3 *v3) noexcept {
        *this = (*v1 - *v2) % (*v2 - *v3);    // Perform cross product of two lines on plane
        normalize();
    }
    
    void setReflect(GrVec3 *direction, GrVec3 *normal) noexcept {
        
        GrVec3 tempNormal = *normal;
        r64_t dot = direction->dot(tempNormal);
        
        if (dot > 0.0) {
            // Ensure that the surface normal points outward by negating it if necessary
            tempNormal.flip();
            dot = -dot;
        }
        
        T f = dot + dot;
        mX = direction->mX - tempNormal.mX * f;
        mY = direction->mY - tempNormal.mY * f;
        mZ = direction->mZ - tempNormal.mZ * f;
    }

    void setFromSphericalLatLon(T latitude, T longitude) {
        T latRad = latitude * M_PI / 180.0;
        T lonRad = longitude * M_PI / 180.0;
        mX = std::sin(latRad) * std::cos(lonRad);
        mY = std::sin(latRad) * std::sin(lonRad);
        mZ = std::cos(latRad);
    }
    
    /**
     *  @brief Converts a location to a position.
     *
     *  Location has angle in degree, distance and elevation.
     *  Position has x, y and z in cartesian coordinates.
     */
    GrVec3 locToPos() const noexcept {
        GrVec3 result(0, mY, mZ);
        result.rotateZ(-mX);
        return result;
    }
    
    /**
     *  @brief Converts position to a location.
     */
    GrVec3 posToLoc() const noexcept {
        T distance = std::sqrt(mX * mX + mY * mY);
        T angle = distance > 0 ? (atan2(-mX, -mY) / M_PI) * 180 + 180 : 0;
        return GrVec3(angle, distance, mZ);
    }
};


// Standard types

typedef GrVec3<i32_t> GrVec3i;		// 32 bit integer
typedef GrVec3<i64_t> GrVec3l;		// 64 bit integer
typedef GrVec3<r32_t> GrVec3f;		// 32 bit floating point
typedef GrVec3<r64_t> GrVec3d;		// 64 bit floating point


// Specialized methods

template <> void GrVec3<i32_t>::setCSV(const char *csv);
template <> void GrVec3<i64_t>::setCSV(const char *csv);
template <> void GrVec3<r32_t>::setCSV(const char *csv);
template <> void GrVec3<r64_t>::setCSV(const char *csv);




template <class T> class GrRay3 {

public:
    GrVec3<T> mOrigin;
    GrVec3<T> mDirection;
    
    
    GrRay3(const GrVec3<T> &origin, const GrVec3<T> &direction) noexcept : mOrigin(origin), mDirection(direction) {

        mDirection.normalize();
    }
    
    
    void print(FILE *stream = stdout) const {}

    
    bool triangleIntersect(GrVec3<T> *p0, GrVec3<T> *p1, GrVec3<T> *p2, T *t) {

        GrVec3<T> edge1, edge2, h, s, q;
        r64_t a, f, u, v;

        edge1 = *p1 - *p0;
        edge2 = *p2 - *p0;
        
        h = mDirection.cross(edge2);
        a = edge1.dot(h);

        if (a > -FLT_EPSILON && a < FLT_EPSILON)
            return false;

        f = 1.0 / a;
        s = mOrigin - *p0;
        u = f * s.dot(h);

        if (u < 0.0 || u > 1.0)
            return false;

        q = s.cross(edge1);
        v = f * mDirection.dot(q);

        if (v < 0.0 || u + v > 1.0)
            return false;


        GrVec3<T> normal = edge1.cross(edge2);
        if (normal.dot(mDirection) > 0.0) {
            *t = -(*t);
        }

        *t = f * edge2.dot(q);
        if (*t < 0.0)
            return false;

        return true;
    }
};



// Standard types

typedef GrRay3<u8_t> GrRay3u8;        // 8 bit unsigned integer
typedef GrRay3<i32_t> GrRay3i;        // 32 bit integer
typedef GrRay3<i64_t> GrRay3l;        // 64 bit integer
typedef GrRay3<r32_t> GrRay3f;        // 32 bit floating point
typedef GrRay3<r64_t> GrRay3d;        // 64 bit floating point


// Specialized methods

template <>
void GrRay3f::print(FILE *stream) const;

template <>
void GrRay3d::print(FILE *stream) const;





#endif  /* __GrVec3_h__ */
