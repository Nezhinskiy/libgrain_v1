//
//  GrNSTimer.mm
//  GrLib
//
//  Created by Roald Christesen on 11.12.15.
//

#import "GrNSTimerHandler.h"



@implementation GrNSTimerHandler



- (GrNSTimerHandler *)initWithTimer:(GrTimer *)timer {

	mTimer = timer;
	mNSTimer = nil;

	return self;
}



- (void)start:(bool)repeatFlag {

	if (mNSTimer == nil) {


		NSTimer *mNSTimer = [NSTimer timerWithTimeInterval:mTimer->interval() target: self selector:@selector(_action:) userInfo:nil repeats:repeatFlag];

		NSRunLoop *nsRunLoop = [NSRunLoop mainRunLoop];
		[nsRunLoop addTimer:mNSTimer forMode: NSRunLoopCommonModes];
//		[nsTimer release];
		mTimer->setRepeating(repeatFlag);

		
/*		mNSTimer =
			[NSTimer scheduledTimerWithTimeInterval:mTimer->getInterval()
											 target:self
										   selector:@selector(_action:)
										   userInfo:nil
											repeats:repeatFlag];
		mTimer->setRepeating(repeatFlag);
 */
	}
}



- (void)stop {

	if (mNSTimer != nil) {
		[mNSTimer invalidate];
//		[mNSTimer release];	// TODO: Necessary yes or no?
		mNSTimer = nil;
	}
}




- (void)_action:(NSTimer *)timer {

	mTimer->_action();

	if (!mTimer->isRepeating())
		mNSTimer = nil;
}



@end
