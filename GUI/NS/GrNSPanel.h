//
//  GrNSPanel.h
//  GrLib
//
//  Created by Roald Christesen on 02.06.14.
//

#ifndef __GrNSPanel_h__
#define __GrNSPanel_h__

#import <Cocoa/Cocoa.h>



class GrPanel;



@interface GrNSPanel : NSPanel {
	
@protected
	GrPanel *mPanel;
}



- (id)initWithContentRect:(NSRect)contentRect styleMask:(NSUInteger)aStyle backing:(NSBackingStoreType)bufferingType defer:(BOOL)flag panel:(GrPanel *)panel screen:(NSScreen *)screen;
	


@end



#endif  /* __GrNSPanel_h__ */
