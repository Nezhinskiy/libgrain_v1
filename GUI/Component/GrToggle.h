//
//  GrToggle.h
//  GrLib
//
//  Created by Roald Christesen on 02.05.15.
//

#ifndef __GrToggle_h__
#define __GrToggle_h__



#include "GrCheckBox.h"



class GrToggle : public GrCheckBox {
	
private:	

public:
	GrToggle(const GrRectd &rect, i32_t tag) noexcept;
	virtual ~GrToggle() noexcept;
	
	virtual const char *className() const noexcept override{ return "GrToggle"; }

	static GrToggle *add(GrView *view, const GrRectd &rect, i32_t tag = 0);

	virtual void draw(const GrRectd &dirtyRect) noexcept override;
	
};



#endif  /* __GrToggle_h__ */
