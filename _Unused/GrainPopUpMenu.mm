//
//  GrainPopUpMenu.mm
//  GrainLib
//
//  Created by Roald Christesen on 17.01.16.
//
//

#include "GrainPopUpMenu.h"
#include "GrainPopUpWindow.h"
#include "GrainDraw.h"
#include "GrainPositioningRect.h"



GrainPopUpMenuItem::GrainPopUpMenuItem(GrainPopUpMenu *popUpMenu, const char *title, int32_t tag, Type type) {

	ivType = type;
	ivTitle = title != nullptr ? strdup(title) : nullptr;
	
	ivEnabled = true;
	ivEnabled = true;
	ivVisibility = true;
	ivRadioGroup = 0;
	ivTag = tag;

	ivPopUpMenu = popUpMenu;
	ivNextItem = nullptr;
}



GrainPopUpMenuItem::~GrainPopUpMenuItem() {
	
}



bool GrainPopUpMenuItem::hit(GrainVec2 *pos) {
	return pos == nullptr ? false : ivRect.hit(pos);
}



void GrainPopUpMenuItem::draw(GrainPopUpMenu *popUpMenu) {

	if (ivVisibility) {

		bool textFlag = true;
		real32_t blendFactor = 0.0f;
		bool highlighted = false;
		
		switch (ivType) {
			case Type::Action:
			case Type::Check:
			case Type::SubMenu:
			case Type::PopUpButtonItem:
				highlighted = popUpMenu->ivHighlightedItem == this;
				break;
				
			case Type::Title:
				blendFactor = 0.65f;
				break;
				
			case Type::Separator:
				blendFactor = 0.8f;
				textFlag = false;
				break;
		}

		GrainRGB bgColor = highlighted ? ivPopUpMenu->ivBGColorSelected : ivPopUpMenu->ivBGColor;
		GrainRGB fgColor = highlighted ? ivPopUpMenu->ivFGColorSelected : ivPopUpMenu->ivFGColor;
		
		if (!ivEnabled)
			blendFactor = 0.65f;

		if (blendFactor > 0.0f)
			fgColor.blend(bgColor, blendFactor);
		
		bgColor.setFillColor();
		ivRect.fillRect();

		if (ivType == Type::Separator) {
			fgColor.setFillColor();
			GrainRect(0, roundf(ivRect.getCenterY()), ivPopUpMenu->ivWidth, 1.0f).fillRect();
		}

		if (textFlag && ivTitle != nullptr) {
			GrainFont *font = ivPopUpMenu->getFont();
			if (font != nullptr) {

				GrainRect textRect = ivRect;
				textRect.insetLeft(ivPopUpMenu->ivTextSpacing);
				textRect.drawText(ivTitle, font, &fgColor, 1.0f, 0.0f, GrainAlignment::Left, 0.0f);
			}
		}
	}
}



GrainPopUpMenuView::GrainPopUpMenuView(GrainPopUpMenu *popUpMenu) : GrainView(GrainRect(0, 0, 0, 0)) {

	ivCanGetFocus = true;
	ivPopUpMenu = popUpMenu;
	setFillBGFlag(false);
}



GrainPopUpMenuView::~GrainPopUpMenuView() {
}



void GrainPopUpMenuView::draw(GrainRect dirtyRect) {

	GrainDraw::saveState();

	//

	GrainVec2 mousePos = getMousePos();
	
	GrainPopUpMenuItem *item = ivPopUpMenu->getItemAtPos(&mousePos);
	if (item != ivPopUpMenu->ivHighlightedItem)
		ivPopUpMenu->ivHighlightedItem = item;
	
	//

	GrainRect boundsRect = getBoundsRect();
	
	GrainDraw::setClearColor();
	NSRectFill(NSMakeRect(0, 0, 100000, 100000));	// TODO: ...

	ivPopUpMenu->ivBGColor.setFillColor();
	boundsRect.fillRect(ivPopUpMenu->ivCornerRadius);

	if (ivPopUpMenu != nullptr) {

		GrainPopUpMenuItem *item = ivPopUpMenu->ivFirstItem;
		while (item != nullptr) {
			item->draw(ivPopUpMenu);
			item = item->ivNextItem;
		}
	}
	
	GrainDraw::restoreState();
}



