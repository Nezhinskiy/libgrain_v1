//
//  GrNSTimer.h
//  GrLib
//
//  Created by Roald Christesen on 11.12.15.
//

#include "GrTimer.h"
#import <Foundation/Foundation.h>



@interface GrNSTimerHandler : NSObject {

@protected
	NSTimer *mNSTimer;
	GrTimer *mTimer;
}



- (GrNSTimerHandler *)initWithTimer:(GrTimer *)timer;
- (void)start:(bool)repeatFlag;
- (void)stop;
- (void)_action:(NSTimer *)timer;



@end
