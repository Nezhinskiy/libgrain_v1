//
//  GrainProgressBarLayer.mm
//  GrainLib
//
//  Created by Roald Christesen on 04.06.16.
//  Copyright 2012 Roald Christesen. All rights reserved.
//

#include "GrainProgressBarLayer.h"



@implementation GrainProgressBarLayer



+ (BOOL)needsDisplayForKey:(NSString *)key {
	if ([key isEqualToString:@"transform"]) {
		return YES;
	}
	return [super needsDisplayForKey:key];
}



- (void)drawInContext:(CGContextRef)ctx {
	NSBeep();
}



@end
