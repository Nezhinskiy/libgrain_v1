//
//  GrAudioLocationControl.cpp
//  GrLib
//
//  Created by Roald Christesen on 30.03.15.
//

#include "GrAudioLocationControl.h"

#include "GrNSView.h"
#include "GrGraphicContext.h"
#include "GrLook.h"
#include "GrView.h"
#include "GrUtils.h"
#include "GrSlider.h"
#include "GrTextField.h"
#include "GrLine.h"
#include "GrRGB.h"
#include "GrHSV.h"



GrAudioLocationControl::GrAudioLocationControl(const GrRectd &rect) noexcept : GrComponent(rect) {

	mComponentType = GrComponentType::AudioLocationControl;
	mNSView = [[GrNSView alloc] initForUI:this rect:rect];
	
	setAudioLocation(GrVec2d());
}



GrAudioLocationControl::~GrAudioLocationControl() noexcept {

}



GrAudioLocationControl *GrAudioLocationControl::add(GrView *view, const GrRectd &rect) {
	
	return (GrAudioLocationControl *)GrComponent::addComponentToView((GrComponent *)new GrAudioLocationControl(rect), view);
}



GrRGB GrAudioLocationControl::color() const noexcept {
	
	return audioLocationColor(_mAudioLoc, 0.8f);
}



bool GrAudioLocationControl::setEnabled(bool enabled) noexcept {
	
	bool result = GrComponent::setEnabled(enabled);
	
	if (mAngleTextField)
		mAngleTextField->setEnabled(enabled);
	if (mDistanceTextField)
		mDistanceTextField->setEnabled(enabled);
			
	if (mAngleSlider)
		mAngleSlider->setEnabled(enabled);
	if (mDistanceSlider)
		mDistanceSlider->setEnabled(enabled);
					
	return result;
}



void GrAudioLocationControl::setContinuousUpdate(bool continuousUpdate) noexcept {
	
	GrComponent::setContinuousUpdate(continuousUpdate);
	
	if (mAngleSlider)
		mAngleSlider->setContinuousUpdate(continuousUpdate);
	if (mDistanceSlider)
		mDistanceSlider->setContinuousUpdate(continuousUpdate);
}



void GrAudioLocationControl::updateRepresentations() noexcept {
	
	if (mAngleTextField)
		mAngleTextField->setValue(mAudioAngle);
		
	if (mDistanceTextField)
		mDistanceTextField->setValue(mAudioDistance);
			
	if (mAngleSlider)
		mAngleSlider->setValue(mAudioAngle);
				
	if (mDistanceSlider)
		mDistanceSlider->setValue(mAudioDistance);
}



void GrAudioLocationControl::setByComponent(GrComponent *component) noexcept {
	
	if (component->componentType() == GrComponentType::Slider) {
		
		GrSlider *slider = (GrSlider *)component;

		GrFix value = slider->value();
		
		if (slider == mAngleSlider && value != mAudioAngle) {
			setAudioAngle(value);
			if (mAngleTextField)
				mAngleTextField->setValue(value);
		}
		else if (slider == mDistanceSlider && value != mAudioDistance) {
			setAudioDistance(value);
			if (mDistanceTextField)
				mDistanceTextField->setValue(value);
		}
	}
	else if (component->componentType() == GrComponentType::TextField) {
		GrTextField *textField = (GrTextField *)component;
		GrFix value = textField->value();
		
		if (textField == mAngleTextField && value != mAudioAngle) {
			setAudioAngle(value);
			if (mAngleSlider)
				mAngleSlider->setValue(value);
		}
		else if (textField == mDistanceTextField && value != mAudioDistance) {
			setAudioDistance(value);
			if (mDistanceSlider)
				mDistanceSlider->setValue(value);
		}
	}
	
	_checkModified();
	needsDisplay();
	fireAction();
}



void GrAudioLocationControl::draw(const GrRectd &dirtyRect) noexcept {
	
	GrGraphicContext context(this);

	_updateDimensions();
	mLook->drawAudioLocationControl(context, this);
}



void GrAudioLocationControl::handleMouseDown(const GrEvent &event) noexcept {
	
	GrVec2d mouseDownPos = event.getMouseDownPos();
	if (mouseDownPos.distance(_mCenter) < mRadius) {
		
		GrVec2d p = audioPosToView(_mAudioPos);
		if (p.distance(mouseDownPos) < 8.0) {
			_mRememberedAudioPos = _mAudioPos;
		}
		else {
			_mousePointerAction(event);
		}
	}
	else {
		event.mousePressedFinished();
	}
}



void GrAudioLocationControl::handleMouseDrag(const GrEvent &event) noexcept {

	_mousePointerAction(event);
}



void GrAudioLocationControl::handleMouseUp(const GrEvent &event) noexcept {

	_mousePointerAction(event);
}



