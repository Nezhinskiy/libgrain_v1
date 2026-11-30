//
//  GrNSMenu.m
//  GrLib
//
//  Created by Roald Christesen on 30.12.15.
//

#import "GrNSMenu.h"
#include "GrMenu.h"



@implementation GrNSMenu



- (instancetype)initForUI:(GrMenu *)menu {
	
	self = [super init];
	[self setAutoenablesItems:NO];
	mMenu = menu;
	
	return self;
}



- (IBAction)menuAction:(id)sender {

	if (mMenu) {
		mMenu->fireAction((i32_t)[sender tag]);
	}
}



@end
