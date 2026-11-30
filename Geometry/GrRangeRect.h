//
//  GrRangeRect.h
//  GrLib
//
//  Created by Roald Christesen on 23.11.15.
//

#ifndef __GrRangeRect_h__
#define __GrRangeRect_h__

#include "Gr.h"
#include "GrVec2.h"
#include "GrRect.h"



template <class T> class GrRangeRect {
	
public:
	T mMinX = 0;
	T mMaxX = 0;
	T mMinY = 0;
	T mMaxY = 0;
	
	
public:
	GrRangeRect() noexcept {}
	GrRangeRect(T minX, T maxX, T minY, T maxY) noexcept : mMinX(minX), mMinY(minY), mMaxX(maxX), mMaxY(maxY) {}
	
    virtual const char *className() const noexcept { return "GrRangeRect"; }

    virtual void print(FILE *stream = stdout) const {
        if (std::is_same<T, i32_t>::value) { fprintf(stream, "GrRangeRecti: %d, %d - %d, %d\n", mMinX, mMinY, mMaxX, mMaxY); }
        else if (std::is_same<T, i64_t>::value) { fprintf(stream, "GrRangeRectl: %ld, %ld - %ld, %ld\n", mMinX, mMinY, mMaxX, mMaxY); }
        else if (std::is_same<T, r32_t>::value) { fprintf(stream, "GrRangeRectf: %f, %f - %f, %f\n", mMinX, mMinY, mMaxX, mMaxY); }
        else if (std::is_same<T, r64_t>::value) { fprintf(stream, "GrRangeRectd: %f, %f - %f, %f\n", mMinX, mMinY, mMaxX, mMaxY); }
        else { fprintf(stream, "GrRangeRect of type: %s\n", typeid(T).name()); }
    }

    

    GrRangeRect& operator = (const GrVec2<T> &v) {
        mMinX = mMaxX = v.mX; mMinY = mMaxY = v.mY;
        return *this;
    }


    GrRangeRect& operator = (const GrRect<T> &r) {
        mMinX = r.mWidth > 0 ? r.mX : r.mX + r.mWidth;
        mMaxX = r.mWidth > 0 ? r.mX + r.mWidth : r.mX;
        mMinY = r.mHeight > 0 ? r.mY : r.mY + r.mHeight;
        mMaxY = r.mHeight > 0 ? r.mY + r.mHeight : r.mY;
        return *this;
    }

    
	bool operator == (const GrRangeRect &v) const {
		return mMinX == v.mMinX && mMaxX == v.mMaxX && mMinY == v.mMinY && mMaxY == v.mMaxY;
	}

	bool operator != (const GrRangeRect &v) const {
		return mMinX != v.mMinX || mMaxX != v.mMaxX || mMinY != v.mMinY || mMaxY != v.mMaxY;
	}

    GrRangeRect operator + (const GrRangeRect<T> &r) const {
        GrRangeRect result;
        result.mMinX = mMinX < r.mMinX ? mMinX : r.mMinX;
        result.mMinY = mMinY < r.mMinY ? mMinY : r.mMinY;
        result.mMaxX = mMaxX > r.mMaxX ? mMaxX : r.mMaxX;
        result.mMaxY = mMaxY > r.mMaxY ? mMaxY : r.mMaxY;
        return result;
    }

    GrRangeRect operator + (const GrVec2<T> &v) const {
        GrRangeRect result = *this;
        if (v.mX < mMinX) { result.mMinX = v.mX; }
        if (v.mX > mMaxX) { result.mMaxX = v.mX; }
        if (v.mY < mMinY) { result.mMinY = v.mY; }
        if (v.mY > mMaxY) { result.mMaxY = v.mY; }
        return result;
    }

    GrRangeRect operator + (const GrRect<T> &r) const {
        GrRangeRect result;
        T rMinX = r.mWidth > 0 ? r.mX : r.mX + r.mWidth;
        T rMaxX = r.mWidth > 0 ? r.mX + r.mWidth : r.mX;
        T rMinY = r.mHeight > 0 ? r.mY : r.mY + r.mHeight;
        T rMaxY = r.mHeight > 0 ? r.mY + r.mHeight : r.mY;
        result.mMinX = mMinX < rMinX ? mMinX : rMinX;
        result.mMinY = mMinY < rMinY ? mMinY : rMinY;
        result.mMaxX = mMaxX > rMaxX ? mMaxX : rMaxX;
        result.mMaxY = mMaxY > rMaxY ? mMaxY : rMaxY;
        return result;
    }

    GrRangeRect& operator += (const GrRangeRect<T> &r) {
        mMinX = mMinX < r.mMinX ? mMinX : r.mMinX;
        mMinY = mMinY < r.mMinY ? mMinY : r.mMinY;
        mMaxX = mMaxX > r.mMaxX ? mMaxX : r.mMaxX;
        mMaxY = mMaxY > r.mMaxY ? mMaxY : r.mMaxY;
        return *this;
    }

    GrRangeRect& operator += (const GrVec2<T> &v) {
        if (v.mX < mMinX) { mMinX = v.mX; }
        if (v.mX > mMaxX) { mMaxX = v.mX; }
        if (v.mY < mMinY) { mMinY = v.mY; }
        if (v.mY > mMaxY) { mMaxY = v.mY; }
        return *this;
    }

    GrRangeRect& operator += (const GrRect<T> &r) {
        T rMinX = r.mWidth > 0 ? r.mX : r.mX + r.mWidth;
        T rMaxX = r.mWidth > 0 ? r.mX + r.mWidth : r.mX;
        T rMinY = r.mHeight > 0 ? r.mY : r.mY + r.mHeight;
        T rMaxY = r.mHeight > 0 ? r.mY + r.mHeight : r.mY;
        mMinX = mMinX < rMinX ? mMinX : rMinX;
        mMinY = mMinY < rMinY ? mMinY : rMinY;
        mMaxX = mMaxX > rMaxX ? mMaxX : rMaxX;
        mMaxY = mMaxY > rMaxY ? mMaxY : rMaxY;
        return *this;
    }

	
    T minX() const noexcept { return mMinX; }
    T maxX() const noexcept { return mMaxX; }
    T minY() const noexcept { return mMinY; }
    T maxY() const noexcept { return mMaxY; }
	T centerX() const noexcept { return mMinX + (mMaxX - mMinX) / 2; }
	T centerY() const noexcept { return mMinY + (mMaxY - mMinY) / 2; }
	T width() const noexcept { return std::fabs(mMaxX - mMinX); }
	T height() const noexcept { return std::fabs(mMaxY - mMinY); }

	T aspectRatio() const noexcept {
		r64_t w = width();
		r64_t h = height();
		if (w > DBL_MIN && h > DBL_MIN)
			return h / w;
		return 1;
	}

	GrRect<T> toRect() const noexcept {
		return GrRect<T>(mMinX, mMinY, mMaxX - mMinX, mMaxY - mMinY);
	}

    void set(T x, T y) noexcept { mMinX = mMaxX = x; mMinY = mMaxY = y; }
    void set(GrVec2<T> &v) noexcept { mMinX = mMaxX = v.mX; mMinY = mMaxY = v.mY; }
    void set(GrVec2<T> *v) noexcept { if (v) { mMinX = mMaxX = v->mX; mMinY = mMaxY = v->mY; } }

    void set(T minX, T maxX, T minY, T maxY) noexcept {
		mMinX = minX; mMaxX = maxX; mMinY = minY; mMaxY = maxY;
	}

	bool add(const GrVec2<T> &v) noexcept {
        bool result = false;
        if (v.mX < mMinX) { mMinX = v.mX; result = true; }
        if (v.mX > mMaxX) { mMaxX = v.mX; result = true; }
        if (v.mY < mMinY) { mMinY = v.mY; result = true; }
        if (v.mY > mMaxY) { mMaxY = v.mY; result = true; }
        return result;
	}

    bool add(const GrVec2<T> *v) noexcept { if (v) { return add(*v); } return false; }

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

    bool add(T x, T y) noexcept {
        bool result = false;
        if (x < mMinX) { mMinX = x; result = true; }
        if (x > mMaxX) { mMaxX = x; result = true; }
        if (y < mMinY) { mMinY = y; result = true; }
        if (y > mMaxY) { mMaxY = y; result = true; }
        return result;
    }

	void add(const GrRect<T> &rect) noexcept {
		if (rect.mX < mMinX) mMinX = rect.mX;
		if (rect.x2() > mMaxX) mMaxX = rect.x2();
		if (rect.mY < mMinY) mMinY = rect.mY;
		if (rect.y2() > mMaxY) mMaxY = rect.y2();
	}

    void add(const GrRangeRect<T> &r) noexcept {
        this += r;
    }

    
    void limit(const GrRangeRect &maxRect) noexcept {
        if (mMinX < maxRect.mMinX) mMinX = maxRect.mMinX;
        if (mMaxX > maxRect.mMaxX) mMaxX = maxRect.mMaxX;
        if (mMinY < maxRect.mMinY) mMinY = maxRect.mMinY;
        if (mMaxY > maxRect.mMaxY) mMaxY = maxRect.mMaxY;
    }
    
	void adjustUniform(T viewWidth, T viewHeight) noexcept {
			
		T xScale = width() / viewWidth;	// TODO: check 0
		T yScale = height() / viewHeight;
			
		if (yScale < xScale) {
			T c = centerY();
			T r = height() * (xScale / yScale) / 2;
			mMinY = c - r;
			mMaxY = c + r;
		}
		else {
			T c = centerX();
			T r = width() * (yScale / xScale) / 2;
			mMinX = c - r;
			mMaxX = c + r;
		}
	}

	void scrollX(T amount) noexcept { mMinX += amount; mMaxX += amount; }
	void scrollY(T amount) noexcept { mMinY += amount; mMaxY += amount; }
	void scroll(T xAmount, T yAmount) noexcept { scrollX(xAmount); scrollY(yAmount); }
	void scrollRight() noexcept { scrollX(width() / 2); }
	void scrollLeft() noexcept { scrollX(-width() / 2); }
	void scrollUp() noexcept { scrollY(height() / 2); }
	void scrollDown() noexcept { scrollY(-height() / 2); }
	
	void zoom(T factor) noexcept { zoomX(factor); zoomY(factor); }
	void zoom(T factor, GrVec2<T> pivot) noexcept {
		if (factor != 0) {
			mMinX = pivot.mX + (mMinX - pivot.mX) / factor;
			mMaxX = pivot.mX + (mMaxX - pivot.mX) / factor;
			mMinY = pivot.mY + (mMinY - pivot.mY) / factor;
			mMaxY = pivot.mY + (mMaxY - pivot.mY) / factor;
		}
	}

	void zoomX(T factor) noexcept {
		if (factor != 0) {
			T c = centerX();
			T s = width() / factor / 2;
			mMinX = c - s;
			mMaxX = c + s;
		}
	}

	void zoomX(T factor, T pivotX) noexcept {
		if (factor != 0) {
			mMinX =  pivotX + (mMinX - pivotX) / factor;
			mMaxX =  pivotX + (mMaxX - pivotX) / factor;
		}
	}

	void zoomY(T factor) noexcept {
		if (factor != 0) {
			T c = centerY();
			T s = height() / factor / 2.0;
			mMinY = c - s;
			mMaxY = c + s;
		}
	}
	
	void zoomY(T factor, T pivotY) noexcept {
		if (factor != 0) {
			mMinY =  pivotY + (mMinY - pivotY) / factor;
			mMaxY =  pivotY + (mMaxY - pivotY) / factor;
		}
	}

	void zoomIn() noexcept { zoomInX(); zoomInY(); }
	
	void zoomInX() noexcept {
		T amount = width() / 4;
		T center = centerX();
		mMinX = center - amount;
		mMaxX = center + amount;
	}

	void zoomInY() noexcept {
		T amount = height() / 4;
		T center = centerY();
		mMinY = center - amount;
		mMaxY = center + amount;
	}

	void zoomOut() noexcept { zoomOutX(); zoomOutY(); }

	void zoomOutX() noexcept {
		T amount = width();
		T center = centerX();
		mMinX = center - amount;
		mMaxX = center + amount;
	}

	void zoomOutY() noexcept {
		T amount = height();
		T center = centerY();
		mMinY = center - amount;
		mMaxY = center + amount;
	}
    
    void lerp(const GrRangeRect<T> r, r64_t t) noexcept {
        GrRangeRect<T> result;
        result.mMinX = mMinX + t * (r.mMinX - mMinX);
        result.mMinY = mMinY + t * (r.mMinY - mMinY);
        result.mMaxX = mMaxX + t * (r.mMaxX - mMaxX);
        result.mMaxY = mMaxY + t * (r.mMaxY - mMaxY);
        return result;
    }

    static GrRangeRect<T> lerp(const GrRangeRect<T> a, const GrRangeRect<T> b, r64_t t) noexcept {
        GrRangeRect<T> result;
        result.mMinX = a.mMinX + t * (b.mMinX - a.mMinX);
        result.mMinY = a.mMinY + t * (b.mMinY - a.mMinY);
        result.mMaxX = a.mMaxX + t * (b.mMaxX - a.mMaxX);
        result.mMaxY = a.mMaxY + t * (b.mMaxY - a.mMaxY);
        return result;
    }
};



// Standard types

typedef GrRangeRect<i32_t> GrRangeRecti;		// 32 bit integer
typedef GrRangeRect<i64_t> GrRangeRectl;		// 64 bit integer
typedef GrRangeRect<r32_t> GrRangeRectf;		// 32 bit floating point
typedef GrRangeRect<r64_t> GrRangeRectd;		// 64 bit floating point



#endif  /* __GrRangeRect_h__ */
