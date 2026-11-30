//
//  GrainImage.h
//
//  Created by Roald Christesen on 15.06.12.
//  Copyright 2012 Roald Christesen. All rights reserved.
//


#ifndef GrainImage_h
#define GrainImage_h

#include "GrainColor.h"
#include "GrainGradient.h"
#include "GrainVec2.h"



// Forward declarations

class GrainLUT3;
class GrainLevelCurve;
class GrainLevelCurveComputer;
class GrainCDL;
class GrainVec2_ui8;
class GrainVec2_i32;
class GrainVec2_ui32;
class GrainRect_i32;



class GrainNSImageAccessor
{
private:
	NSImage *nsImage;
	NSData *data;
	NSBitmapImageRep *bitmapRep;
	
public:
	int32_t width;
	int32_t height;
	int16_t depth;
	int16_t bitDepth;
	bool isPlanar;

public:
	GrainNSImageAccessor(NSImage *nsImage);
	~GrainNSImageAccessor();
	
	bool isGreyScale();
	bool isRGB();
	void *getDataPtr();
	
	void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout);
};



#pragma mark -
#pragma mark GrainImageUInt8


class GrainImageUInt8
{
private:
	int16_t depth;				// Number of channels
	int32_t width;				// Width in pixels
	int32_t height;				// Height in pixels
	int16_t bytesPerPixel;
	int32_t bytesPerRow;
	
	size_t currDataSize;
	uint8_t *data;
	
	
public:
	GrainImageUInt8(int16_t depth, int32_t width, int32_t height);
	GrainImageUInt8(NSImage *image);
	~GrainImageUInt8();

	void _init(int16_t depth, int32_t width, int32_t height, bool realloc);

	grain_err_t copyData(void *data, int32_t width, int32_t height, int16_t depth, int16_t bitDepth, bool isPlanar);
	grain_err_t copyData(GrainNSImageAccessor *acc);
	
	bool usable();
	
	int16_t getDepth();
	int32_t getWidth();
	int32_t getHeight();
	int16_t getBytesPerPixel();
	int32_t getBytesPerRow();
	
	int32_t getPixelCount();
	int32_t getValuesCount();
	
	
	uint8_t *getPtr();
	uint8_t *getPtrAtRow(int32_t row);
	uint8_t *getPtrAtPos(int32_t x, int32_t y);
	GrainVec2_ui8 *getVec2();
	GrainVec2_ui8 *getVec2AtRow(int32_t row);
	GrainVec2_ui8 *getVec2AtPos(int32_t x, int32_t y);
	size_t getDataSize();
	
	bool setSize(int32_t width, int32_t height);
	bool setTypeAndSize(GrainImageUInt8 *image);
	bool setTypeAndSize(int16_t depth, int32_t width, int32_t height);
	
	static GrainImageUInt8 *useBuffer(GrainImageUInt8 *buffer, int16_t depth, int32_t width, int32_t height);
	
	void clear();
	void clear(uint8_t value);
	void invert();

	void flipHorizontal();
	void flipVertical();
	void rotate180();


	void draw(GrainImageUInt8 *image, int32_t x, int32_t y);

	
	GrainImageUInt8 *getGreyscaleVersion(GrainImageUInt8 *buffer = nullptr);

	NSBitmapImageRep *getNSBitmapImageRep();
	void copyToNSBitmapImageRep(NSBitmapImageRep *bitmapRep);
	bool saveTIFF(const char *path);

	static GrainImageUInt8 *fromFile(const char *path, grain_err_t *err);
	static GrainImageUInt8 *fromBundle(NSBundle *bundle, const char *name, grain_err_t *err);


	
	// OpenGL functions
	
	GLenum glGetFormat();
	GLenum glGetType();
	bool glTexture(GLenum textureUnitID, bool initMode);
};



#pragma mark -
#pragma mark GrainImageUInt16


class GrainImageUInt16
{
private:
	int16_t depth;				// Number of channels
	int32_t width;				// Width in pixels
	int32_t height;				// Height in pixels
	int16_t bytesPerPixel;
	int32_t bytesPerRow;

