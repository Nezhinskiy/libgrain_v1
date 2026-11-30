//
//  GrImageView.mm
//  GrLib
//
//  Created by Roald Christesen on 05.06.15.
//  Copyright (c) 2015 Roald Christesen. All rights reserved.
//

#include "GrImageView.h"
#include "GrView.h"
#include "GrNSView.h"
#include "GrImage.h"



GrImageView::GrImageView(GrComponent *parent, const GrRectd &rect) : GrScrollView(parent, rect) {

	mUIType = GrUIType::ImageView;
	mDelayed = true;

	mPadding.set(3.0f);

	mNSView = [[GrNSView alloc] initForUI:this rect:rect];
	
	mImage = nullptr;
}



GrImageView::~GrImageView() {
}



void GrImageView::draw(const GrRectd &dirtyRect) noexcept {
/* Todo
	GrDraw::saveState();
	
	GrRectd boundsRect = getBoundsRect();

	GrRGB bgColor = getUIViewColor();
	bgColor.setFillColor();
	boundsRect.fillRect();

	boundsRect.inset(8);
	if (mImage) {
 mImage->drawInRect(&boundsRect);
	}

	
	GrDraw::restoreState();
 */
}



void GrImageView::handleMouseDown(const GrEvent &event) noexcept {
	// TODO
}



void GrImageView::handleMouseDrag(const GrEvent &event) noexcept  {
	// TODO
}



void GrImageView::handleMouseUp(const GrEvent &event) noexcept  {
	// TODO
}




void GrImageView::setImage(GrImage *image) noexcept {

	if (image != mImage) {
		GR_RELEASE(mImage);
		GR_RETAIN(image);
		mImage = image;
	}
}


