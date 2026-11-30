//
//  GrGL.mm
//  GrLib
//
//  Created by Roald Christesen on 28.02.14.
//
//

#include "GrGL.h"

#include "Gr.h"
#include "GrTypes.h"

#include "iostream"




void GrGL::error(const char *message) noexcept {
	
	GLenum err = glGetError();
	if (err) {
		if (message != nullptr)
			printf("WARNING: OPENGL error occurred: %d - %s\n", err, message);
		else
			printf("WARNING: OPENGL error occurred: %d\n", err);
	}
}



size_t GrGL::getTypeSize(GLenum type) noexcept {

	switch (type) {

		case GL_UNSIGNED_BYTE:
		case GL_BYTE:
			return 1;

		case GL_UNSIGNED_SHORT:
		case GL_SHORT:
			return 2;

		case GL_UNSIGNED_INT:
		case GL_INT:
			return 4;

		case GL_FLOAT:
			return 4;
		case GL_DOUBLE:
			return 8;
	}
	
	return 0;
}



bool GrGL::isType(GLenum type) noexcept {

	return
		type == GL_BYTE || type == GL_UNSIGNED_BYTE ||
		type == GL_SHORT || type == GL_UNSIGNED_SHORT ||
		type == GL_INT || type == GL_UNSIGNED_INT ||
		type == GL_FLOAT || type == GL_DOUBLE;
}



GLint GrGL::getPlaneCount(GLenum format) noexcept {

	switch (format) {

		case GL_RED:	return 1;
		case GL_RG:		return 2;
		case GL_RGB:	return 3;
		case GL_RGBA:	return 4;
	}
	
	return 0;
}



size_t GrGL::getPixelBufferSize(GLenum type, GLenum format, GLsizei width, GLsizei height) noexcept {

	return GrGL::getTypeSize(type) * (size_t)GrGL::getPlaneCount(format) * (size_t)width * (size_t)height;
}



GLuint GrGL::buildProgram(const char *vrtSource, const char *frgSource, GrGL_ShaderAttributeConf *attributeConf, int32_t attributeCount) noexcept {

	// Compile shaders
	
	int shaderCount = 2;
	GLuint shaders[shaderCount];
	shaders[0] = compileShader(GL_VERTEX_SHADER, vrtSource);
	shaders[1] = compileShader(GL_FRAGMENT_SHADER, vrtSource);
	
	
	// Link program
	
	GLuint program = linkProgram(shaders, shaderCount, attributeConf, attributeCount);
	
	
	// Delete shaders
	
	for (int32_t i = 0; i < shaderCount; i++)
		glDeleteShader(shaders[i]);
	
	return program;
}



GLuint GrGL::buildProgramFromFiles(const char *vrtPath, const char *frgPath, GrGL_ShaderAttributeConf *attributeConf, int32_t attributeCount) noexcept {

	// Compile shaders
	
	int shaderCount = 2;
	GLuint shaders[shaderCount];
	shaders[0] = compileShaderFromFile(GL_VERTEX_SHADER, vrtPath);
	shaders[1] = compileShaderFromFile(GL_FRAGMENT_SHADER, frgPath);
	
	
	// Link program
	
	GLuint program = linkProgram(shaders, shaderCount, attributeConf, attributeCount);
	
	
	// Delete shaders
	
	for (int32_t i = 0; i < shaderCount; i++)
		glDeleteShader(shaders[i]);
	
	
	return program;
}



GLuint GrGL::buildProgramFromBundle(NSBundle *bundle, const char *vertexName, const char *fragmentName, GrGL_ShaderAttributeConf *attributeConf, int32_t attributeCount) noexcept {

	int shaderCount = 2;
	GLuint shaders[shaderCount];

	shaders[0] = GrGL::compileShaderFromBundle(bundle, GL_VERTEX_SHADER, vertexName);
	shaders[1] = GrGL::compileShaderFromBundle(bundle, GL_FRAGMENT_SHADER, fragmentName);

	GLuint program = linkProgram(shaders, shaderCount, attributeConf, attributeCount);
	
	// Delete shaders
	
	for (int32_t i = 0; i < shaderCount; i++)
		glDeleteShader(shaders[i]);
	
	return program;
}



GLuint GrGL::compileShaderFromBundle(NSBundle *bundle, GLenum type, const char *name) noexcept {

	GLuint shaderHandle = 0;
	NSString *code = nil;
	
	try {
	
		if (!name)
			GR_THROW(Gr::ERR_NULL_DATA);
		
		NSString *path = [bundle pathForResource:[NSString stringWithUTF8String:name] ofType:@"glsl"];
		if (path == nil)
			GR_THROW(Gr::ERR_SPECIFIC);

		code = [[NSString alloc] initWithData:[NSData dataWithContentsOfFile:path] encoding:NSUTF8StringEncoding];
		if (code == nil)
			GR_THROW(Gr::ERR_SPECIFIC);

		shaderHandle = compileShader(type, [code UTF8String]);
	}
	catch (gr_err_t excValue) {
	}

	if (code != nil)
		[code release];

	return shaderHandle;
}



