//
//  GrSimpleSlider.h
//  GrLib
//
//  Created by Roald Christesen on 12.09.2016.
//

#ifndef __GrSimpleSlider_h__
#define __GrSimpleSlider_h__

#include "Gr.h"
#include "GrRect.h"
#include "GrRGB.h"



class GrViewport;
class GrGraphicContext;



class GrSimpleSlider {

protected:
	GrRectd mRect;
	GrRectd mHandleRect;
	GrRGB mColor;

	r32_t mMinValue = 0.0f;
	r32_t mMaxValue = 1.0f;
	r32_t mValue = 0.0f;
	
	bool mVertical = true;
	bool mMute = false;
	r32_t mTrackSize = 0.06f;
	r32_t mHandleSize = 0.12f;

public:
	GrSimpleSlider() noexcept;
	GrSimpleSlider(const GrRectd &rect) noexcept;
	virtual ~GrSimpleSlider() noexcept;
	
	void setRect(r32_t x, r32_t y, r32_t width, r32_t height) noexcept {
		mRect.mX = x;
		mRect.mY = y;
		mRect.mWidth = width;
		mRect.mHeight = height;
	}

	void setRect(const GrRectd &rect) noexcept { mRect = rect; }
	void setColor(const GrRGB &color) noexcept { mColor = color; }
	void setValue(r32_t value) noexcept { mValue = GR_IN_RANGE(value, mMinValue, mMaxValue); }
	void setRange(r32_t minValue, r32_t maxValue) noexcept {
		mMinValue = minValue;
		mMaxValue = maxValue;
	}
	void setMute(bool value) noexcept { mMute = value; }

	void draw(const GrViewport *view, GrGraphicContext &gc) noexcept;
};



#endif  /* __GrSimpleSlider_h__ */
