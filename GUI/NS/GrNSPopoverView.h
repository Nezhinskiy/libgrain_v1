//
//  GrNSPopoverView.h
//  GrLib
//
//  Created by Roald Christesen on 03.05.17.
//

#ifndef __GrNSPopoverView_h__
#define __GrNSPopoverView_h__

#include "Gr.h"
#include "GrRGB.h"



@class GrNSPopoverView;



@interface GrNSPopoverRootView : NSView {

	GrRGB mBGColor;
	GrNSPopoverView *mView;
}

- (void)setBGColor:(GrRGB)color;

@end



@interface GrNSPopoverView : NSView {

	GrRGB mBGColor;
}

- (void)setBGColor:(GrRGB)color;

@end



#endif  /* __GrNSPopoverView_h__ */
