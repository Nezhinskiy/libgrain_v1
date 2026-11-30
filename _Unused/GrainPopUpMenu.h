//
//  GrainPopUpMenu.h
//  GrainLib
//
//  Created by Roald Christesen on 17.01.16.
//
//

#ifndef __GrainPopUpMenu_h__
#define __GrainPopUpMenu_h__



#include "GrainRefOb.h"
#include "GrainFont.h"
#include "GrainView.h"



class GrainPopUpMenu;
class GrainPopUpWindow;



typedef void (*GrainPopUpMenuAction)(GrainPopUpMenu *popUpMenu, int32_t tag, void *infoPtr);



class GrainPopUpMenuItem {

	friend class GrainPopUpMenu;
	friend class GrainPopUpMenuView;
	friend class GrainPopUpButton;

public:
	enum class Type {
		Action = 0,
		Title,
		Separator,
		Check,
		SubMenu,
		PopUpButtonItem
	};
	
protected:
	Type ivType;
	GrainRect ivRect;
	char *ivTitle;
	bool ivEnabled;
	bool ivVisibility;
	int32_t ivRadioGroup;
	int32_t ivTag;

	GrainPopUpMenu *ivPopUpMenu;
	GrainPopUpMenuItem *ivNextItem;


public:
	GrainPopUpMenuItem(GrainPopUpMenu *popUpMenu, const char *title, int32_t tag, Type type);
	~GrainPopUpMenuItem();

	const char *getTitle() { return ivTitle; }
	
	void setEnabled(bool enabled) { ivEnabled = enabled; }
	void disable() { setEnabled(false); }
	void enable() { setEnabled(true); }
	
	bool hit(GrainVec2 *pos);
	
	void draw(GrainPopUpMenu *popUpMenu);
	
	void setAction();	// TODO: ...
};



class GrainPopUpMenuView : public GrainView {

protected:
	GrainPopUpMenu *ivPopUpMenu;
	
public:
	GrainPopUpMenuView(GrainPopUpMenu *popUpMenu);
	~GrainPopUpMenuView();
	
	virtual const char *getClassName() { return "GrainPopUpMenuView"; }
	virtual int32_t getClassID() { return (int32_t)GrainClassID::GrainPopUpMenuView; }

	virtual void draw(GrainRect dirtyRect);
	virtual void handleMouseDown(GrainUIEvent *event);
	virtual void handleMouseDrag(GrainUIEvent *event);
	virtual void handleScrollWheel(GrainUIEvent *event);
	virtual void handleMouseEntered(GrainUIEvent *event);
	virtual void handleMouseExited(GrainUIEvent *event);
	virtual void handleMouseMoved(GrainUIEvent *event);
	virtual void handleKeyDown(GrainUIEvent *event);

	void _mouseChanged();
};



class GrainPopUpMenu : GrainRefOb {

	friend class GrainPopUpMenuItem;
	friend class GrainPopUpMenuView;
	friend class GrainPopUpButton;

protected:
	GrainPopUpWindow *ivPopUpWindow;
	GrainPopUpMenuView *ivView;
	GrainPopUpMenuItem *ivFirstItem;
	GrainFont *ivFont;
	
	GrainRGB ivBGColor;
	GrainRGB ivBGColorSelected;
	GrainRGB ivFGColor;
	GrainRGB ivFGColorSelected;

	real32_t ivCornerRadius;
	real32_t ivFontHeight;
	real32_t ivItemHeight;
	real32_t ivTextSpacing;
	real32_t ivWidth;
	real32_t ivHeight;

	GrainPopUpMenuItem *ivHighlightedItem;

	GrainPopUpMenuAction ivAction;
	void *ivActionInfoPtr;
	
	bool _ivMustUpdateDimensions;


public:
	GrainPopUpMenu();
	~GrainPopUpMenu();

	virtual const char *getClassName() { return "GrainPopUpMenu"; }


	GrainPopUpMenuItem *getFirstItem() { return ivFirstItem; }
	GrainPopUpMenuItem *getLastItem();

	GrainPopUpMenuItem *addItem(const char *title, int32_t tag = 0, GrainPopUpMenuItem::Type type = GrainPopUpMenuItem::Type::Action);
	GrainPopUpMenuItem *addTitle(const char *title) { return addItem(title, 0, GrainPopUpMenuItem::Type::Title); }
	GrainPopUpMenuItem *addSeparator() { return addItem(nullptr, 0, GrainPopUpMenuItem::Type::Separator); }

	GrainPopUpMenuItem *getItemAtPos(GrainVec2 *pos);
	GrainPopUpMenuItem *getItemWithTag(int32_t tag);

	real32_t getTextSpacing() { return ivTextSpacing; }
	real32_t getFontHeight() { return ivFontHeight; }
	real32_t getItemHeight() { return ivItemHeight; }
	
	void setAction(GrainPopUpMenuAction action, void *infoPtr);
	void fireAction(GrainPopUpMenuItem *item);

	bool hasFont() { return ivFont != nullptr; }
	GrainFont *getFont() { return ivFont != nullptr ? ivFont : GrainApp::getDefaultUIFontPtr(); }
	
	void _updateFontDependent();
	void _updateDimensions(real32_t minWidth);

	void show(GrainUIObject *object, int32_t selectedTag, real32_t minWidth);
	void hide();
};




#endif
