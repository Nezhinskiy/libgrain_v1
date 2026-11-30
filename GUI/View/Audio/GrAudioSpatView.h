//
//  GrAudioSpatView.h
//  GrLib
//
//  Created by Roald Christesen on 29.06.21.
//  Copyright 2021 Roald Christesen. All rights reserved.
//

#ifndef __GrAudioSpatView_h__
#define __GrAudioSpatView_h__

#include "GrView.h"
#include "GrColor.h"
#include "GrVec3.h"
#include "GrBorder.h"



class GrAudioSpatSys;



class GrAudioSpatView : public GrView {

protected:
	GrAudioSpatSys *mSpatSys = nullptr;
	GrVec3d mEye;
	GrVec3d mRemEye;

public:
	GrAudioSpatView(const GrRectd &rect, i32_t tag = 0);
	~GrAudioSpatView();
	
	virtual const char *className() const noexcept override { return "GrAudioSpatView"; }
    
    static GrAudioSpatView *add(GrView *view, i32_t tag = 0) { return add(view, GrRectd(), tag); }
    static GrAudioSpatView *add(GrView *view, const GrRectd &rect, i32_t tag = 0);


	void setSpatSys(GrAudioSpatSys *spatSys) noexcept;

	virtual void draw(const GrRectd &dirtyRect) noexcept override;
	virtual void handleMouseDown(const GrEvent &event) noexcept override;
	virtual void handleMouseDrag(const GrEvent &event) noexcept override;
};



#endif
