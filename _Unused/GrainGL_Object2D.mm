//
//  GrainGL_Object2D.mm
//  Grain
//
//  Created by Roald Christesen on 03.01.2014.
//  Copyright 2014 Roald Christesen. All rights reserved.
//


#import "Grain.h"
#import "GrainLog.h"
#import "GrainUtils.h"
#import "GrainMatrix3.h"
#import "GrainImage.h"
#import "GrainGL.h"
#import "GrainGL_Object2D.h"



GrainGL_Sprite::GrainGL_Sprite(GrainGL_Object2D *object2d, int16_t textureX, int16_t textureY, int16_t textureWidth, int16_t textureHeight) {

	ivObject2d = object2d;
	
	ivTextureX = textureX;
	ivTextureY = textureY;
	ivTextureWidth = textureWidth;
	ivTextureHeight = textureHeight;
	
	
	ivColor[0] = ivColor[1] = ivColor[2] = ivColor[3] = 1.0;

	ivDrawMode = object2d->ivDrawMode;

	ivUseBlendMode = true;
	ivBlendSFactor = GL_SRC_ALPHA;
	ivBlendDFactor = GL_ONE_MINUS_SRC_ALPHA;
}



void GrainGL_Sprite::setColor(real32_t r, real32_t g, real32_t b, real32_t alpha) {
	ivColor[0] = r; ivColor[1] = g; ivColor[2] = b; ivColor[3] = alpha;
}



void GrainGL_Sprite::setColor(GrainRGB *color) {
	ivColor[0] = color->ivR; ivColor[1] = color->ivG; ivColor[2] = color->ivB; ivColor[3] = 1.0;
}



void GrainGL_Sprite::setColor(GrainRGB *color, real32_t alpha) {
	ivColor[0] = color->ivR; ivColor[1] = color->ivG; ivColor[2] = color->ivB; ivColor[3] = alpha;
}



void GrainGL_Sprite::setDrawMode(GLint drawMode) {
	ivDrawMode = drawMode;
}



void GrainGL_Sprite::setBlendMode(bool use, GLenum sFactor, GLenum dFactor) {

	ivUseBlendMode = use;
	ivBlendSFactor = sFactor;
	ivBlendDFactor = dFactor;
}



void GrainGL_Sprite::draw(int16_t frameIndex, real32_t x, real32_t y, real32_t scaleX, real32_t scaleY, real32_t rotation) {

	if (!ivObject2d)
		return;

	if (ivObject2d->ivTextureWidth < 1 || ivObject2d->ivTextureHeight < 1)
		return;

	
	GrainGL_BlendMode savedBlendMode;
	if (ivUseBlendMode)
		GrainGL::saveBlendMode(&savedBlendMode);

	
	int32_t tx = ivTextureX + ivTextureWidth * frameIndex;
	int32_t tyIndex = tx / ivObject2d->ivTextureWidth;
	tx -= tyIndex * ivObject2d->ivTextureWidth;
	int32_t ty = tyIndex * ivTextureHeight;
	
	real32_t uvLeft = (real32_t)tx / (ivObject2d->ivTextureWidth - 1);
	real32_t uvTop = (real32_t)ty / (ivObject2d->ivTextureHeight - 1);
	real32_t uvRight = (real32_t)(tx + ivTextureWidth - 1) / (ivObject2d->ivTextureWidth - 1);
	real32_t uvBottom = (real32_t)(ty + ivTextureHeight - 1) / (ivObject2d->ivTextureHeight - 1);

	ivObject2d->setUV(0, uvLeft, uvTop);
	ivObject2d->setUV(1, uvRight, uvTop);
	ivObject2d->setUV(2, uvRight, uvBottom);
	ivObject2d->setUV(3, uvLeft, uvBottom);
	ivObject2d->updateVAO(GrainGL_Object2D::UPDATE_UV);

	ivObject2d->setOrigin(x, y);
	ivObject2d->setScale(scaleX, scaleY);
	ivObject2d->setRotation(rotation);
	
	ivObject2d->setMainColor(ivColor[0], ivColor[1], ivColor[2], ivColor[3]);

	ivObject2d->draw(GrainGL_Object2D::DRAW_PARAMETER_ALL);

	if (ivUseBlendMode)
		GrainGL::setBlendMode(&savedBlendMode);
}



