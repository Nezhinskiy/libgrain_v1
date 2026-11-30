//
//  GrNSColorPaletteView.h
//  GrLib
//
//  Created by Roald Christesen on 11.04.15.
//

#ifndef __GrNSColorPaletteView_h__
#define __GrNSColorPaletteView_h__

#include "GrNSView.h"



class GrColorPaletteControl;



@interface GrNSColorPaletteView : GrNSView <NSDraggingSource, NSDraggingDestination, NSPasteboardItemDataProvider> {
	
	GrColorPaletteControl *mColorPaletteControl;
}



- (id)initForUI:(GrComponent *)component rect:(GrRectd)rect;



@end



#endif  /* __GrNSColorPaletteView_h__ */
