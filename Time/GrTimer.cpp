//
//  GrTimer.mm
//  GrLib
//
//  Created by Roald Christesen on 11.12.15.
//

#include "GrTimer.h"
#include "GrNSTimerHandler.h"



GrTimer::GrTimer(r32_t interval) {

	mInterval = interval;
	mRunning = false;
	mAction = nullptr;
	mNSTimerHandler = [[GrNSTimerHandler alloc] initWithTimer:this];
}



GrTimer::~GrTimer() {
}



void GrTimer::start(bool repeatFlag) {
	
	[mNSTimerHandler start:repeatFlag];
}



void GrTimer::stop() {
	
	[mNSTimerHandler stop];
}



void GrTimer::_action() {

	if (mAction)
		mAction(this, mActionInfoPtr);
}


/*
void progressBarTick(NSTimer *timer) {
	_demoProgressBarPos += 1.0f;
	_demoProgressBar->setPos(_demoProgressBarPos);
	
	if (_demoProgressBarPos >= _demoProgressBarLength) {
		_demoProgressBar->stop();
		
		if (_demoProgressBarTimer != nil) {
			[_demoProgressBarTimer invalidate];
			[_demoProgressBarTimer release];
			_demoProgressBarTimer = nil;
			
			_demoProgressStartButton->enable();
		}
	}
}



void startProgressBar() {
	if (_demoProgressBarTimer == nil) {
		_demoProgressBarLength = 100.0f;
		_demoProgressBarPos = 0.0f;
		
		_demoProgressBar->setLength(_demoProgressBarLength);
		_demoProgressBar->start();
		_demoProgressBarTimer = [NSTimer scheduledTimerWithTimeInterval:0.05
																 target:self
															   selector:@selector(progressBarTick:)
															   userInfo:nil
																repeats:YES];
		[_demoProgressBarTimer retain];
		
		[_demoProgressStartButton setEnabled:false];
	}
}
*/
