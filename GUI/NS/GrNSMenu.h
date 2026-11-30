//
//  GrNSMenu.h
//  GrLib
//
//  Created by Roald Christesen on 30.12.15.
//

#ifndef __GrNSMenu_h__
#define __GrNSMenu_h__

#import <Cocoa/Cocoa.h>



class GrMenu;



@interface GrNSMenu : NSMenu {

@protected
	GrMenu *mMenu;
}



- (instancetype)initForUI:(GrMenu *)menu;
- (IBAction)menuAction:(id)sender;



@end


#endif  /* __GrNSMenu_h__ */
