//
//  GrColorWheel.cpp
//  GrLib
//
//  Created by Roald Christesen on 11.12.15.
//

#include "GrColorWheel.h"
#include "GrGraphicContext.h"
#include "GrLook.h"
#include "GrNSView.h"
#include "GrUtils.h"
#include "GrLine.h"
#include "GrTextField.h"
#include "GrSlider.h"
#include "GrColorWell.h"
#include "GrLabel.h"



GrColorWheel::GrColorWheel(const GrRectd &rect) noexcept : GrComponent(rect) {

	mComponentType = GrComponentType::ColorWheel;
	mNSView = [[GrNSView alloc] initForUI:this rect:rect];
	
	mColor.zero();
	mDefaultColor.zero();
	
	mMouseMode = GrColorWheel::MOUSE_MODE_NONE;
	
	_updateDimensions();
}



GrColorWheel::~GrColorWheel() noexcept {
	
}



GrColorWheel *GrColorWheel::add(GrView *view, const GrRectd &rect) {
	
	return (GrColorWheel *)GrComponent::addComponentToView((GrComponent *)new GrColorWheel(rect), view);
}



GrVec2f GrColorWheel::colorPos() const noexcept {

	GrVec2f pos(0, -mColor.yReal32() * (mInnerRadius - mInnerSpacing));
	pos.rotate(mColor.xReal32() * 360);
	pos += mCenter;
	return pos;
}



r32_t GrColorWheel::hueAngle(const GrVec2f &pos) const noexcept {
	
	return (r32_t)(atan2(pos.mX - mCenter.mX, mCenter.mY - pos.mY) * 180.0 / M_PI + 180.0);
}



r32_t GrColorWheel::valueAngle(const GrVec2f &pos) const noexcept {
	
	return (r32_t)(atan2(pos.mX - mCenter.mX, mCenter.mY - pos.mY) * 180.0 / M_PI + 180.0);
}



r32_t GrColorWheel::distance(const GrVec2f &pos) const noexcept {
	
	GrVec2f v = pos - mCenter;
	return (r32_t)(std::sqrt(v.mX * v.mX + v.mY * v.mY) / (mInnerRadius - mInnerSpacing));
}



bool GrColorWheel::setEnabled(bool enabled) noexcept {
	
	bool result = GrComponent::setEnabled(enabled);

	if (result) {

		if (mColorWell)
			mColorWell->setEnabled(enabled);
		
		if (mHueTextField)
			mHueTextField->setEnabled(enabled);
		if (mSaturationTextField)
			mSaturationTextField->setEnabled(enabled);
		if (mValueTextField)
			mValueTextField->setEnabled(enabled);

		if (mHueSlider)
			mHueSlider->setEnabled(enabled);
		if (mSaturationSlider)
			mSaturationSlider->setEnabled(enabled);
		if (mValueSlider)
			mValueSlider->setEnabled(enabled);
	}
	
	if (mLabel)
		mLabel->setEnabled(enabled);
		
	return result;
}



void GrColorWheel::setColorPos(const GrVec2f &pos) noexcept {
	
	r32_t angle = hueAngle(pos) - 180;
	r32_t h = angle / 360;
	if (h < 0)
		h += 1;
	else if (h > 1)
		h -= 1;
	mColor.mX = h;
			
	r32_t s = distance(pos);
	if (s > 1)
		s = 1;
	mColor.mY =s;
}



void GrColorWheel::setHueTextField(GrTextField *textField) noexcept {

	mHueTextField = textField;
	if (textField) {
		textField->setReceiverComponent(this);
		textField->setValueRangeInt32(0, 360);
		textField->setValue(mColor.mX);
		textField->setStepFlipMode(true);
		textField->setTag(CONTROL_TAG_HUE_TEXTFIELD);
	}
}



void GrColorWheel::setSaturationTextField(GrTextField *textField) noexcept {
	
	mSaturationTextField = textField;
	if (textField) {
		textField->setReceiverComponent(this);
		textField->setValueRangeInt32(0, 100);
		textField->setValue(mColor.mY);
		textField->setTag(CONTROL_TAG_SATURATION_TEXTFIELD);
	}
}



void GrColorWheel::setValueTextField(GrTextField *textField) noexcept {

	mValueTextField = textField;
	if (textField) {
		textField->setReceiverComponent(this);
		textField->setValueRangeInt32(0, 100);
		textField->setValue(mColor.mZ);
		textField->setTag(CONTROL_TAG_VALUE_TEXTFIELD);
	}
}



void GrColorWheel::setHueSlider(GrSlider *slider) noexcept {

	mHueSlider= slider;
	if (slider) {
		slider->setReceiverComponent(this);
		slider->setValue(mColor.mX);
		slider->setTag(CONTROL_TAG_HUE_SLIDER);
	}
}



