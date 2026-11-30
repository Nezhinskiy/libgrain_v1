//
//  GrCheckBox.cpp
//  GrLib
//
//  Created by Roald Christesen on 02.05.15.
//

#include "GrCheckBox.h"
#include "GrView.h"
#include "GrLook.h"



GrCheckBox::GrCheckBox(const GrRectd &rect, const char *text, i32_t tag) noexcept : GrButton(rect, text, tag) {
	
	mComponentType = GrComponentType::CheckBox;
	mToggleMode = true;
	
	mRadius = 2;

	mCheckSize = 12;
	mRadioGroup = 0;
	mRadioValue = 0;
	mDrawAsButton = false;

	mTextAlignment = GrAlignment::Left;
	mTextYOffset = -1;

	setText(text);
}



i32_t GrCheckBox::selectedRadioValue() const noexcept {

	GrView *parentView = (GrView *)parent();
	
	if (parentView) {
	
        GrRefListIterator iter(parentView->getComponentsPtr());

		while (auto component = (GrComponent *)iter.next()) {
			if (component->isCheckBox()) {
				GrCheckBox *checkBox = (GrCheckBox *)component;
                if (checkBox->radioGroup() == mRadioGroup && checkBox->isSelected()) {
                    return checkBox->radioValue();
                }
			}
		}
	}
	
	return -1;
}



GrCheckBox *GrCheckBox::add(GrView *view, const GrRectd &rect, i32_t tag) {
	
	return add(view, rect, "", 0, 0, tag);
}



GrCheckBox *GrCheckBox::add(GrView *view, const GrRectd &rect, const char *text, i32_t tag) {
	
	return add(view, rect, text, 0, 0, tag);
}



GrCheckBox *GrCheckBox::add(GrView *view, const GrRectd &rect, const char *text, i32_t radioGroup, i32_t radioValue, i32_t tag) {
	
	auto checkBox = (GrCheckBox *)GrComponent::addComponentToView((GrComponent *)new GrCheckBox(rect, text, tag), view);
	if (checkBox != nullptr) {
		checkBox->setRadioGroup(radioGroup);
		checkBox->setRadioValue(radioValue);
	}

	return checkBox;
}



void GrCheckBox::draw(const GrRectd &dirtyRect) noexcept {
	
	GrGraphicContext context(this);
	mLook->drawCheckBox(context, this);
}

