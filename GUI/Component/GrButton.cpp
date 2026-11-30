//
//  GrButton.cpp
//  GrLib
//
//  Created by Roald Christesen on 02.05.15.
//

#include "GrButton.h"
#include "GrGraphicContext.h"
#include "GrLook.h"
#include "GrView.h"



GrButton::GrButton(const GrRectd &rect, const char *text, i32_t tag) noexcept : GrComponent(rect, tag) {

	mComponentType = GrComponentType::Button;
	mNSView = [[GrNSView alloc] initForUI:this rect:rect];

	mRadius = GrApp::defaultCornerRadius();
	mPadding.set(6);
	mTextYOffset = -1;
	
	mRadioGroup = 0;
	mRadioValue = 0;
	mDrawAsButton = true;
	
	setText(text);
}



GrButton *GrButton::add(GrView *view, const GrRectd &rect, const char *text, i32_t tag) {

	return (GrButton *)GrComponent::addComponentToView((GrComponent *)new GrButton(rect, text, tag), view);
}



GrButton *GrButton::addSmall(GrView *view, const GrRectd &rect, const char *text, i32_t tag) {

	GrButton *button = add(view, rect, text, tag);
	if (button) {
		button->setFont(GrApp::smallUiFont());
	}

	return button;
}



void GrButton::draw(const GrRectd &dirtyRect) noexcept {

	GrGraphicContext context(this);
	mLook->drawButton(context, this);
}



void GrButton::setSelected(bool selected) noexcept {
	
	if (mRadioGroup > 0) {
		if (selected && mParent)
			mParent->deselectRadioGroup(mRadioGroup);
	}
	mSelected = selected;
	needsDisplay();
}



void GrButton::handleMouseDown(const GrEvent &event) noexcept {
	
	if (hit(event)) {
		
		highlight();
		
		if (!isDelayed()) {
			if (mRadioGroup > 0) {
				if (!mSelected) {
					select();
					forcedDisplay();
					fireAction();
				}
			}
			else {
				if (isToggleMode()) {
					toggleSelection();
				}

				if (hasAction()) {
					forcedDisplay();
					fireAction();
				}
				
			}

			dehighlight();
			event.mousePressedFinished();
		}
	}
}



void GrButton::handleMouseDrag(const GrEvent &event) noexcept {
	
	setHighlighted(hit(event));
}



void GrButton::handleMouseUp(const GrEvent &event) noexcept {
	
	if (hit(event)) {
		if (mRadioGroup > 0) {
			if (!mSelected) {
				select();
				fireAction();
			}
		}
		else {
			if (isToggleMode())
				toggleSelection();

			if (isDelayed())
				fireAction();
		}
	}
		
	dehighlight();
}

