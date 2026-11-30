//
//  GrValueComponent.cpp
//  GrLib
//
//  Created by Roald Christesen on 17.11.15.
//

#include "GrValueComponent.h"
#include "GrNSView.h"
#include "GrTextField.h"
#include "GrSlider.h"
#include "GrKnob.h"
#include "GrGradient.h"
#include "GrFix.h"



GrValueComponent::GrValueComponent(const GrRectd &rect, i32_t tag) noexcept : GrComponent(rect, tag) {

	mNSView = [[GrNSView alloc] initForUI:this rect:rect];
	
	mValue = 0;
	mMin = 0;
	mMax = 100;
	mOffset = 0;
	mDefault = 0;
	mStep = 1;
	mBigStep = 10;
}



GrValueComponent::~GrValueComponent() noexcept {
}



void GrValueComponent::setUp(GrFix min, GrFix max, GrFix offset, GrFix defaultValue, GrFix step, GrFix bigStep) noexcept {

	if (min > max) {
		GrFix temp = min;
		min = max;
		max = temp;
	}

	defaultValue.clamp(min, max);
	offset.clamp(min, max);
	
	mValue = defaultValue;
	mMin = min;
	mMax = max;
	mOffset = offset;
	mDefault = defaultValue;
	mStep = step;
	mBigStep = bigStep;
	
	if (mTextField) {
		mTextField->setVariable(&mValue, GrDataType::Fix);
		mTextField->setValueRange(min, max);
		mTextField->setStep(step, bigStep);
		mTextField->setValue(mValue);
	}
	
	needsDisplay();
}



void GrValueComponent::setUpInt(i32_t min, i32_t max, i32_t offset, i32_t def, i32_t step, i32_t bigStep) noexcept {
	
	setUp(GrFix(min), GrFix(max), GrFix(offset), GrFix(def), GrFix(step), GrFix(bigStep));
}



void GrValueComponent::setUpReal(r64_t min, r64_t max, r64_t offset, r64_t def, r64_t step, r64_t bigStep) noexcept {
	
	setUp(GrFix(min), GrFix(max), GrFix(offset), GrFix(def), GrFix(step), GrFix(bigStep));
}



void GrValueComponent::setFractionalDigits(i32_t fractionalDigits) noexcept {

	mFractionalDigits = GR_IN_RANGE(fractionalDigits, 0, GR_FIX_DECIMAL_PRECISION);
}



void GrValueComponent::setTextField(GrTextField *textField) noexcept {

	if (textField != mTextField) {
		mTextField = textField;

		if (mTextField) {
			mTextField->setVariable(&mValue, GrDataType::Fix);
			mTextField->setValueRange(mMin, mMax);
			mTextField->setStep(mStep, mBigStep);
			mTextField->setValue(mValue);
			mTextField->setFractionalDigits(mFractionalDigits);
			mTextField->setTextAlignment(GrAlignment::Right);
			mTextField->setReceiverComponent(this);
			updateRepresentations();
		}
	}
}



void GrValueComponent::setByComponent(GrComponent *component) noexcept {

	if (component) {
		setValue(component->value());
		fireAction();
	}
}



void GrValueComponent::removeGradient() noexcept {

	if (mGradient) {
		delete mGradient;
		mGradient = nullptr;
	}
}



