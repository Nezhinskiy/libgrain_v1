//
//  GrProgressBar.h
//  GrLib
//
//  Created by Roald Christesen on 02.05.15.
//

#ifndef __GrProgressBar_h__
#define __GrProgressBar_h__

#include "GrComponent.h"
#include "GrRect.h"



class GrProgressBar : public GrComponent {
	
private:
	r32_t mPos = 0.0f;
	r32_t mLength = 1.0f;

	bool mShowSeconds = true;
	bool mRunning = false;
	gr_time_t mStartTime = 0;
	gr_time_t mLastDrawingTime = 0;
	r64_t mAccumulatedSec = 0.0;
	
	i32_t mTextWidth = 0;
	i32_t mTextSpacing = 10;

	
public:
	GrProgressBar(const GrRectd &rect) noexcept;
	~GrProgressBar() noexcept;
	
	virtual const char *className() const noexcept override { return "GrProgressBar"; }


	static GrProgressBar *add(GrView *view, const GrRectd &rect);


	virtual void draw(const GrRectd &dirtyRect) noexcept override;


	void start() noexcept;
	void stop() noexcept;

	r64_t remainingSeconds() noexcept;

	void setShowSeconds(bool showSecondsFlag) noexcept { mShowSeconds = showSecondsFlag; }
	void setLength(r32_t length) noexcept;
	void setPos(r32_t pos) noexcept;
	

	void _updateDisplay() noexcept;	
};



#endif  /* __GrProgressBar_h__ */