void GrainPopUpMenuView::handleMouseDown(GrainUIEvent *event) {

	if (ivPopUpMenu->ivHighlightedItem != nullptr) {
		switch (ivPopUpMenu->ivHighlightedItem->ivType) {
			case GrainPopUpMenuItem::Type::Action:
			case GrainPopUpMenuItem::Type::PopUpButtonItem:
				ivPopUpMenu->fireAction(ivPopUpMenu->ivHighlightedItem);
				break;

			default:
				break;
		}
	}
	
	ivPopUpMenu->hide();
}



void GrainPopUpMenuView::handleMouseDrag(GrainUIEvent *event) {
	_mouseChanged();
}



void GrainPopUpMenuView::handleScrollWheel(GrainUIEvent *event) {

	real32_t mouseY = event->getMousePos().ivY;
	real32_t delta = -event->getDeltaY() * 4.0f;

	real32_t y = Grain::clampReal32(mouseY + delta, 10, getHeight() - 10);
	delta = y - mouseY;

	ivPopUpMenu->ivPopUpWindow->moveY(delta);
	_mouseChanged();
}


void GrainPopUpMenuView::handleMouseEntered(GrainUIEvent *event) { _mouseChanged(); }
void GrainPopUpMenuView::handleMouseExited(GrainUIEvent *event) { _mouseChanged(); }
void GrainPopUpMenuView::handleMouseMoved(GrainUIEvent *event) { _mouseChanged(); }



void GrainPopUpMenuView::_mouseChanged() {
	
	GrainVec2 mousePos = getMousePos();

	GrainPopUpMenuItem *item = ivPopUpMenu->getItemAtPos(&mousePos);
	if (item != ivPopUpMenu->ivHighlightedItem) {
		ivPopUpMenu->ivHighlightedItem = item;
		needsDisplay();
	}
}



void GrainPopUpMenuView::handleKeyDown(GrainUIEvent *event) {
	
	if (event->getKeyCharactersCount() == 1) {
		
		event->writeLog();
		
		switch (event->getKeyChar()) {
			case 27:	// Escape
				ivPopUpMenu->ivPopUpWindow->hide();
				break;
		}
	}
}





GrainPopUpMenu::GrainPopUpMenu() {
	
	ivPopUpWindow = new GrainPopUpWindow();
	ivView = new GrainPopUpMenuView(this);
	ivPopUpWindow->setView(ivView);

	ivFirstItem = nullptr;

	ivFont = nullptr;
	
	ivBGColor.set(0.8f);
	ivBGColorSelected = GrainApp::getSelectionColor();

	if (ivBGColor.getGrey() > 0.5f)
		ivFGColor.set(0.1f);
	else
		ivFGColor.set(0.9f);

	if (ivBGColorSelected.getGrey() > 0.5f)
		ivFGColorSelected.set(0.1f);
	else
		ivFGColorSelected.set(0.9f);

	ivCornerRadius = 4.0f;
	ivFontHeight = 0.0f;
	ivItemHeight = 0.0f;
	ivTextSpacing = 0.0f;
	ivWidth = 0.0f;
	ivHeight = 0.0f;
	
	ivHighlightedItem = nullptr;
	ivAction = nullptr;

	_ivMustUpdateDimensions = true;
	
	_updateFontDependent();
}



GrainPopUpMenu::~GrainPopUpMenu() {
	
}



GrainPopUpMenuItem *GrainPopUpMenu::getLastItem() {
	if (ivFirstItem != nullptr) {
		GrainPopUpMenuItem *item = ivFirstItem;
		while (item->ivNextItem != nullptr) {
			item = item->ivNextItem;
		}

		return item;
	}
	
	return nullptr;
}



