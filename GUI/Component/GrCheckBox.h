//
//  GrCheckBox.h
//  GrLib
//
//  Created by Roald Christesen on 02.05.15.
//

#ifndef __GrCheckBox_h__
#define __GrCheckBox_h__

#include "GrButton.h"



class GrCheckBox : public GrButton {

protected:
	r32_t mCheckSize;
	

public:
	GrCheckBox(const GrRectd &rect, const char *text, i32_t tag) noexcept;
	virtual ~GrCheckBox() noexcept {}
	
	virtual const char *className() const noexcept override { return "GrCheckBox"; }


	static GrCheckBox *add(GrView *view, const GrRectd &rect, i32_t tag = 0);
	static GrCheckBox *add(GrView *view, const GrRectd &rect, const char *text, i32_t tag = 0);
	static GrCheckBox *add(GrView *view, const GrRectd &rect, const char *text, i32_t radioGroup, i32_t radioValue, i32_t tag = 0);

	
	virtual r32_t checkSize() const noexcept { return mCheckSize; }
	virtual void setCheckSize(r32_t checkSize) noexcept { mCheckSize = checkSize; needsDisplay(); }
	
	
	i32_t selectedRadioValue() const noexcept;

	
	virtual void draw(const GrRectd &dirtyRect) noexcept override;
};



#endif  /* __GrCheckBox_h__ */
