//
//  GrLine.h
//  GrLib
//
//  Created by Roald Christesen on 23.11.15.
//

/**
 *  @brief Line class.
 *
 *  GrLine represents a straight line segment in two-dimensional space.
 *  It is defined by two endpoints p1 and p2. The class provides methods
 *  for calculating the length of the line, determining its slope, and checking for
 *  intersections with other lines or shapes.
 *
 *  This templated class supports various data types and can be used for different numerical representations.
 *  Predefined specialized versions include datatypes i32_t, i64_t, r32_t, and r64_t, named as GrLinei, GrLinel, GrLinef, and GrLined respectively.
 *  
 *  @note This class is commonly used in geometry, computer graphics, and other fields
 *  where straight lines are relevant.
 */

#ifndef __GrLine_h__
#define __GrLine_h__

#include "Gr.h"
#include "GrVec2.h"
#include "GrRect.h"



template <class T> class GrLine {

public:
	GrVec2<T> mP1, mP2;
	
public:
	GrLine() noexcept : mP1(0, 0), mP2(0, 0) {}
	GrLine(const GrVec2<T> &p1, const GrVec2<T> &p2) noexcept { set(p1, p2); }
	GrLine(T x1, T y1, T x2, T y2) noexcept : mP1(x1, y1), mP2(x2, y2) {}

	GrLine(const GrVec2<T> &center, T length, r64_t deg) noexcept {
		mP1.mX = -length / 2;
		mP1.mY = 0;
		mP2.mX = length / 2;
		mP2.mY = 0;
		rotate(deg);
		translate(center);
	}
    
    virtual const char *className() const noexcept { return "GrLine"; }

    virtual void print(FILE *stream = stdout) const {
        if (std::is_same<T, i32_t>::value) {
            fprintf(stream, "GrLinei: %d, %d to %d, %d\n",
                    static_cast<i32_t>(mP1.mX), static_cast<i32_t>(mP1.mY),
                    static_cast<i32_t>(mP2.mX), static_cast<i32_t>(mP2.mY));
        }
        else if (std::is_same<T, i64_t>::value) {
            fprintf(stream, "GrLinel: %ld, %ld to %ld, %ld\n",
                    static_cast<i64_t>(mP1.mX), static_cast<i64_t>(mP1.mY),
                    static_cast<i64_t>(mP2.mX), static_cast<i64_t>(mP2.mY));
        }
        else if (std::is_same<T, r32_t>::value) {
            fprintf(stream, "GrLinef: %f, %f to %f, %f\n",
                    static_cast<r32_t>(mP1.mX), static_cast<r32_t>(mP1.mY),
                    static_cast<r32_t>(mP2.mX), static_cast<r32_t>(mP2.mY));
        }
        else if (std::is_same<T, r64_t>::value) {
            fprintf(stream, "GrLined: %f, %f to %f, %f\n",
                    static_cast<r64_t>(mP1.mX), static_cast<r64_t>(mP1.mY),
                    static_cast<r64_t>(mP2.mX), static_cast<r64_t>(mP2.mY));
        }
        else {
            fprintf(stream, "GrLine of type: %s\n", typeid(T).name());
        }
    }
    
    static void _memFunc(void *mem, GrMemAllocMode mode) {
        if (mode == GrMemAllocMode::Init) {
            new (mem)GrLine<T>();
        }
        else if (mode == GrMemAllocMode::Clean) {
        }
    }


	// Operator overloading
	
	bool operator == (const GrLine &v) const { return mP1 == v.mP1 && mP2 == v.mP2; }
	bool operator != (const GrLine &v) const { return mP1 != v.mP1 || mP2 != v.mP2; }


	T length() const noexcept { return vec().length(); }
	T minX() const noexcept { return GR_MIN(mP1.mX, mP2.mX); }
	T minY() const noexcept { return GR_MIN(mP1.mY, mP2.mY); }
	T maxX() const noexcept { return GR_MAX(mP1.mX, mP2.mX); }
	T maxY() const noexcept { return GR_MAX(mP1.mY, mP2.mY); }

	GrVec2<T> vec() const noexcept { return GrVec2<T>(mP1 - mP2); }
	GrVec2<T> normalizedVec() const noexcept { return GrVec2<T>(mP1 - mP2).normalized(); }

	GrVec2<T> center() const noexcept { return mP1 + (mP2 - mP1) / 2; }
	GrVec2<T> normal() const noexcept { return GrVec2<T>(-(mP2.mY - mP1.mY), mP2.mX - mP1.mX).normalized(); }

	T distance(const GrVec2<T> &v) const noexcept {
		T dx = mP2.mX - mP1.mX;
		T dy = mP2.mY - mP1.mY;
		T a = std::fabs(dy * v.mX - dx * v.mY + mP2.mX * mP1.mY - mP2.mY * mP1.mX);
		T b = std::sqrt(dy * dy + dx * dx);
		return b <= 0 ? DBL_MAX : a / b;
	}

	T side(const GrVec2<T> &v) const noexcept {
		return (mP2.mX - mP1.mX) * (v.mY - mP1.mY) - (mP2.mY - mP1.mY) * (v.mX - mP1.mX);
	}

	
	void set(const GrVec2<T> &p1, const GrVec2<T> &p2) noexcept { mP1 = p1; mP2 = p2; }
	void set(T x1, T y1, T x2, T y2) noexcept { mP1.mX = x1; mP1.mY = y1; mP2.mX = x2; mP2.mY = y2; }
	
	void inset(T inset1, T inset2) noexcept {
		GrVec2<T> v = normalizedVec();
		mP1.mX = mP1.mX + v.mX * inset1;
		mP1.mY = mP1.mY + v.mY * inset1;
		mP2.mX = mP2.mX - v.mX * inset2;
		mP2.mY = mP2.mY - v.mY * inset2;
	}

	void translate(T tx, T ty) noexcept { mP1.mX += tx; mP1.mY += ty; mP2.mX += tx; mP2.mY += ty; }
	void translate(const GrVec2<T> &t) noexcept { mP1.mX += t.mX; mP1.mY += t.mY; mP2.mX += t.mX; mP2.mY += t.mY; }
	void rotate(T deg) noexcept { mP1.rotate(deg); mP2.rotate(deg); }
	void rotate(const GrVec2<T> &pivot, T deg) noexcept { mP1.rotate(deg, pivot); mP2.rotate(deg, pivot); }
	void rotateP2(T deg) noexcept { mP2 -= mP1; mP2.rotate(deg); mP2 += mP1; }

	void offset(T offset) noexcept {
		GrVec2<T> v(-(mP2.mY - mP1.mY), mP2.mX - mP1.mX);
		v.setLength(offset);
		mP1 += v;
		mP2 += v;
	}

	void scaleCentered(T scale) noexcept {
		GrVec2<T> center = center();
		mP1.scaleCentered(center, scale);
		mP2.scaleCentered(center, scale);
	}
	
	bool intersect(const GrLine &line, GrVec2<T> &outVec) const noexcept {
		
		T x1 = mP1.mX, x2 = mP2.mX, x3 = line.mP1.mX, x4 = line.mP2.mX;
		T y1 = mP1.mY, y2 = mP2.mY, y3 = line.mP1.mY, y4 = line.mP2.mY;
		T d = (x2 - x1) * (y4 - y3) - (y2 - y1) * (x4 - x3);
		if (d == 0) {
			return false;
		}
		
		T r = (((y1 - y3) * (x4 - x3)) - (x1 - x3) * (y4 - y3)) / d;
		//	T s = (((y1 - y3) * (x2 - x1)) - (x1 - x3) * (y2 - y1)) / d;
		outVec.mX = x1 + r * (x2 - x1);
		outVec.mY = y1 + r * (y2 - y1);
		
		return true;
	}

    r64_t nearestPoint(const GrLine &line) const noexcept {
        r64_t result = DBL_MAX;
        r64_t d = mP1.distance(line.mP1);
        if (d < result)
            result = d;
        d = mP1.distance(line.mP2);
        if (d < result)
            result = d;
        d = mP2.distance(line.mP1);
        if (d < result)
            result = d;
        d = mP2.distance(line.mP2);
        if (d < result)
            result = d;
        return result;
    }

    bool hit(const GrVec2<T> &pos, T tolerance, T &outDistance) const noexcept {
		
		T lineDistance = mP2.distance(mP1);
		if (lineDistance <= 0)
			return false;
			
		T u = (((pos.mX - mP1.mX) * (mP2.mX - mP1.mX)) + ((pos.mY - mP1.mY) * (mP2.mY - mP1.mY))) / (lineDistance * lineDistance);
			
		if (u < 0 || u > 1)
			return false;		// closest point does not fall within the line segment
			
		GrVec2<T> intersection(mP1.mX + u * (mP2.mX - mP1.mX), mP1.mY + u * (mP2.mY - mP1.mY));
		T distance = pos.distance(intersection);
		outDistance = distance;
		
		return distance < tolerance;
	}

	bool hit(const GrRect<T> &rect) const noexcept {
		
		T minX = this->minX();
		T maxX = this->maxX();
				
		T rectMinX = rect.x();
		T rectMaxX = rect.x2();
		T rectMinY = rect.y();
		T rectMaxY = rect.y2();

				
		// Find the intersection of the segment's and rectangle's x-projections
				
		if (maxX > rectMaxX)
			maxX = rectMaxX;

		if (minX < rectMinX)
			minX = rectMinX;

		if (minX > maxX) 	// If their projections do not intersect return false
			return false;


		// Find corresponding min and max Y for min and max X we found before

		T minY = mP1.mY;
		T maxY = mP2.mY;
		T dx = mP2.mX - mP1.mX;
			
		if (std::fabs(dx) > 0) {
			T a = (mP2.mY - mP1.mY) / dx;
			T b = mP1.mY - a * mP1.mX;
			minY = a * minX + b;
			maxY = a * maxX + b;
		}
				
		if (minY > maxY) {
			T tmp = maxY;
			maxY = minY;
			minY = tmp;
		}


		// Find the intersection of the segment's and rectangle's y-projections
			  
		if (maxY > rectMaxY)
			maxY = rectMaxY;
			  
		if (minY < rectMinY)
			minY = rectMinY;
			  
		if (minY > maxY)	// If Y-projections do not intersect return false
			return false;

		return true;
	}
};


// Standard types

typedef GrLine<i32_t> GrLinei;		// 32 bit integer
typedef GrLine<i64_t> GrLinel;		// 64 bit integer
typedef GrLine<r32_t> GrLinef;		// 32 bit floating point
typedef GrLine<r64_t> GrLined;		// 64 bit floating point


#endif  /* __GrLine_h__ */