/*
 *	GrainGL_Object2D
 *
 ********************************************************************************/


GrainGL_Object2D::GrainGL_Object2D(GLuint programID, bool perVertexColor, GrainGL::TextureMode textureMode, GLenum textureUnitID, int32_t vertexCount, int32_t indexCount) {

	ivIndex = 0;

	ivPerVertexColor = perVertexColor;
	ivTextureMode = textureMode;

	setMainColor(1.0f, 0.0f, 0.0f, 1.0f);
	ivOrigin.set(0.0f, 0.0f);
	ivScale.set(1.0f, 1.0f);
	ivRotation = 0.0f;

	ivVertexCount = vertexCount;
	ivIndexCount = indexCount;

	ivVertexData = (GrainVec2 *)malloc((size_t)vertexCount * sizeof(GrainVec2));
	ivUvData = textureMode != GrainGL::TextureMode::None ? (GrainVec2 *)malloc((size_t)vertexCount * sizeof(GrainVec2)) : nullptr;
	ivColorData = perVertexColor ? (GLfloat *)malloc((size_t)vertexCount * sizeof(GLfloat) * 4) : nullptr;
	ivIndexData = (GLushort *)malloc((size_t)indexCount * sizeof(GLushort));
	
	ivTextureWidth = 0;
	ivTextureHeight = 0;
	ivTextureUnitID = textureUnitID;
	ivTextureBufferID = 0;

	ivDrawColorMode = DRAW_COLOR_MODE_SINGLE;
	ivDrawMode = DRAW_MODE_COLOR;

	ivVboIndexUV = 1;
	ivVboIndexColor = textureMode != GrainGL::TextureMode::None ? ivVboIndexUV + 1 : VBO_INDEX_VERTEX + 1;
	ivVboIndexIndex = ivVboIndexColor + 1;

	ivVao = new GrainGL_VAO(programID, _computeVBOLength(perVertexColor, textureMode));
}



GrainGL_Object2D::~GrainGL_Object2D() {

	free(ivVertexData);
	free(ivUvData);
	free(ivColorData);
	
	delete ivVao;
}




void GrainGL_Object2D::writeLog(const char *name, int16_t indent, FILE *stream) {

	GrainLogString(stream, indent, name ? name : "GrainGL_Object2D");
	indent++;
	
	GrainLogUInt32(stream, indent, "index", ivIndex);
	GrainLogBool(stream, indent, "perVertexColor", ivPerVertexColor);
	GrainLogInt32(stream, indent, "textureMode", (int32_t)ivTextureMode);
	GrainLog(stream, indent, "mainColor: %f, %f, %f, %f\n",
			 ivMainColor[0], ivMainColor[1], ivMainColor[2], ivMainColor[3]);
	GrainLog(stream, indent, "origin: %f, %f\n", ivOrigin.ivX, ivOrigin.ivY);
	GrainLog(stream, indent, "scale: %f, %f\n", ivScale.ivX, ivScale.ivY);
	GrainLogInt32(stream, indent, "vertexCount", ivVertexCount);
	
	indent++;
	for (int i = 0; i < ivVertexCount; i++) {

		GrainLog(stream, indent, "vertex: %f, %f", ivVertexData[i].ivX, ivVertexData[i].ivY);
		if (ivUvData)
			GrainLog(stream, 0, " - uv: %f, %f", ivUvData[i].ivX, ivUvData[i].ivY);
		if (ivColorData)
			GrainLog(stream, 0, " - color: %f, %f, %f, %f (RGBA)",
					 ivColorData[i * 4], ivColorData[i * 4 + 1], ivColorData[i * 4 + 2], ivColorData[i * 4 + 3]);
		GrainLog(stream, 0, "\n");
	}
	indent--;


	GrainLogInt32(stream, indent, "indexCount", ivIndexCount);
	
	indent++;
	for (int i = 0; i < ivIndexCount; i++) {
		GrainLog(stream, indent + 1, "index: %d\n", ivIndexData[i]);
	}
	indent--;

	GrainLogUInt32(stream, indent, "textureUnitID", ivTextureUnitID);
	GrainLogUInt32(stream, indent, "textureBufferID", ivTextureBufferID);
	GrainLogInt32(stream, indent, "ivTextureWidth", ivTextureWidth);
	GrainLogInt32(stream, indent, "ivTextureHeight", ivTextureHeight);
}



