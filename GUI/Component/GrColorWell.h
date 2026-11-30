//
//  GrColorWell.h
//  GrLib
//
//  Created by Roald Christesen on 02.05.15.
//

#ifndef __GrColorWell_h__
#define __GrColorWell_h__

#include "GrComponent.h"
#include "GrRGB.h"
#include "GrHSV.h"
#include "GrRect.h"
#include "GrNSColorWell.h"



class GrColorWell : public GrComponent {
	
private:
	GrRGB mColor;

public:
	GrColorWell(const GrRectd &rect) noexcept;
	virtual ~GrColorWell() noexcept;
	
	virtual const char *className() const noexcept override { return "GrColorWell"; }


	static GrColorWell *add(GrView *view, const GrRectd &rect);

	
	virtual void draw(const GrRectd &dirtyRect) noexcept override;
	virtual void setByComponent(GrComponent *component) noexcept override;
	virtual void setColor(const GrRGB &color) noexcept override { mColor = color; needsDisplay(); }

	
	GrNSColorWell *nsColorWell() const noexcept { return (GrNSColorWell *)mNSView; }

	GrRGB color() const noexcept { return mColor; }
	GrHSV hsvColor() const noexcept { return GrHSV(mColor); }

	void setHSVColor(const GrHSV &hsv) noexcept { mColor.set(hsv); needsDisplay(); }
};



#endif  /* __GrColorWell_h__ */
