//
//  GrainDataView.h
//  Grain
//
//  Created by Roald Christesen on 20.04.15.
//  Copyright 2012 Roald Christesen. All rights reserved.
//


#ifndef GrainDataView_h
#define GrainDataView_h

#include "GrainView.h"
#include "GrainColor.h"
#include "Grain.h"

#import "NSView+GrainNSViewExtension.h"



@interface GrainDataView : GrainView
{
@protected
	int32_t _selectedIndex;
	real32_t _sampleWidth;
	real32_t _sampleHeight;
	real32_t _sampleBorderSize;

	NSFont *_font;
	NSDictionary *_stringAttributes;
}


- (void)setTextColor:(GrainRGB)color;

- (int32_t)getSelectedIndex;




@end



#endif