int16_t GrainGL_Object2D::_computeVBOLength(bool perVertexColor, GrainGL::TextureMode textureMode) {

	int16_t length = 2;		// vertex + index
	
	if (perVertexColor)		// color
		length++;

	if (textureMode != GrainGL::TextureMode::None)	// uv
		length++;
	
	return length;
}



GrainVec2 *GrainGL_Object2D::getVertexPtr(int32_t offs) {
	return offs < ivVertexCount ? &ivVertexData[offs] : ivVertexData;
}



void GrainGL_Object2D::setVertex(int32_t offs, real32_t x, real32_t y) {

	if (offs < ivVertexCount) {
		ivVertexData[offs].ivX = x;
		ivVertexData[offs].ivY = y;
	}
}



void GrainGL_Object2D::setVertex(int32_t offs, GrainVec2 *vertex) {

	if (offs < ivVertexCount && vertex)
		ivVertexData[offs] = *vertex;
}



GrainVec2 *GrainGL_Object2D::getUVPtr(int32_t offs) {
	return offs < ivVertexCount && ivUvData ? &ivUvData[offs] : ivUvData;
}



void GrainGL_Object2D::setUV(int32_t offs, real32_t u, real32_t v) {

	if (offs < ivVertexCount && ivUvData) {
		ivUvData[offs].ivX = u;
		ivUvData[offs].ivY = v;
	}
}



void GrainGL_Object2D::setUV(int32_t offs, GrainVec2 *uv) {

	if (offs < ivVertexCount && ivUvData && uv)
		ivUvData[offs] = *uv;
}



GLfloat *GrainGL_Object2D::getVertexColorPtr(int32_t offs) {
	return offs < ivVertexCount && ivColorData ? &ivColorData[offs * 4] : ivColorData;
}



void GrainGL_Object2D::setMainColor(real32_t r, real32_t g, real32_t b, real32_t a) {
	ivMainColor[0] = r; ivMainColor[1] = g; ivMainColor[2] = b; ivMainColor[3] = a;
}



void GrainGL_Object2D::setMainColor(GrainRGB *color) {
	ivMainColor[0] = color->ivR; ivMainColor[1] = color->ivG; ivMainColor[2] = color->ivB; ivMainColor[3] = 1.0;
}



void GrainGL_Object2D::setMainColor(GrainRGB *color, real32_t alpha) {
	ivMainColor[0] = color->ivR; ivMainColor[1] = color->ivG; ivMainColor[2] = color->ivB; ivMainColor[3] = alpha;
}



void GrainGL_Object2D::setVertexColor(int32_t offs, real32_t r, real32_t g, real32_t b, real32_t alpha) {

	if (offs < ivVertexCount && ivColorData) {
		GLfloat *c =  &ivColorData[offs * 4];
		c[0] = r;
		c[1] = g;
		c[2] = b;
		c[3] = alpha;
	}
}



void GrainGL_Object2D::setVertexColor(int32_t offs, GrainRGB *color) {
	setVertexColor(offs, color, 1.0);
}



void GrainGL_Object2D::setVertexColor(int32_t offs, GrainRGB *color, real32_t alpha) {

	if (offs < ivVertexCount && ivColorData && color) {
		GLfloat *c =  &ivColorData[offs * 4];
		c[0] = color->ivR;
		c[1] = color->ivG;
		c[2] = color->ivB;
		c[3] = alpha;
	}
}



