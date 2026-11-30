//
//  GrLabel.h
//  GrLib
//
//  Created by Roald Christesen on 02.05.15.
//

#ifndef __GrLabel_h__
#define __GrLabel_h__

#include "GrComponent.h"



class GrLabel : public GrComponent {
	
public:
	GrLabel(const GrRectd &rect, const char *text, GrAlignment textAlignment, i32_t tag = 0) noexcept;
	~GrLabel() noexcept {}
	
	virtual const char *className() const noexcept override { return "GrLabel"; }
	

	static GrLabel *add(GrView *view, const GrRectd &rect, const char *text, GrAlignment alignment = GrAlignment::Left, i32_t tag = 0);
	static GrLabel *addSmall(GrView *view, const GrRectd &rect, const char *text, GrAlignment alignment = GrAlignment::Left, i32_t tag = 0);

	
	virtual void draw(const GrRectd &dirtyRect) noexcept override;
};



#endif  /* __GrLabel_h__ */
