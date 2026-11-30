//
//  GrColorWell.cpp
//  GrLib
//
//  Created by Roald Christesen on 02.05.15.
//

#include "GrColorWell.h"
#include "GrGraphicContext.h"
#include "GrView.h"
#include "GrEvent.h"
#include "GrRect.h"
#include "Gr.h"



GrColorWell::GrColorWell(const GrRectd &rect) noexcept : GrComponent(rect, 0) {
	
	mNSView = [[GrNSColorWell alloc] initForUI:this];
	mComponentType = GrComponentType::ColorWell;
	
	mRadius = 2;
	mColor = GrRGB::gBlack;
}



GrColorWell::~GrColorWell() noexcept {
}



GrColorWell *GrColorWell::add(GrView *view, const GrRectd &rect) {
	
	return (GrColorWell *)GrComponent::addComponentToView((GrComponent *)new GrColorWell(rect), view);
}



void GrColorWell::draw(const GrRectd &dirtyRect) noexcept {

	GrGraphicContext context(this);


	GrRectd boundsRect = this->boundsRect();
	
	r32_t alpha = 1.0f;
	GrRGB bgColor;
	
	if (!mEnabled) {
		bgColor = uiColor(Gr::UI_COLOR_BG);
		alpha = GrApp::uiDisabledAlpha();
	}
	else if (mDragEntered)
		bgColor = uiColor(Gr::UI_COLOR_BG_SELECTED);
	else
		bgColor = uiColor(Gr::UI_COLOR_BG);
	
	r32_t radius = mRadius;

	context.setFillColor(bgColor);
	context.fillRect(boundsRect, radius);
	
	bgColor = uiViewColor();
	GrRectd rect = boundsRect;
	rect.inset(3);
	context.setFillColor(bgColor);
	context.fillRect(rect);
	
	rect.inset(1);
	context.setFillColor(mColor, alpha);
	context.fillRect(rect);
}



void GrColorWell::setByComponent(GrComponent *component) noexcept {
	
	if (component)
		setColor(component->color());
}

