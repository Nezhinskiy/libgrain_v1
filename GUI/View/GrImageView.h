//
//  GrImageView.h
//  GrLib
//
//  Created by Roald Christesen on 01.04.16.
//  Copyright (c) 2016 Roald Christesen. All rights reserved.
//

#ifndef __GrImageView_h__
#define __GrImageView_h__

#import "GrScrollView.h"



class GrImage;

// TODO:!!!!

class GrImageView : public GrScrollView {

protected:
	GrImage *mImage;
	
	
public:
	GrImageView(GrComponent *parent, const GrRectd &rect);
	~GrImageView();

	virtual const char *className() const noexcept override { return "GrImageView"; }

	virtual void draw(const GrRectd &dirtyRect) noexcept override;
	virtual void handleMouseDown(const GrEvent &event) noexcept override;
	virtual void handleMouseDrag(const GrEvent &event) noexcept override;
	virtual void handleMouseUp(const GrEvent &event) noexcept override;
	
	void setImage(GrImage *image) noexcept;
};



#endif