GLushort *GrainGL_Object2D::getIndexPtr(int32_t offs) {
	return offs < ivIndexCount && ivIndexData ? &ivIndexData[offs * 4] : ivIndexData;
}



void GrainGL_Object2D::setIndex(int32_t offs, GLushort index) {

	if (offs < ivIndexCount && ivIndexData)
		ivIndexData[offs] = index;
}




void GrainGL_Object2D::setVertexAll(int32_t offs, GrainVec2 *vertex, GrainVec2 *uv, GrainRGB *color, real32_t alpha) {

	if (vertex)
		setVertex(offs, vertex);

	if (uv)
		setUV(offs, uv);

	if (color)
		setVertexColor(offs, color, alpha);
}



void GrainGL_Object2D::setImage(GrainImage *image, bool initMode) {

	if (ivTextureBufferID == 0)
		glGenTextures(1, &ivTextureBufferID);

	glActiveTexture(ivTextureUnitID);
	glBindTexture(GL_TEXTURE_2D, ivTextureBufferID);

	image->glTexture(ivTextureUnitID, initMode);

	ivTextureWidth = image->getWidth();
	ivTextureHeight = image->getHeight();
}



void GrainGL_Object2D::updateVAO(uint16_t mask) {

	//	Todo
	//	GL_STATIC_DRAW
	

	if (!ivVao)
		return;

	ivVao->beginSetup();	// Todo: Optimize without deleting buffers

	if (mask & UPDATE_VERTEX) {
		glBindBuffer(GL_ARRAY_BUFFER, ivVao->getVBO(VBO_INDEX_VERTEX));
		glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)sizeof(GrainVec2) * ivVertexCount, ivVertexData, GL_STATIC_DRAW);
		GLuint attr = (GLuint)ivVao->enableVertexAttribArray("vVertex");
		glVertexAttribPointer(attr, 2, GL_FLOAT, GL_FALSE, 0, 0);
	}

	if (ivUvData && (mask & UPDATE_UV)) {
		glBindBuffer(GL_ARRAY_BUFFER, ivVao->getVBO(ivVboIndexUV));
		glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)sizeof(GrainVec2) * ivVertexCount, ivUvData, GL_STATIC_DRAW);
		GLuint attr = (GLuint)ivVao->enableVertexAttribArray("vUV");
		glVertexAttribPointer(attr, 2, GL_FLOAT, GL_FALSE, 0, 0);
	}

	if (ivColorData && (mask & UPDATE_COLOR)) {
		glBindBuffer(GL_ARRAY_BUFFER, ivVao->getVBO(ivVboIndexColor));
		glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)sizeof(GLfloat) * 4 * ivVertexCount, ivColorData, GL_STATIC_DRAW);
		GLuint attr = (GLuint)ivVao->enableVertexAttribArray("vVertexColor");
		glVertexAttribPointer(attr, 4, GL_FLOAT, GL_FALSE, 0, 0);
	}

	if (ivIndexData && (mask & UPDATE_INDEX)) {
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ivVao->getVBO(ivVboIndexIndex));
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, (GLsizeiptr)sizeof(GLushort) * ivIndexCount, ivIndexData, GL_STATIC_DRAW);
	}

	ivVao->endSetup();
}



void GrainGL_Object2D::setOrigin(real32_t x, real32_t y) { ivOrigin.ivX = x; ivOrigin.ivY = y; }
void GrainGL_Object2D::setOrigin(GrainVec2 *origin) { ivOrigin = *origin; }
void GrainGL_Object2D::setScale(real32_t x, real32_t y) { ivScale.ivX = x; ivScale.ivY = y; }
void GrainGL_Object2D::setScale(GrainVec2 *scale) { ivScale = *scale; }
void GrainGL_Object2D::setRotation(real32_t rotation) { ivRotation = rotation; }