	size_t currDataSize;
	uint16_t *data;


public:
	GrainImageUInt16(int16_t depth, int32_t width, int32_t height);
	GrainImageUInt16(GrainImageUInt16 *image);
	GrainImageUInt16(NSImage *image);
	~GrainImageUInt16();

	void _init(int16_t depth, int32_t width, int32_t height, bool realloc);
	
	bool copyData(GrainImageUInt16 *image);
	bool copyData(GrainImage *image);
	grain_err_t copyData(void *data, int32_t width, int32_t height, int16_t depth, int16_t bitsPerPixel, bool isPlanar);
	grain_err_t copyData(GrainNSImageAccessor *acc);
	bool copyRegion(GrainImageUInt16 *image, GrainRect_i32 *region);
	bool copyRegion(GrainImageUInt16 *image, int32_t regionX, int32_t regionY, int32_t regionWidth, int32_t regionHeight);

	bool usable();

	int16_t getDepth();
	int32_t getWidth();
	int32_t getHeight();
	int16_t getBytesPerPixel();
	int32_t getBytesPerRow();

	int32_t getPixelCount();
	int32_t getValuesCount();


	uint16_t *getPtr();
	uint16_t *getPtrAtRow(int32_t row);
	uint16_t *getPtrAtPos(int32_t x, int32_t y);
	size_t getDataSize();
	
	bool setSize(int32_t width, int32_t height);
	bool setTypeAndSize(GrainImageUInt16 *image);
	bool setTypeAndSize(int16_t depth, int32_t width, int32_t height);

	void clear();
	void clear(uint16_t v);
	void shiftBits(int32_t shift);
	
	
	static GrainImageUInt16 *useBuffer(GrainImageUInt16 *buffer, int16_t depth, int32_t width, int32_t height);

	bool sameSize(GrainImageUInt16 *image);
	


	void flipHorizontal();
	void flipVertical();
	void rotate180();
	
	void linearization(uint16_t *table, int32_t tableLength);
	
	bool getMosaicRGBSample(int16_t cfaPattern, GrainVec2_i32 *point, int16_t size, uint16_t max, GrainRGB *sample);
	bool getMosaicBlack(int16_t cfaPattern, int16_t hBorder, int16_t vBorder, GrainRGB *black);

	int32_t getOffsets(int32_t left, int32_t right, int32_t top, int32_t bottom, bool exclFlag, int32_t exclX, int32_t exclY, int32_t plane, int32_t size, int32_t *output);
	
	
	// OpenGL functions
	
	GLenum glGetFormat();
	GLenum glGetType();
	bool glTexture(GLenum textureUnitID, bool initMode);
	
	
	NSBitmapImageRep *getNSBitmapImageRep(int16_t bitsPerSample);
	void copyToNSBitmapImageRep(NSBitmapImageRep *bitmapRep);
	bool saveTIFF(const char *path, int16_t bitsPerSample);
	
	static GrainImageUInt16 *fromFile(const char *path, grain_err_t *err);
	static GrainImageUInt16 *fromBundle(NSBundle *bundle, const char *name, grain_err_t *err);
};



#pragma mark -
#pragma mark GrainImage

class GrainImage
{
public:
	enum
	{
		TYPE_UNKNOWN = 0,
		TYPE_GREY = 1,
		TYPE_RGB = 2,
		TYPE_RGBA = 3,
		TYPE_YUV = 4,
		TYPE_XYZ = 5,
		TYPE_XY = 6
	};

	
	
private:
	int16_t type;				// Image type
	int32_t width;				// Width in pixels
	int32_t height;				// Height in pixels
	int16_t depth;				// Number of channels
	int16_t bytesPerPixel;
	int32_t bytesPerRow;

	size_t currDataSize;
	real32_t *data;

	
public:
	GrainImage(GrainImage *image);
	GrainImage(int16_t type, int32_t width, int32_t height);
	GrainImage(NSImage *image);
	~GrainImage();
	
	void _init(int16_t type, int32_t width, int32_t height, bool realloc);
	bool usable();

