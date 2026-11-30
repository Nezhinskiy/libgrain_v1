//
//  GrSeparator.cpp
//  GrLib
//
//  Created by Roald Christesen on 02.05.15.
//

#include "GrSeparator.h"
#include "GrGraphicContext.h"
#include "GrLook.h"
#include "GrView.h"



GrSeparator::GrSeparator(const GrRectd &rect) noexcept : GrComponent(rect) {

	mComponentType = GrComponentType::Separator;
	mNSView = [[GrNSView alloc] initForUI:this rect:rect];
}



GrSeparator *GrSeparator::add(GrView *view, const GrRectd &rect) {

	return (GrSeparator *)GrComponent::addComponentToView((GrComponent *)new GrSeparator(rect), view);
}



void GrSeparator::draw(const GrRectd &dirtyRect) noexcept {

	GrGraphicContext context(this);
	mLook->drawSeparator(context, this);
}
