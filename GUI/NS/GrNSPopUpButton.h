//
//  GrNSPopUpButton.h
//  GrLib
//
//  Created by Roald Christesen on 16.02.14.
//

#ifndef __GrNSPopUpButton_h__
#define __GrNSPopUpButton_h__

#import <Cocoa/Cocoa.h>
#import "GrRect.h"



class GrComponent;
@class GrNSPopUpButtonCell;



@interface GrNSPopUpButton : NSPopUpButton {

@protected
	GrComponent *mComponent;
	GrNSPopUpButtonCell *mNSPopUpButtonCell;
}



- (id)initForUI:(GrComponent *)component rect:(GrRectd)rect;

- (GrComponent *)getComponent;
- (void)itemAction:(id)sender;


@end



#endif  /* __GrNSPopUpButton_h__ */
