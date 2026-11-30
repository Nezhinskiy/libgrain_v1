//
//  GrGL.h
//  GrLib
//
//  Created by Roald Christesen on 28.02.14.
//
//

#ifndef __GrGL_h__
#define __GrGL_h__



#import <OpenGL/gl3.h>
#import <Cocoa/Cocoa.h>

#include <cstddef>



struct GrGL_BlendMode {

	GLboolean ivBlendEnabled;
	GLint ivBlendSrc;
	GLint ivBlendDst;
};



struct GrGL_ShaderAttributeConf {
	
	char *ivName;
	GLuint ivLocation;
};



class GrGL {
	
public:
	enum class TextureMode : int16_t {
		None = 1,
		Grey,
		Alpha,
		RGB,
		RGBA
	};


public:
	static void error(const char *message) noexcept;

	static size_t getTypeSize(GLenum type) noexcept;
	static bool isType(GLenum type) noexcept;
	static GLint getPlaneCount(GLenum format) noexcept;
	static size_t getPixelBufferSize(GLenum type, GLenum format, GLsizei width, GLsizei height) noexcept;
	
	
	// Program
	
	static GLuint buildProgram(const char *vrtSource, const char *frgSource, GrGL_ShaderAttributeConf *attributeConf, int32_t attributeCount) noexcept;
	static GLuint buildProgramFromFiles(const char *vrtPath, const char *frgPath, GrGL_ShaderAttributeConf *attributeConf, int32_t attributeCount) noexcept;
	static GLuint buildProgramFromBundle(NSBundle *bundle, const char *vertexName, const char *fragmentName, GrGL_ShaderAttributeConf *attributeConf, int32_t attributeCount) noexcept;
	static GLuint compileShaderFromBundle(NSBundle *bundle, GLenum type, const char *name) noexcept;
	static GLuint compileShaderFromFile(GLenum type, const char *path) noexcept;
	static GLuint compileShader(GLenum type, const char *source) noexcept;
	static GLuint linkProgram(GLuint *shaders, int32_t shaderCount, GrGL_ShaderAttributeConf *attributeConf = nullptr, int32_t attributeCount = 0) noexcept;
	

	//
	
	static bool set2DTexture(GLenum textureUnitID, int32_t width, int32_t height, int16_t depth, GLvoid *pixels, GLenum type, bool initMode) noexcept;
	static void saveBlendMode(GrGL_BlendMode *mode) noexcept;
	static void setBlendMode(GrGL_BlendMode *mode) noexcept;
};



#endif
