//
//  GrLabel.cpp
//  GrLib
//
//  Created by Roald Christesen on 02.05.15.
//

#include "GrLabel.h"
#include "GrGraphicContext.h"
#include "GrLook.h"
#include "GrView.h"



GrLabel::GrLabel(const GrRectd &rect, const char *text, GrAlignment textAlignment, i32_t tag) noexcept : GrComponent(rect, tag) {

	mComponentType = GrComponentType::Label;
	mNSView = [[GrNSView alloc] initForUI:this rect:rect];

	mTextAlignment = textAlignment;
	mFillBGFlag = false;
	
	setText(text);
}



GrLabel *GrLabel::add(GrView *view, const GrRectd &rect, const char *text, GrAlignment alignment, i32_t tag) {

	return (GrLabel *)GrComponent::addComponentToView((GrComponent *)new GrLabel(rect, text, alignment, tag), view);
}



GrLabel *GrLabel::addSmall(GrView *view, const GrRectd &rect, const char *text, GrAlignment alignment, i32_t tag) {

	GrLabel *label = add(view, rect, text, alignment, tag);
	if (label) {
		label->useAppSmallFont();
	}

	return label;
}



void GrLabel::draw(const GrRectd &dirtyRect) noexcept {

	GrGraphicContext context(this);
	mLook->drawLabel(context, this);
}