void GrColorWheel::setSaturationSlider(GrSlider *slider) noexcept {

	mSaturationSlider = slider;
	if (slider) {
		slider->setReceiverComponent(this);
		slider->setValue(mColor.mY);
		slider->setTag(CONTROL_TAG_SATURATION_SLIDER);
	}
}



void GrColorWheel::setValueSlider(GrSlider *slider) noexcept {

	mValueSlider = slider;
	if (slider) {
		slider->setReceiverComponent(this);
		slider->setValue(mColor.mZ);
		slider->setTag(CONTROL_TAG_VALUE_SLIDER);
	}
}




void GrColorWheel::setColorWell(GrColorWell *colorWell) noexcept {

	mColorWell = colorWell;
	if (colorWell) {
		GrHSV hsv;
		mColor.hsv(hsv);
		colorWell->setHSVColor(hsv);
		colorWell->setReceiverComponent(this);
	}
}



void GrColorWheel::draw(const GrRectd &dirtyRect) noexcept {

	GrGraphicContext gc(this);

	
	_updateDimensions();

	mLook->drawColorWheel(gc, this);

	drawCrossLine(gc, dirtyRect);

	GrRGB handleColor = uiHandleColor();


	// Circle at hue on the ring

	if (mEnabled && mColor.yReal32() > 0.01f) {

		GrVec2f pos(0, -0.5f * (mHueOuterRadius + mHueInnerRadius));
		pos.rotate(mColor.xReal32() * 360);
		pos += mCenter;
        gc.setFillColor(1, 1, 1, 0.7f);
        gc.fillCircle(pos, 0.3f * (mHueOuterRadius - mHueInnerRadius));
	}
	

	// Hue/saturation point
	
	if (mMouseMode == GrColorWheel::MOUSE_MODE_HUE_SATURATION) {

		// Draw old position during mouse drag
		
        gc.setFillColor(handleColor, 0.25f);
        gc.fillCircle(mRememberedColorPos, 3);
	}
	
	GrVec2f colorPos = this->colorPos();
    gc.setFillColor(handleColor, mEnabled ? 1.0 : mLook->getAlpha());
    gc.fillCircle(colorPos, 3);
}



void GrColorWheel::drawHueRing(GrGraphicContext &gc, const GrRectd &dirtyRect) noexcept {

    gc.fillColorWheel(mCenter, mHueInnerRadius, mHueOuterRadius);
}



void GrColorWheel::drawCrossLine(GrGraphicContext &gc, const GrRectd &dirtyRect) noexcept {

    gc.disableAliasing();

    gc.setStrokeColor(uiColor(Gr::UI_COLOR_LINE + (!mEnabled)));

	r32_t length = mInnerRadius * 2 - 4;

	GrLined hLine(mCenter, length, 0);
    gc.strokeLine(hLine);
	
	GrLined vLine(mCenter, length, 90);
    gc.strokeLine(vLine);

    gc.enableAliasing();
}



void GrColorWheel::handleMouseDown(const GrEvent &event) noexcept {

	mMouseDownColor = mCurrentColor = mColor;
	
	mMouseMode = GrColorWheel::MOUSE_MODE_NONE;
	
	GrVec2d v = event.getMouseDownPos();
	v -= mCenter;
	r32_t distance = v.length();
	if (distance < mInnerRadius) {
		mMouseMode = GrColorWheel::MOUSE_MODE_HUE_SATURATION;
	}
	else if (distance < mTrackOuterRadius + 2 && distance > mTrackInnerRadius - 2) {
		mMouseMode = GrColorWheel::MOUSE_MODE_VALUE;
	}
	else
		return;
		
	mRememberedColorPos = colorPos();
	
	if (_mousePointerAction(event))
		_checkModified();
}



void GrColorWheel::handleMouseDrag(const GrEvent &event) noexcept {
	if (_mousePointerAction(event))
		_checkModified();
}



void GrColorWheel::handleMouseUp(const GrEvent &event) noexcept {

	if (_mousePointerAction(event))
		mMouseMode = GrColorWheel::MOUSE_MODE_NONE;

	needsDisplay();
}



void GrColorWheel::handleScrollWheel(const GrEvent &event) noexcept {

    r64_t h = mColor.xReal64();
    r64_t s = mColor.yReal64();
	
    r64_t newH = h - event.getDeltaX() / 400;
	if (newH < 0.0)
		newH += 1.0;
	else if (newH > 1.0)
		newH -= 1.0;

    r64_t newS = s + event.getDeltaY() / 200;
	if (newS < 0.0)
		newS = 0.0;
	if (newS > 1.0)
		newS = 1.0;
	
	if (newH != h || newS != s) {
		mColor.mX = h;
		mColor.mY = s;
		fireAction();
		needsDisplay();
	}
}



