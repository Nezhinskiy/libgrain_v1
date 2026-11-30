//
//  GrDimension.h
//  GrLib
//
//  Created by Roald Christesen on 23.11.15.
//

#ifndef __GrDimension_h__
#define __GrDimension_h__


#include "Gr.h"
#include "GrVec2.h"
#include "GrRect.h"



template <class T> class GrDimension {

public:
	T mWidth = 0;
	T mHeight = 0;

public:
	GrDimension() noexcept {}
	GrDimension(T width, T height) noexcept : mWidth(width), mHeight(height) {}
    
    virtual const char *className() const noexcept { return "GrDimension"; }

    void print(FILE *stream = stdout) const {
        fprintf(stream, "GrDimension: mWidth: %f, mHeight: %f\n", mWidth, mHeight);
    }

    GrDimension& operator = (const GrDimension<i32_t> &r) {
        mWidth = (T)r.mWidth; mHeight = (T)r.mHeight; return *this;
    }
    
    GrDimension& operator = (const GrDimension<i64_t> &r) {
        mWidth = (T)r.mWidth; mHeight = (T)r.mHeight; return *this;
    }
    
    GrDimension& operator = (const GrDimension<r32_t> &r) {
        mWidth = (T)r.mWidth; mHeight = (T)r.mHeight; return *this;
    }
    
    GrDimension& operator = (const GrDimension<r64_t> &r) {
        mWidth = (T)r.mWidth; mHeight = (T)r.mHeight; return *this;
    }

    
    GrDimension& operator = (const GrRect<T> &v) { mWidth = v.mWidth; mHeight = v.mHeight; return *this; }
	GrDimension& operator = (NSRect v) { mWidth = v.size.width; mHeight = v.size.height; return *this; }
	
    
    
	bool operator == (const GrDimension &v) const { return mWidth == v.mWidth && mHeight == v.mHeight; }
	bool operator != (const GrDimension &v) const { return mWidth != v.mWidth || mHeight != v.mHeight; }

    T width() const noexcept { return mWidth; }
    T height() const noexcept { return mHeight; }
    T centerX() const noexcept { return mWidth / 2; }
    T centerY() const noexcept { return mHeight / 2; }
    GrVec2<T> center() const noexcept { return GrVec2<T>(mWidth / 2, mHeight / 2); }

	i64_t roundedWidth() noexcept { return (i64_t)std::round(mWidth); }
	i64_t roundedHeight() noexcept { return (i64_t)std::round(mHeight); }
	T area() noexcept { return mWidth * mHeight; }
    
    void scale(T scale) noexcept {
        mWidth *= scale;
        mHeight *= scale;
    }

    void setCGSizeInt32(CGSize size) noexcept { mWidth = (i32_t)std::round(size.width); mHeight = (i32_t)std::round(size.height); }
    void set(T value) noexcept { mWidth = value; mHeight = value; }
    void set(T width, T height) noexcept { mWidth = width; mHeight = height; }
	void zero() noexcept { mWidth = mHeight = 0; }
	
};



// Standard types

typedef GrDimension<i32_t> GrDimensioni;		// 32 bit integer
typedef GrDimension<i64_t> GrDimensionl;		// 64 bit integer
typedef GrDimension<r32_t> GrDimensionf;		// 32 bit floating point
typedef GrDimension<r64_t> GrDimensiond;		// 64 bit floating point






#endif  /* __GrDimension_h__ */
