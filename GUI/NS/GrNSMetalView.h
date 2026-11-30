//
//  GrNSMetalView.h
//  GrLib
//
//  Created by Roald Christesen on 16.06.21.
//

#ifndef __GrNSMetalView_h__
#define __GrNSMetalView_h__

#include "Gr.h"
#include "GrRect.h"

#import <MetalKit/MetalKit.h>

/**
 *  @brief
 *
 *  Links:
 *  https://alain.xyz/blog/raw-metal
 */


class GrComponent;
class GrMetalView;


@interface GrNSMetalView : MTKView <NSDraggingDestination> {

@protected
    GrMetalView *mComponent;
    NSTrackingArea *mTrackingArea;
    bool mRememberAcceptingMouseEvents;
    
    CAMetalLayer *_mMetalLayer;
}



- (id)initForUI:(GrComponent *)component rect:(GrRectd)rect;
- (id <CAMetalDrawable>)getCurrentDrawable;

@end



#endif  /* __GrNSMetalView_h__ */
