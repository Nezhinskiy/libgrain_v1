//
//  GrToggle.cpp
//  GrLib
//
//  Created by Roald Christesen on 02.05.15.
//

#include "GrToggle.h"
#include "GrGraphicContext.h"
#include "GrView.h"
#include "GrLook.h"



GrToggle::GrToggle(const GrRectd &rect, i32_t tag) noexcept : GrCheckBox(rect, nullptr, tag) {
	
	mPadding.set(3);
	mComponentType = GrComponentType::Toggle;
}



GrToggle::~GrToggle() noexcept {
}



GrToggle *GrToggle::add(GrView *view, const GrRectd &rect, i32_t tag) {

	GrRectd toggleRect(22, 12);
	toggleRect.alignInRect(rect, GrAlignment::Center);
	return (GrToggle *)GrComponent::addComponentToView((GrComponent *)new GrToggle(toggleRect, tag), view);
}



void GrToggle::draw(const GrRectd &dirtyRect) noexcept {
	
	GrGraphicContext context(this);
	mLook->drawToggle(context, this);
}


