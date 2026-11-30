//
//  GrBorder.h
//  GrLib
//
//  Created by Roald Christesen on 23.11.15.
//

#ifndef __GrBorder_h__
#define __GrBorder_h__

#include "Gr.h"
#include "GrVec2.h"



template <class T> class GrBorder {

public:
	T mTop = 0;
	T mRight = 0;
	T mBottom = 0;
	T mLeft = 0;
	
public:
	GrBorder() noexcept {}
	GrBorder(T top, T right, T bottom, T left) noexcept : mTop(top), mRight(right), mBottom(bottom), mLeft(left) {}
	GrBorder(T horizontal, T vertical) noexcept : mTop(vertical), mRight(horizontal), mBottom(vertical), mLeft(horizontal) {}
	GrBorder(T size) noexcept : mTop(size), mRight(size), mBottom(size), mLeft(size) {}
	
	
	
	void set(T top, T right, T bottom, T left) noexcept {
		mTop = top; mRight = right; mBottom = bottom; mLeft = left;
	}

	void set(T horizontal, T vertical) noexcept {
		mTop = mBottom = vertical; mRight = mLeft = horizontal;
	}

	void set(T size) noexcept { mTop = mRight = mBottom = mLeft = size; }
	
	T width() const noexcept { return mLeft + mRight; }
	T height() const noexcept { return mTop + mBottom; }
};


// Standard types

typedef GrBorder<i32_t> GrBorderi;		// 32 bit integer
typedef GrBorder<i64_t> GrBorderl;		// 64 bit integer
typedef GrBorder<r32_t> GrBorderf;		// 32 bit floating point
typedef GrBorder<r64_t> GrBorderd;		// 64 bit floating point


#endif  /* __GrBorder_h__ */
