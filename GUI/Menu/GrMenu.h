//
//  GrMenu.h
//  GrLib
//
//  Created by Roald Christesen on 13.05.14.
//

#ifndef __GrMenu_h__
#define __GrMenu_h__

#include "GrOb.h"
#include "GrNSMenu.h"
#include "GrVec2.h"
#include "GrRefList.h"



typedef void (*GrMenuAction)(GrMenu *menu, i32_t tag, void *infoPtr);



class GrComponent;



class GrMenu : public GrOb {

public:
	enum class ItemState {
		Mixed = -1,
		Off = 0,
		On
	};
	
	
protected:
	GrNSMenu *mNSMenu = nil;
	i32_t mCurrentItemIndex = 0;
    GrRefList mSubMenus;
	GrMenuAction mAction = nullptr;
	GrOb *mActionInfoObject = nullptr;
	i32_t mMenuID = 0;
	
public:
	GrMenu() noexcept;
	~GrMenu() noexcept;
	
	virtual const char *className() const noexcept override { return "GrMenu"; }

	NSMenuItem *_addItem(const char *title, i32_t tag) noexcept;
	void addItem(const char *title, i32_t tag) noexcept;
	void addSeparator() noexcept;
	GrMenu *addSubMenu(const char *title, i32_t menuID = 0) noexcept;

	GrMenu *getSubMenu(i32_t menuID) noexcept;

	void setItemEnabled(i32_t tag, bool enabled) noexcept;
	void setItemState(i32_t tag, ItemState state) noexcept;

	void popUp(GrComponent *component, GrVec2d pos) noexcept;

	void setAction(GrMenuAction action, GrOb *infoObject, bool includeSubMenus = true) noexcept;
	void fireAction(i32_t tag) noexcept;
};



#endif  /* __GrMenu_h__ */
