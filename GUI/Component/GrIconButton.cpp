//
//  GrIconButton.cpp
//  GrLib
//
//  Created by Roald Christesen on 07.04.15.
//

#include "GrIconButton.h"
#include "GrGraphicContext.h"
#include "GrLook.h"
#include "GrView.h"
#include "GrIcon.h"



GrIconButton::GrIconButton(const GrRectd &rect, const GrIcon *icon, const GrIcon *altIcon) noexcept : GrButton(rect, nullptr) {
	
	mComponentType = GrComponentType::IconButton;
//	mBorderSize = 2;

	mIcon = icon ? new GrIcon(icon) : nullptr;
	mAltIcon = altIcon ? new GrIcon(altIcon) : nullptr;
}



GrIconButton::~GrIconButton() noexcept {

	delete mIcon;
	delete mAltIcon;
}



GrIconButton *GrIconButton::add(GrView *view, const GrRectd &rect, const GrIcon *icon, const GrIcon *altIcon) {
	
	return (GrIconButton *)GrComponent::addComponentToView((GrComponent *)new GrIconButton(rect, icon, altIcon), view);
}



void GrIconButton::draw(const GrRectd &dirtyRect) noexcept {
	
	GrGraphicContext context(this);
	mLook->drawIconButton(context, this);
}

