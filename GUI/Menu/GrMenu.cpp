//
//  GrMenu.cpp
//  GrLib
//
//  Created by Roald Christesen on 13.05.14.
//

#include "GrMenu.h"
#include "GrComponent.h"
#include "GrApp.h"



GrMenu::GrMenu() noexcept {
	
	mNSMenu = [[GrNSMenu alloc] initForUI:this];
}



GrMenu::~GrMenu() noexcept {

    GrRefListIterator iter(mSubMenus);
	while (auto subMenu = (GrMenu *)iter.next()) {
		delete subMenu;
	}

	[mNSMenu release];
}



NSMenuItem *GrMenu::_addItem(const char *title, i32_t tag) noexcept {
	
	NSMenuItem *menuItem = [mNSMenu addItemWithTitle:[NSString stringWithUTF8String:title]
											   action:@selector(menuAction:)
										keyEquivalent:@""];
	
	[menuItem setTarget:mNSMenu];
	[menuItem setEnabled:YES];
	[menuItem setTag:tag];
	
	NSDictionary *attr = [[NSDictionary alloc] initWithObjectsAndKeys:
		GrApp::defaultUiFont()->getNSFont(), NSFontAttributeName, nil];
	
	NSAttributedString *attrTitle = [[NSAttributedString alloc] initWithString:[menuItem title] attributes:attr];
	[menuItem setAttributedTitle:attrTitle];
	[attr release];

	mCurrentItemIndex++;

	return menuItem;
}



void GrMenu::addItem(const char *title, i32_t tag) noexcept {
	
	_addItem(title, tag);
}



void GrMenu::addSeparator() noexcept {
	
	[mNSMenu addItem:[NSMenuItem separatorItem]];
	mCurrentItemIndex++;
}



GrMenu *GrMenu::addSubMenu(const char *title, i32_t menuID) noexcept {

	GrMenu *subMenu = nullptr;

    subMenu = new GrMenu();
    if (subMenu != nullptr) {
        subMenu->mMenuID = menuID;
        mSubMenus.addRef(subMenu);

        NSMenuItem *menuItem = _addItem(title, -1);
        [menuItem setSubmenu:subMenu->mNSMenu];
    }
	
    return subMenu;
}



GrMenu *GrMenu::getSubMenu(i32_t menuID) noexcept {
	
    GrRefListIterator iter(mSubMenus);
    while (auto subMenu = (GrMenu *)iter.next()) {
        if (subMenu->mMenuID == menuID) {
            return subMenu;
        }
    }
	
	return nullptr;
}



void GrMenu::setItemEnabled(i32_t tag, bool enabled) noexcept {

	if (mNSMenu != nil) {
		NSMenuItem *item = [mNSMenu itemWithTag:tag];
		if (item != nil) {
			[item setEnabled:enabled];
			return;
		}
		
        GrRefListIterator iter(mSubMenus);
		while (auto subMenu = (GrMenu *)iter.next()) {
			subMenu->setItemEnabled(tag, enabled);
		}
	}
}



void GrMenu::setItemState(i32_t tag, ItemState state) noexcept {

	if (mNSMenu != nil) {
		NSMenuItem *item = [mNSMenu itemWithTag:tag];
		if (item != nil) {
			[item setState:(NSControlStateValue)state];
		}
	}
}



void GrMenu::popUp(GrComponent *component, GrVec2d pos) noexcept {

	if (component) {
	
		[mNSMenu popUpMenuPositioningItem:nil
								atLocation:pos.nsPoint()
									inView:component->nsView()];
	}
}



void GrMenu::setAction(GrMenuAction action, GrOb *infoObject, bool includeSubMenus) noexcept {
	
	mAction = action;
	mActionInfoObject = infoObject;
	
	if (includeSubMenus == true) {
        GrRefListIterator iter(mSubMenus);
		while (auto subMenu = (GrMenu *)iter.next()) {
			subMenu->setAction(action, infoObject, includeSubMenus);
		}
	}
}



void GrMenu::fireAction(i32_t tag) noexcept {

	if (mAction) {
		mAction(this, tag, mActionInfoObject);
	}
}


