//
//  GrGLFrameBuffer.h
//  GrLib
//
//  Created by Roald Christesen on 20.02.14.
//
//

#ifndef __GrGLFrameBuffer_h__
#define __GrGLFrameBuffer_h__



#import <OpenGL/gl3.h>

#include "Gr.h"
#include "GrImage.h"

#include <vector>



class GrImage;



class GrGLFrameBuffer {

public:
	enum {
	
		ERR_UNSUPPORTED_DIMENSIONS = Gr::ERR_SPECIFIC,
		ERR_INCOMPLETE_FRAME_BUFFER,
		ERR_UNSUPPORTED_BIT_DEPTH,
		ERR_WRONG_IMAGE_SIZE
	};
	
	
private:
	NSOpenGLContext *ivOpenGLContext = nil;
	GLuint ivFrameBufferID = 0;
	GLuint ivDepthBufferID = 0;

	char *ivShadingLanguageVersion = nullptr;
	GLint ivMaxDrawBufferCount = 0;
	GLint ivMaxTextureSize = 0;
	GLint ivMaxTextureImageUnits = 0;
	GLint ivMaxRenderBufferSize = 0;
	
	GLsizei ivWidth = 0;
	GLsizei ivHeight = 0;
	
	gr_err_t ivErrCode = Gr::ERR_NONE;

	
private:
	bool _createGLContext(NSOpenGLContext *sharedContext) noexcept;

public:
	GrGLFrameBuffer(int32_t width, int32_t height, NSOpenGLContext *sharedContext = nil) noexcept;
	~GrGLFrameBuffer() noexcept;

	virtual void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout) const noexcept;

	gr_err_t getErrCode() const noexcept { return ivErrCode; }
	GLenum getStatus() noexcept;
	int32_t getWidth() const noexcept { return ivWidth; }
	int32_t getHeight() const noexcept { return ivHeight; }
	real32_t getRatio() const noexcept { return ivHeight != 0 ? (real32_t)ivWidth / ivHeight : 1.0f; }


	GLint getMaxDrawBufferCount() const noexcept { return ivMaxDrawBufferCount; }
	GLint getMaxTextureSize() const noexcept { return ivMaxTextureSize; }
	GLint getMaxTextureImageUnits() const noexcept { return ivMaxTextureImageUnits; }
	GLint getMaxRenderBufferSize() const noexcept { return ivMaxRenderBufferSize; }
	
	void makeCurrentContext() noexcept;
	void bind2Dtexture(GLuint textureID) noexcept;
	
	gr_err_t createDepthBuffer(int32_t depth) noexcept;

	bool addRenderTexture(GLenum format, GLenum type, GLuint &outTextureID) noexcept;
	
	gr_err_t readImage(GrImage *image, GLuint textureID) noexcept;
};



#endif
