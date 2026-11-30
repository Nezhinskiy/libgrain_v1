//
//  GrNSWindow.h
//  GrLib
//
//  Created by Roald Christesen on 02.06.14.
//

#ifndef __GrNSWindow_h__
#define __GrNSWindow_h__

#import <Cocoa/Cocoa.h>



class GrWindow;



@interface GrNSWindow : NSWindow {

@protected
	GrWindow *mWindow;
}



- (id)initWithContentRect:(NSRect)contentRect styleMask:(NSUInteger)aStyle backing:(NSBackingStoreType)bufferingType defer:(BOOL)flag window:(GrWindow *)window screen:(NSScreen *)screen;

- (GrWindow *)getWindow;
	

@end



#endif  /* __GrNSWindow_h__ */
