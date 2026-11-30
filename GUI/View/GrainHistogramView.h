//
//  GrainHistogramView.h
//  Grain
//
//  Created by Roald Christesen on 25.01.13.
//  Copyright 2012 Roald Christesen. All rights reserved.
//


#ifndef GrainHistogramView_h
#define GrainHistogramView_h


#import <Cocoa/Cocoa.h>

#include "Grain.h"
#include "GrainHistogram.h"



@interface GrainHistogramView : NSView
{
	GrainHistogram *_histogram;
}


- (NSBezierPath *)buildPath:(uint16_t)componentIndex;
- (void)setHistogram:(GrainHistogram *)histogram;



@end



#endif
