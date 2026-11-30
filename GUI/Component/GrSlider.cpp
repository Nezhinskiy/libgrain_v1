//
//  GrSlider.cpp
//  GrLib
//
//  Created by Roald Christesen on 25.04.14.
//

#include "GrSlider.h"
#include "GrGraphicContext.h"
#include "GrLook.h"
#include "GrView.h"
#include "GrTextField.h"
#include "GrColorWell.h"
#include "GrGradient.h"



GrSlider::GrSlider(const GrRectd &rect, i32_t tag) noexcept : GrValueComponent(rect, tag) {

	mComponentType = GrComponentType::Slider;

	mHandleSize = 8;
	mTrackSize = 4;
	mCustomColor.set(-1);
}



GrSlider::~GrSlider() noexcept {
	
	delete mGradient;
}



GrSlider *GrSlider::add(GrView *view, const GrRectd &rect, i32_t tag) {
	
	return (GrSlider *)GrComponent::addComponentToView((GrComponent *)new GrSlider(rect, tag), view);
}



GrSlider *GrSlider::add(GrView *view, const GrRectd &rect, GrFix min, GrFix max, GrFix offset, GrFix defaultValue, GrFix step, GrFix bigStep, i32_t fractionalDigits, GrComponentAction action, i32_t tag, void *infoPtr) {

    auto slider = (GrSlider *)GrComponent::addComponentToView((GrComponent *)new GrSlider(rect, tag), view);
    if (slider != nullptr) {
        slider->setUp(min, max, offset, defaultValue, step, bigStep);
        slider->setAction(action, infoPtr);
        slider->setFractionalDigits(fractionalDigits);
    }
    
    return slider;
}



GrSlider *GrSlider::add(GrView *view, const GrRectd &rect, GrParamSetupData *setupData, i32_t tag, GrComponentAction action, void *infoPtr) {

    if (setupData) {
        return GrSlider::add(view, rect, setupData->mMin, setupData->mMax, setupData->mOffset, setupData->mDefault, setupData->mStep, setupData->mBigStep, setupData->mPrecision, action, tag, infoPtr);
    }
    
    return nullptr;
}




GrRGB GrSlider::color() const noexcept {
	
	GrRGB color;
	
	switch (mSliderType) {
		case SliderType::Normal:
			return mCustomColor;
		
		case SliderType::Kelvin:
			color.setKelvin(valueAsReal64());
			break;

		case SliderType::Hue:
			color.setHSV(valueAsReal64(), 1, 1);
			break;
	}
	
	return color;
}



bool GrSlider::hit(const GrEvent &event) noexcept {
	
	return boundsRect().hit(event.getMousePos());
}




void GrSlider::draw(const GrRectd &dirtyRect) noexcept {
	
	GrGraphicContext context(this);
	mLook->drawSlider(context, this);
}



void GrSlider::handleMouseDown(const GrEvent &event) noexcept {
	
	if (hit(event)) {
		
		GrValueComponent::handleMouseDown(event);
		
		mHandleHit = event.distanceFromMouse(mHandleRect.center()) < (mHandleSize / 2 + 2);
		
		if (event.isMouseDoubleClicked()) {
			if (mValue != mDefault) {
				mModifiedSinceMouseDown = true;
				setValue(mDefault);
				fireAction();
			}
			event.mousePressedFinished();
		}
		else if (mMousePrecisionMode) {
			mRememberedValue = mValue;
		}
		else if (!mHandleHit) {
			setValueByPos(event.getMouseDownPos());
			
			mRememberedValue = mValue;
			mHandleHit = true;
			mModifiedSinceMouseDown = mModifiedWhileMouseDrag = true;
		}
	}
}



void GrSlider::handleMouseDrag(const GrEvent &event) noexcept {
	
	r64_t delta = isHorizontal() ? event.getMouseDragDeltaX() : -event.getMouseDragDeltaY();
	if (mMousePrecisionMode)
		delta *= 0.1f;
		
	GrFix newValue = mRememberedValue;
	newValue += delta * pixelStep();
	newValue.clamp(mMin, mMax);
		
	if (newValue != mValue) {
		setValue(newValue);
		mModifiedWhileMouseDrag = true;
		fireAction();
	}
	
	if (mRememberedValue != mValue)
		mModifiedSinceMouseDown = true;
}



void GrSlider::setColorWell(GrColorWell *colorWell) noexcept {
	
	mColorWell = colorWell;
	if (colorWell) {
		colorWell->setColor(color());
	}
}



r64_t GrSlider::pixelStep() const noexcept {

	return (r32_t)((mMax.real64() - mMin.real64()) / (mRect.longSide() - mHandleSize));
}



void GrSlider::setKelvinSlider(i32_t k0, i32_t k1, i32_t kDefault, r32_t saturation, r32_t value) noexcept {
	
	mSliderType = SliderType::Kelvin;
	
	removeGradient();
	mGradient = new GrGradient();
	mGradient->buildKelvinGradient(k0, k1, saturation, value);
	setUpReal(k0, k1, 0, kDefault, 10, 100);
}



void GrSlider::setHueSlider(r32_t saturation, r32_t value) noexcept {
	
	mSliderType = SliderType::Hue;
	
	removeGradient();
	mGradient = new GrGradient();
	mGradient->buildHueGradient(saturation, value);
	setUpReal(0, 360, 0, 0, 1, 10);
}



bool GrSlider::setValueByPos(const GrVec2d &pos) noexcept {

	r32_t p = directionalPos(pos, isHorizontal());

    r64_t min = mMin.real64();
    r64_t max = mMax.real64();
    r64_t range = max - min;

	GrFix newValue;
	newValue.setReal64(min + (range * (p - mHandleSize / 2) / (length() - mHandleSize)));
	newValue.clamp(mMin, mMax);
	if (newValue == mValue)
		return false;

	setValue(newValue);
	fireAction();

	return true;
}





