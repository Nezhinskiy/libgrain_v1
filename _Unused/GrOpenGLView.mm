//
//  GrOpenGLView.mm
//  GrLib
//
//  Created by Roald Christesen on 13.12.2013.
//  Copyright 2013 Roald Christesen. All rights reserved.
//

#import "GrOpenGLView.h"

#include "GrRect.h"
#include "GrTimeStamp.h"
#include "GrMat4.h"
#include "GrGL.h"



GrOpenGLView::GrOpenGLView(const GrRect &rect) noexcept : GrView(nullptr, rect) {
	
	_init(rect);
}



GrOpenGLView::GrOpenGLView(GrComponent *parent, const GrRect &rect) noexcept : GrView(parent, rect) {
	
	_init(rect);
}



GrOpenGLView::~GrOpenGLView() noexcept {
}



void GrOpenGLView::_init(const GrRect &rect) noexcept {
	
	ivUIType = GrUIType::OpenGLView;
	ivNSView = [[GrNSOpenGLView alloc] initForUI:this rect:rect];

	ivFirstKeyComponent = nullptr;
	ivCurrKeyComponent = nullptr;
	ivCanGetFocus = true;
	
	initUIColors();
	
	_ivDrawFunction = nullptr;
}



void GrOpenGLView::makeCurrentContext() noexcept {

	GrNSOpenGLView *nsOpenGLView = (GrNSOpenGLView *)ivNSView;
	CGLLockContext([[nsOpenGLView openGLContext] CGLContextObj]);
	[[nsOpenGLView openGLContext] makeCurrentContext];
}



void GrOpenGLView::flushBuffer() noexcept {

	GrNSOpenGLView *nsOpenGLView = (GrNSOpenGLView *)ivNSView;
	[[nsOpenGLView openGLContext] flushBuffer];
	CGLUnlockContext([[nsOpenGLView openGLContext] CGLContextObj]);
}



bool GrOpenGLView::start() noexcept {
	
	return [((GrNSOpenGLView *)ivNSView) start];
}



bool GrOpenGLView::stop() noexcept {
	
	return [((GrNSOpenGLView *)ivNSView) stop];
}



bool GrOpenGLView::isRunning() const noexcept {
	
	return [((GrNSOpenGLView *)ivNSView) isRunning];
}



void GrOpenGLView::clear(const GrRect &dirtyRect) noexcept {
	
	if (ivClearFlag) {
	
		glClearColor(ivClearColor[0], ivClearColor[1], ivClearColor[2], ivClearColor[3]);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	}
}



void GrOpenGLView::draw(const GrRect &dirtyRect) noexcept {
}