	int16_t getType();
	bool isGreyType();
	bool isRGBType();
	bool isRGBAType();
	bool isYUVType();
	bool isXYZType();
	bool isXYType();

	int32_t getWidth();
	int32_t getHeight();
	int16_t getDepth();
	int16_t getBytesPerPixel();
	int32_t getBytesPerRow();
	int32_t getPixelCount();
	int32_t getValuesCount();
	
	void getRect(GrainRect_i32 *rect);
	
	real32_t getAspect();
	
	real32_t *getPtr();
	real32_t *getPtrAtRow(int32_t row);
	real32_t *getPtrAtPos(int32_t x, int32_t y);
	GrainRGB *getRGBPtr();
	GrainRGB *getRGBPtrAtRow(int32_t row);
	GrainRGB *getRGBPtrAtPos(int32_t x, int32_t y);
	GrainVec2 *getVec2AtPos(int32_t x, int32_t y);
	size_t getDataSize();

	bool setSize(int32_t width, int32_t height);
	bool setTypeAndSize(GrainImage *image);
	bool setTypeAndSize(int16_t type, int32_t width, int32_t height);
	
	static GrainImage *useBuffer(GrainImage *buffer, int16_t type, int32_t width, int32_t height);


	bool sameSize(GrainImage *image);
	bool sameSize(GrainImageUInt8 *image);
	bool sameSize(GrainImageUInt16 *image);

	bool sameFormat(GrainImage *image);

	GrainImage *copy();
	bool copyData(GrainImage *image);
	bool copyData(GrainImageUInt8 *image);
	bool copyData(GrainImageUInt16 *image);
	bool copyData(void *data, int32_t width, int32_t height, int16_t depth, int16_t bitsPerPixel, bool planar, bool floatingPoint);
	bool copyPlanes(GrainImage *image, uint8_t (*planesIndizes)[2], int16_t planeCount);
	bool copyRegion(GrainImage *image, GrainRect_i32 *region);
	bool copyRegion(GrainImage *image, int32_t regionX, int32_t regionY, int32_t regionWidth, int32_t regionHeight);
	bool copyRows(GrainImage *image, int32_t offset, int32_t count);
	bool copyColumns(GrainImage *image, int32_t offset, int32_t count);
	bool copyColumns(GrainImage *image, int32_t offset, int32_t count, int32_t skipTop, int32_t skipBottom);
	bool copyBorder(GrainImage *image, int32_t size);
	
	bool copyQuadrilateral(GrainImage *image, GrainVec2 *p0, GrainVec2 *p1, GrainVec2 *p2, GrainVec2 *p3);
	
	bool __lut(GrainVec2 *p0, GrainVec2 *p1, GrainVec2 *p2, GrainVec2 *p3, GrainVec2 *lut0, GrainVec2 *lut1, int32_t size, int32_t iteration);

	bool getColorAt(int32_t x, int32_t y, GrainRGB *output);
	bool setColorAt(int32_t x, int32_t y, GrainRGB *input);
	bool addColor(int32_t x, int32_t y, GrainRGB *color);
	bool addScaledColorAt(int32_t x, int32_t y, GrainRGB *input, real32_t scale);
	
	bool sample(GrainVec2 *pos, real32_t *sample);
	bool sample(real32_t x, real32_t y, real32_t *sample);

	void cell(real32_t *s, real32_t *output);

	void clear();
	void clear(real32_t value);
	void clear(real32_t r, real32_t g, real32_t b);
	void clear(GrainRGB *color);
	void clearChannel(int16_t channelIndex, real32_t value);

	void fillRow(int32_t y, GrainRGB *color);
	void fillColumn(int32_t x, GrainRGB *color);
	void fillGradientHorizontal(GrainGradient *gradient);
	void fillGradientVertical(GrainGradient *gradient);
	void fillGradient(GrainGradient *gradient, GrainVec2 *p0, GrainVec2 *p1);

	
	
	// Todo!
	// setType ... converts the type
	// scale

	void invert();
	
	// gamma

	void flipHorizontal();
	void flipVertical();
	
	grain_err_t rotate90(GrainImage *buffer = nullptr);
	void rotate180();
	
