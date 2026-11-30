//
//  GrGLTexture.mm
//  GrLib
//
//  Created by Roald Christesen on 20.02.14.
//
//

#include "GrGLTexture.h"
#include "GrGL.h"
#include "GrLog.h"



/*
 *	GrGLTexture
 *
 ********************************************************************************/



GrGLTexture::GrGLTexture(GLenum textureUnit, GLenum attachment, GLint level, GLsizei width, GLsizei height, GLenum type, GLenum format, GLint internalFormat, GLint wrapS, GLint wrapT, GLint minFilter, GLint magFilter, gr_err_t *outErrCode) {
	
	if (outErrCode)
		*outErrCode = Gr::ERR_NONE;
	
	try {

		// Check parameters

		if (width < 64 || height < 64)
			GR_THROW(Gr::ERR_GL_UNKNOWN);
		
		// Check 'width' and 'height against 'GL_MAX_TEXTURE_SIZE'
		GLint maxTextureSize;
		glGetIntegerv(GL_MAX_TEXTURE_SIZE, &maxTextureSize);
		if (width > maxTextureSize || height > maxTextureSize)
			GR_THROW(Gr::ERR_GL_TEXTURE_SIZE_EXCEEDED);


		// Check 'textureUnit' against 'GL_MAX_TEXTURE_IMAGE_UNITS'
		GLint maxTextureImageUnits;
		glGetIntegerv(GL_MAX_TEXTURE_IMAGE_UNITS, &maxTextureImageUnits);
		if ((GLint)textureUnit - GL_TEXTURE0 >= maxTextureImageUnits)
			GR_THROW(Gr::ERR_GL_TEXTURE_UNIT_EXCEEDED);


		// Check 'type'
		if (!GrGL::isType(type))
			GR_THROW(Gr::ERR_GL_TEXTURE_UNSUPPORTED_TYPE);


		// Check 'format'
		if (format != GL_RED && format != GL_RG && format != GL_RGB && format != GL_RGBA)
			GR_THROW(Gr::ERR_GL_TEXTURE_UNSUPPORTED_FORMAT);

		
		// Check 'internalFormat'
		if (internalFormat != GL_RED && internalFormat != GL_RG && internalFormat != GL_RGB && internalFormat != GL_RGBA)
			GR_THROW(Gr::ERR_GL_TEXTURE_UNSUPPORTED_FORMAT);

		
		ivTextureUnit = textureUnit;
		ivAttachment = attachment;
		ivLevel = level;
		ivWidth = width;
		ivHeight = height;
		ivType = type;
		ivFormat = format;
		ivInternalFormat = internalFormat;
		ivWrapS = wrapS;
		ivWrapT = wrapT;
		ivMinFilter = minFilter;
		ivMagFilter = magFilter;

		_ivFirstTimeLoadImageDone = false;

	
		glGetError();	// Clear

		glActiveTexture(textureUnit);
		printf("err 1: %d\n", glGetError());
		glGenTextures(1, &ivTextureID);
		printf("err 2: %d, ivTextureID: ivTextureID: %d\n", glGetError(), ivTextureID);
		glBindTexture(GL_TEXTURE_2D, ivTextureID);
		printf("err 3: %d\n", glGetError());
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrapS);
		printf("err 4: %d\n", glGetError());
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrapT);
		printf("err 5: %d\n", glGetError());
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, minFilter);
		printf("err 6: %d\n", glGetError());
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, magFilter);
		printf("err 7: %d\n", glGetError());

		// The use of 'buffer' guarantees a working texture buffer
		uint8_t *buffer = (uint8_t *)malloc(GrGL::getPixelBufferSize(type, format, width, height));
		glTexImage2D(GL_TEXTURE_2D, level, internalFormat, width, height, 0, format, type, buffer);
		free(buffer);
		printf("err 8: %d\n", glGetError());
		glBindTexture(GL_TEXTURE_2D, 0);
		
//		glBindFramebuffer(GL_FRAMEBUFFER, 0);
//		if (attachment != 0)
//			glFramebufferTexture2D(GL_FRAMEBUFFER, attachment, GL_TEXTURE_2D, ivTextureID, level);
//		printf("err 9: %d\n", glGetError());
		
//		GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
//		if (status != GL_FRAMEBUFFER_COMPLETE) {
//			printf("Could not validate framebuffer\n");
//		}
//		glBindFramebuffer(GL_FRAMEBUFFER, 0);

		GLenum glErr = glGetError();
		if (glErr) {
			printf("glGetError: %d\n", glErr);
			GR_THROW(Gr::ERR_GL_UNKNOWN);
		}
	}
	catch (gr_err_t excValue) {
		if (outErrCode)
			*outErrCode = excValue;
	}
	catch (...) {
		if (outErrCode)
			*outErrCode = Gr::ERR_UNKOWN;
	}
}



GrGLTexture::~GrGLTexture() {

	if (_ivFirstTimeLoadImageDone)
		glDeleteBuffers(1, &ivTextureID);
}



void GrGLTexture::writeLog(const char *name, int16_t indent, FILE *stream) const noexcept {
	
	GrLog log(stream, indent);

	log.startLabelRight(name, "GrGLTexture");

	log.uint32("ivTextureUnit", ivTextureUnit);
	log.uint32("ivTextureID", ivTextureID);

	log.int32("ivLevel", ivLevel);
	log.int32("ivInternalFormat", ivInternalFormat);
	log.int32("ivWidth", ivWidth);
	log.int32("ivHeight", ivHeight);
	log.int32("ivWrapS", ivWrapS);
	log.int32("ivWrapT", ivWrapT);
	log.int32("ivMinFilter", ivMinFilter);
	log.int32("ivMagFilter", ivMagFilter);
}



gr_err_t GrGLTexture::loadImage(GrImage *image) {

	if (!image)
		return Gr::ERR_NULL_DATA;

	if (image->getWidth() != ivWidth || image->getHeight() != ivHeight)
		return Gr::ERR_GL_TEXTURE_WRONG_SIZE;

	if (ivFormat != image->glGetFormat())
		return Gr::ERR_GL_TEXTURE_WRONG_FORMAT;
		
	if (ivType != image->glGetType())
		return Gr::ERR_GL_TEXTURE_WRONG_TYPE;

	
	glGetError();	// Clear

	glActiveTexture(ivTextureUnit);
	glBindTexture(GL_TEXTURE_2D, ivTextureID);
	if (!_ivFirstTimeLoadImageDone) {
		glTexImage2D(GL_TEXTURE_2D, 0, ivInternalFormat, image->getWidth(), image->getHeight(), 0, ivFormat, ivType, image->getPixelDataPtr());
		_ivFirstTimeLoadImageDone = true;
	}
	else {
		glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, image->getWidth(), image->getHeight(), ivFormat, ivType, image->getPixelDataPtr());
	}

	GLenum err = glGetError();

	if (err) {
		return Gr::ERR_UNKOWN;
	}
	
	return Gr::ERR_NONE;
}



gr_err_t GrGLTexture::readImage(GrImage *image) {

	if (!image)
		return Gr::ERR_NULL_DATA;

	// TODO: Error handling

	glActiveTexture(ivTextureUnit);
	glBindTexture(GL_TEXTURE_2D, ivTextureID);
	glGetTexImage(GL_TEXTURE_2D, 0, image->glGetFormat(), image->glGetType(), image->getPixelDataPtr());
	
	return Gr::ERR_NONE;
}

