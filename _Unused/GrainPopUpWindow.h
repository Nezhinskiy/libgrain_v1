//
//  GrainPopUpWindow.h
//  GrainLib
//
//  Created by Roald Christesen on 17.01.16.
//
//

#ifndef __GrainPopUpWindow_h__
#define __GrainPopUpWindow_h__



#include "GrainObject.h"
#include "GrainRect.h"
#include "GrainNSPopUpWindow.h"



class GrainView;



class GrainPopUpWindow : public GrainObject {

protected:
	GrainRect ivRect;

	GrainNSPopUpWindow *ivNSPopUpWindow;
	GrainView *ivRootView;
	
	id ivMouseEventMonitor;

	
public:
	GrainPopUpWindow();
	~GrainPopUpWindow();
	
	GrainNSPopUpWindow *getNSPopUpWindow() { return ivNSPopUpWindow; }
	void setView(GrainView *view);
	
	void show(GrainRect rect);
	void hide();

	void setY(real32_t y);
	void moveY(real32_t y);
};



#endif
