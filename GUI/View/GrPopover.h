//
//  GrPopover.h
//  GrLib
//
//  Created by Roald Christesen on 04.05.17.
//

#ifndef __GrPopover_h__
#define __GrPopover_h__

#include "GrOb.h"
#include "GrRect.h"
#include "GrComponent.h"
#include "GrView.h"
#include "GrNSPopoverView.h"



class GrPopover : public GrOb {
	
public:
	enum class Behavior {
		ApplicationDefined = 0,
		Transient,
		Semitransient
	};
	
private:
	GrNSPopoverRootView *_mRootView = nil;
	NSViewController *_mViewController = nil;
	NSPopover *_mNSPopover = nil;
	
public:
	GrPopover() noexcept;
	~GrPopover() noexcept;
	
	void setView(GrView *view) noexcept;
	void setBehavior(Behavior behavior) noexcept;
	void showRelativeToComponent(GrComponent *component) noexcept;
	void close() noexcept;
};



#endif  /* __GrPopover_h__ */
