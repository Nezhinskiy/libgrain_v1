//
//  GrOpenGLView.h
//  GrLib
//
//  Created by Roald Christesen on 13.12.13.
//  Copyright 2013 Roald Christesen. All rights reserved.
//

#ifndef __GrOpenGLView_h__
#define __GrOpenGLView_h__


#import <Foundation/Foundation.h>

#import <OpenGL/gl3.h>

#include "Gr.h"
#include "GrView.h"
#include "GrTimeStamp.h"
#include "GrNSOpenGLView.h"



class GrOpenGLView : public GrView {

protected:
	bool ivClearFlag = true;
	bool ivDepthBufferFlag = true;
	int32_t ivDepthBufferBits = 32;
	real32_t ivClearColor[4] = { 0.8f, 0.4f, 0.2f, 1.0f };

public:
	GrOpenGLView(const GrRect &rect) noexcept;
	GrOpenGLView(GrComponent *parent, const GrRect &rect) noexcept;
	virtual ~GrOpenGLView() noexcept;

	void _init(const GrRect &rect) noexcept;

	
	bool getClearFlag() const noexcept { return ivClearFlag; }
	bool getDepthBufferFlag() const noexcept { return ivDepthBufferFlag; }
	int32_t getDepthBufferBits() const noexcept { return ivDepthBufferBits; }

	void makeCurrentContext() noexcept;
	void flushBuffer() noexcept;

	bool start() noexcept;
	bool stop() noexcept;
	bool isRunning() const noexcept;

	virtual void clear(const GrRect &dirtyRect) noexcept;
	virtual void draw(const GrRect &dirtyRect) noexcept;
	virtual void animationDraw(const GrTimeStamp &timeStamp) noexcept;
};


#endif