	// gaussian blur
	// unsharpMask
	// vignette
	
	
	void getLimits(real32_t *min, real32_t *max);
	
	GrainImage *getGreyscaleVersion(GrainImage *buffer = nullptr);
	
	GrainImage *getFourFifthSized(GrainImage *buffer = nullptr);	// 4/5
	GrainImage *getTwoThirdsSized(GrainImage *buffer = nullptr);	// 2/3
	GrainImage *getHalfSized(GrainImage *buffer = nullptr);		// 1/2
	GrainImage *getTwoFifthSized(GrainImage *buffer = nullptr);	// 2/5
	GrainImage *getOneThirdsSized(GrainImage *buffer = nullptr);	// 1/3
	GrainImage *getQuarterSized(GrainImage *buffer = nullptr);		// 1/4
	GrainImage *getOneFifthSized(GrainImage *buffer = nullptr);	// 1/5
	// 1/6
	// 1/8
	// 1/10


	GrainImage *resize(GrainImage *buffer, int32_t newWidth, int32_t newHeight);
	
	GrainImage *extendFrame(GrainImage *buffer, int32_t borderSize);
	

	void scale(real32_t scale);
	void scale(real32_t scale0, real32_t scale1, real32_t scale2);
	void scale(real32_t min, real32_t max, real32_t newMin, real32_t newMax);
	void scaleChannel(int16_t channelIndex, real32_t scale);
	void translateChannel(int16_t channelIndex, real32_t offset);
	void scaleSaturation(real32_t scale);
	void normalize();
	void limit(real32_t min, real32_t max);
	void limit(real32_t min0, real32_t max0, real32_t min1, real32_t max1, real32_t min2, real32_t max2);

	void difference(GrainImage *image);
	void difference(GrainImage *image0, GrainImage *image1);
	
	bool combineDiffSoftLight(GrainImage *input, real32_t amount, GrainImage *output = nullptr);


	bool applyCDL(GrainCDL *cdl);

	bool applyCDL(real32_t blackPoint, real32_t lift, real32_t *gammaSamples, real32_t gain, int32_t gammaSamplesLength);
	bool applyCDL(real32_t blackPoint, real32_t lift, real32_t gamma, real32_t gain);

	bool applyCDL(real32_t blackPoint,
				  real32_t rLift, real32_t *rGammaSamples, real32_t rGain,
				  real32_t gLift, real32_t *gGammaSamples, real32_t gGain,
				  real32_t bLift, real32_t *bGammaSamples, real32_t bGain,
				  int32_t gammaSamplesLength);

	bool applyCDL(real32_t blackPoint,
				  real32_t rLift, real32_t rGamma, real32_t rGain,
				  real32_t gLift, real32_t gGamma, real32_t gGain,
				  real32_t bLift, real32_t bGamma, real32_t bGain);

	bool transform(GrainMatrix3 *matrix);
	bool applyLevelCurve(GrainLevelCurveComputer *curveComputer);
	bool applyLUT(real32_t *redLUT, real32_t *greenLUT, real32_t *blueLUT, int32_t resolution);
	void applyLUT3(GrainLUT3 *lut);
	
	void highlightClipping(real32_t bottomLevel, real32_t topLevel, GrainRGB *bottomColor, GrainRGB *topColor);
	
	
	GrainImage *buildUVLuminaCombination(GrainImage *uImage, GrainImage *vImage, GrainRect_i32 *region, GrainImage *combinedImage);
	GrainImage *buildUVLuminaCombination(GrainImage *uImage, GrainImage *vImage, int32_t regionX, int32_t regionY, int32_t regionWidth, int32_t regionHeight, GrainImage *combinedImage);

	void getFilmGrainPos(GrainImage *filmGrainImage, int32_t *xOffs, int32_t *yOffs);
	bool addFilmGrain(GrainImage *filmGrainImage, int16_t mode, real32_t f, int32_t xOffs, int32_t yOffs);
	
