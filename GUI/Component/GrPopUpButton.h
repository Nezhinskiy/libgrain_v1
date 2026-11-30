//
//  GrPopUpButton.h
//  GrLib
//
//  Created by Roald Christesen on 16.02.14.
//

#ifndef __GrPopUpButton_h__
#define __GrPopUpButton_h__



#include "GrComponent.h"



@class GrNSPopUpButton;	// TODO???



class GrPopUpButton : public GrComponent {

protected:
//	GrNSPopUpButton *mNSPopupButton = nil;	// TODO:!!!!! Raus?
	i32_t mValue = -1;

public:
	GrPopUpButton(const GrRectd &rect, i32_t tag = 0) noexcept;
	~GrPopUpButton() noexcept;

	virtual const char *className() const noexcept override { return "GrPopUpButton"; }
	
	
	static GrPopUpButton *add(GrView *view, const GrRectd &rect, i32_t tag = 0);
	

	virtual i32_t valueAsInt32() const noexcept override { return mValue; }
	virtual bool setValue(const GrFix &value) noexcept override;
	virtual bool setValueInt(i32_t value) noexcept override;

	void _itemAction(i32_t value) noexcept;
	
	
	void addItem(const char *title, i32_t tag) noexcept;
	void addSeparator() noexcept;
};


#endif  /* __GrPopUpButton_h__ */
