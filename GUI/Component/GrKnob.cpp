//
//  GrKnob.cpp
//  GrLib
//
//  Created by Roald Christesen on 26.04.14.
//

#include "GrKnob.h"
#include "GrGraphicContext.h"
#include "GrLook.h"
#include "GrView.h"



GrKnob::GrKnob(const GrRectd &rect, i32_t tag) noexcept : GrValueComponent(rect, tag) {
	
	mComponentType = GrComponentType::Knob;

	mDisplaysValue = true;
	mTextYOffset = -1;
	mFillBGFlag = false;
		
	geometryChanged();
}



GrKnob::~GrKnob() noexcept {
	
}



GrKnob *GrKnob::add(GrView *view, const GrRectd &rect, i32_t tag) {
	
	return (GrKnob *)GrComponent::addComponentToView((GrComponent *)new GrKnob(rect, tag), view);
}



GrKnob *GrKnob::add(GrView *view, const GrRectd &rect, GrFix min, GrFix max, GrFix offset, GrFix defaultValue, GrFix step, GrFix bigStep, i32_t fractionalDigits, GrComponentAction action, i32_t tag, void *infoPtr) {

	GrKnob *knob = nullptr;
	if (view) {
		knob = new GrKnob(rect, tag);
		if (knob) {
			knob->setUp(min, max, offset, defaultValue, step, bigStep);
			if (fractionalDigits < 0) {
				knob->disableValueDisplay();
			}
			knob->setFractionalDigits(fractionalDigits);
			knob->setDisplayPrecision(fractionalDigits);
			knob->setAction(action, infoPtr);
			view->addComponent(knob);
		}
	}

	return knob;
}



GrKnob *GrKnob::add(GrView *view, const GrRectd &rect, GrParamSetupData *setupData, i32_t tag, GrComponentAction action, void *infoPtr) {

    if (setupData) {
        return GrKnob::add(view, rect, setupData->mMin, setupData->mMax, setupData->mOffset, setupData->mDefault, setupData->mStep, setupData->mBigStep, setupData->mPrecision, action, tag, infoPtr);
    }
    return nullptr;
}



void GrKnob::draw(const GrRectd &dirtyRect) noexcept {

	GrGraphicContext context(this);
	mLook->drawKnob(context, this);
}



void GrKnob::handleMouseDown(const GrEvent &event) noexcept {
	
	if (!hit(event)) {
		event.mousePressedFinished();
	}
	else {

		if (event.isMouseDoubleClicked()) {
			if (mValue != mDefault) {
				mModifiedSinceMouseDown = true;
				setValue(mDefault);
				fireAction();
			}
			event.mousePressedFinished();
		}
		else {
			mRememberedValue = mValue;
			
			if (mMousePrecisionMode) {
				
			}
			else {
				if (setValueByPos(event.getMouseDownPos())) {
					mModifiedSinceMouseDown = true;
					fireAction();
				}
			}
		}
	}
}



void GrKnob::handleMouseDrag(const GrEvent &event) noexcept {
	
	if (mMousePrecisionMode) {
		
		r64_t range = mMax.real64() - mMin.real64();
		
		GrFix newValue = mRememberedValue;
		newValue -= range * event.getMouseDragDeltaY() / 500;
		if (setValue(newValue))
			mModifiedSinceMouseDown = mModifiedWhileMouseDrag = true;
			fireAction();
	}
	else {
		if (setValueByPos(event.getMousePos())) {
			mModifiedSinceMouseDown = mModifiedWhileMouseDrag = true;
			fireAction();
		}
	}
}



bool GrKnob::hit(const GrEvent &event) noexcept {
	
	GrVec2d center = this->center();
	mMousePrecisionMode = false;

	r32_t distance = event.getMouseDownPos().distance(center);
	if (distance < mKnobRect.radius()) {
		mMousePrecisionMode = true;
		return true;
	}
	
	return distance < (mTrackRect.radius() + 4);
}



void GrKnob::geometryChanged() noexcept {
	
	GrRectd contentRect = this->contentRect();
	mTrackRect = contentRect.centeredSquare();
	mKnobRect = mTrackRect;
	mKnobRect.inset(mTrackSize + mTrackSpacing);
}



bool GrKnob::setValueByPos(const GrVec2d &pos) noexcept {

	r64_t min = mMin.real64();
	r64_t max = mMax.real64();
	r64_t range = max - min;
	
	r32_t angle = angleAtPos(pos, center());
	GrFix newValue(min + (angle - mTrackAngleOffset) / (mTrackAngleSpan) * range);
	newValue.setPrecision(mFractionalDigits);
	return setValue(newValue);
}











