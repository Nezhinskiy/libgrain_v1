//
//  GrNSOpenGLView.h
//  GrLib
//
//  Created by Roald Christesen on 06.08.12.
//  Copyright 2012 Roald Christesen. All rights reserved.
//

#ifndef __GrNSOpenGLView_h__
#define __GrNSOpenGLView_h__



#include "GrColor.h"
#include "Gr.h"
#include "GrOpenGLView.h"
#include "GrNSOpenGLContext.h"



class GrView;
class GrComponent;



@interface GrNSOpenGLView : NSOpenGLView {

@protected
	GrNSOpenGLContext *ivOpenGLContext;
	GrOpenGLView *ivComponent;
	
	CVDisplayLinkRef ivDisplayLink;
}



- (id)initForUI:(GrComponent *)component rect:(GrRect)rect;

- (BOOL)start;
- (BOOL)stop;
- (BOOL)isRunning;



@end



#endif