void GrOpenGLView::animationDraw(const GrTimeStamp &timeStamp) noexcept {

	makeCurrentContext();

	
	glEnable(GL_DEPTH_TEST);
	
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glEnable(GL_BLEND);
	
	glEnable(GL_MULTISAMPLE);

	glClearColor(0.0, 0.0, 0.0, 1.0);
	glClear(GL_COLOR_BUFFER_BIT);

	
	static GrTimeStamp t1;
	static GLuint shaderPogram = 0;
	static GLint viewMatrixID = -1;
	static GLint modelMatrixID = -1;
	 
	 
	static GLuint vbo = 0;
	static GLuint vboColors = 0;
	static GLuint vao = 0;
	const static int32_t pointN = 9;
	 
	static GLfloat points[pointN * 3] = {
		0.0f,  0.5f, 0.0f,
	 	0.5f, -0.5f, 0.5f,
	   -0.5f, -0.5f, 0.5f,
		
	   -0.5f,  0.5f, -0.5f,
	 	0.5f,  0.5f, -0.5f,
	 	0.0f, -0.5f, -0.0f,
	 
	   -1.5f,  0.5f, -0.2f,
	   -0.5f,  0.5f, -0.2f,
	 	0.0f, -0.5f,  0.0f,
	};
	 
	static GLfloat colors[pointN * 3] = {
	 
		0.0, 0.0, 0.8,
		0.0, 0.4, 1.0,
		0.0, 0.6, 1.0,
	 
		1.0, 0.0, 0.0,
		1.0, 0.2, 0.0,
		1.0, 0.6, 0.0,
	 
		1.0, 0.0, 0.0,
		1.0, 1.0, 0.0,
		0.0, 1.0, 0.5,
	};
	 
	 
	if (shaderPogram == 0) {
	 
		glGenVertexArrays(1, &vao);
	 	glBindVertexArray(vao);
	 
	 	glGenBuffers(1, &vbo);
	 	glBindBuffer(GL_ARRAY_BUFFER, vbo);
	 	glBufferData(GL_ARRAY_BUFFER, pointN * 3 * sizeof(GLfloat), points, GL_DYNAMIC_DRAW);
	 	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
	 	glEnableVertexAttribArray(0);
	 
	 	glGenBuffers(1, &vboColors);
	 	glBindBuffer(GL_ARRAY_BUFFER, vboColors);
	 	glBufferData(GL_ARRAY_BUFFER, pointN * 3 * sizeof(GLfloat), colors, GL_DYNAMIC_DRAW);
	 	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 0, NULL);
	 	glEnableVertexAttribArray(1);
	 
	 	glBindBuffer(GL_ARRAY_BUFFER, 0);
	 	glBindVertexArray(0);
	 
	 
//		glBindBuffer(GL_ARRAY_BUFFER, vbo);
//		glBindBuffer(GL_ARRAY_BUFFER, vboColors);
//		glEnableVertexAttribArray(1);
//		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
	 
	 
		shaderPogram = GrGL::buildProgramFromBundle(GrApp::getFrameworkBundle(), "cube_vertex", "cube_fragment", nullptr, 0);
	 
		viewMatrixID = glGetUniformLocation(shaderPogram, "view_matrix");
		modelMatrixID = glGetUniformLocation(shaderPogram, "model_matrix");
	}
	 
	GrRect bounds = getBoundsRect();
	glViewport(0, 0, (GLsizei)bounds.ivWidth, (GLsizei)bounds.ivHeight);
	 
	real32_t seconds = t1.measure().getSeconds();
	 
	 
	// append new vertex
	 
	GrMat4f ortho;
	ortho.ortho(-1, 1, -1, 1, 1, -1);
	 
	 
	GrMat4f projection;
	projection.perspective(45.0f + sinf(seconds * M_PI / 6) * 0.0f, getRatio(), 0.01f, 100.0f);
	 
	 
	 
	GrVec3f eye(0, 1.0f + sinf(seconds * M_PI / 6), 4);
	GrVec3f target(0, 0, 0);
	GrVec3f up(0, 1, 0);
	 
	GrMat4f rr;
	rr.rotateY(seconds * 180);
	rr.transformVec3(eye);
	 
	 
	GrMat4f view;
	view.lookAt(eye, target, up);
	 
//	view.identity();
//	view.translateZ(-3);
//	view.rotateY(sinf(seconds * M_PI / 6) * 200.0f);
//	view.rotateX(sinf(seconds * M_PI / 7.234) * 100.0f);

	GrMat4f mv = projection * view;

	GrMat4f model;
//	model.translate(0, 0, -3);
//	model.scaleX(sinf(seconds * M_PI * 3.1f) * 0.6f + 0.5f);
	model.translateX(sinf(seconds * M_PI * 3.1f) * 0.02f);

	glUseProgram(shaderPogram);

	if (viewMatrixID >= 0) {
		glUniformMatrix4fv(viewMatrixID, 1, GL_TRUE, mv.getPtr());
	}

	if (modelMatrixID >= 0) {
	 	glUniformMatrix4fv(modelMatrixID, 1, GL_TRUE, model.getPtr());
	}
	 
	 
//	glBindBuffer(GL_ARRAY_BUFFER, vbo);
//	glBufferSubData(GL_ARRAY_BUFFER, 0, pointN * 3 * sizeof(GLfloat), points);
	 
//	glDisable(GL_CULL_FACE);
	 
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	 
	glBindVertexArray(vao);
	glDrawArrays(GL_TRIANGLES, 0, pointN);

		
	flushBuffer();
}

