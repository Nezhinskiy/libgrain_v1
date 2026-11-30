//
//  GrGLTexture.h
//  GrLib
//
//  Created by Roald Christesen on 20.02.14.
//
//

#ifndef __GrGLTexture_h__
#define __GrGLTexture_h__



#import <OpenGL/gl3.h>

#include "Gr.h"
#include "GrImage.h"

#include <vector>



class GrGLTexture {

public:
	GLenum ivAttachment;		// Texture attachment for use with 'glDrawBuffers(...)'
	GLenum ivTextureUnit;		// Which OPENGL texture unit should be used
	GLuint ivTextureID;			// The textures identifier
	GLint ivLevel;				// Mipmap level
	GLenum ivType;				// Texture type, can be GL_SHORT or GL_FLOAT
	GLenum ivFormat;			// Texture format, can be GL_RED, GL_RG, GL_RGB, GL_RGBA
	GLint ivInternalFormat;		// Internal format, can be GL_RED, GL_RG, GL_RGB, GL_RGBA
	GLsizei ivWidth;			// Width in pixel
	GLsizei ivHeight;			// Height in pixel
	GLint ivWrapS;				// Horizontal wrap mode
	GLint ivWrapT;				// Vertical wrap mode
	GLint ivMinFilter;
	GLint ivMagFilter;

	bool _ivFirstTimeLoadImageDone;


public:
	GrGLTexture(GLenum textureUnit, GLenum attachment, GLint level, GLsizei width, GLsizei height, GLenum type, GLenum format, GLint internalFormat, GLint wrapS, GLint wrapT, GLint minFilter, GLint magFilter, gr_err_t *outErrCode);
	~GrGLTexture();

	virtual void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout) const noexcept;

	gr_err_t loadImage(GrImage *image);
	gr_err_t readImage(GrImage *image);

};



#endif
