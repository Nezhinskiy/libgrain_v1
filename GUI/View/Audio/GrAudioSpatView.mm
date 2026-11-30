//
//  GrAudioSpatView.cpp
//  GrLib
//
//  Created by Roald Christesen on 29.06.21.
//  Copyright 2021 Roald Christesen. All rights reserved.
//

#include "GrAudioSpatView.h"
#include "GrAudioSpatSys.h"
#include "GrVec2.h"
#include "GrVec3.h"
#include "GrMat4.h"
#include "GrApp.h"
#include "GrAudioSpatSys.h"
#include "GrPosRect.h"
#include "GrGraphicContext.h"
#include "GrNSView.h"
#include "GrHSV.h"



GrAudioSpatView::GrAudioSpatView(const GrRectd &rect, i32_t tag) : GrView(rect) {

	mNSView = [[GrNSView alloc] initForUI:this rect:rect];
	setPadding(GrBorderd(10, 4, 10, 4));
	
	mEye.set(-20.0, 20.0, -60);
}



GrAudioSpatView::~GrAudioSpatView() {
}



GrAudioSpatView *GrAudioSpatView::add(GrView *view, const GrRectd &rect, i32_t tag) {
    
    GrAudioSpatView *spatView = nullptr;
    if (view) {
        spatView = new GrAudioSpatView(rect, tag);
        if (spatView) {
            view->addComponent(spatView);
        }
    }

    return spatView;
}



void GrAudioSpatView::setSpatSys(GrAudioSpatSys *spatSys) noexcept {

	mSpatSys = spatSys;
	needsDisplay();
}



void GrAudioSpatView::draw(const GrRectd &dirtyRect) noexcept {
		
	GrGraphicContext context(this);
	context.save();

	
	GrRectd boundsRect = this->boundsRect();
	
	GrRGB bgColor = uiColor(Gr::UI_COLOR_WAVE_BG);
	GrRGB waveColor = uiColor(Gr::UI_COLOR_WAVE);
	GrRGB gridColor = uiColor(Gr::UI_COLOR_GRID);


	context.setFillColor(bgColor);
	context.fillRect(boundsRect);
	
	context.setStrokeColor(gridColor);
	context.setStrokeWidth(1);
	context.strokeLine(0, centerY(), boundsRect.mWidth, centerY());

	GrHSV color(240.0 / 360.0, 0.8f, 1.0f);

	if (mSpatSys) {
	
		GrMat4d viewMatrix, projectionMatrix, matrix;
		viewMatrix.lookAtLeftHand(mEye, GrVec3d(0, 0, 0), GrVec3d(0, 1, 0));
		projectionMatrix.perspectiveLeftHand(0.2, 1.0, 10, 100);
		matrix = projectionMatrix * viewMatrix;
	
		r64_t scale = 100.0;
		
        GrRefListIterator planeIter(mSpatSys->getPlanes());
		while (auto plane = (GrAudioSpatPlane *)planeIter.next()) {
			
            GrRefListIterator ringIter(plane->getRings());
			while (auto ring = (GrAudioSpatRing *)ringIter.next()) {
				
				GrVec3d v(0, plane->getElevation() * scale, ring->getDistance() * scale);
				
				context.setStrokeWidth(2.0);
				context.setStrokeColor(GrRGB(color), 0.5f);
				for (i32_t i = 0; i < 360; i += 2) {
					GrVec3d a = v;
					GrVec3d b = v;
					a.rotateY(i);
					b.rotateY(i + 1);
					matrix.transformVec3(a);
					matrix.transformVec3(b);
					context.strokeLine(center() + GrVec2d(a.mX, -a.mY), GrVec2d(b.mX, -b.mY) + center());
				}

//				context.setStrokeWidth(1.0);
//				context.setStrokeColor(GrRGB(color), 0.5f);
//				context.strokeCircle(getCenter(), scale * ring->getDistance());
				
                GrRefListIterator speakerIter(ring->getSpeakers());
                i32_t speakerIndex = 0;
				while (auto speaker = (GrAudioSpatSpeaker *)speakerIter.next()) {
				
					GrVec3d pos(0.0, plane->getElevation() * scale, ring->getDistance() * scale);
					pos.rotateY(speaker->getAngle());
					matrix.transformVec3(pos);
                    
					context.setStrokeWidth(1.0);
					context.setStrokeColor(GrRGB::gWhite);
					context.strokeCircle(center() + GrVec2d(pos.mX, -pos.mY), speaker->getLevel() * 40.0 + 40);
                    speakerIndex++;
				}
			}
			
			color.addHue(0.2);
		}

		context.setStrokeColor(waveColor);
		context.setStrokeWidth(2);
		context.setStrokeJoinStyle(GrStrokeJoinStyle::Round);

		GrRectd rect = boundsRect;
		rect.inset(mPadding);
	}

	context.restore();
}



void GrAudioSpatView::handleMouseDown(const GrEvent &event) noexcept {

	mRemEye = mEye;
}



void GrAudioSpatView::handleMouseDrag(const GrEvent &event) noexcept {

	if (event.isShiftPressedOnly()) {
		mEye.mZ = mRemEye.mZ - event.getMouseDragDeltaY();
	}
	else {
		mEye.mX = mRemEye.mX - event.getMouseDragDeltaX();
		mEye.mY = mRemEye.mY + event.getMouseDragDeltaY();
	}

	needsDisplay();
}
