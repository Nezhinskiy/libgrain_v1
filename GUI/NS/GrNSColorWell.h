//
//  GrNSColorWell.h
//  GrLib
//
//  Created by Roald Christesen on 10.04.15.
//

#ifndef __GrNSColorWell_h__
#define __GrNSColorWell_h__

#include "GrNSView.h"



class GrColorWell;



@interface GrNSColorWell : NSView <NSDraggingSource, NSDraggingDestination, NSPasteboardItemDataProvider> {

@protected
	GrColorWell *mComponent;
}



- (id)initForUI:(GrColorWell *)colorWell;



@end



#endif  /* __GrNSColorWell_h__ */