GLuint GrGL::compileShaderFromFile(GLenum type, const char *path) noexcept {

	GLuint shaderHandle = 0;

	gr_err_t errCode;
	size_t size;
	char *source = Gr::readText(path, &size, &errCode);
//	printf("Gr::readText errCode = %d ... %s\n", errCode, source);
	if (errCode)
		return 0;

	shaderHandle = compileShader(type, source);
	free(source);

	return shaderHandle;
}



GLuint GrGL::compileShader(GLenum type, const char *source) noexcept {

	const GLuint shaderHandle = glCreateShader(type);
	GLint length = (GLint)strlen(source);

    glShaderSource(shaderHandle, 1, &source, &length);
    glCompileShader(shaderHandle);

	// Check for errors

    GLint status;
    glGetShaderiv(shaderHandle, GL_COMPILE_STATUS, &status);
    if (status == GL_FALSE) {

		// Get info log
        GLint logLength;
        glGetShaderiv(shaderHandle, GL_INFO_LOG_LENGTH, &logLength);
        GLchar *logText = new GLchar[logLength];
        glGetShaderInfoLog(shaderHandle, logLength, nullptr, logText);

		// TODO: what happens with the 'logText'
		std::cout << "Compilation failed:\n" << logText << "\n";
        delete [] logText;
		
		// Todo: handle errors
    }
	
    return shaderHandle;
}



GLuint GrGL::linkProgram(GLuint *shaders, int32_t shaderCount, GrGL_ShaderAttributeConf *attributeConf, int32_t attributeCount) noexcept {

	const GLuint program = glCreateProgram();
	

	// Attach the shaders
    
	for (int32_t i = 0; i < shaderCount; i++) {
		glAttachShader(program, shaders[i]);
	}
	
	
	// Bind attributes, must happen before linking

	for (int32_t i = 0; i < attributeCount; i++) {
		glBindAttribLocation(program, attributeConf[i].ivLocation, attributeConf[i].ivName);
	}

	
	// Link
	
	GLint logLength;
    glLinkProgram(program);
	glGetProgramiv(program, GL_INFO_LOG_LENGTH, &logLength);
    if (logLength > 0) {
        GLchar *log = (GLchar*)malloc((size_t)logLength);
        glGetProgramInfoLog(program, logLength, &logLength, log);
		// TODO: Error handling
        printf("Program link log:\n%s\n", log);
        free(log);
    }
	
    
	// Detach the shaders

	for (int32_t i = 0; i < shaderCount; i++)
        glDetachShader(program, shaders[i]);
	

    // Check for errors
    
	GLint status;
    glGetProgramiv(program, GL_LINK_STATUS, &status);
    if (status == GL_FALSE) {

		GLint logLength;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &logLength);
        GLchar *logText = new GLchar[logLength];
        glGetProgramInfoLog(program, logLength, nullptr, logText);
		
		// TODO: what happens with the 'logText'
		printf("Linking of shader program failed: %s\n", logText);
        delete [] logText;
		
		// Todo: handle errors
    }
	
    return program;
}



bool GrGL::set2DTexture(GLenum textureUnitID, int32_t width, int32_t height, int16_t depth, GLvoid *pixels, GLenum type, bool initMode) noexcept {

	glActiveTexture(textureUnitID);
	
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);		// GL_NEAREST
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	
	GLenum format;
	GLint internalFormat = GL_RGBA;			// Todo: Is this correct?
	
	switch (depth) {

		case 1:	format = GL_RED; break;		// Greyscale image
		case 2:	format = GL_RG; break;		// 2 channel image
		case 3:	format = GL_RGB; break;		// RGB image
		case 4:	format = GL_RGBA; break;	// RGBA image
		default: return false;
	}
	
	if (initMode)
		glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, width, height, 0, format, type, pixels);
	else
		// Avoid reallocation of memory on GPU
		glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, width, height, format, type, pixels);
	
	return true;
}



void GrGL::saveBlendMode(GrGL_BlendMode *mode) noexcept {

	glGetBooleanv(GL_BLEND, &mode->ivBlendEnabled);
	glGetIntegerv(GL_BLEND_SRC_ALPHA, &mode->ivBlendSrc);
	glGetIntegerv(GL_BLEND_DST_ALPHA, &mode->ivBlendDst);
}



void GrGL::setBlendMode(GrGL_BlendMode *mode) noexcept {

	mode->ivBlendEnabled ? glEnable(GL_BLEND) : glDisable(GL_BLEND);
	glBlendFunc((GLenum)mode->ivBlendSrc, (GLenum)mode->ivBlendDst);
}



