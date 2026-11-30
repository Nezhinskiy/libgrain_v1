//
//  GrainSeparator.h
//  Grain
//
//  Created by Roald Christesen on 04.02.14.
//  Copyright 2014 Roald Christesen. All rights reserved.
//


#ifndef GrainSeparator_h
#define GrainSeparator_h


#import <Cocoa/Cocoa.h>

#include "Grain.h"
#include "GrainColor.h"



@interface GrainSeparator: NSBox
{
@protected

	GrainRGB _color;
}



- (id)initForUI:(GrainRect)rect;
- (void)setColor:(GrainRGB *)color;
- (GrainRGB)getColor;



@end



#endif
