//
//  GrNSSplitView.h
//  libgrain
//
//  Created by Roald Christesen on 06.08.12.
//

#ifndef __GrNSSplitView_h__
#define __GrNSSplitView_h__

#include "GrComponent.h"



@interface GrNSSplitView : NSSplitView {

@protected
	GrComponent *mComponent;
}



- (id)initForUI:(GrComponent *)component rect:(GrRectd)rect;



@end



#endif  /* __GrNSSplitView_h__ */
