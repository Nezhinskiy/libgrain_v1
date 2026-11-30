//
//  GrButton.h
//  GrLib
//
//  Created by Roald Christesen on 02.05.15.
//

#ifndef __GrButton_h__
#define __GrButton_h__

#include "GrComponent.h"



class GrButton : public GrComponent {

protected:
	i32_t mRadioGroup = 0;
	i32_t mRadioValue = 0;
	bool mDrawAsButton = true;


public:
	GrButton(const GrRectd &rect, const char *text) noexcept : GrButton(rect, text, 0) {}
	GrButton(const GrRectd &rect, const char *text, i32_t tag) noexcept;
	virtual ~GrButton() noexcept {}
	
	virtual const char *className() const noexcept override { return "GrButton"; }

	
	static GrButton *add(GrView *view, const GrRectd &rect, const char *text, i32_t tag = 0);
	static GrButton *addSmall(GrView *view, const GrRectd &rect, const char *text, i32_t tag = 0);

	
	virtual void draw(const GrRectd &dirtyRect) noexcept override;
	virtual void setSelected(bool selected) noexcept override;

	virtual i32_t radioGroup() const noexcept override { return mRadioGroup; }
	virtual i32_t radioValue() const noexcept override { return mRadioValue; }
	virtual bool doesDrawAsButton() const noexcept override { return mDrawAsButton; }

	virtual void setRadioGroup(i32_t radioGroup) noexcept override { mRadioGroup = radioGroup; }
	virtual void setRadioValue(i32_t radioValue) noexcept override { mRadioValue = radioValue; }
	virtual void setDrawAsButton(bool drawAsButton) noexcept override { mDrawAsButton = drawAsButton; needsDisplay(); }
	
	virtual void handleMouseDown(const GrEvent &event) noexcept override;
	virtual void handleMouseDrag(const GrEvent &event) noexcept override;
	virtual void handleMouseUp(const GrEvent &event) noexcept override;

	bool isPopUpButton() const noexcept { return mComponentType == GrComponentType::PopUpButton; }
};



#endif  /* __GrButton_h__ */
