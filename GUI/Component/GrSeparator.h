//
//  GrSeparator.h
//  GrLib
//
//  Created by Roald Christesen on 02.05.15.
//

#ifndef __GrSeparator_h__
#define __GrSeparator_h__

#include "GrComponent.h"



class GrSeparator : public GrComponent {
	
public:
	GrSeparator(const GrRectd &rect) noexcept;
	~GrSeparator() noexcept {}
	
	virtual const char *className() const noexcept override { return "GrSeparator"; }
	
	static GrSeparator *add(GrView *view, const GrRectd &rect);


	virtual void draw(const GrRectd &dirtyRect) noexcept override;
};



#endif  /* __GrSeparator_h__ */
