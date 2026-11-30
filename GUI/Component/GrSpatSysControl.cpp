//
//  GrSpatSysControl.cpp
//  GrLib
//
//  Created by Roald Christesen on 02.09.2023.
//

#include "GrSpatSysControl.h"
#include "GrGraphicContext.h"
#include "GrLook.h"
#include "GrView.h"



GrSpatSysControl::GrSpatSysControl(const GrRectd &rect, i32_t tag) noexcept : GrValueComponent(rect, tag) {
	
	mComponentType = GrComponentType::GrSpatSysControl;

	mDisplaysValue = false;
	mTextYOffset = -1;
	mFillBGFlag = false;
    mHandleSize = 2;
		
	geometryChanged();
}



GrSpatSysControl::~GrSpatSysControl() noexcept {
	
}



GrSpatSysControl *GrSpatSysControl::add(GrView *view, const GrRectd &rect, i32_t tag) {
	
	return (GrSpatSysControl *)GrComponent::addComponentToView((GrComponent *)new GrSpatSysControl(rect, tag), view);
}




GrSpatSysControl *GrSpatSysControl::add(GrView *view, const GrRectd &rect, GrFix min, GrFix max, GrFix offset, GrFix defaultValue, GrFix step, GrFix bigStep, i32_t fractionalDigits, GrComponentAction action, i32_t tag, void *infoPtr) {

    GrSpatSysControl *ssc = nullptr;
    if (view) {
        ssc = new GrSpatSysControl(rect, tag);
        if (ssc) {
            ssc->setUp(min, max, offset, defaultValue, step, bigStep);
            if (fractionalDigits < 0) {
                ssc->disableValueDisplay();
            }
            ssc->setFractionalDigits(fractionalDigits);
            ssc->setDisplayPrecision(fractionalDigits);
            ssc->setAction(action, infoPtr);
            view->addComponent(ssc);
        }
    }

    return ssc;
}



GrSpatSysControl *GrSpatSysControl::add(GrView *view, const GrRectd &rect, GrParamSetupData *setupData, i32_t tag, GrComponentAction action, void *infoPtr) {

    return GrSpatSysControl::add(view, rect, setupData->mMin, setupData->mMax, setupData->mOffset, setupData->mDefault, setupData->mStep, setupData->mBigStep, setupData->mPrecision, action, tag, infoPtr);
}




void GrSpatSysControl::draw(const GrRectd &dirtyRect) noexcept {

	GrGraphicContext context(this);
	mLook->drawSpatSysControl(context, this);
}



void GrSpatSysControl::handleMouseDown(const GrEvent &event) noexcept {
	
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



void GrSpatSysControl::handleMouseDrag(const GrEvent &event) noexcept {
	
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
    
    printf("%f\n", mValue.real64());
}



bool GrSpatSysControl::hit(const GrEvent &event) noexcept {
    
    GrVec2d center = this->center();
    mMousePrecisionMode = false;
    
    r32_t distance = event.getMouseDownPos().distance(center);
    if (distance < mActiveRect.radius()) {
        mMousePrecisionMode = true;
        return true;
    }
    
    return false;
}



void GrSpatSysControl::geometryChanged() noexcept {
	
	GrRectd contentRect = this->contentRect();
    mActiveRect = contentRect.centeredSquare();
}



bool GrSpatSysControl::setValueByPos(const GrVec2d &pos) noexcept {

	r64_t min = mMin.real64();
	r64_t max = mMax.real64();
	r64_t range = max - min;
	
	r32_t v = angleAtPos(pos, center());
    GrFix newValue(min + pos.distance(center()) / mActiveRect.radius() / 5.0 * range);
	newValue.setPrecision(mFractionalDigits);
	return setValue(newValue);
}











