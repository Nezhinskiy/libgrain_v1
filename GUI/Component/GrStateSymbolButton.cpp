//
//  GrStateSymbolButton.cpp
//  GrLib
//
//  Created by Roald Christesen on 02.10.16.
//

#include "GrStateSymbolButton.h"
#include "GrGraphicContext.h"
#include "GrLook.h"
#include "GrView.h"
#include "GrNSView.h"



GrStateSymbolButton::GrStateSymbolButton(const GrRectd &rect, i32_t tag) noexcept : GrButton(rect, nullptr, tag) {
	
	mComponentType = GrComponentType::SymbolButton;
	mNSView = [[GrNSView alloc] initForUI:this rect:rect];
	
	mRadius = GrApp::defaultCornerRadius();
}



GrStateSymbolButton::~GrStateSymbolButton() noexcept {
	
}



GrStateSymbolButton *GrStateSymbolButton::add(GrView *view, const GrRectd &rect, i32_t tag) {

	return (GrStateSymbolButton *)GrComponent::addComponentToView((GrComponent *)new GrStateSymbolButton(rect, tag), view);
}



void GrStateSymbolButton::draw(const GrRectd &dirtyRect) noexcept {
	
	GrGraphicContext context(this);
	mLook->drawStateSymbolButton(context, this);
}



void GrStateSymbolButton::fireAction() noexcept {

	GrButton::fireAction();
}