bool GrainGL_Object2D::doesUseTexture() {
	return ivDrawMode >= DRAW_MODE_FIRST_TEXTURE_MODE && ivDrawMode <= DRAW_MODE_LAST_TEXTURE_MODE;
}



void GrainGL_Object2D::setMatrix(GrainMatrix4 *modelMatrix, GrainMatrix4 *viewMatrix) {

	if (!ivVao)
		return;
	
	if (modelMatrix) {
		GLint vModelMatrixLocation = glGetUniformLocation(ivVao->ivProgramID, "vModelMatrix");
		glUniformMatrix4fv(vModelMatrixLocation, 1, GL_TRUE, modelMatrix->getPtr());
	}
	
	if (viewMatrix) {
		GLint vViewMatrixLocation = glGetUniformLocation(ivVao->ivProgramID, "vViewMatrix");
		glUniformMatrix4fv(vViewMatrixLocation, 1, GL_TRUE, viewMatrix->getPtr());
	}
}



void GrainGL_Object2D::set(GrainVec2 origin, GrainVec2 scale, real32_t rotation, GrainRGB color, GLint drawColorMode, GLint drawMode) {

	if (!ivVao)
		return;

	glUniform2fv(glGetUniformLocation(ivVao->ivProgramID, "vOrigin"), 1, origin.glPtr());
	glUniform2fv(glGetUniformLocation(ivVao->ivProgramID, "vScale"), 1, scale.glPtr());
	glUniform1f(glGetUniformLocation(ivVao->ivProgramID, "vRotation"), rotation);

	GLfloat colorValues[4] = { color.ivR, color.ivG, color.ivB, 1.0f };
	glUniform4fv(glGetUniformLocation(ivVao->ivProgramID, "vMainColor"), 1, colorValues);
	
	glUniform1i(glGetUniformLocation(ivVao->ivProgramID, "vDrawColorMode"), drawColorMode);
	glUniform1i(glGetUniformLocation(ivVao->ivProgramID, "vDrawMode"), drawMode);
}



void GrainGL_Object2D::draw(int16_t parameterMask) {

	static GrainMatrix4 identityMatrix;

	if (!ivVao)
		return;

	ivVao->beginDrawing();

	if (doesUseTexture()) {
		glActiveTexture(ivTextureUnitID);
		glBindTexture(GL_TEXTURE_2D, ivTextureBufferID);
		GLint vColorTextureLocation = glGetUniformLocation(ivVao->ivProgramID, "vColorTexture");
		glUniform1i(vColorTextureLocation, (GLint)ivTextureUnitID - GL_TEXTURE0);
	}

	if (parameterMask & DRAW_PARAMETER_ORIGIN)
		glUniform2fv(glGetUniformLocation(ivVao->ivProgramID, "vOrigin"), 1, ivOrigin.glPtr());

	if (parameterMask & DRAW_PARAMETER_SCALE)
		glUniform2fv(glGetUniformLocation(ivVao->ivProgramID, "vScale"), 1, ivScale.glPtr());

	if (parameterMask & DRAW_PARAMETER_ROTATION)
		glUniform1f(glGetUniformLocation(ivVao->ivProgramID, "vRotation"), ivRotation);

	if (parameterMask & DRAW_PARAMETER_MAIN_COLOR)
		glUniform4fv(glGetUniformLocation(ivVao->ivProgramID, "vMainColor"), 1, ivMainColor);

	if (parameterMask & DRAW_PARAMETER_DRAW_COLOR_MODE)
		glUniform1i(glGetUniformLocation(ivVao->ivProgramID, "vDrawColorMode"), ivDrawColorMode);

	if (parameterMask & DRAW_PARAMETER_DRAW_MODE)
		glUniform1i(glGetUniformLocation(ivVao->ivProgramID, "vDrawMode"), ivDrawMode);

	glDrawElements(GL_TRIANGLES, ivIndexCount / 3, GL_UNSIGNED_SHORT, ivIndexData);

	ivVao->endDrawing();
}


// Todo: draw without parameter updates for faster sprites and glyphs



