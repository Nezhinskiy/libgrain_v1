//
//  GrainGL_VAO.h
//  GrainLib
//
//  Created by Roald Christesen on 19.12.2013.
//  Copyright 2013 Roald Christesen. All rights reserved.
//

#ifndef __GrainGL_VAO_h__
#define __GrainGL_VAO_h__



#import <Foundation/Foundation.h>

#import <OpenGL/OpenGL.h>
#import <OpenGL/gl3.h>
#import <OpenGL/CGLTypes.h>
#import <OpenGL/CGLCurrent.h>
#import <GLKit/GLKMath.h>



class GrainGL_VAO {

public:
	GLuint ivVaoID;			// Vertex Array Object

	int16_t ivVboLength;
	GLuint *ivVboIDs;		// Vertex Buffer Object(s)
	GLuint ivIboID;			// Index Buffer Object
	
	GLuint ivProgramID;
	GLuint ivSavedProgramID;
	int32_t ivDrawDepth;


public:
	GrainGL_VAO(GLuint programID, int16_t vboLength);
	~GrainGL_VAO();

	void setProgram(GLuint programID);

	bool beginSetup();
	bool endSetup();
	
	void beginDrawing();
	void endDrawing();

	GLuint getVBO(int32_t index);
	GLint getAttribLocation(const char *name);
	GLint enableVertexAttribArray(const char *name);
};



#endif
