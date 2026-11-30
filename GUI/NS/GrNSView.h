//
//  GrNSView.h
//  GrLib
//
//  Created by Roald Christesen on 06.08.12.
//

#ifndef __GrNSView_h__
#define __GrNSView_h__

#include "Gr.h"
#include "GrRect.h"



class GrComponent;



@interface GrNSView : NSView <NSDraggingDestination> {

@protected
	GrComponent *mComponent;
	NSTrackingArea *mTrackingArea;
	bool mRememberAcceptingMouseEvents;
}



- (id)initForUI:(GrComponent *)component rect:(GrRectd)rect;



@end



#endif  /* __GrNSView_h__ */
