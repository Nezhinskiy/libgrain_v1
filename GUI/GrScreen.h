//
//  GrScreen.h
//  GrLib
//
//  Created by Roald Christesen on 02.05.15.
//

#ifndef __GrScreen_h__
#define __GrScreen_h__

#include "Gr.h"
#include "GrOb.h"
#include "GrRect.h"



class GrScreen : public GrOb {

	friend class GrApp;

private:
	i32_t mWidth = 0;
	i32_t mHeight = 0;
	i32_t mVisibleWidth = 0;
	i32_t mVisibleHeight = 0;
	NSScreen *mNSScreen = nil;

public:
	GrScreen() : GrOb() {}
	virtual ~GrScreen() {};

	virtual const char *className() const noexcept override { return "GrScreen"; }

	
	i32_t getWidth() const noexcept { return mWidth; }
	i32_t getHeight() const noexcept { return mHeight; }
	i32_t getVisibleWidth() const noexcept { return mVisibleWidth; }
	i32_t getVisibleHeight() const noexcept { return mVisibleHeight; }
	i32_t getPixelCount() const noexcept { return mWidth * mHeight; }
	GrRectd getRect() const noexcept { return GrRectd(0, 0, mWidth, mHeight); }
	GrRectd getVisibleRect() const noexcept { return GrRectd(0, 0, mVisibleWidth, mVisibleHeight); }
	
	NSScreen *getNSScreen() const noexcept { return mNSScreen; }
	
	bool isValid() const noexcept { return mWidth > 1 && mHeight > 1 && mVisibleWidth > 1 && mVisibleHeight > 1; }

};



#endif  /* __GrScreen_h__ */
