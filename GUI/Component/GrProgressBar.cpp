//
//  GrProgressBar.cpp
//  GrLib
//
//  Created by Roald Christesen on 02.05.15.
//

#include "GrProgressBar.h"
#include "GrGraphicContext.h"
#include "GrLook.h"
#include "GrView.h"



GrProgressBar::GrProgressBar(const GrRectd &rect) noexcept : GrComponent(rect) {
	
	mComponentType = GrComponentType::ProgressBar;
	mNSView = [[GrNSView alloc] initForUI:this rect:rect];
	
	mTextYOffset = -1;

	mPos = 0;
	mLength = 1;
	mShowSeconds = true;
	mRunning = false;
	mLastDrawingTime = 0;
	mTextWidth = 0;
	mTextSpacing = 10;
	
	setRect(rect);
}



GrProgressBar::~GrProgressBar() noexcept {
}



GrProgressBar *GrProgressBar::add(GrView *view, const GrRectd &rect) {

	return (GrProgressBar *)GrComponent::addComponentToView((GrComponent *)new GrProgressBar(rect), view);
}



void GrProgressBar::draw(const GrRectd &dirtyRect) noexcept {
	
	
	GrGraphicContext context(this);

	GrRectd boundsRect = this->boundsRect();
	
	GrRGB bgColor = uiBGColor(false, false);
	GrRGB fgColor = uiColor(Gr::UI_COLOR_FG);
	GrRGB barColor = uiColor(Gr::UI_COLOR_EDITOR_COLOR1);
	
	context.setFillColor(bgColor);
	context.fillRoundBar(boundsRect);
	
	if (mRunning) {

		// Draw text
		
		if (mShowSeconds) {
			
			char buffer[100];
			snprintf(buffer, 100, "%.1f", remainingSeconds());

			GrRectd textRect = boundsRect;
			textRect.insetRight(8);
			mTextWidth = context.drawTextInRect(buffer, textRect, GrAlignment::Right, font(), fgColor);
		}
		else
			mTextWidth = 0;

		// Draw bar

		GrRectd barRect = boundsRect;
		barRect.inset(3);

		if (mShowSeconds)
			barRect.mWidth = mPos / mLength * (barRect.mWidth - mTextWidth - 6 - 8);
		else
			barRect.mWidth = mPos / mLength * barRect.mWidth;

		if (barRect.mWidth < barRect.mHeight)
			barRect.mWidth = barRect.mHeight;
						
		context.setFillColor(barColor);
		context.fillRoundBar(barRect);
	}
	
	mLastDrawingTime = Gr::timeStamp();
}



void GrProgressBar::start() noexcept {

	if (!mRunning) {

		mPos = 0;
		mStartTime = mLastDrawingTime = Gr::timeStamp();
		mAccumulatedSec = 0;
		mTextWidth = 0;
		mRunning = true;
		
//		NSRunLoop *runloop = [NSRunLoop currentRunLoop];
//		NSTimer *timer = [NSTimer timerWithTimeInterval:0.1 target:mNSView selector:@selector(myTimerAction:) userInfo:nil repeats:YES];
//		[runloop addTimer:timer forMode:NSRunLoopCommonModes];
	}
}



void GrProgressBar::stop() noexcept {

	if (mRunning) {
		mRunning = false;
		needsDisplay();
	}
}



r64_t GrProgressBar::remainingSeconds() noexcept {
	if (!mRunning)
		return 0.0;
	
	if (mPos < mLength / 10000)	// Unable to compute time
		return 0.0;
	
	
	gr_time_t t = Gr::timeStamp();
	
	
	r64_t sec = 0.001 * (t - mStartTime) / mPos * mLength;
	mAccumulatedSec = mAccumulatedSec == 0.0 ? sec : (mAccumulatedSec * 2 + sec) / 3;
	
	r64_t runSec = (t - mStartTime) / 1000.0;
	r64_t remainingSec = mAccumulatedSec - runSec;
	if (remainingSec < 0.0)
		remainingSec = 0.0;
		
		return remainingSec;
}



void GrProgressBar::setLength(r32_t length) noexcept {

	mLength = GR_MAX(length, FLT_MIN);
	_updateDisplay();
}



void GrProgressBar::setPos(r32_t pos) noexcept {

	mPos = Gr::clampReal32(pos, 0, mLength);
	_updateDisplay();
}



void GrProgressBar::_updateDisplay() noexcept {
	
	gr_time_t t = Gr::timeStamp();
	if (t > mLastDrawingTime + 100) {		// 10 drawings per second
		forcedDisplay();
	}
}

