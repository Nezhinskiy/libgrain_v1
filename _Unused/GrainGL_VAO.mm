//
//  GrainGL_VAO.mm
//  GrainLib
//
//  Created by Roald Christesen on 18.12.2013.
//  Copyright 2013 Roald Christesen. All rights reserved.
//

#import "GrainGL_VAO.h"



GrainGL_VAO::GrainGL_VAO(GLuint programID, int16_t vboLength) {

	ivVaoID = 0;		// Not used
	
	ivVboLength = vboLength;
	ivVboIDs = (GLuint *)malloc((size_t)vboLength * sizeof(GLuint));

	ivIboID = 0;
	
	ivProgramID = programID;
	ivSavedProgramID = 0;

	ivDrawDepth = 0;
}



GrainGL_VAO::~GrainGL_VAO() {

	if (ivVaoID > 0) {
		glDeleteVertexArrays(1, &ivVaoID);
		glDeleteBuffers(ivVboLength, &ivVboIDs[0]);
		glDeleteBuffers(1, &ivIboID);
	}

	free(ivVboIDs);
}



void GrainGL_VAO::setProgram(GLuint programID) {
	ivProgramID = programID;
}



bool GrainGL_VAO::beginSetup() {

	if (ivVaoID == 0) {		// Generate VAO and VBOs only if necessary
		glGenVertexArrays(1, &ivVaoID);
		glGenBuffers(ivVboLength, &ivVboIDs[0]);
		glGenBuffers(1, &ivIboID);
	}

	glBindVertexArray(ivVaoID);
	
	return true;
}



bool GrainGL_VAO::endSetup() {

	glBindVertexArray(0);
	return true;
}



void GrainGL_VAO::beginDrawing() {

	if (ivDrawDepth == 0) {
		glGetIntegerv(GL_CURRENT_PROGRAM, (GLint *)&ivSavedProgramID);
		glUseProgram(ivProgramID);
		glBindVertexArray(ivVaoID);
	}

	ivDrawDepth++;
}



void GrainGL_VAO::endDrawing() {

	if (ivDrawDepth < 1)
		return;

	ivDrawDepth--;
	if (ivDrawDepth == 0) {
		glBindVertexArray(0);
		glUseProgram(ivSavedProgramID);
	}
}



GLuint GrainGL_VAO::getVBO(int32_t index) {

	if (index >= ivVboLength)
		return 0;
	
	return ivVboIDs[index];
}



GLint GrainGL_VAO::getAttribLocation(const char *name) {
	return glGetAttribLocation(ivProgramID, name);
}



GLint GrainGL_VAO::enableVertexAttribArray(const char *name) {

	GLint attribLocation = getAttribLocation(name);
	glEnableVertexAttribArray((GLuint)attribLocation);
	
	return attribLocation;
}