void GrAudioLocationControl::setAngleTextField(GrTextField *textField) noexcept {

	mAngleTextField = textField;

	if (textField) {
		textField->setReceiverComponent(this);
		textField->setValueRangeInt32(-180, 180);
		textField->setValue(mAudioAngle);
		textField->setStepReal64(1, 10);
		textField->setStepFlipMode(true);
	}
}



void GrAudioLocationControl::setDistanceTextField(GrTextField *textField) noexcept {

	mDistanceTextField = textField;

	if (textField) {
		textField->setReceiverComponent(this);
		textField->setValueRangeInt32(0, 100);
		textField->setValue(mAudioDistance);
		textField->setStepReal64(1, 10);
	}
}



void GrAudioLocationControl::setAngleSlider(GrSlider *slider) noexcept {
	
	mAngleSlider = slider;

	if (slider) {
		
		slider->setReceiverComponent(this);
		slider->setUpReal(-180, 180, 0, 0, 1, 10);
		slider->setContinuousUpdate(isContinuousUpdate());
		slider->setValue(mAudioAngle);
	}
}



void GrAudioLocationControl::setDistanceSlider(GrSlider *slider) noexcept {

	mDistanceSlider = slider;
	
	if (slider) {
		
		slider->setReceiverComponent(this);
		slider->setUpReal(0, 1, 0, 0, 0.01, 0.1);
		slider->setContinuousUpdate(isContinuousUpdate());
		slider->setValue(mAudioDistance);
	}
}



void GrAudioLocationControl::_checkModified() noexcept {

	if (_mAudioPos != _mRememberedAudioPos) {
		mModifiedSinceMouseDown = true;
		mModifiedWhileMouseDrag = true;
	}
}



void GrAudioLocationControl::_updateDimensions() noexcept {
	
	GrRectd contentRect = this->contentRect();
	_mCenter = contentRect.center();
	mRadius = contentRect.shortSide() / 2 - 6;
}



void GrAudioLocationControl::_updatePos() noexcept {

	_mAudioLoc.mX = mAudioAngle.real32();
	_mAudioLoc.mY = mAudioDistance.real32();
	_mAudioPos = _mAudioLoc.locToPos();
}



GrVec2d GrAudioLocationControl::audioPosToView(const GrVec2d &audioPos) const noexcept {

	return GrVec2d(audioPos.mX * mRadius + _mCenter.mX, _mCenter.mY - audioPos.mY * mRadius);
}



GrVec2d GrAudioLocationControl::audioPosFromView(const GrVec2d &viewPos) const noexcept {
	
	if (mRadius < FLT_EPSILON)
		return GrVec2d();

	GrVec2d audioPos((viewPos.mX - _mCenter.mX) / mRadius, (_mCenter.mY - viewPos.mY) / mRadius);
	audioPos.truncate(1);
	return audioPos;
}



void GrAudioLocationControl::_mousePointerAction(const GrEvent &event) noexcept {

	GrVec2d newAudioPos = _mAudioPos;
	GrVec2d mouseDownPos = event.getMouseDownPos();
	
	if (event.isMouseDown()) {
		newAudioPos = audioPosFromView(mouseDownPos);
		_mRememberedAudioPos = newAudioPos;
	}
	else {
		GrVec2d delta = event.getMouseDragDelta();
		if (mMousePrecisionMode)
			delta *= 0.1f;
		GrVec2d p = audioPosToView(_mRememberedAudioPos);
		p += delta;
		newAudioPos = audioPosFromView(p);
	}

	if (newAudioPos.distance(_mAudioPos) > 0.001f) {
		setAudioPos(newAudioPos);
		if (event.isMouseDown())
			_mRememberedAudioPos = newAudioPos;
		mModifiedSinceMouseDown = mModifiedWhileMouseDrag = true;
		
		fireAction();
	}
}



void GrAudioLocationControl::setAudioPos(const GrVec2d &audioPos) noexcept {
	
	setAudioLocation(audioPos.posToLoc());
}



void GrAudioLocationControl::setAudioLocation(const GrVec2d &location) noexcept {
	
	setAudioLocation(GrFix(location.mX), GrFix(location.mY));
}



void GrAudioLocationControl::setAudioLocation(const GrFixVec2 &location) noexcept {
	
	setAudioLocation(location.mX, location.mY);
}



void GrAudioLocationControl::setAudioAngle(const GrFix &angle) noexcept {
	
	setAudioLocation(angle, mAudioDistance);
}



void GrAudioLocationControl::setAudioDistance(const GrFix &distance) noexcept {

	setAudioLocation(mAudioAngle, distance);
}



void GrAudioLocationControl::setAudioLocation(const GrFix &angle, const GrFix &distance) noexcept {
	
	mAudioAngle = angle;
	mAudioDistance = distance;
	_updatePos();

	needsDisplay();
	updateRepresentations();
}



GrRGB GrAudioLocationControl::audioLocationColor(const GrVec2d &location, r32_t value) const noexcept {
	
	GrRGB rgb;
    // Todo: Implement!
	return rgb;
}


