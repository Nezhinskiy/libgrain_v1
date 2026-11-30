//
//  GrainGL_Object2D.h
//  GrainLib
//
//  Created by Roald Christesen on 03.01.2014.
//  Copyright 2014 Roald Christesen. All rights reserved.
//

#ifndef __GrainGL_Object2D_h__
#define __GrainGL_Object2D_h__



#import <Foundation/Foundation.h>

#import <OpenGL/OpenGL.h>
#import <OpenGL/gl3.h>
#import <OpenGL/CGLTypes.h>
#import <OpenGL/CGLCurrent.h>
#import <GLKit/GLKMath.h>

#include "Grain.h"
#include "GrainColor.h"
#include "GrainMatrix3.h"
#include "GrainMatrix4.h"
#include "GrainGL_VAO.h"



class GrainGL_Object2D;
class GrainImage;



class GrainGL_Sprite {

public:
	GrainGL_Object2D *ivObject2d;

	int16_t ivTextureX;
	int16_t ivTextureY;
	int16_t ivTextureWidth;
	int16_t ivTextureHeight;

	GLfloat ivColor[4];	// RGBA
	GLint ivDrawMode;
	bool ivUseBlendMode;
	GLenum ivBlendSFactor;
	GLenum ivBlendDFactor;

public:
	GrainGL_Sprite(GrainGL_Object2D *object, int16_t textureX, int16_t textureY, int16_t textureWidth, int16_t textureHeight);
	

	void setColor(real32_t r, real32_t g, real32_t b, real32_t alpha);
	void setColor(GrainRGB *color);
	void setColor(GrainRGB *color, real32_t alpha);
	void setDrawMode(GLint drawMode);
	void setBlendMode(bool use, GLenum sFactor, GLenum dFactor);

	void draw(int16_t frameIndex, real32_t x, real32_t y, real32_t scaleX, real32_t scaleY, real32_t rotation);
};



class GrainGL_Object2D {

public:
	enum {
		UPDATE_VERTEX = 0x1,
		UPDATE_UV = 0x2,
		UPDATE_COLOR = 0x4,
		UPDATE_INDEX = 0x8,

		UPDATE_ALL = UPDATE_VERTEX | UPDATE_UV | UPDATE_COLOR | UPDATE_INDEX
	};

	enum {
		VBO_INDEX_VERTEX = 0
	};

	enum {
		DRAW_COLOR_MODE_SINGLE = 1,
		DRAW_COLOR_MODE_PER_VERTEX = 2,
		
		DRAW_MODE_COLOR = 1,
		DRAW_MODE_RGB_TEXTURE = 2,
		DRAW_MODE_RGBA_TEXTURE = 3,
		DRAW_MODE_GREY_TEXTURE = 4,
		DRAW_MODE_ALPHA_TEXTURE = 5,
		
		DRAW_MODE_FIRST_TEXTURE_MODE = DRAW_MODE_RGB_TEXTURE,
		DRAW_MODE_LAST_TEXTURE_MODE = DRAW_MODE_ALPHA_TEXTURE
	};
	
	
	enum {
		DRAW_PARAMETER_ORIGIN = 0x1,
		DRAW_PARAMETER_SCALE = 0x2,
		DRAW_PARAMETER_ROTATION = 0x4,
		DRAW_PARAMETER_MAIN_COLOR = 0x8,
		DRAW_PARAMETER_DRAW_COLOR_MODE = 0x10,
		DRAW_PARAMETER_DRAW_MODE = 0x20,
		DRAW_PARAMETER_MODEL_MATRIX = 0x40,
		DRAW_PARAMETER_VIEW_MATRIX = 0x80,
		
		DRAW_PARAMETER_NONE = 0x0,
		DRAW_PARAMETER_ALL = 0xFF,
		DRAW_PARAMETER_WITHOUT_MATRIX = 0x3F
	};


public:
	GLuint ivIndex;
	bool ivPerVertexColor;
	GrainGL::TextureMode ivTextureMode;

	GLfloat ivMainColor[4];
	GrainVec2 ivOrigin;
	GrainVec2 ivScale;
	GLfloat ivRotation;

	int32_t ivVertexCount;
	int32_t ivIndexCount;

	GrainVec2 *ivVertexData;
	GrainVec2 *ivUvData;
	GLfloat *ivColorData;		// RGBA
	GLushort *ivIndexData;

	int32_t ivTextureWidth;
	int32_t ivTextureHeight;
	GLenum ivTextureUnitID;
	GLuint ivTextureBufferID;

	GLint ivDrawColorMode;
	GLint ivDrawMode;
	
	GrainGL_VAO	*ivVao;
	int32_t ivVboIndexUV;
	int32_t ivVboIndexColor;
	int32_t ivVboIndexIndex;


public:
	GrainGL_Object2D(GLuint programID, bool perVertexColor, GrainGL::TextureMode textureMode, GLenum textureUnitID, int32_t vertexCount, int32_t indexCount);
	~GrainGL_Object2D();

	void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout);

	
	static int16_t _computeVBOLength(bool perVertexColor, GrainGL::TextureMode textureMode);
	
	GrainVec2 *getVertexPtr(int32_t offs);
	void setVertex(int32_t offs, real32_t x, real32_t y);
	void setVertex(int32_t offs, GrainVec2 *vertex);

	GrainVec2 *getUVPtr(int32_t offs);
	void setUV(int32_t offs, real32_t x, real32_t y);
	void setUV(int32_t offs, GrainVec2 *uv);

	GLfloat *getVertexColorPtr(int32_t offs);
	void setMainColor(real32_t r, real32_t g, real32_t b, real32_t a);
	void setMainColor(GrainRGB *color);
	void setMainColor(GrainRGB *color, real32_t alpha);
	void setVertexColor(int32_t offs, real32_t r, real32_t g, real32_t b, real32_t alpha);
	void setVertexColor(int32_t offs, GrainRGB *color);
	void setVertexColor(int32_t offs, GrainRGB *color, real32_t alpha);
	
	GLushort *getIndexPtr(int32_t offs);
	void setIndex(int32_t offs, GLushort index);

	void setVertexAll(int32_t offs, GrainVec2 *vertex, GrainVec2 *uv, GrainRGB *color, real32_t alpha);


	void setImage(GrainImage *image, bool initMode);

	void updateVAO(uint16_t mask = UPDATE_ALL);
	
	void setOrigin(real32_t x, real32_t y);
	void setOrigin(GrainVec2 *origin);
	void setScale(real32_t x, real32_t y);
	void setScale(GrainVec2 *scale);
	void setRotation(real32_t rotation);


	bool doesUseTexture();

	void setMatrix(GrainMatrix4 *modelMatrix, GrainMatrix4 *viewMatrix);
	void set(GrainVec2 origin, GrainVec2 scale, real32_t rotation, GrainRGB color, GLint drawColorMode, GLint drawMode);
	void draw(int16_t parameterMask = 0x0);
};



#endif
