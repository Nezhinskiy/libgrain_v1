//
//  GrGLFrameBuffer.mm
//  GrLib
//
//  Created by Roald Christesen on 20.02.14.
//
//

#include "GrGLFrameBuffer.h"
#include "GrGL.h"
#include "GrImage.h"
#include "GrLog.h"



GrGLFrameBuffer::GrGLFrameBuffer(int32_t width, int32_t height, NSOpenGLContext *sharedContext) noexcept {

	try {
		ivShadingLanguageVersion = (char *)"";
		
		if (width < 64 || height < 64)
			throw ERR_UNSUPPORTED_DIMENSIONS;

		ivWidth = width;
		ivHeight = height;

		if (!_createGLContext(sharedContext))
			throw Gr::ERR_UNKOWN;
	}
	catch (gr_err_t excValue) {
		ivErrCode = excValue;
	}
	catch (...) {
		ivErrCode = Gr::ERR_UNKOWN;
	}
}



GrGLFrameBuffer::~GrGLFrameBuffer() noexcept {

	if (ivOpenGLContext != nil) {
		if ([NSOpenGLContext currentContext] == ivOpenGLContext)
			[NSOpenGLContext clearCurrentContext];
		[ivOpenGLContext release];
	}
	
	// TODO: Delete textures
	// TODO: Delete programs

	glDeleteFramebuffers(1, &ivFrameBufferID);
	
	free(ivShadingLanguageVersion);
}



void GrGLFrameBuffer::writeLog(const char *name, int16_t indent, FILE *stream) const noexcept {
	
	GrLog log(stream, indent);

	log.startLabelRight(name, "GrGLFrameBuffer");

	log.str("ivShadingLanguageVersion", ivShadingLanguageVersion);
	log.int32("ivMaxDrawBufferCount", ivMaxDrawBufferCount);
	log.int32("ivMaxTextureImageUnits", ivMaxTextureImageUnits);
	log.int32("ivMaxRenderBufferSize", ivMaxRenderBufferSize);
	log.int32("ivMaxDrawBufferCount", ivMaxDrawBufferCount);
	log.int32("ivWidth", ivWidth);
	log.int32("ivHeight", ivHeight);
}



GLenum GrGLFrameBuffer::getStatus() noexcept{
	
	return glCheckFramebufferStatus(GL_FRAMEBUFFER);
}



bool GrGLFrameBuffer::_createGLContext(NSOpenGLContext *sharedContext) noexcept {

	if (ivOpenGLContext != nil) {
		if ([NSOpenGLContext currentContext] == ivOpenGLContext)
			[NSOpenGLContext clearCurrentContext];
		[ivOpenGLContext release];
		ivOpenGLContext = nil;
	}

	NSOpenGLPixelFormatAttribute pixelFormatAttributes[] = {
		NSOpenGLPFAOpenGLProfile, NSOpenGLProfileVersion3_2Core,
		NSOpenGLPFAAccelerated,
//		NSOpenGLPFAFullScreen,
//		NSOpenGLPFAScreenMask,
//		(NSOpenGLPixelFormatAttribute)CGDisplayIDToOpenGLDisplayMask(kCGDirectMainD​isplay),
//		NSOpenGLPFADoubleBuffer,
		NSOpenGLPFAColorSize, 96,	// Todo: Correct? 3 x 32 bit
//		NSOpenGLPFADepthSize, 0,
		NSOpenGLPFAAlphaSize, 32,
//		NSOpenGLPFASingleRenderer,
//		NSOpenGLPFAPixelBuffer,
		(NSOpenGLPixelFormatAttribute)0
	};
	
	NSOpenGLPixelFormat *pixelFormat = [[[NSOpenGLPixelFormat alloc] initWithAttributes:pixelFormatAttributes] autorelease];
    ivOpenGLContext = [[NSOpenGLContext alloc] initWithFormat:pixelFormat shareContext:sharedContext];

	
	// Context must be set for the following calls
	
	makeCurrentContext();


	// Get some infos

	ivShadingLanguageVersion = strdup((char *)glGetString(GL_SHADING_LANGUAGE_VERSION));
	glGetIntegerv(GL_MAX_DRAW_BUFFERS, &ivMaxDrawBufferCount);
	glGetIntegerv(GL_MAX_TEXTURE_SIZE, &ivMaxTextureSize);
	glGetIntegerv(GL_MAX_TEXTURE_IMAGE_UNITS, &ivMaxTextureImageUnits);
	glGetIntegerv(GL_MAX_RENDERBUFFER_SIZE, &ivMaxRenderBufferSize);

	
	// Generate the frameBuffer
	
	glGenFramebuffers(1, &ivFrameBufferID);
	glBindFramebuffer(GL_FRAMEBUFFER, ivFrameBufferID);
	

	return true;
}




gr_err_t GrGLFrameBuffer::createDepthBuffer(int32_t depth) noexcept {
	
	GLint internalformat;

	switch (depth) {
			
		case 16: internalformat = GL_DEPTH_COMPONENT16; break;
		case 24: internalformat = GL_DEPTH_COMPONENT24; break;
		case 32: internalformat = GL_DEPTH_COMPONENT32; break;
		default: return ERR_UNSUPPORTED_BIT_DEPTH;
	}
	
	glGenRenderbuffers(1, &ivDepthBufferID);
	glBindRenderbuffer(GL_RENDERBUFFER, ivDepthBufferID);
	glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT32, ivWidth, ivHeight);
	glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, ivDepthBufferID);

	GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
	if (status != GL_FRAMEBUFFER_COMPLETE)
		return Gr::ERR_SPECIFIC;

	return Gr::SUCCESS;
}



void GrGLFrameBuffer::makeCurrentContext() noexcept {

	[ivOpenGLContext makeCurrentContext];

	glBindFramebuffer(GL_DRAW_FRAMEBUFFER, ivFrameBufferID);
	glDrawBuffer(GL_COLOR_ATTACHMENT0);
}



void GrGLFrameBuffer::bind2Dtexture(GLuint textureID) noexcept {

	// Set 'textureID' as our color attachement 0

	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, textureID, 0);
	glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, textureID);

	// Set the list of draw buffers.

//	GLenum drawBuffers[1] = { GL_COLOR_ATTACHMENT0 };
//	glDrawBuffers(1, drawBuffers);		// 1 is the size of DrawBuffers
}



bool GrGLFrameBuffer::addRenderTexture(GLenum format, GLenum type, GLuint &outTextureID) noexcept {

	glGenTextures(1, &outTextureID);
	glBindTexture(GL_TEXTURE_2D, outTextureID);
	glTexImage2D(GL_TEXTURE_2D, 0, format, ivWidth, ivHeight, 0, format, type, 0);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	
	return true;
}



gr_err_t GrGLFrameBuffer::readImage(GrImage *image, GLuint textureID) noexcept {
	
	if (!image)
		return Gr::ERR_NULL_DATA;
	
	if (image->getWidth() != ivWidth || image->getHeight() != ivHeight)
		return ERR_WRONG_IMAGE_SIZE;

	glBindTexture(GL_TEXTURE_2D, textureID);
	glGetTexImage(GL_TEXTURE_2D, 0, image->glGetFormat(), image->glGetType(), image->getPixelDataPtr());
	
	// TODO: Error handling

	return Gr::SUCCESS;
}



