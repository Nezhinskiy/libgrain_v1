//
//  GrSimpleSlider.cpp
//  GrLib
//
//  Created by Roald Christesen on 12.09.2016.
//

#include "GrSimpleSlider.h"
#include "GrView.h"



GrSimpleSlider::GrSimpleSlider() noexcept {
	
	mColor = GrRGB::gWhite;
}



GrSimpleSlider::GrSimpleSlider(const GrRectd &rect) noexcept {
	
	mRect = rect;
	mColor = GrRGB::gWhite;
}



GrSimpleSlider::~GrSimpleSlider() noexcept {
	
}



void GrSimpleSlider::draw(const GrViewport *viewport, GrGraphicContext &gc) noexcept {

	if (viewport) {
		r32_t trackWidth = 2.0f * mTrackSize * mRect.mWidth;
		
		GrRectd trackRect(mRect.centerX() - trackWidth / 2, mRect.mY, trackWidth, mRect.mHeight);
		if (mMute) {
			trackRect.setWidthFromCenter(trackRect.mWidth / 2.0f);
			trackRect.setHeightFromCenter(trackRect.mHeight / 1.1f);
		}

        gc.setFillColor(mColor);
        gc.fillRect(trackRect);
		
		r32_t handleHeight = 2.0f * mHandleSize * mRect.mWidth;
		
		r32_t t = (mValue - mMinValue) / (mMaxValue - mMinValue);
		r32_t handleY = mRect.y2() - handleHeight - t * (mRect.mHeight - handleHeight);

		if (!mMute) {
			mHandleRect.set(mRect.mX, handleY, mRect.mWidth, handleHeight);
            gc.fillRect(mHandleRect, handleHeight * 0.5f);
		}
	}
}



