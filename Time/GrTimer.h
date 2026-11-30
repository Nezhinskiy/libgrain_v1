//
//  GrTimer.h
//  GrLib
//
//  Created by Roald Christesen on 11.12.15.
//

#ifndef __GrTimer_h__
#define __GrTimer_h__

#include "Gr.h"



@class GrNSTimerHandler;
class GrTimer;



typedef void (*GrTimerAction)(GrTimer *timer, void *infoPtr);



class GrTimer {
	
private:
	r32_t mInterval;
	bool mRunning;
	bool mRepeatFlag;

	GrTimerAction mAction;
	void *mActionInfoPtr;
	GrNSTimerHandler *mNSTimerHandler;

	

public:
	GrTimer(r32_t interval);
	~GrTimer();
	
	
	r32_t interval() { return mInterval; }
	bool isRunning() { return mRunning; }
	bool isRepeating() { return mRepeatFlag; }

	void setRepeating(bool repeatFlag) { mRepeatFlag = repeatFlag; }
	void setAction(GrTimerAction action, void *infoPtr = nullptr) {
		mAction = action; mActionInfoPtr = infoPtr;
	}
	
	void start(bool repeatFlag = false);
	void stop();

	void _action();
};



#endif  /* __GrTimer_h__ */
