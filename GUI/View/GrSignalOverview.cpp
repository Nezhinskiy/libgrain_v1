//
//  GrSignalOverview.mm
//  GrLib
//
//  Created by Roald Christesen on 27.08.19.
//

#include "GrSignalOverview.h"
#include "GrFix.h"
#include "GrView.h"
#include "GrNSView.h"
#include "GrGraphicContext.h"
#include "GrSignal.h"
#include "GrApp.h"
#include "GrIcon.h"
#include "GrSlider.h"
#include "GrTextField.h"
#include "GrRect.h"
#include "GrPosRect.h"
#include "GrAudio.h"



GrSignalOverview::GrSignalOverview(const GrRectd &rect) : GrViewport(rect) {
	
	mComponentType = GrComponentType::SignalOverview;
	mCanGetFocus = true;

    mKeepProportions = false;
    
    mScrollXEnabled = false;
	mScrollYEnabled = false;
	mZoomXEnabled = false;
	mZoomYEnabled = false;

	mMarginY = 6.0f;

	mData = (r32_t *)malloc(sizeof(r32_t) * MAX_DATA_LENGTH);
	
	setRange(0, MAX_DATA_LENGTH, -1, 1);
}



GrSignalOverview::~GrSignalOverview() {
	
	free(mData);
}



GrSignalOverview *GrSignalOverview::add(GrView *view, const GrRectd &rect) {
	
	GrSignalOverview *signalOverview = nullptr;
	if (view) {
		signalOverview = new GrSignalOverview(rect);
		if (signalOverview) {
			view->addComponent(signalOverview);
		}
	}

	return signalOverview;
}



void GrSignalOverview::setSignal(GrSignal *signal) noexcept {

	if (signal != mSignal) {
		
		GR_RELEASE(mSignal);
		GR_RETAIN(signal);
		mSignal = signal;

		needsUpdate();
		needsDisplay();
	}
}



void GrSignalOverview::updateBeforeDrawing(const GrRectd &dirtyRect) noexcept {
	
	_update();
	GrViewport::updateBeforeDrawing(dirtyRect);
}



void GrSignalOverview::draw(const GrRectd &dirtyRect) noexcept {
	
	GrGraphicContext context(this);
	context.save();
	

	GrRectd boundsRect = this->boundsRect();

	GrRGB bgColor = uiColor(Gr::UI_COLOR_WAVE_BG);
	GrRGB waveColor = uiColor(Gr::UI_COLOR_WAVE);

	r32_t alpha = 0.5f;
	r32_t strokeWidth = 1.0f;

	
	// Background
	
	context.setFillColor(bgColor);
	context.fillRect(boundsRect);

	context.moveToPoint(xToView(0), yToView(mData[0]));
	for (i32_t i = 1; i < mDataCount; i++) {
		context.lineToPoint(xToView(i), yToView(mData[i]));
	}
	for (i32_t i = mDataCount - 1; i >= 0; i--) {
		context.lineToPoint(xToView(i), yToView(-mData[i]));
	}

	
	context.setStrokeColor(waveColor, alpha);
	context.setStrokeWidth(strokeWidth);
	context.setStrokeJoinStyle(GrStrokeJoinStyle::Round);
//	context.strokePath();
	context.setFillColor(waveColor);
	context.fillPath();
    
    
    if (GrApp::isDebugInfoInViews()) {

        GrVec2d pos(10, 10);
        char buffer[200];
    
        snprintf(buffer, 200, "x: %f, %f, diff: %f", mRange.mMinX, mRange.mMaxX, mRange.mMaxX - mRange.mMinX);
        context.drawDebugText(buffer, pos);
        snprintf(buffer, 200, "y: %f, %f", mRange.mMinY, mRange.mMaxY);
        context.drawDebugText(buffer, pos);
    }
	
	drawFocusFrame(context);
	context.restore();
}



void GrSignalOverview::_update() noexcept {
	
	if (mSignal && mNeedsUpdate) {

		i32_t n = mSignal->length();
		i32_t minStep = (i32_t)std::round((r64_t)n / 500 * mSignal->sampleRate() / 44100);
		i32_t ms = (i32_t)std::round(15.0 * mSignal->sampleRate() / 44100);
		if (minStep < ms)
			minStep = ms;
		i32_t step = (i32_t)std::round((r64_t)n / MAX_DATA_LENGTH);
		if (step < minStep)
			step = minStep;
		printf("n: %d, step: %d, minStep: %d\n", n, step, minStep);

        r32_t *d = mData;
		i32_t dn = 0;
		for (i32_t i = 0; i < n; i += step) {
			r32_t v = 0.0f;
			for (i32_t j = 0; j < step; j++) {
				r32_t s = std::fabs(mSignal->sampleReal32(mChannel, i + j));
				v += s * s;
			}
			*d++ = sqrtf(v / step);
			dn++;
			if (dn >= MAX_DATA_LENGTH)
				break;
		}
		

		mDataCount = GR_MIN(dn, MAX_DATA_LENGTH);
		if (mSignal->duration() < 0.5f) {	// Less than a half second
			mRange.set(0, (r32_t)mDataCount / mSignal->duration() * 0.5f, -1, 1);
		}
		else
			mRange.set(0, mDataCount, -1, 1);

		mNeedsUpdate = false;
	}
}

