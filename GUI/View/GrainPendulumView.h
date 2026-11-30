//
//  GrainPendulumView.h
//  Grain
//
//  Created by Roald Christesen on 24.06.15.
//  Copyright 2012 Roald Christesen. All rights reserved.
//


#ifndef GrainPendulumView_h
#define GrainPendulumView_h

#include "GrainNSView.h"
#include "GrainColor.h"
#include "Grain.h"

#import "NSView+GrainNSViewExtension.h"


class GrainDoublePendulum;


@interface GrainPendulumView : GrainNSView
{
@protected
	GrainDoublePendulum *_doublePendulum;

	GrainRGB _linkColor;
	GrainRGB _upperColor;
	GrainRGB _lowerColor;

	real32_t _linkLineWidth;
	real32_t _borderSizePercent;
	
	real64_t t;
}


- (GrainDoublePendulum *)getDoublePendulum;
- (void)setDoublePendulum:(GrainDoublePendulum *)doublePendulum;

- (void)updatePendulum;



@end



#endif