GrainPopUpMenuItem *GrainPopUpMenu::addItem(const char *title, int32_t tag, GrainPopUpMenuItem::Type type) {
	
	GrainPopUpMenuItem *item = new GrainPopUpMenuItem(this, title, tag, type);
	if (item != nullptr) {
		if (ivFirstItem == nullptr) {
			ivFirstItem = item;
		}
		else {
			GrainPopUpMenuItem *lastItem = getLastItem();
			if (lastItem != nullptr) {
				lastItem->ivNextItem = item;
			}
		}
		
		_ivMustUpdateDimensions = true;
	}

	return item;
}



void GrainPopUpMenu::setAction(GrainPopUpMenuAction action, void *infoPtr) {
	ivAction = action;
	ivActionInfoPtr = infoPtr;
}



void GrainPopUpMenu::fireAction(GrainPopUpMenuItem *item) {
	if (ivAction != nullptr && item != nullptr)
		ivAction(this, item->ivTag, ivActionInfoPtr);
}



GrainPopUpMenuItem *GrainPopUpMenu::getItemAtPos(GrainVec2 *pos) {
	
	if (pos != nullptr) {
		GrainPopUpMenuItem *item = ivFirstItem;
		while (item != nullptr) {
			if (item->hit(pos))
				return item;
			item = item->ivNextItem;
		}
	}

	return nullptr;
}



GrainPopUpMenuItem *GrainPopUpMenu::getItemWithTag(int32_t tag) {
	
	GrainPopUpMenuItem *item = ivFirstItem;
	while (item != nullptr) {
		if (item->ivTag == tag)
			return item;
		item = item->ivNextItem;
	}
	
	return nullptr;
}

	

void GrainPopUpMenu::_updateFontDependent() {

	GrainFont *font = getFont();
	if (font == nullptr) {
		ivFontHeight = ivItemHeight = 0.0f;
		return;
	}
	
	ivFontHeight = font->getAscent() + font->getDescent();
	ivItemHeight = ceil(ivFontHeight * 1.35f);
	ivTextSpacing = ceil(ivFontHeight / 2);
}



void GrainPopUpMenu::_updateDimensions(real32_t minWidth) {

	if (!_ivMustUpdateDimensions)
		return;
	
	ivWidth = 0.0f;
	ivHeight = ivCornerRadius * 2;

	GrainFont *font = getFont();
	if (font == nullptr)
		return;

	real32_t y = ivCornerRadius;

	GrainPopUpMenuItem *item = ivFirstItem;
	while (item != nullptr) {
		if (item->ivVisibility) {
			item->ivRect.ivY = y;
			item->ivRect.ivHeight = ivItemHeight;
			real32_t w = GrainDraw::getTextWidth(item->ivTitle, font);
			if (w > ivWidth)
				ivWidth = w;
			ivHeight += ivItemHeight;
			y += ivItemHeight;
		}
		
		item = item->ivNextItem;
	}
	
	ivWidth = ceil(ivWidth + ivTextSpacing * 2);
	if (ivWidth < minWidth)
		ivWidth = minWidth;

	item = ivFirstItem;
	while (item != nullptr) {
		if (item->ivVisibility) {
			item->ivRect.ivX = 0.0f;
			item->ivRect.ivWidth = ivWidth;
		}
		
		item = item->ivNextItem;
	}
	

	_ivMustUpdateDimensions = false;
}



void GrainPopUpMenu::show(GrainUIObject *object, int32_t selectedTag, real32_t minWidth) {

	if (object != nullptr) {
		
		_updateDimensions(minWidth);
		ivHighlightedItem = nullptr;
	
		GrainVec2 pos = object->getScreenPos();

		int32_t index = 0;
		GrainPopUpMenuItem *item = ivFirstItem;
		while (item != nullptr) {
			if (item->ivVisibility) {
				if (item->ivTag == selectedTag)
					break;
				index++;
			}
			
			item = item->ivNextItem;
		}

		real32_t y =
			pos.ivY - ivHeight +
			index * ivItemHeight +
			ivCornerRadius -
			round((object->getHeight() - ivItemHeight) / 2) + 1;

		ivPopUpWindow->show(GrainRect(pos.ivX, y, ivWidth, ivHeight));
	}
}



void GrainPopUpMenu::hide() {
	ivPopUpWindow->hide();
}