void GrColorWheel::handleMagnification(const GrEvent &event) noexcept {
	if (mEnabled) {
        r64_t v = mColor.zReal64();
        r64_t newV = v + (event.getValue() - 1) / 10;
		if (newV != v) {
			mColor.mZ = v;
			fireAction();
			needsDisplay();
		}
	}
}



void GrColorWheel::handleRotation(const GrEvent &event) noexcept {
}



void GrColorWheel::setByComponent(GrComponent *component) noexcept {

	if (component) {

		GrFixVec3 newColor = mColor;
		GrFix value;

		if (component->componentType() == GrComponentType::TextField) {
			GrTextField *textField = (GrTextField *)component;
			value = textField->value();
		}
		else if (component->componentType() == GrComponentType::Slider) {
			GrSlider *slider = (GrSlider *)component;
			value = slider->value();
		}
		else if (component->componentType() == GrComponentType::ColorWell) {
			GrColorWell *colorWell = (GrColorWell *)component;
			GrHSV hsv = colorWell->hsvColor();
			newColor.setHSV(hsv);
		}

		switch (component->tag()) {
			case CONTROL_TAG_HUE_TEXTFIELD: newColor.mX = value / 360; break;
			case CONTROL_TAG_HUE_SLIDER: newColor.mX = value; break;
			case CONTROL_TAG_SATURATION_TEXTFIELD: newColor.mY = value / 100; break;
			case CONTROL_TAG_SATURATION_SLIDER: newColor.mY = value; break;
			case CONTROL_TAG_VALUE_TEXTFIELD: newColor.mZ = value / 100; break;
			case CONTROL_TAG_VALUE_SLIDER: newColor.mZ = value; break;
		}

		if (newColor != mColor) {
			mColor = newColor;
			needsDisplay();
			updateRepresentations();
			fireAction();
		}
	}
}


bool GrColorWheel::_mousePointerAction(const GrEvent &event) noexcept {

	switch (mMouseMode) {
		case GrColorWheel::MOUSE_MODE_NONE:
			return false;

		case GrColorWheel::MOUSE_MODE_HUE_SATURATION:
			{
				GrVec2f pos;
				pos.mX = mRememberedColorPos.mX + event.getMouseDragDeltaX() / 5;
				pos.mY = mRememberedColorPos.mY + event.getMouseDragDeltaY() / 5;
				setColorPos(pos);
			}
			break;
			
		case GrColorWheel::MOUSE_MODE_VALUE:
			{
				r32_t newAngle = valueAngle(event.getMousePos());
				mColor.mZ = Gr::clampReal32((newAngle - mValueSliderOffsetAngle) / (360.0f - mValueSliderOffsetAngle * 2));
			}
			break;
	}

	return true;
}



void GrColorWheel::_checkModified() noexcept {

	bool modified = false;
	
	if (mMouseDownColor != mColor) {
		mModifiedSinceMouseDown = true;
	}
	
	if (mCurrentColor != mColor) {
		mModifiedWhileMouseDrag = true;
		modified = true;
	}
	
	mCurrentColor = mColor;
	
	if (modified) {
		needsDisplay();
		updateRepresentations();
		fireAction();
	}
}



void GrColorWheel::_updateDimensions() noexcept {

	GrRectd boundsRect = this->boundsRect();
	GrRectd contentRect = this->contentRect();
	GrRectd rect = contentRect.centeredSquare();
		
	mCenter = boundsRect.center();
	mTrackOuterRadius = rect.shortSide() / 2;
	mTrackInnerRadius = mTrackOuterRadius - mTrackSize;
	mHueOuterRadius = mTrackInnerRadius - mSpacerSize;
	mHueInnerRadius = mHueOuterRadius - mHueSize;
	mInnerRadius = mHueInnerRadius - mSpacerSize;
	mTrackRect.set(mCenter, mTrackOuterRadius);
	mHueRect.set(mCenter, mHueOuterRadius);
	mInnerRect.set(mCenter, mInnerRadius);
}



void GrColorWheel::updateRepresentations() noexcept {
	
	GrHSV hsv;
	mColor.hsv(hsv);

	GrFix value;

	if (mColorWell) {
		mColorWell->setHSVColor(hsv);
	}

	if (mHueTextField) {
		value = mColor.mX;
		value *= 360;
		mHueTextField->setValue(value);
	}

	if (mSaturationTextField) {
		value = mColor.mY;
		value *= 100;
		mSaturationTextField->setValue(value);
	}
	
	if (mValueTextField) {
		value = mColor.mZ;
		value *= 100;
		mValueTextField->setValue(value);
	}

	
	if (mHueSlider)
		mHueSlider->setValue(mColor.mX);

	if (mSaturationSlider)
		mSaturationSlider->setValue(mColor.mY);
	
	if (mValueSlider)
		mValueSlider->setValue(mColor.mZ);
}

