//
//  GrPopUpButton.cpp
//  GrLib
//
//  Created by Roald Christesen on 16.02.14.
//

#include "GrPopUpButton.h"
#include "GrGraphicContext.h"
#include "GrView.h"
#include "GrLook.h"
#include "GrNSPopUpButton.h"



GrPopUpButton::GrPopUpButton(const GrRectd &rect, i32_t tag) noexcept : GrComponent(rect, tag) {
	
	mComponentType = GrComponentType::PopUpButton;
	mRadius = GrApp::defaultCornerRadius();

	mFont = GrApp::defaultUiFont();
	mTextAlignment = GrAlignment::Left;

	mNSView = [[GrNSPopUpButton alloc] initForUI:this rect:rect];

	setRect(rect);
}



GrPopUpButton::~GrPopUpButton() noexcept {
}



GrPopUpButton *GrPopUpButton::add(GrView *view, const GrRectd &rect, i32_t tag) {

	return (GrPopUpButton *)GrComponent::addComponentToView((GrComponent *)new GrPopUpButton(rect, tag), view);
}



bool GrPopUpButton::setValue(const GrFix &value) noexcept {

	return setValueInt(value.int32());
}



bool GrPopUpButton::setValueInt(i32_t value) noexcept {

	if (value != mValue) {
		mValue = value;
		[(GrNSPopUpButton *)mNSView selectItemWithTag:value];
		return true;
	}
	
	return false;
}



void GrPopUpButton::_itemAction(i32_t value) noexcept {

	if (value != mValue) {
		mValue = value;
		if (mAction) {
			mAction(this, mTag, mActionInfoPtr);
		}
	}
}



void GrPopUpButton::addItem(const char *title, i32_t tag) noexcept {
	
	NSMenu *nsMenu = [(GrNSPopUpButton *)mNSView menu];
	
	
	NSDictionary *attr = [[NSDictionary alloc] initWithObjectsAndKeys:mFont->getNSFont(), NSFontAttributeName, nil];
	NSAttributedString *attrStr = [[NSAttributedString alloc] initWithString:[NSString stringWithUTF8String:title]
																  attributes:attr];

	NSMenuItem *nsMenuItem = [[NSMenuItem alloc] initWithTitle:[NSString stringWithUTF8String:title]
														action:nil
												 keyEquivalent:@""];
	
	if (mValue < 0 && tag >= 0)
		mValue = tag;
	
	[nsMenuItem setTarget:nsView()];
	[nsMenuItem setAction:@selector(itemAction:)];
	[nsMenuItem setTag:tag];
	[nsMenuItem setEnabled:YES];
	
	[nsMenuItem setAttributedTitle:attrStr];
	[nsMenu addItem:nsMenuItem];

	[attr release];
	[attrStr release];
	[nsMenuItem release];
}



void GrPopUpButton::addSeparator() noexcept {
	
	[[(GrNSPopUpButton *)mNSView menu] addItem:[NSMenuItem separatorItem]];
}
