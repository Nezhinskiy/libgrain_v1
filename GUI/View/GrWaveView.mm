//
//  GrWaveView.cpp
//  GrLib
//
//  Created by Roald Christesen on 13.05.17.
//

#include "GrWaveView.h"
#include "GrVec2.h"
#include "GrApp.h"
#include "GrWave.h"
#include "GrPosRect.h"
#include "GrGraphicContext.h"
#include "GrNSView.h"



GrWaveView::GrWaveView(const GrRectd &rect) noexcept : GrComponent(rect) {

	mNSView = [[GrNSView alloc] initForUI:this rect:rect];
	setPadding(GrBorderd(10, 4, 10, 4));
}



GrWaveView::~GrWaveView() noexcept {
}



void GrWaveView::draw(const GrRectd &dirtyRect) noexcept {
		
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
	
	if (mWave) {
		
		context.setStrokeColor(waveColor);
		context.setStrokeWidth(2);
		context.setStrokeJoinStyle(GrStrokeJoinStyle::Round);

		GrRectd rect = boundsRect;
		rect.inset(mPadding);
		mWave->draw((GrView *)this, context, rect);
	}

	context.restore();
}



void GrWaveView::setWave(GrWave *wave) noexcept {

	mWave = wave;
	needsDisplay();
}