	grain_err_t buildRGBWaveformScope(GrainImage *image, real32_t scale);
	grain_err_t buildRGBVectorScope(GrainImage *image, GrainRect_i32 *region, real32_t scale);

	
	real32_t *getRGBHistogram(int32_t resolution, real32_t *buffer);


	real32_t cdl(real32_t value, real32_t offset, real32_t slope, real32_t power);
	real32_t lift(real32_t value, real32_t lift, real32_t gain, real32_t gamma);
	
	
	NSBitmapImageRep *getNSBitmapImageRep(int16_t bitsPerSample);
	NSBitmapImageRep *getNSBitmapImageRepReuseData();
	void copyToNSBitmapImageRep(NSBitmapImageRep *bitmapRep);

	static GrainImage *fromFile(const char *path, int16_t type);
	bool saveJPEG(const char *path);
	bool saveTIFF(const char *path, int16_t bitsPerSample);


	// Todo!
	// getCIImage

	void renderVignette();

	void getAverageColor(GrainVec2_i32 *point, int32_t size, GrainRGB *color);

	void copyMosaicValues(GrainImage *cfaImage, int16_t cfaPattern);
	bool getMosaicRGBSample(int16_t cfaPattern, GrainVec2_i32 *point, int32_t size, GrainRGB *sample);
	GrainImage *getMosaicVersion(int16_t cfaPattern);
	GrainImageUInt16 *getMosaicVersionUInt16(int16_t cfaPattern, GrainRGB *cfaMin = nullptr, GrainRGB *cfaMax = nullptr, real32_t gamma = 1.0, int16_t bitDepth = 16);

	bool cfaSimpleGreenInterpolation(int16_t cfaPattern);
	
	GrainImage *median3x3(GrainImage *output);
	
	GrainImage *denoise(GrainImage *output, GrainImage *buffer, real32_t threshold, real32_t offset, real32_t slope, real32_t power, real32_t exponent);
	GrainImage *blur5(GrainImage *output);
	GrainImage *blur5(GrainImage *output, real32_t *kernelValues);
	GrainImage *blur3(GrainImage *buffer, real32_t *kernelValues = nullptr);
	GrainImage *blur3Fine(GrainImage *output, real32_t *kernelValues);
	GrainImage *blurWeighted(GrainImage *output, real32_t low, real32_t high);
	GrainImage *blurRoald2(GrainImage *output, GrainImage *buffer, real32_t low, real32_t high);
	void denoiseRoald(GrainImage *buffer, real32_t low, real32_t high);
	
	void buildMaskRoald(GrainImage *image, real32_t threshold);
	void buildContrastMask3(GrainImage *image);
	void buildContrastMask5(GrainImage *image);
	
	GrainImage *edges(GrainImage *output);

	bool blend(GrainImage *image, GrainImage *mask);

	
	// Utilities

	int32_t getOffsets(int32_t left, int32_t right, int32_t top, int32_t bottom, bool exclFlag, int32_t exclX, int32_t exclY, int32_t plane, int32_t size, int32_t *output);

	GLenum glGetFormat();
	GLenum glGetType();
	

	void buildLUT3Slice(GrainLUT3 *lut, int32_t sliceIndex);
	
	void nlMeansInterpolation(int32_t iDWin, int32_t iDBloc, real32_t fSigma, real32_t fFiltPar, GrainImage *denoisedImage);
};



#pragma mark -
#pragma mark Helper functions

/*
 *	Helper functions
 *
 ********************************************************************************/


NSImage *Grain_NSImageFromBundle(NSBundle *bundle, const char *name);

int32_t GrainImage_getOffsets(int32_t width, int32_t height, int32_t depth,
							  int32_t left, int32_t right, int32_t top, int32_t bottom,
							  bool exclFlag, int32_t exclX, int32_t exclY, int32_t plane,
							  int32_t size, int32_t *output);

grain_err_t GrainImage_getCFAOffsets(int16_t cfaPattern, int32_t width, int32_t height, int32_t blockWidth, int32_t blockHeight,
									 int32_t *redLength, int32_t *greenLength, int32_t *blueLength,
									 int32_t **redOffsets, int32_t **greenOffsets, int32_t **blueOffsets);





#endif
