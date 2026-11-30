//
//  GrainImage.mm
//
//  Created by Roald Christesen on 15.06.12.
//  Copyright 2012 Roald Christesen. All rights reserved.
//


#include "GrainImage.h"
#include "GrainLog.h"
#include "Grain.h"
#include "GrainMatrix3.h"
#include "GrainGL_Context.h"
#include "GrainDemosaic.h"
#include "GrainLevelCurve.h"
#include "GrainLUT3.h"
#include "GrainUtils.h"
#include "GrainQuadrilateral.h"
#include "GrainLine.h"
#include "GrainRect_i32.h"
#include "GrainCDL.h"
#include "GrainYUV.h"


#import <OpenGL/OpenGL.h>
#import <OpenGL/gl3.h>
//#import <OpenGL/CGLTypes.h>
//#import <OpenGL/CGLCurrent.h>


//	Todo
//	...



/*
 *	GrainNSImageAccessor
 *
 *	Helps dealing with images of type OSX NSImage
 *
 ********************************************************************************/


GrainNSImageAccessor::GrainNSImageAccessor(NSImage *nsImage)
{
	this->nsImage = nsImage;
	data = [[NSData alloc] initWithData:[nsImage TIFFRepresentation]];
	bitmapRep = [[NSBitmapImageRep alloc] initWithData:data];
	
	width = (int32_t)[bitmapRep pixelsWide];
	height = (int32_t)[bitmapRep pixelsHigh];
	depth = (int16_t)[bitmapRep samplesPerPixel];
	bitDepth = (int16_t)[bitmapRep bitsPerPixel] / depth;
	isPlanar =  [bitmapRep isPlanar];
}



GrainNSImageAccessor::~GrainNSImageAccessor()
{
	[data release];
	[bitmapRep release];
}


/*doc-oc
 *
 *	
 *
 */

bool GrainNSImageAccessor::isGreyScale()
{
	return depth == 1;
}



bool GrainNSImageAccessor::isRGB()
{
	return depth == 3;
}



void * GrainNSImageAccessor::getDataPtr()
{
	return (void *)[bitmapRep bitmapData];
}



void GrainNSImageAccessor::writeLog(const char *name, int16_t indent, FILE *stream)
{
	//	Todo
	//	Simple and complete version
	
	GrainLog(stream, indent, "%s\n", name != nullptr ? name : "GrainNSImageAccessor");
	indent++;

	GrainLog(stream, indent, "dimension: %d x %d (width x height)\n", width, height);
	GrainLog(stream, indent, "depth: %d\n", depth);
	GrainLog(stream, indent, "bitDepth: %d\n", bitDepth);
	GrainLog(stream, indent, "isPlanar: %d\n", isPlanar);
}



/*
 *	GrainImageUInt8
 *
 ********************************************************************************/


GrainImageUInt8::GrainImageUInt8(int16_t depth, int32_t width, int32_t height)
{
	data = nullptr;
	currDataSize = 0;
	_init(depth, width, height, true);
}



GrainImageUInt8::GrainImageUInt8(NSImage *image)
{
	//	Todo:
	//	Support for 16 bit images
	//	Support for RGB

	data = nullptr;
	currDataSize = 0;
	
	
	GrainNSImageAccessor *nsImageAccessor = new GrainNSImageAccessor(image);
	
	_init((int16_t)nsImageAccessor->depth, nsImageAccessor->width, nsImageAccessor->height, true);
	grain_err_t err = copyData(nsImageAccessor);

	if (err != Grain::SUCCESS)
	{
		// Todo, implement error handling ...
	}
	
	// Clean up

	delete nsImageAccessor;
}



GrainImageUInt8::~GrainImageUInt8()
{
	free(data);
}



void GrainImageUInt8::_init(int16_t depth, int32_t width, int32_t height, bool realloc)
{
	this->depth = depth;
	this->width = width;
	this->height = height;
	bytesPerPixel = depth * (int16_t)sizeof(uint8_t);
	bytesPerRow = (int32_t)bytesPerPixel * width;
	
	size_t newDataSize = (size_t)width * (size_t)height * (size_t)bytesPerPixel;
	
	if (realloc || newDataSize > currDataSize)	// Force memory reallocation
	{
		free(data);
		data = nullptr;
		currDataSize = 0;
	}
		
	if (data == nullptr)
	{
		data = (uint8_t *)malloc(newDataSize);
		currDataSize = data != nullptr ? newDataSize : 0;
	}
	
	clear();
}



grain_err_t GrainImageUInt8::copyData(void *data, int32_t width, int32_t height, int16_t depth, int16_t bitDepth, bool isPlanar)
{
	if (!usable())
		return Grain::ERR_IMAGE_UNUSABLE;

	if (data == nullptr)
		return Grain::ERR_NULL_DATA;
	
	if (width != this->width || height != this->height)
		return Grain::ERR_IMAGE_UNSUPPORTED_DIMENSION;
	

	if (isPlanar)
	{
		// RRR...GGG...BBB...

		// Todo, implementation ...
		
		return Grain::ERR_IMAGE_UNSUPPORTED_PLANARITY;
	}
	else
	{
		// RGB RGB RGB...

		int n = getValuesCount();
		uint8_t *d = getPtr();

		if (depth == this->depth)
		{
			if (bitDepth == 8)
			{
				memcpy(d, data, getDataSize());
				return Grain::SUCCESS;
			}
			
			if (bitDepth == 16)
			{
				uint16_t *s = (uint16_t *)data;
				while (n--)
				{
					*d++ = (*s >> 8);
					s++;
				}
				
				return Grain::SUCCESS;
			}
		}
		else if (this->depth == 1)
		{
			// Destination is Grey

			if (bitDepth == 8 && (depth == 3 || depth == 4))	// 8 bit RGB or RGBA
			{
				uint8_t *s = (uint8_t *)data;
				while (n--)
				{
					*d++ = (uint8_t)(((int16_t)s[0] + (int16_t)s[1] + (int16_t)s[2]) / 3);	// Todo: Rec709 weights
					s += depth;
				}
				return Grain::SUCCESS;
			}
		}
	}
	
	return Grain::ERR_BAD_ARGS;
}



grain_err_t GrainImageUInt8::copyData(GrainNSImageAccessor *acc)
{
	return copyData(acc->getDataPtr(), acc->width, acc->height, acc->depth, acc->bitDepth, acc->isPlanar);
}



bool GrainImageUInt8::usable() { return (width > 0 && height > 0 && depth > 0 && data != nullptr); }

int16_t GrainImageUInt8::getDepth() { return depth; }
int32_t GrainImageUInt8::getWidth() { return width; }
int32_t GrainImageUInt8::getHeight() { return height; }
int16_t GrainImageUInt8::getBytesPerPixel() { return bytesPerPixel; }
int32_t GrainImageUInt8::getBytesPerRow() { return bytesPerRow; }
int32_t GrainImageUInt8::getPixelCount() { return width * height; }
int32_t GrainImageUInt8::getValuesCount() { return width * height * depth; }



uint8_t *GrainImageUInt8::getPtr() { return data; }



uint8_t *GrainImageUInt8::getPtrAtRow(int32_t row)
{
	return &data[row * width * depth];
}



uint8_t *GrainImageUInt8::getPtrAtPos(int32_t x, int32_t y)
{
	return &data[(y * width + x) * depth];
}


GrainVec2_ui8 *GrainImageUInt8::getVec2()
{
	return (GrainVec2_ui8 *)data;
}


GrainVec2_ui8 *GrainImageUInt8::getVec2AtRow(int32_t row)
{
	return (GrainVec2_ui8 *)&data[row * width * depth];
}


GrainVec2_ui8 *GrainImageUInt8::getVec2AtPos(int32_t x, int32_t y)
{
	return (GrainVec2_ui8 *)&data[(y * width + x) * depth];
}



size_t GrainImageUInt8::getDataSize()
{
	return (size_t)width * (size_t)height * (size_t)bytesPerPixel;
}



bool GrainImageUInt8::setSize(int32_t width, int32_t height)
{
	_init(depth, width, height, false);
	return data != nullptr;
}



bool GrainImageUInt8::setTypeAndSize(GrainImageUInt8 *image)
{
	return setTypeAndSize(image->getDepth(), image->getWidth(), image->getHeight());
}



bool GrainImageUInt8::setTypeAndSize(int16_t depth, int32_t width, int32_t height)
{
	_init(depth, width, height, false);
	return data != nullptr;
}



GrainImageUInt8 *GrainImageUInt8::useBuffer(GrainImageUInt8 *buffer, int16_t depth, int32_t width, int32_t height)
{
	if (buffer != nullptr)
		buffer->_init(depth, width, height, true);		// Reuse an existing buffer
	else
		buffer = new GrainImageUInt8(depth, width, height);	// Allocate new buffer
	
	return buffer;
}



void GrainImageUInt8::clear()
{
	clear(0);
}



void GrainImageUInt8::clear(uint8_t value)
{
	uint8_t *p = getPtr();
	int32_t n = getValuesCount();
	while (n--)
		*p++ = value;
}



void GrainImageUInt8::invert()
{
	uint8_t *p = getPtr();
	int32_t n = getValuesCount();
	while (n--)
	{
		*p = 255 - *p;
		p++;
	}
}



void GrainImageUInt8::flipHorizontal()
{
	if (!usable())
		return;
	

	if (depth == 1)
	{
		for (int32_t yi = 0; yi < height; yi++)
		{
			uint8_t *a = getPtrAtPos(0, yi);
			uint8_t *b = getPtrAtPos(width - 1, yi);
			uint8_t temp;

			for (int32_t xi = 0; xi < width / 2; xi++)
			{
				temp = *a;
				*a++ = *b;
				*b-- = temp;
			}
		}
	}
	else if (depth == 3)
	{
		for (int32_t yi = 0; yi < height; yi++)
		{
			uint8_t *a = getPtrAtPos(0, yi);
			uint8_t *b = getPtrAtPos(width - 1, yi);
			uint8_t temp;
			
			for (int32_t xi = 0; xi < width / 2; xi++)
			{
				temp = *a; *a++ = *b; *b++ = temp;
				temp = *a; *a++ = *b; *b++ = temp;
				temp = *a; *a++ = *b; *b = temp;
				b -= 5;
			}
		}
	}
}



void GrainImageUInt8::flipVertical()
{
	if (!usable())
		return;
	

	if (depth == 1)
	{
		for (int32_t yi = 0; yi < height / 2; yi++)
		{
			uint8_t *a = getPtrAtPos(0, yi);
			uint8_t *b = getPtrAtPos(0, height - 1 - yi);
			uint8_t temp;
			
			for (int32_t xi = 0; xi < width; xi++)
			{
				temp = *a;
				*a++ = *b;
				*b++ = temp;
			}
		}
	}
	else if (depth == 3)
	{
		for (int32_t yi = 0; yi < height / 2; yi++)
		{
			uint8_t *a = getPtrAtPos(0, yi);
			uint8_t *b = getPtrAtPos(0, height - 1 - yi);
			uint8_t temp;
			
			for (int32_t xi = 0; xi < width; xi++)
			{
				temp = *a; *a++ = *b; *b++ = temp;
				temp = *a; *a++ = *b; *b++ = temp;
				temp = *a; *a++ = *b; *b++ = temp;
			}
		}
	}
}



void GrainImageUInt8::rotate180()
{
	//	Rotates image 180 degrees by diagonal swapping the pixels

	if (!usable())
		return;
	
	uint8_t *a = getPtr();
	uint8_t *b = getPtrAtPos(width - 1, height - 1);
	int32_t n = getPixelCount() / 2;
	uint8_t temp;

	if (depth == 1)
	{
		while (n--)
		{
			temp = *a; *a++ = *b; *b-- = temp;
		}
	}
	else if (depth == 3)
	{
		while (n--)
		{
			temp = a[0]; a[0] = b[0]; b[0] = temp;
			temp = a[1]; a[1] = b[1]; b[1] = temp;
			temp = a[2]; a[2] = b[2]; b[2] = temp;
			a += 3;
			b -= 3;
		}
	}
	else	// Depth other than 1 or 3
	{
		while (n--)
		{
			for (int i = 0; i < depth; i++)
			{
				temp = a[i]; a[i] = b[i]; b[i] = temp;
			}
			a += depth;
			b -= depth;
		}
	}
}



void GrainImageUInt8::draw(GrainImageUInt8 *image, int32_t x, int32_t y)
{
	//	Todo
	//	Support for different depths
	
	
	if (image->depth != depth)
		return;

	int32_t x1 = x + image->getWidth() - 1;
	int32_t y1 = y + image->getHeight() - 1;

	if (x >= width || y >= height || x1 < 0 || y1 < 0)		// Check intersection
		return;

	int32_t sx0 = x < 0 ? -x : 0;
	int32_t sy0 = y < 0 ? -y : 0;
	int32_t sx1 = x1 > width - 1 ? (image->getWidth() - 1) - (x1 - (width - 1)) : image->getWidth() - 1;
	int32_t sy1 = y1 > height - 1 ? (image->getHeight() - 1) - (y1 - (height - 1)) : image->getHeight() - 1;

	for (int32_t yi = sy0, dy = y; yi <= sy1; yi++, dy++)
	{
		uint8_t *s = image->getPtrAtPos(sx0, yi);
		uint8_t *d = getPtrAtPos(x, dy);

		for (int32_t xi = sx0; xi <= sx1; xi++)
		{
			*d++ = *s++;
		}
	}
}



GrainImageUInt8 *GrainImageUInt8::getGreyscaleVersion(GrainImageUInt8 *buffer)
{
	if (!usable())
		return nullptr;

	buffer = GrainImageUInt8::useBuffer(buffer, 1, width, height);
	if (buffer == nullptr || !buffer->usable())
		return nullptr;

	uint8_t *s = getPtr();
	uint8_t *d = buffer->getPtr();
	int32_t n = getPixelCount();

	if (depth == 1)
	{
		// Source image is allready greyscale, copy data only
		memcpy(d, s, getDataSize());
	}
	else if (depth >= 3)
	{
		// Source image has minimum 3 channels, assumes they are RGB
		while (n--)
		{
			*d++ = (uint8_t)(GRAIN_LUMINA_709_SCALE_R * (real32_t)s[0] + GRAIN_LUMINA_709_SCALE_G * (real32_t)s[1] + GRAIN_LUMINA_709_SCALE_B * (real32_t)s[2]);
			s += depth;
		}
	}

	return buffer;
}



GLenum GrainImageUInt8::glGetFormat()
{
	switch (depth)
	{
		case 1: return GL_RED;
		case 2: return GL_RG;
		case 3: return GL_RGB;
		case 4: return GL_RGBA;
	}
	
	return 0;
}



GLenum GrainImageUInt8::glGetType() { return GL_UNSIGNED_BYTE; }



bool GrainImageUInt8::glTexture(GLenum textureUnitID, bool initMode)
{
	return GrainGL_set2DTexture(textureUnitID, width, height, depth, getPtr(), GL_UNSIGNED_BYTE, initMode);
}



NSBitmapImageRep *GrainImageUInt8::getNSBitmapImageRep()
{
	//	TODO
	//	Error with unequal sizes

	if (!usable())
		return nil;
	
	
	NSBitmapImageRep *bitmapRep = nil;
	
	if (depth == 1)		// Grey
	{
		bitmapRep =
			[[NSBitmapImageRep alloc] initWithBitmapDataPlanes:nullptr
													pixelsWide:width
													pixelsHigh:height
												 bitsPerSample:8
											   samplesPerPixel:1
													  hasAlpha:NO
													  isPlanar:NO
												colorSpaceName:NSCalibratedWhiteColorSpace
												   bytesPerRow:(unsigned)width * sizeof(uint8_t)
												  bitsPerPixel:8];
	}
	else if (depth == 3)	// RGB
	{
		bitmapRep =
			[[NSBitmapImageRep alloc] initWithBitmapDataPlanes:nullptr
													pixelsWide:width
													pixelsHigh:height
												 bitsPerSample:8
											   samplesPerPixel:3
													  hasAlpha:NO
													  isPlanar:NO
												colorSpaceName:NSCalibratedRGBColorSpace
												   bytesPerRow:(unsigned)width * 3 * sizeof(uint8_t)
												  bitsPerPixel:8 * 3];
	}
	else if (depth == 4)	// RGBA
	{
		bitmapRep =
			[[NSBitmapImageRep alloc] initWithBitmapDataPlanes:nullptr
													pixelsWide:width
													pixelsHigh:height
												 bitsPerSample:8
											   samplesPerPixel:4
													  hasAlpha:YES
													  isPlanar:NO
												colorSpaceName:NSCalibratedRGBColorSpace
												   bytesPerRow:(unsigned)width * 4 * sizeof(uint8_t)
												  bitsPerPixel:8 * 4];
	}
	else
		return nil;

	if (bitmapRep != nil)
		copyToNSBitmapImageRep(bitmapRep);	// Copy pixels
	
	return bitmapRep;
}



void GrainImageUInt8::copyToNSBitmapImageRep(NSBitmapImageRep *bitmapRep)
{
	//	Todo
	//	Compare pixelsWide, pixelsHigh, bitsPerSample, samplesPerPixel, isPlanar, hasAlpha

	if ([bitmapRep bitmapData] != nullptr)
		memcpy([bitmapRep bitmapData], getPtr(), getDataSize());
}



bool GrainImageUInt8::saveTIFF(const char *path)
{
	// Todo: Return error code
	
	NSBitmapImageRep *bitmapRep = getNSBitmapImageRep();
	if (bitmapRep == nil)
		return false;
	
	NSString *filePath = [[[NSString alloc] initWithUTF8String:path] autorelease];
	NSData *data = [bitmapRep representationUsingType:NSTIFFFileType properties: nil];	// Autoreleased
	[data writeToFile:filePath atomically: NO];
	[bitmapRep release];

	return true;
}



GrainImageUInt8 *GrainImageUInt8::fromFile(const char *path, grain_err_t *err)
{
	//	Todo
	//	Should handle TIFF, JPEG, PNG ...
	//	Check planar, floatingPoint etc ...
	// 	!!! release image, imageData, bitmapRep?


	NSImage *nsImage = nil;
	GrainImageUInt8 *output = nullptr;
	
	if (err != nullptr)
		*err = Grain::ERR_NONE;
	
	try
	{
		if (path == nullptr)
			throw (grain_err_t)Grain::ERR_BAD_ARGS;

		NSString *filePath = [[[NSString alloc] initWithUTF8String:path] autorelease];
		nsImage = [[NSImage alloc] initWithContentsOfFile:filePath];
		if (nsImage == nil)
			throw (grain_err_t)Grain::ERR_FILE_CANT_READ;
		
		output = new GrainImageUInt8(nsImage);
	}
	catch (grain_err_t excValue)
	{
		if (err != nullptr)
			*err = excValue;
	}
	catch (...)
	{
		if (err != nullptr)
			*err = Grain::ERR_UNKOWN;
	}
	
	if (nsImage != nil)
		[nsImage release];
	
	return output;
}



GrainImageUInt8 *GrainImageUInt8::fromBundle(NSBundle *bundle, const char *name, grain_err_t *err)
{
	NSImage *nsImage = Grain_NSImageFromBundle(bundle, name);
	if (nsImage != nil)
	{
		GrainImageUInt8 *image = new GrainImageUInt8(nsImage);
		[nsImage release];
		return image;
	}

	return nullptr;
}



/*
 *	GrainImageUInt16
 *
 ********************************************************************************/


GrainImageUInt16::GrainImageUInt16(int16_t depth, int32_t width, int32_t height)
{
	data = nullptr;
	currDataSize = 0;
	_init(depth, width, height, true);
}



GrainImageUInt16::GrainImageUInt16(GrainImageUInt16 *image)
{
	data = nullptr;
	currDataSize = 0;
	if (image != nullptr)
		_init(image->depth, image->width, image->height, true);
	else
		_init(1, 64, 64, true);

}


GrainImageUInt16::GrainImageUInt16(NSImage *image)
{
	//	Todo:
	//	Support for 16 bit images
	//	Support for RGB

	data = nullptr;
	currDataSize = 0;

	
	GrainNSImageAccessor *nsImageAccessor = new GrainNSImageAccessor(image);
	
	_init(nsImageAccessor->depth, nsImageAccessor->width, nsImageAccessor->height, true);
	grain_err_t err = copyData(nsImageAccessor);

	if (err != Grain::ERR_NONE)
	{
		// Todo, implement error handling ...
	}


	// Clean up
	
	delete nsImageAccessor;
}



GrainImageUInt16::~GrainImageUInt16()
{
	free(data);
}



void GrainImageUInt16::_init(int16_t depth, int32_t width, int32_t height, bool realloc)
{
	this->depth = depth;
	this->width = width;
	this->height = height;
	bytesPerPixel = depth * (int16_t)sizeof(uint16_t);
	bytesPerRow = (int32_t)bytesPerPixel * width;

	size_t newDataSize = (size_t)width * (size_t)height * (size_t)bytesPerPixel;
	
	if (realloc || newDataSize > currDataSize)	// Force memory reallocation
	{
		free(data);
		data = nullptr;
		currDataSize = 0;
	}
	
	if (data == nullptr)
	{
		data = (uint16_t *)malloc(newDataSize);
		currDataSize = data != nullptr ? newDataSize : 0;
	}
	
	clear();
}



bool GrainImageUInt16::copyData(GrainImageUInt16 *image)
{
	//	Todo:
	//	Support for different depth

	if (!usable() || !image->usable() || image->width != width || image->height != height)
		return false;

	if (image->depth == depth)
	{
		memcpy(this->getPtr(), image->getPtr(), getDataSize());
		return true;
	}
	
	return false;
}



bool GrainImageUInt16::copyData(GrainImage *image)
{
	//	Todo:
	//	Support for different depth
	//	Support for YUV image type

	if (!usable() || !image->usable() || image->getWidth() != width || image->getHeight() != height)
		return false;

	if (image->getDepth() == depth)
	{
		real32_t *s = image->getPtr();
		uint16_t *d = getPtr();
		int32_t n = getValuesCount();
		for (int i = 0; i < n; i++)
		{
			real32_t v = *s++;
			*d++ = (uint16_t)(Grain::clampReal32(v) * UINT16_MAX);
		}
		
		return true;
	}

	return false;
}



grain_err_t GrainImageUInt16::copyData(void *data, int32_t width, int32_t height, int16_t depth, int16_t bitDepth, bool isPlanar)
{
	if (!usable())
		return Grain::ERR_IMAGE_UNUSABLE;

	if (data == nullptr)
		return Grain::ERR_NULL_DATA;

	if (width != this->width || height != this->height)
		return Grain::ERR_IMAGE_UNSUPPORTED_DIMENSION;

	if (depth != this->depth)
		return Grain::ERR_IMAGE_UNSUPPORTED_TYPE;


	if (isPlanar)
	{
		// RRR...GGG...BBB...
		
		// Todo, implementation ...
		
		return Grain::ERR_IMAGE_UNSUPPORTED_PLANARITY;
	}
	else
	{
		// RGB RGB RGB...
		
		int32_t n = getValuesCount();
		uint16_t *d = getPtr();
		
		if (depth == this->depth)
		{
			if (bitDepth == 8)
			{
				uint8_t *s = (uint8_t *)data;	// Copy high bytes only
				while (n--)
				{
					*d++ = (uint16_t)((int)*s << 8);
					s++;
				}
				
				return Grain::SUCCESS;
			}
			
			if (bitDepth == 16)
			{
				memcpy(d, data, getDataSize());
				return Grain::SUCCESS;
			}
		}
		else if (this->depth == 1)
		{
			// Destination is Grey
			
			if (bitDepth == 8 && (depth == 3 || depth == 4))	// 8 bit RGB or RGBA
			{
				uint8_t *s = (uint8_t *)data;
				while (n--)
				{
					*d++ = (uint16_t)(((int32_t)s[0] + (int32_t)s[1] + (int32_t)s[2]) / 3);	// Todo: Conversion with Rec709 weights
					s += depth;
				}
				return Grain::SUCCESS;
			}
		}
	}
	
	return Grain::ERR_BAD_ARGS;
}



grain_err_t GrainImageUInt16::copyData(GrainNSImageAccessor *acc)
{
	return copyData(acc->getDataPtr(), acc->width, acc->height, acc->depth, acc->bitDepth, acc->isPlanar);
}



bool GrainImageUInt16::copyRegion(GrainImageUInt16 *image, GrainRect_i32 *region)
{
	if (image == nullptr || region == nullptr)
		return false;
	
	if (!image->usable())
		return false;
	
	region->makeValidForImage(image);
	if (!region->usable())
		return false;
	
	setTypeAndSize(image->depth, region->width, region->height);
	if (!usable())
		return false;
	
	size_t rowBytes = (size_t)getBytesPerRow();
	for (int32_t yi = 0; yi < region->height; yi++)
	{
		uint16_t *s = image->getPtrAtPos(region->x, region->y + yi);
		uint16_t *d = getPtrAtPos(0, yi);
		memcpy(d, s, rowBytes);
	}
	
	return true;
}



bool GrainImageUInt16::copyRegion(GrainImageUInt16 *image, int32_t regionX, int32_t regionY, int32_t regionWidth, int32_t regionHeight)
{
	GrainRect_i32 region(regionX, regionY, regionWidth, regionHeight);
	return copyRegion(image, &region);
}


bool GrainImageUInt16::usable() { return (width > 0 && height > 0 && depth > 0 && data != nullptr); }

int16_t GrainImageUInt16::getDepth() { return depth; }
int32_t GrainImageUInt16::getWidth() { return width; }
int32_t GrainImageUInt16::getHeight() { return height; }
int16_t GrainImageUInt16::getBytesPerPixel() { return bytesPerPixel; }
int32_t GrainImageUInt16::getBytesPerRow() { return bytesPerRow; }
int32_t GrainImageUInt16::getPixelCount() { return width * height; }
int32_t GrainImageUInt16::getValuesCount() { return width * height * depth; }



uint16_t *GrainImageUInt16::getPtr() { return data; }



uint16_t *GrainImageUInt16::getPtrAtRow(int32_t row)
{
	return &data[row * width * depth];
}



uint16_t *GrainImageUInt16::getPtrAtPos(int32_t x, int32_t y)
{
	return &data[(y * width + x) * depth];
}



size_t GrainImageUInt16::getDataSize()
{
	return (size_t)width * (size_t)height * (size_t)bytesPerPixel;
}



bool GrainImageUInt16::setSize(int32_t width, int32_t height)
{
	_init(depth, width, height, false);
	return data != nullptr;
}



bool GrainImageUInt16::setTypeAndSize(GrainImageUInt16 *image)
{
	return setTypeAndSize(image->depth, image->width, image->height);
}



bool GrainImageUInt16::setTypeAndSize(int16_t depth, int32_t width, int32_t height)
{
	_init(depth, width, height, false);
	return data != nullptr;
}



GrainImageUInt16 *GrainImageUInt16::useBuffer(GrainImageUInt16 *buffer, int16_t depth, int32_t width, int32_t height)
{
	if (buffer != nullptr)
		buffer->_init(depth, width, height, true);		// Reuse an existing buffer
	else
		buffer = new GrainImageUInt16(depth, width, height);	// Allocate new buffer

	return buffer;
}



void GrainImageUInt16::clear()
{
	clear(0);
}



void GrainImageUInt16::clear(uint16_t v)
{
	uint16_t *p = getPtr();
	int32_t n = getValuesCount();
	while (n--)
		*p++ = v;
}



void GrainImageUInt16::shiftBits(int32_t shift)
{
	if (shift != 0)
	{
		uint16_t *p = getPtr();
		int32_t n = getValuesCount();
		if (shift < 0)
		{
			shift = -shift;
			while (n--)
			{
				*p = (uint16_t)((int)*p << shift);
				p++;
			}
		}
		else
		{
			while (n--)
			{
				*p = *p >> shift;
				p++;
			}
		}
	}
}



bool GrainImageUInt16::sameSize(GrainImageUInt16 *image)
{
	return (width == image->width && height == image->height);
}



void GrainImageUInt16::flipHorizontal()
{
	if (!usable())
		return;
	
	if (depth == 1)
	{
		for (int32_t yi = 0; yi < height; yi++)
		{
			uint16_t *a = getPtrAtPos(0, yi);
			uint16_t *b = getPtrAtPos(width - 1, yi);
			uint16_t temp;
			
			for (int32_t xi = 0; xi < width / 2; xi++)
			{
				temp = *a;
				*a++ = *b;
				*b-- = temp;
			}
		}
	}
	else if (depth == 3)
	{
		for (int32_t yi = 0; yi < height; yi++)
		{
			uint16_t *a = getPtrAtPos(0, yi);
			uint16_t *b = getPtrAtPos(width - 1, yi);
			uint16_t temp;
			
			for (int xi = 0; xi < width / 2; xi++)
			{
				temp = *a; *a++ = *b; *b++ = temp;
				temp = *a; *a++ = *b; *b++ = temp;
				temp = *a; *a++ = *b; *b = temp;
				b -= 5;
			}
		}
	}
}



void GrainImageUInt16::flipVertical()
{
	if (!usable())
		return;
	
	if (depth == 1)
	{
		for (int32_t yi = 0; yi < height / 2; yi++)
		{
			uint16_t *a = getPtrAtPos(0, yi);
			uint16_t *b = getPtrAtPos(0, height - 1 - yi);
			uint16_t temp;
			
			for (int32_t xi = 0; xi < width; xi++)
			{
				temp = *a;
				*a++ = *b;
				*b++ = temp;
			}
		}
	}
	else if (depth == 3)
	{
		for (int32_t yi = 0; yi < height / 2; yi++)
		{
			uint16_t *a = getPtrAtPos(0, yi);
			uint16_t *b = getPtrAtPos(0, height - 1 - yi);
			uint16_t temp;
			
			for (int32_t xi = 0; xi < width; xi++)
			{
				temp = *a; *a++ = *b; *b++ = temp;
				temp = *a; *a++ = *b; *b++ = temp;
				temp = *a; *a++ = *b; *b++ = temp;
			}
		}
	}
}



void GrainImageUInt16::rotate180()
{
	//	Todo
	//	Support for depth other than 1 and 3
	
	if (!usable())
		return;
	
	uint16_t *a = getPtr();
	uint16_t *b = getPtrAtPos(width - 1, height - 1);
	int32_t n = getPixelCount() / 2;
	uint16_t temp;
	
	if (depth == 1)
	{
		while (n--)
		{
			temp = *a; *a++ = *b; *b-- = temp;
		}
	}
	else if (depth == 3)
	{
		while (n--)
		{
			temp = a[0]; a[0] = b[0]; b[0] = temp;
			temp = a[1]; a[1] = b[1]; b[1] = temp;
			temp = a[2]; a[2] = b[2]; b[2] = temp;
			a += 3;
			b -= 3;
		}
	}
	else	// Depth other than 1 or 3
	{
		while (n--)
		{
			for (int i = 0; i < depth; i++)
			{
				temp = a[i]; a[i] = b[i]; b[i] = temp;
			}
			a += depth;
			b -= depth;
		}
	}
}



void GrainImageUInt16::linearization(uint16_t *table, int32_t tableLength)
{
	if (table == nullptr || tableLength < 1)
		return;
	
	int32_t maxIndex = tableLength - 1;

	uint16_t *t = table;
	uint16_t *p = getPtr();

	int32_t n = getValuesCount();
	while (n--)
	{
		*p = t[MIN(*p, maxIndex)];
		p++;
	}
}



bool GrainImageUInt16::getMosaicRGBSample(int16_t cfaPattern, GrainVec2_i32 *point, int16_t size, uint16_t max, GrainRGB *sample)
{
	//	Todo
	//	Check with all cfaPattern and x, y positions and sizes

	if (sample == nullptr)
		return false;
	
	sample->black();
	if (size < 1 || max == 0)
		return false;

	
	GrainCFAPixelLoop loop;
	GrainRect_i32 region(point->x - size / 2, point->y - size / 2, size, size);
	
	loop.set(cfaPattern, Grain::CFA_PIXEL_ALL, width, height, &region);

	int32_t rCount = 0;
	int32_t gCount = 0;
	int32_t bCount = 0;
	
	GRAIN_CFA_PIXEL_LOOP_Y
	{
		loop.startRow(yi);
		
		uint16_t *s = getPtrAtPos(loop.xStart, yi);
		GRAIN_CFA_PIXEL_LOOP_X
		{
			switch (loop.getPixelType(xi, yi))
			{
				case Grain::CFA_G_R:
				case Grain::CFA_G_B:
					sample->g += *s;
					gCount++;
					break;
				case Grain::CFA_R:
					sample->r += *s;
					rCount++;
					break;
				case Grain::CFA_B:
					sample->b += *s;
					bCount++;
					break;
			}
			
			s += loop.xStep;
		}
	}

	if (rCount > 0)	sample->r /= rCount * max;
	if (gCount > 0)	sample->g /= gCount * max;
	if (bCount > 0)	sample->b /= bCount * max;
	
	return rCount > 1 && gCount > 1 & bCount > 1;
}



bool GrainImageUInt16::getMosaicBlack(int16_t cfaPattern, int16_t hBorder, int16_t vBorder, GrainRGB *black)
{
	//	Todo
	//	Verify
	
	
	int32_t left = hBorder;
	int32_t right = width - hBorder - 1;
	int32_t top = vBorder;
	int32_t bottom = height - vBorder - 1;
	
	if (left > right || top > bottom)
		return false;
	
	uint16_t min[2][2] = { { UINT16_MAX, UINT16_MAX }, { UINT16_MAX, UINT16_MAX } };
	for (int32_t yi = top; yi <= bottom; yi++)
	{
		uint16_t *s = getPtrAtPos(left, yi);
		uint16_t *m;
		for (int32_t xi = left; xi <= right; xi++)
		{
			m = &min[yi & 0x1][xi & 0x1];
			if (*s < *m)
				*m = *s;
			s++;
		}
	}
	
	switch (cfaPattern)
	{
		case Grain::CFA_PATTERN_GRBG:
			black->r = min[0][1];
			black->g = MIN(min[0][0], min[1][1]);
			black->b = min[1][0];
			return true;

		case Grain::CFA_PATTERN_GBRG:
			black->r = min[1][0];
			black->g = MIN(min[0][0], min[1][1]);
			black->b = min[0][1];
			return true;

		case Grain::CFA_PATTERN_RGGB:
			black->r = min[0][0];
			black->g = MIN(min[0][1], min[1][0]);
			black->b = min[1][1];
			return true;

		case Grain::CFA_PATTERN_BGGR:
			black->r = min[1][1];
			black->g = MIN(min[0][1], min[1][0]);
			black->b = min[0][0];
			return true;
	}


	return false;
}



int32_t GrainImageUInt16::getOffsets(int32_t left, int32_t right, int32_t top, int32_t bottom, bool exclFlag, int32_t exclX, int32_t exclY, int32_t plane, int32_t size, int32_t *output)
{
	return GrainImage_getOffsets(width, height, depth, left, right, top, bottom, exclFlag, exclX, exclY, plane, size, output);
}


GLenum GrainImageUInt16::glGetFormat()
{
	switch (depth)
	{
		case 1: return GL_RED;
		case 2: return GL_RG;
		case 3: return GL_RGB;
		case 4: return GL_RGBA;
	}
	
	return 0;
}



GLenum GrainImageUInt16::glGetType() { return GL_UNSIGNED_SHORT; }



bool GrainImageUInt16::glTexture(GLenum textureUnitID, bool initMode)
{
	return GrainGL_set2DTexture(textureUnitID, width, height, depth, getPtr(), GL_UNSIGNED_SHORT, initMode);
}



NSBitmapImageRep *GrainImageUInt16::getNSBitmapImageRep(int16_t bitsPerSample)
{
	//	TODO
	//	Error with unequal sizes
	
	if (!usable())
		return nil;
	if (bitsPerSample != 8 && bitsPerSample != 16)
		return nil;
	if (depth != 1 && depth != 3)
		return nil;


	int samplesPerPixel = depth;
	unsigned bytesPerRow;
	NSString *colorSpaceName;
	int bitsPerPixel = bitsPerSample * depth;

	switch (bitsPerSample)
	{
		case 8:
			bytesPerRow = (unsigned)(width * depth) * sizeof(uint8_t);
			break;
			
		case 16:
			bytesPerRow = (unsigned)(width * depth) * sizeof(uint16_t);
			break;
			
		default:
			return nil;
	}

	switch (depth)
	{
		case 1:
			colorSpaceName = NSCalibratedWhiteColorSpace;
			break;
			
		case 3:
			colorSpaceName = NSCalibratedRGBColorSpace;
			break;

		default:
			return nil;
	}
	
	NSBitmapImageRep *bitmapRep =
			[[NSBitmapImageRep alloc] initWithBitmapDataPlanes:nullptr
													pixelsWide:width
													pixelsHigh:height
												 bitsPerSample:bitsPerSample
											   samplesPerPixel:samplesPerPixel
													  hasAlpha:NO
													  isPlanar:NO
												colorSpaceName:colorSpaceName
												   bytesPerRow:bytesPerRow
												  bitsPerPixel:bitsPerPixel];
	if (bitmapRep != nil)
		copyToNSBitmapImageRep(bitmapRep);	// Copy pixels


	return bitmapRep;
}



void GrainImageUInt16::copyToNSBitmapImageRep(NSBitmapImageRep *bitmapRep)
{
	//	TODO: Compare pixelsWide, pixelsHigh, bitsPerSample, samplesPerPixel, isPlanar, hasAlpha

	if ([bitmapRep bitmapData] == nullptr)
		return;

	if ([bitmapRep bitsPerSample] == 16)
		memcpy([bitmapRep bitmapData], getPtr(), getDataSize());
	else if ([bitmapRep bitsPerSample] == 8)
	{
		if (depth == 1 || depth == 3)
		{
			uint16_t *s = getPtr();
			uint8_t *d = (uint8_t *)([bitmapRep bitmapData]);
			
			int32_t n = getValuesCount();
			while (n--)
			{
				*d++ = (uint8_t)(*s >> 8);
				s++;
			}
		}
	}
}



bool GrainImageUInt16::saveTIFF(const char *path, int16_t bitsPerSample)
{
	// TODO: Return error code
	
	NSBitmapImageRep *bitmapRep = getNSBitmapImageRep(bitsPerSample);
	if (bitmapRep == nil)
		return false;
	
	NSString *filePath = [[[NSString alloc] initWithUTF8String:path] autorelease];
	NSData *data = [bitmapRep representationUsingType:NSTIFFFileType properties: nil];	// Autoreleased
	[data writeToFile:filePath atomically: NO];
	[bitmapRep release];
	
	return true;
}



GrainImageUInt16 *GrainImageUInt16::fromFile(const char *path, grain_err_t *err)
{
	//	Todo
	//	Should handle TIFF, JPEG, PNG ...
	//	Check planar, floatingPoint etc ...
	// 	!!! release image, imageData, bitmapRep?


	NSImage *nsImage = nil;
	GrainImageUInt16 *output = nullptr;

	if (err != nullptr)
		*err = Grain::ERR_NONE;

	try
	{
		if (path == nullptr)
			throw (grain_err_t)Grain::ERR_BAD_ARGS;

		NSString *filePath = [[[NSString alloc] initWithUTF8String:path] autorelease];
		nsImage = [[NSImage alloc] initWithContentsOfFile:filePath];
		if (nsImage == nil)
			throw (grain_err_t)Grain::ERR_FILE_CANT_READ;

		output = new GrainImageUInt16(nsImage);
	}
	catch (grain_err_t excValue)
	{
		if (err != nullptr)
			*err = excValue;
	}
	catch (...)
	{
		if (err != nullptr)
			*err = Grain::ERR_UNKOWN;
	}

	if (nsImage != nil)
		[nsImage release];

	return output;
}



GrainImageUInt16 *GrainImageUInt16::fromBundle(NSBundle *bundle, const char *name, grain_err_t *err)
{
	NSImage *nsImage = Grain_NSImageFromBundle(bundle, name);
	if (nsImage != nullptr)
	{
		GrainImageUInt16 *image = new GrainImageUInt16(nsImage);
		[nsImage release];
		return image;
	}
	
	return nullptr;
}




/*
 *	GrainImage
 *
 ********************************************************************************/


GrainImage::GrainImage(GrainImage *image)
{
	data = nullptr;
	currDataSize = 0;
	_init(image->type, image->width, image->height, true);
}



GrainImage::GrainImage(int16_t type, int32_t width, int32_t height)
{
	data = nullptr;
	currDataSize = 0;
	_init(type, width, height, true);
}



GrainImage::GrainImage(NSImage *image)
{
	//	Todo:
	//	Support for 16 bit images
	//	Support for RGB
	
	data = nullptr;
	currDataSize = 0;

	
	NSData *sData = [[NSData alloc] initWithData:[image TIFFRepresentation]];
	NSBitmapImageRep *bitmapRep = [[NSBitmapImageRep alloc] initWithData:sData];

	int32_t sWidth = (int32_t)[bitmapRep pixelsWide];
	int32_t sHeight = (int32_t)[bitmapRep pixelsHigh];

	int32_t sBitsPerPixel = (int32_t)[bitmapRep bitsPerPixel];
	int32_t sNumberOfPlanes = (int32_t)[bitmapRep numberOfPlanes];
	int32_t sSamplesPerPixel = (int32_t)[bitmapRep samplesPerPixel];

	if (sNumberOfPlanes == 1 && sSamplesPerPixel == 1)	// Greyscale image
	{
		_init(TYPE_GREY, sWidth, sHeight, true);

		if (usable())
		{
			if (sBitsPerPixel == 8)	// 8 bits per pixel
			{
				uint8 *s = (uint8 *)[bitmapRep bitmapData];
				real32_t *d = getPtr();
				for (int32_t n = getValuesCount(); n > 0; n--)
					*d++ = (real32_t)*s++ / 255.0f;
			}
		}
	}

	
	// Clean up

	[sData release];
	[bitmapRep release];
}



GrainImage::~GrainImage()
{
	free(data);
}



void GrainImage::_init(int16_t type, int32_t width, int32_t height, bool realloc)
{
	this->width = width;
	this->height = height;

	depth = 0;			// Unknown
	bytesPerPixel = 0;	// Unknown
	bytesPerRow = 0;	// Unknown

	switch (type)
	{
		case TYPE_GREY:
			depth = 1;
			break;

		case TYPE_XY:
			depth = 2;
			break;

		case TYPE_RGB:
		case TYPE_YUV:
		case TYPE_XYZ:
			depth = 3;
			break;

		case TYPE_RGBA:
			depth = 4;
			break;

		default:
			type = TYPE_UNKNOWN;
			depth = 0;
			data = nullptr;
			return;
	}
	
	this->type = type;
	bytesPerPixel = depth * (int16_t)sizeof(real32_t);
	bytesPerRow = bytesPerPixel * width;

	size_t newDataSize = (size_t)width * (size_t)height * (size_t)bytesPerPixel;

	if (realloc || newDataSize > currDataSize)	// Force memory reallocation
	{
		free(data);
		data = nullptr;
		currDataSize = 0;
	}
	
	if (data == nullptr)
	{
		data = (real32_t *)malloc(newDataSize);
		currDataSize = data != nullptr ? newDataSize : 0;
	}

	clear();
}



bool GrainImage::usable() { return (width > 0 && height > 0 && depth > 0 && data != nullptr); }



int16_t GrainImage::getType() { return type; }
bool GrainImage::isGreyType() { return type == TYPE_GREY; }
bool GrainImage::isRGBType() { return type == TYPE_RGB; }
bool GrainImage::isRGBAType() { return type == TYPE_RGBA; }
bool GrainImage::isYUVType() { return type == TYPE_YUV; }
bool GrainImage::isXYZType() { return type == TYPE_XYZ; }
bool GrainImage::isXYType() { return type == TYPE_XY; }

int32_t GrainImage::getWidth() { return width; }
int32_t GrainImage::getHeight() { return height; }
int16_t GrainImage::getDepth() { return depth; }
int16_t GrainImage::getBytesPerPixel() { return bytesPerPixel; }
int32_t GrainImage::getBytesPerRow() { return bytesPerRow; }
int32_t GrainImage::getPixelCount() { return width * height; }
int32_t GrainImage::getValuesCount() { return width * height * depth; }

void GrainImage::getRect(GrainRect_i32 *rect)
{
	if (rect != nullptr)
	{
		rect->x = rect->y = 0;
		rect->width = width;
		rect->height = height;
	}
}




real32_t GrainImage::getAspect()
{
	return height > 0 ? (real32_t)width / (real32_t)height : 1;
}



real32_t *GrainImage::getPtr()
{
	return data;
}

real32_t *GrainImage::getPtrAtRow(int32_t row)
{
	return &data[row * width * depth];
}

real32_t *GrainImage::getPtrAtPos(int32_t x, int32_t y)
{
	return &data[(y * width + x) * depth];
}



GrainRGB *GrainImage::getRGBPtr()
{
	return (GrainRGB *)data;
}

GrainRGB *GrainImage::getRGBPtrAtRow(int32_t row)
{
	return (GrainRGB *)&data[row * width * depth];
}

GrainRGB *GrainImage::getRGBPtrAtPos(int32_t x, int32_t y)
{
	return (GrainRGB *)&data[(y * width + x) * depth];
}

GrainVec2 *GrainImage::getVec2AtPos(int32_t x, int32_t y)
{
	return (GrainVec2 *)&data[(y * width + x) * depth];
}



size_t GrainImage::getDataSize()
{
	return (size_t)width * (size_t)height * (size_t)depth * sizeof(real32_t);
}



bool GrainImage::setSize(int32_t width, int32_t height)
{
	_init(type, width, height, false);
	return data != nullptr;
}



bool GrainImage::setTypeAndSize(GrainImage *image)
{
	return setTypeAndSize(image->getType(), image->getWidth(), image->getHeight());
}



bool GrainImage::setTypeAndSize(int16_t type, int32_t width, int32_t height)
{
	_init(type, width, height, false);
	return data != nullptr;
}



GrainImage *GrainImage::useBuffer(GrainImage *buffer, int16_t type, int32_t width, int32_t height)
{
	if (buffer != nullptr)
		buffer->_init(type, width, height, true);			// Reuse an existing buffer
	else
		buffer = new GrainImage(type, width, height);		// Allocate new buffer
	
	return buffer;
}



bool GrainImage::sameSize(GrainImage *image)
{
	return (width == image->width && height == image->height);
}



bool GrainImage::sameSize(GrainImageUInt8 *image)
{
	return (width == image->getWidth() && height == image->getHeight());
}



bool GrainImage::sameSize(GrainImageUInt16 *image)
{
	return (width == image->getWidth() && height == image->getHeight());
}



bool GrainImage::sameFormat(GrainImage *image)
{
	return (type == image->type && width == image->width && height == image->height);
}



void GrainImage::clear()
{
	clear(0.0f);
}



void GrainImage::clear(real32_t value)
{
	if (!usable())
		return;
	
	real32_t *d = getPtr();
	int32_t n = getValuesCount();
	while (n--)
		*d++ = value;
}



void GrainImage::clear(real32_t r, real32_t g, real32_t b)
{
	if (!usable())
		return;

	GrainRGB color(r, g, b);
	clear(&color);
}



void GrainImage::clear(GrainRGB *color)
{
	if (!usable())
		return;

	if (type == TYPE_GREY)
	{
		clear(color->getY709());
	}
	else if (type == TYPE_RGB)
	{
		GrainRGB *d = getRGBPtr();
		int32_t n = getPixelCount();
		while (n--)
		{
			d->r = color->r;
			d->g = color->g;
			d->b = color->b;
			d++;
		}
	}
}



void GrainImage::clearChannel(int16_t channelIndex, real32_t value)
{
	if (!usable() || channelIndex >= depth)
		return;
	
	real32_t *d = getPtr();
	d += channelIndex;
	int32_t n = getPixelCount();
	while (n--)
	{
		*d = value;
		d += depth;
	}
}



void GrainImage::fillRow(int32_t y, GrainRGB *color)
{
	if (y < 0 || y >= height || color == nullptr)
		return;
	
	real32_t *d = getPtrAtRow(y);
	for (int32_t x = 0; x < width; x++)
	{
		*d++ = color->r;
		*d++ = color->g;
		*d++ = color->b;
	}
}



void GrainImage::fillColumn(int32_t x, GrainRGB *color)
{
	if (x < 0 || x >= width || color == nullptr)
		return;
	
	real32_t *d = getPtrAtPos(x, 0);
	int32_t step = depth * width;
	for (int32_t y = 0; y < height; y++)
	{
		d[0] = color->r;
		d[1] = color->g;
		d[2] = color->b;
		d += step;
	}
}



void GrainImage::fillGradientHorizontal(GrainGradient *gradient)
{
	if (!isRGBType())
		return;		// TODO: Support other types

	if (gradient == nullptr || width < 1)
		return;

	real32_t maxX = width > 2 ? width - 1 : 1;
	for (int32_t x = 0; x < width; x++)
	{
		GrainRGB color;
		gradient->lookUpColor((real32_t)x / maxX, &color);
		fillColumn(x, &color);
	}
}



void GrainImage::fillGradientVertical(GrainGradient *gradient)
{
	if (!isRGBType())
		return;		// TODO: Support other types
	
	if (gradient == nullptr || width < 1)
		return;
	
	real32_t maxY = height > 2 ? height - 1 : 1;
	for (int32_t y = 0; y < height; y++)
	{
		GrainRGB color;
		gradient->lookUpColor((real32_t)y / maxY, &color);
		fillRow(y, &color);
	}
}



void GrainImage::fillGradient(GrainGradient *gradient, GrainVec2 *p0, GrainVec2 *p1)
{
	if (!isRGBType() && !isRGBAType())
		return;		// TODO: Support other types
	
	if (gradient == nullptr)
		return;

	GrainLine line(p0, p1);
	real32_t lineLength = line.getLength();
	if (lineLength == 0.0f)
		return;

	line.rotateP1(-90.0f);

	real32_t *d = getPtr();
	for (int32_t y = 0; y < height; y++)
	{
		for (int32_t x = 0; x < width; x++)
		{
			real32_t f = 0.0f;
			GrainVec2 pos(x, y);
			if (line.side(&pos) >= 0.0f)
			{
				real32_t distance = line.distance(&pos);
				f = distance / lineLength;
			}
			
			GrainRGB color;
			gradient->lutLookUpColor(f, (GrainRGB *)d);
//			gradient->LookUpColor(f, (GrainRGB *)d);
			if (depth == 4)
				d[3] = 1.0f;	// Alpha
			d += depth;
		}
	}
}



GrainImage *GrainImage::copy()
{
	GrainImage *copyImage = new GrainImage(this);
	if (copyImage == nullptr)
		return nullptr;

	if (usable() && copyImage->usable())
		memcpy(copyImage->getPtr(), getPtr(), getDataSize());

	return copyImage;
}



bool GrainImage::copyData(GrainImage *image)
{
	//	Todo:
	//	Support for YUV image type

	
	if (!usable() || !image->usable() || !sameSize(image))
		return false;
	
	if (sameFormat(image))
	{
		memcpy(getPtr(), image->getPtr(), getDataSize());
		return true;
	}
	
	if (image->type == TYPE_RGB && type == TYPE_GREY)
	{
		// Convert rgb to grey scale
		
		real32_t *s = image->getPtr();
		real32_t *d = getPtr();
		int32_t n = getPixelCount();
		while (n--)
		{
			*d++ = GRAIN_LUMINA_709_SCALE_R * s[0] + GRAIN_LUMINA_709_SCALE_G * s[1] + GRAIN_LUMINA_709_SCALE_B * s[2];
			s += 3;
		}
		
		return true;
	}
	
	if (image->type == TYPE_GREY && type == TYPE_RGB)
	{
		// Convert grey scale to rgb
		
		real32_t *s = image->getPtr();
		real32_t *d = getPtr();
		int n = getPixelCount();
		while (n--)
		{
			*d++ = *s;
			*d++ = *s;
			*d++ = *s++;
		}
		
		return true;
	}
	
	return false;
}




bool GrainImage::copyData(GrainImageUInt8 *image)
{
	if (!usable() || !image->usable() || !sameSize(image))
		return false;
	
	if (image->getDepth() == depth)
	{
		uint8_t *s = image->getPtr();
		real32_t *d = getPtr();
		for (int n = getValuesCount(); n--; )
		{
			*d++ = (real32_t)*s / UINT8_MAX;
			s++;
		}

		return true;
	}
	else if (image->getDepth() == 1 && depth == 3)
	{
		uint8_t *s = image->getPtr();
		real32_t *d = getPtr();
		for (int n = getPixelCount(); n--; )
		{
			d[0] = d[1] = d[2] = (real32_t)*s / UINT8_MAX;
			s++;
			d += 3;
		}
		
		return true;
	}
	
	return false;
}



bool GrainImage::copyData(GrainImageUInt16 *image)
{
	if (!usable() || !image->usable() || !sameSize(image))
		return false;
	
	if (image->getDepth() == depth)
	{
		uint16_t *s = image->getPtr();
		real32_t *d = getPtr();
		for (int n = getValuesCount(); n--; )
		{
			*d++ = (real32_t)*s / UINT16_MAX;
			s++;
		}
		
		return true;
	}
	else if (image->getDepth() == 1 && depth == 3)
	{
		uint16_t *s = image->getPtr();
		real32_t *d = getPtr();
		for (int n = getPixelCount(); n--; )
		{
			d[0] = d[1] = d[2] = (real32_t)*s / UINT16_MAX;
			s++;
			d += 3;
		}
		
		return true;
	}
	
	return false;
}



bool GrainImage::copyPlanes(GrainImage *image, uint8_t (*planesIndizes)[2], int16_t planeCount)
{
	if (!sameSize(image))
		return false;

	for (int i = 0; i < planeCount; i++)
	{
		int32_t sPlane = planesIndizes[i][0];
		int32_t dPlane = planesIndizes[i][1];
		
		if (sPlane < image->depth && dPlane < depth)
		{
			real32_t *s = image->getPtr();
			int32_t sStep = image->depth;
			s += sPlane;

			real32_t *d = getPtr();
			int32_t dStep = depth;
			d += dPlane;

			int32_t n = getPixelCount();
			while (n--)
			{
				*d = *s;
				s += sStep;
				d += dStep;
			}
		}
	}
	
	return true;
}



bool GrainImage::copyData(void *data, int32_t width, int32_t height, int16_t depth, int16_t bitsPerPixel, bool planar, bool floatingPoint)
{
	//	Todo
	//	Implement planar, floatingPoint, bitsPerPixel ...
	
	
	if (width != this->width || height != this->height)
		return false;

	if (type == TYPE_GREY)							// Destination image is grey scale
	{
		if (depth == 1)								// data is grey scale
		{
			if (bitsPerPixel == 16)					// 16 bits per component
			{
				uint16_t *s = (uint16_t *)data;
				real32_t *d = getPtr();
				int32_t n = getValuesCount();
				while (n--)
				{
					*d++ = (real32_t)*s / UINT16_MAX;
					s++;
				}
				return true;
			}
		}
		else if (depth == 3)						// data is RGB
		{
			if (bitsPerPixel == 48)					// 48 bits per component
			{
				uint16_t *s = (uint16_t *)data;
				real32_t *d = getPtr();
				int32_t n = getValuesCount();
				while (n--)
				{
					*d++ = (GRAIN_LUMINA_709_SCALE_R * s[0] +
							GRAIN_LUMINA_709_SCALE_G * s[1] +
							GRAIN_LUMINA_709_SCALE_B * s[2]) / UINT16_MAX;
					s += 3;
				}
				return true;
			}
		}
	}
	else if (type == TYPE_RGB)						// Destination image is RGB
	{
		if (depth == 1)								// data is Grey
		{
			if (bitsPerPixel == 16)					// 16 bits per component
			{
				uint16_t *s = (uint16_t *)data;
				real32_t *d = getPtr();
				int32_t n = getPixelCount();
				while (n--)
				{
					d[0] = d[1] = d[2] = (real32_t)*s / UINT16_MAX;
					d += 3, s++;
				}
				return true;
			}
			
		}
		else if (depth == 3)						// data is RGB
		{
			if (bitsPerPixel == 24)					// 8 bits per component
			{
				uint8_t *s = (uint8_t *)data;
				real32_t *d = getPtr();
				int32_t n = getValuesCount();
				while (n--)
				{
					*d++ = (real32_t)*s / UINT8_MAX;
					s++;
				}
				return true;
			}

			if (bitsPerPixel == 48)					// 16 bits per component
			{
				uint16_t *s = (uint16_t *)data;
				real32_t *d = getPtr();
				int32_t n = getValuesCount();
				while (n--)
				{
					*d++ = (real32_t)*s / UINT16_MAX;
					s++;
				}
				return true;
			}
		}
	}

	return false;
}



bool GrainImage::copyRegion(GrainImage *image, GrainRect_i32 *region)
{
	if (image == nullptr || region == nullptr)
		return false;

	if (!image->usable())
		return false;

	region->makeValidForImage(image);
	if (!region->usable())
		return false;
	
	setTypeAndSize(image->type, region->width, region->height);
	if (!usable())
		return false;
	
	size_t rowBytes = (size_t)getBytesPerRow();
	for (int32_t yi = 0; yi < region->height; yi++)
	{
		real32_t *s = image->getPtrAtPos(region->x, region->y + yi);
		real32_t *d = getPtrAtPos(0, yi);
		memcpy(d, s, rowBytes);
	}
	
	return true;
}


bool GrainImage::copyRegion(GrainImage *image, int32_t regionX, int32_t regionY, int32_t regionWidth, int32_t regionHeight)
{
	GrainRect_i32 region(regionX, regionY, regionWidth, regionHeight);
	return copyRegion(image, &region);
}



bool GrainImage::copyRows(GrainImage *image, int32_t offset, int32_t count)
{
	if (!usable() || !image->usable() || !sameFormat(image))
		return false;

	if (count < 1)
		return true;	// Nothing to copy

	
	int32_t y1 = MIN(offset, height - 1);
	int32_t y2 = MIN(offset + count - 1, height - 1);
	count = y2 - y1 + 1;

	memcpy(getPtrAtRow(y1), image->getPtrAtRow(y1), (size_t)bytesPerRow * (size_t)count);

	return true;
}



bool GrainImage::copyColumns(GrainImage *image, int32_t offset, int32_t count)
{
	return copyColumns(image, offset, count, 0, 0);
}



bool GrainImage::copyColumns(GrainImage *image, int32_t offset, int32_t count, int32_t skipTop, int32_t skipBottom)
{
	//	Todo
	//	Implement depth other than 1

	if (!usable() || !image->usable() || !sameFormat(image))
		return false;
	
	if (count < 1 || skipTop + skipBottom >= height)
		return true;	// Nothing to copy


	int32_t y1 = skipTop;
	int32_t y2 = height - 1 - skipBottom;
	if (y1 > y2 || y1 >= height)
		return true;	// Nothing to copy

	
	int32_t x1 = MIN(offset, width - 1);
	int32_t x2 = MIN(offset + count - 1, width - 1);

	if (depth == 1)
	{
		for (int32_t xi = x1; xi <= x2; xi++)
		{
			real32_t *s = image->getPtrAtPos(xi, y1);
			real32_t *d = getPtrAtPos(xi, y1);
			for (int32_t yi = y1; yi <= y2; yi++)
			{
				*d = *s;
				s += width; d += width;
			}
		}
	}
	else
	{
		// Todo, implementation
	}
	
	return true;
}



bool GrainImage::copyBorder(GrainImage *image, int32_t size)
{
	//	Todo:
	//	Support for YUV image type
	
	
	if (!usable() || !image->usable() || !sameFormat(image))
		return false;

	if (size < 1)
		return true;	// Nothing to copy

	if (size > width / 2 || size > height / 2)
		return copyData(image);		// Border size results in copy of complete image


	copyRows(image, 0, size);	// Top
	copyRows(image, height - size, size);	// Bottom
	copyColumns(image, 0, size, size, size);
	copyColumns(image, width - size, size, size, size);

	return true;
}



// Quadrilateral

bool GrainImage::copyQuadrilateral(GrainImage *image, GrainVec2 *p0, GrainVec2 *p1, GrainVec2 *p2, GrainVec2 *p3)
{
	if (type != image->type)
		return false;
	
	GrainQuadrilateral *q = new GrainQuadrilateral(nullptr, 12);
	if (q == nullptr)
		return false;

	q->set(p0, p1, p2, p3);
	if (!q->isSimple())
	{
		delete q;
		return false;
	}
	
	GrainVec2 *lut0, *lut1, *lut2, *lut3;
	q->getLUTs(&lut0, &lut1, &lut2, &lut3);
	

	GrainLine l0, l1;
	GrainVec2 p;
	real32_t *d = getPtr();
	for (int32_t yi = 0; yi < height; yi++)
	{
		real32_t ty = (real32_t)yi / (height - 1);
		for (int32_t xi = 0; xi < width; xi++)
		{
			real32_t tx = (real32_t)xi / (width - 1);

			q->getHorizontalLine(ty, &l0);
			q->getVerticalLine(tx, &l1);
			if (l0.intersect(&l1, &p))
				image->sample(&p, d);

			d += depth;
		}
	}

	delete q;

	return true;
}



bool GrainImage::getColorAt(int32_t x, int32_t y, GrainRGB *color)
{
	if (x < 0 || y < 0 || x >= width || y >= height || type != TYPE_RGB || color == nullptr)
		return false;
	
	GrainRGB *s = getRGBPtrAtPos(x, y);
	*color = *s;
	return true;
}



bool GrainImage::setColorAt(int32_t x, int32_t y, GrainRGB *color)
{
	if (x < 0 || y < 0 || x >= width || y >= height || type != TYPE_RGB || color == nullptr)
		return false;

	GrainRGB *d = getRGBPtrAtPos(x, y);
	*d = *color;
	return true;
}



bool GrainImage::addColor(int32_t x, int32_t y, GrainRGB *color)
{
	if (x < 0 || y < 0 || x >= width || y >= height || type != TYPE_RGB || color == nullptr)
		return false;
	
	GrainRGB *d = getRGBPtrAtPos(x, y);
	d->r += color->r;
	d->g += color->g;
	d->b += color->b;
	return true;
}



bool GrainImage::addScaledColorAt(int32_t x, int32_t y, GrainRGB *color, real32_t scale)
{
	if (x < 0 || y < 0 || x >= width || y >= height || type != TYPE_RGB || color == nullptr)
		return false;
	
	GrainRGB *d = getRGBPtrAtPos(x, y);
	d->r += color->r * scale; if (d->r > color->r) d->r = color->r;
	d->g += color->g * scale; if (d->g > color->g) d->g = color->g;
	d->b += color->b * scale; if (d->b > color->b) d->b = color->b;
	return true;
}




bool GrainImage::sample(GrainVec2 *pos, real32_t *sample)
{
	if (pos == nullptr)
		return false;
	
	return this->sample(pos->x, pos->y, sample);
}



bool GrainImage::sample(real32_t x, real32_t y, real32_t *sample)
{
	//	Todo
	//	Support depth 2 and 4
	
	if (sample == nullptr)
		return false;
	

	// Integer position

	int32_t ix = (int32_t)x;
	int32_t iy = (int32_t)y;

	if (ix < 0 || iy < 0 || ix >= width || iy >= height)
		return false;
	
	// Rest value

	real32_t rx = x - ix;
	real32_t ry = y - iy;

	// Weights

	real32_t w0 = (1.0f - rx) * (1.0f - ry);
	real32_t w1 = rx * (1.0f - ry);
	real32_t w2 = (1.0f - rx) * ry;
	real32_t w3 = rx * ry;
	
	
	int32_t o0 = 0;
	int32_t o1 = depth;
	int32_t o2 = width * depth;
	int32_t o3 = o2 + depth;
	
	int32_t xMax = width - 1;
	int32_t yMax = height - 1;

	real32_t *s = getPtrAtPos(ix, iy);

	if (depth == 1)
	{
		if (ix == xMax)
		{
			if (iy == yMax)
				*sample = w0 * s[o0];
			else
				*sample = w0 * s[o0] + w2 * s[o2];
		}
		else
		{
			if (iy == yMax)
				*sample = w0 * s[o0] + w1 * s[o1];
			else
				*sample = w0 * s[o0] + w1 * s[o1] + w2 * s[o2] + w3 * s[o3];
		}
	}
	else if (depth == 3)
	{
		if (ix == xMax)
		{
			if (iy == yMax)
			{
				sample[0] = w0 * s[o0];
				sample[1] = w0 * s[o0 + 1];
				sample[2] = w0 * s[o0 + 2];
			}
			else
			{
				sample[0] = w0 * s[o0] + w2 * s[o2];
				sample[1] = w0 * s[o0 + 1] + w2 * s[o2 + 1];
				sample[2] = w0 * s[o0 + 2] + w2 * s[o2 + 2];
			}
		}
		else
		{
			if (iy == yMax)
			{
				sample[0] = w0 * s[o0] + w1 * s[o1];
				sample[1] = w0 * s[o0 + 1] + w1 * s[o1 + 1];
				sample[2] = w0 * s[o0 + 2] + w1 * s[o1 + 2];
			}
			else
			{
				sample[0] = w0 * s[o0] + w1 * s[o1] + w2 * s[o2] + w3 * s[o3];
				sample[1] = w0 * s[o0 + 1] + w1 * s[o1 + 1] + w2 * s[o2 + 1] + w3 * s[o3 + 1];
				sample[2] = w0 * s[o0 + 2] + w1 * s[o1 + 2] + w2 * s[o2 + 2] + w3 * s[o3 + 2];
			}
		}
	}
	
	return true;
}



void GrainImage::cell(real32_t *s, real32_t *output)
{
	int32_t valuesPerRow = width * depth;
	int32_t i0 = -valuesPerRow - 1;
	int32_t i1 = i0 + 1;
	int32_t i2 = i0 + 2;
	int32_t i3 = -1;
	int32_t i4 = 0;
	int32_t i5 = 1;
	int32_t i6 = i3 + valuesPerRow;
	int32_t i7 = i6 + 1;
	int32_t i8 = i6 + 2;
	
	output[0] = (s[i0] + s[i1] + s[i3] + s[i4]) * 0.25f;
	output[1] = (s[i1] + s[i4]) * 0.5f;
	output[2] = (s[i1] + s[i2] + s[i4] + s[i5]) * 0.25f;
	output[3] = (s[i3] + s[i4]) * 0.5f;
	output[4] = s[i4];
	output[5] = (s[i4] + s[i5]) * 0.5f;
	output[6] = (s[i3] + s[i4] + s[i6] + s[i7]) * 0.25f;
	output[7] = (s[i4] + s[i7]) * 0.5f;
	output[8] = (s[i4] + s[i5] + s[i7] + s[i8]) * 0.25f;
}



void GrainImage::invert()
{
	//	Todo:
	//	Support for other than Grey and RGB

	if (!usable())
		return;

	if (type == TYPE_GREY || type == TYPE_RGB)
	{
		real32_t *p = getPtr();
		int32_t n = getValuesCount();
		while (n--)
		{
			*p = 1.0f - *p;
			p++;
		}
	}

	if (type == TYPE_RGBA)
	{
		real32_t *p = getPtr();
		int32_t n = getPixelCount();
		while (n--)
		{
			*p = 1.0f - *p; p++;
			*p = 1.0f - *p; p++;
			*p = 1.0f - *p; p++;
			p++;
		}
	}
}



void GrainImage::flipHorizontal()
{
	if (!usable())
		return;
	
	if (depth == 1)
	{
		for (int32_t yi = 0; yi < height; yi++)
		{
			real32_t *a = getPtrAtPos(0, yi);
			real32_t *b = getPtrAtPos(width - 1, yi);
			real32_t temp;
			
			for (int32_t xi = 0; xi < width / 2; xi++)
			{
				temp = *a;
				*a++ = *b;
				*b-- = temp;
			}
		}
	}
	else if (depth == 3)
	{
		for (int32_t yi = 0; yi < height; yi++)
		{
			real32_t *a = getPtrAtPos(0, yi);
			real32_t *b = getPtrAtPos(width - 1, yi);
			real32_t temp;
			
			for (int32_t xi = 0; xi < width / 2; xi++)
			{
				temp = *a; *a++ = *b; *b++ = temp;
				temp = *a; *a++ = *b; *b++ = temp;
				temp = *a; *a++ = *b; *b = temp;
				b -= 5;
			}
		}
	}
}



void GrainImage::flipVertical()
{
	if (!usable())
		return;
	
	if (depth == 1)
	{
		for (int32_t yi = 0; yi < height / 2; yi++)
		{
			real32_t *a = getPtrAtPos(0, yi);
			real32_t *b = getPtrAtPos(0, height - 1 - yi);
			real32_t temp;

			for (int32_t xi = 0; xi < width; xi++)
			{
				temp = *a;
				*a++ = *b;
				*b++ = temp;
			}
		}
	}
	else if (depth == 3)
	{
		for (int32_t yi = 0; yi < height / 2; yi++)
		{
			real32_t *a = getPtrAtPos(0, yi);
			real32_t *b = getPtrAtPos(0, height - 1 - yi);
			real32_t temp;

			for (int32_t xi = 0; xi < width; xi++)
			{
				temp = *a; *a++ = *b; *b++ = temp;
				temp = *a; *a++ = *b; *b++ = temp;
				temp = *a; *a++ = *b; *b++ = temp;
			}
		}
	}
}



grain_err_t GrainImage::rotate90(GrainImage *buffer)
{
	bool useTempBuffer = buffer == nullptr;
	
	if (!usable())
		return Grain::ERR_NONE;
	
	GrainImage *tempBuffer = useBuffer(buffer, type, height, width);
	if (!tempBuffer)
		return Grain::ERR_MEM_CANT_ALLOCATE;

	
	// Rotate the image

	if (depth == 1)
	{
		real32_t *s = getPtr();

		for (int32_t yi = 0; yi < height; yi++)
		{
			for (int32_t xi = 0; xi < width; xi++)
			{
				real32_t *d = tempBuffer->getPtrAtPos(yi, xi);
				*d = *s++;
			}
		}
	}
	else if (depth == 3)
	{
		real32_t *s = getPtr();
		
		for (int32_t yi = 0; yi < height; yi++)
		{
			for (int32_t xi = 0; xi < width; xi++)
			{
				real32_t *d = tempBuffer->getPtrAtPos(yi, xi);
				*d++ = *s++;
				*d++ = *s++;
				*d++ = *s++;
			}
		}
	}


	// Copy pixels and swap width/height
	
	width = tempBuffer->width;
	height = tempBuffer->height;
	copyData(tempBuffer);

	if (useTempBuffer)
		delete tempBuffer;
	
	return Grain::ERR_NONE;
}



void GrainImage::rotate180()
{
	//	Todo
	//	Support for depth other than 1 and 3
	
	if (!usable())
		return;
	
	real32_t *a = getPtr();
	real32_t *b = getPtrAtPos(width - 1, height - 1);
	int32_t n = getPixelCount() / 2;
	real32_t temp;
	
	if (depth == 1)
	{
		while (n--)
		{
			temp = *a; *a++ = *b; *b-- = temp;
		}
	}
	else if (depth == 3)
	{
		while (n--)
		{
			temp = a[0]; a[0] = b[0]; b[0] = temp;
			temp = a[1]; a[1] = b[1]; b[1] = temp;
			temp = a[2]; a[2] = b[2]; b[2] = temp;
			a += 3;
			b -= 3;
		}
	}
}



void GrainImage::getLimits(real32_t *min, real32_t *max)
{
	real32_t tempMin = FLT_MAX;
	real32_t tempMax = FLT_MIN;

	real32_t *s = getPtr();
	int32_t n = getValuesCount();
	while (n--)
	{
		if (*s < tempMin)
			tempMin = *s;
		if (*s > tempMax)
			tempMax = *s;
		s++;
	}
	
	if (min != nullptr)
		*min = tempMin;
	if (max != nullptr)
		*max = tempMax;
}



GrainImage *GrainImage::getGreyscaleVersion(GrainImage *buffer)
{
	if (!usable())
		return nullptr;

	buffer = GrainImage::useBuffer(buffer, TYPE_GREY, width, height);
	if (buffer == nullptr || !buffer->usable())
		return nullptr;
	
	buffer->copyData(this);
	return buffer;
}



GrainImage *GrainImage::getFourFifthSized(GrainImage *buffer)
{
	int32_t newWidth = width / 5 * 4;
	int32_t newHeight = height / 5 * 4;

	GrainImage *tempBuffer = new GrainImage(type, newWidth, height);
	if (tempBuffer == nullptr)
		return nullptr;
	
	buffer = GrainImage::useBuffer(buffer, type, newWidth, newHeight);
	if (buffer == nullptr || !buffer->usable())
	{
		delete tempBuffer;
		return nullptr;
	}
	
	
	if (depth == 1)
	{
		real32_t f = 0.8f;
		
		for (int32_t yi = 0; yi < height; yi++)
		{
			real32_t *s = getPtrAtPos(0, yi);
			real32_t *d = tempBuffer->getPtrAtPos(0, yi);
			
			for (int32_t xi = 0; xi < width - 4; xi += 5)
			{
				*d++ = (s[0] + 0.25f * s[1]) * f;
				*d++ = (0.75f * s[1] + 0.5f * s[2]) * f;
				*d++ = (0.5f * s[2] + 0.75f * s[3]) * f;
				*d++ = (0.25f * s[3] + s[4]) * f;
				s += 5;
			}
		}
		
		int32_t yj = 0;
		for (int32_t yi = 0; yi < height - 4; yi += 5, yj += 4)
		{
			real32_t *s0 = tempBuffer->getPtrAtPos(0, yi);
			real32_t *s1 = tempBuffer->getPtrAtPos(0, yi + 1);
			real32_t *s2 = tempBuffer->getPtrAtPos(0, yi + 2);
			real32_t *s3 = tempBuffer->getPtrAtPos(0, yi + 3);
			real32_t *s4 = tempBuffer->getPtrAtPos(0, yi + 4);
			real32_t *d0 = buffer->getPtrAtPos(0, yj);
			real32_t *d1 = buffer->getPtrAtPos(0, yj + 1);
			real32_t *d2 = buffer->getPtrAtPos(0, yj + 2);
			real32_t *d3 = buffer->getPtrAtPos(0, yj + 3);
			
			for (int32_t xi = 0; xi < newWidth; xi++)
			{
				*d0++ = (*s0 + 0.25f * *s1) * f;
				*d1++ = (0.75f * *s1 + 0.5f * *s2) * f;
				*d2++ = (0.5f * *s2 + 0.75f * *s3) * f;
				*d3++ = (0.25f * *s3 + *s4) * f;
				s0++; s1++; s2++; s3++; s4++;
			}
		}
	}
	else if (depth == 3)
	{
		real32_t f = 0.8f;
		
		for (int32_t yi = 0; yi < height; yi++)
		{
			real32_t *s = getPtrAtPos(0, yi);
			real32_t *d = tempBuffer->getPtrAtPos(0, yi);
			
			for (int32_t xi = 0; xi < width - 4; xi += 5)
			{
				*d++ = (s[0] + 0.25f * s[3]) * f;
				*d++ = (s[1] + 0.25f * s[4]) * f;
				*d++ = (s[2] + 0.25f * s[5]) * f;
				
				*d++ = (0.75f * s[3] + 0.5f * s[6]) * f;
				*d++ = (0.75f * s[4] + 0.5f * s[7]) * f;
				*d++ = (0.75f * s[5] + 0.5f * s[8]) * f;
				
				*d++ = (0.5f * s[6] + 0.75f * s[9]) * f;
				*d++ = (0.5f * s[7] + 0.75f * s[10]) * f;
				*d++ = (0.5f * s[8] + 0.75f * s[11]) * f;
				
				*d++ = (0.25f * s[9] + s[12]) * f;
				*d++ = (0.25f * s[10] + s[13]) * f;
				*d++ = (0.25f * s[11] + s[14]) * f;
				
				s += 15;
			}
		}
		
		int32_t yj = 0;
		for (int32_t yi = 0; yi < height - 4; yi += 5, yj += 4)
		{
			real32_t *s0 = tempBuffer->getPtrAtPos(0, yi);
			real32_t *s1 = tempBuffer->getPtrAtPos(0, yi + 1);
			real32_t *s2 = tempBuffer->getPtrAtPos(0, yi + 2);
			real32_t *s3 = tempBuffer->getPtrAtPos(0, yi + 3);
			real32_t *s4 = tempBuffer->getPtrAtPos(0, yi + 4);
			real32_t *d0 = buffer->getPtrAtPos(0, yj);
			real32_t *d1 = buffer->getPtrAtPos(0, yj + 1);
			real32_t *d2 = buffer->getPtrAtPos(0, yj + 2);
			real32_t *d3 = buffer->getPtrAtPos(0, yj + 3);
			
			for (int32_t xi = 0; xi < newWidth; xi++)
			{
				*d0++ = (s0[0] + 0.25f * s1[0]) * f;
				*d0++ = (s0[1] + 0.25f * s1[1]) * f;
				*d0++ = (s0[2] + 0.25f * s1[2]) * f;
				
				*d1++ = (0.75f * s1[0] + 0.5f * s2[0]) * f;
				*d1++ = (0.75f * s1[1] + 0.5f * s2[1]) * f;
				*d1++ = (0.75f * s1[2] + 0.5f * s2[2]) * f;
				
				*d2++ = (0.5f * s2[0] + 0.75f * s3[0]) * f;
				*d2++ = (0.5f * s2[1] + 0.75f * s3[1]) * f;
				*d2++ = (0.5f * s2[2] + 0.75f * s3[2]) * f;
				
				*d3++ = (0.25f * s3[0] + s4[0]) * f;
				*d3++ = (0.25f * s3[1] + s4[1]) * f;
				*d3++ = (0.25f * s3[2] + s4[2]) * f;
				
				s0 += 3; s1 += 3; s2 += 3; s3 += 3; s4 += 3;
			}
		}
	}
	
	delete tempBuffer;
	
	return buffer;
}



GrainImage *GrainImage::getTwoThirdsSized(GrainImage *buffer)
{
	int32_t newWidth = width / 3 * 2;
	int32_t newHeight = height / 3 * 2;
	
	
	GrainImage *tempBuffer = new GrainImage(type, newWidth, height);
	if (tempBuffer == nullptr)
		return nullptr;
	
	
	buffer = GrainImage::useBuffer(buffer, type, newWidth, newHeight);
	if (buffer == nullptr || !buffer->usable())
	{
		delete tempBuffer;
		return nullptr;
	}
	
	
	if (depth == 1)
	{
		real32_t f = 1.0f / 1.5f;
		
		for (int32_t yi = 0; yi < height; yi++)
		{
			real32_t *s = getPtrAtPos(0, yi);
			real32_t *d = tempBuffer->getPtrAtPos(0, yi);
			
			for (int32_t xi = 0; xi < width - 2; xi += 3)
			{
				*d++ = (s[0] + 0.5f * s[1]) * f;
				*d++ = (0.5f * s[1] + s[2]) * f;
				s += 3;
			}
		}
		
		int32_t yj = 0;
		for (int32_t yi = 0; yi < height - 2; yi += 3, yj += 2)
		{
			real32_t *s0 = tempBuffer->getPtrAtPos(0, yi);
			real32_t *s1 = tempBuffer->getPtrAtPos(0, yi + 1);
			real32_t *s2 = tempBuffer->getPtrAtPos(0, yi + 2);
			real32_t *d0 = buffer->getPtrAtPos(0, yj);
			real32_t *d1 = buffer->getPtrAtPos(0, yj + 1);
			
			for (int32_t xi = 0; xi < newWidth; xi++)
			{
				*d0++ = (*s0 + 0.5f * *s1) * f;
				*d1++ = (0.5f * *s1 + *s2) * f;
				s0++; s1++; s2++;
			}
		}
	}
	else if (depth == 3)
	{
		real32_t f = 1.0f / 1.5f;
		
		for (int32_t yi = 0; yi < height; yi++)
		{
			real32_t *s = getPtrAtPos(0, yi);
			real32_t *d = tempBuffer->getPtrAtPos(0, yi);
			
			for (int32_t xi = 0; xi < width - 2; xi += 3)
			{
				*d++ = (s[0] + 0.5f * s[3]) * f;
				*d++ = (s[1] + 0.5f * s[4]) * f;
				*d++ = (s[2] + 0.5f * s[5]) * f;
				
				*d++ = (0.5f * s[3] + s[6]) * f;
				*d++ = (0.5f * s[4] + s[7]) * f;
				*d++ = (0.5f * s[5] + s[8]) * f;
				
				s += 9;
			}
		}
		
		int32_t yj = 0;
		for (int32_t yi = 0; yi < height - 2; yi += 3, yj += 2)
		{
			real32_t *s0 = tempBuffer->getPtrAtPos(0, yi);
			real32_t *s1 = tempBuffer->getPtrAtPos(0, yi + 1);
			real32_t *s2 = tempBuffer->getPtrAtPos(0, yi + 2);
			real32_t *d0 = buffer->getPtrAtPos(0, yj);
			real32_t *d1 = buffer->getPtrAtPos(0, yj + 1);
			
			for (int32_t xi = 0; xi < newWidth; xi++)
			{
				*d0++ = (s0[0] + 0.5f * s1[0]) * f;
				*d0++ = (s0[1] + 0.5f * s1[1]) * f;
				*d0++ = (s0[2] + 0.5f * s1[2]) * f;
				
				*d1++ = (0.5f * s1[0] + s2[0]) * f;
				*d1++ = (0.5f * s1[1] + s2[1]) * f;
				*d1++ = (0.5f * s1[2] + s2[2]) * f;
				
				s0 += 3; s1 += 3; s2 += 3;
			}
		}
	}
	
	delete tempBuffer;
	
	return buffer;
}



GrainImage *GrainImage::getHalfSized(GrainImage *buffer)
{
	int32_t newWidth = width / 2;
	int32_t newHeight = height / 2;

	
	buffer = GrainImage::useBuffer(buffer, type, newWidth, newHeight);
	if (buffer == nullptr || !buffer->usable())
		return nullptr;

	
	real32_t *d = buffer->getPtr();

	if (depth == 1)
	{
		for (int32_t yi = 0; yi < height - 1; yi += 2)
		{
			real32_t *s0 = getPtrAtPos(0, yi);
			real32_t *s1 = getPtrAtPos(0, yi + 1);

			for (int32_t xi = 0; xi < width - 1; xi += 2)
			{
				*d++ = (s0[0] + s0[1] + s1[0] + s1[1]) / 4.0f;
				s0 += 2; s1 += 2;
			}
		}
	}
	else if (depth == 3)
	{
		for (int32_t yi = 0; yi < height - 1; yi += 2)
		{
			real32_t *s0 = getPtrAtPos(0, yi);
			real32_t *s1 = getPtrAtPos(0, yi + 1);

			for (int32_t xi = 0; xi < width - 1; xi += 2)
			{
				*d++ = (s0[0] + s0[3] + s1[0] + s1[3]) / 4.0f;
				*d++ = (s0[1] + s0[4] + s1[1] + s1[4]) / 4.0f;
				*d++ = (s0[2] + s0[5] + s1[2] + s1[5]) / 4.0f;
				s0 += 6; s1 += 6;
			}
		}
	}

	return buffer;
}



GrainImage *GrainImage::getTwoFifthSized(GrainImage *buffer)
{
	GrainImage *tempBuffer = getFourFifthSized(nullptr);
	if (tempBuffer == nullptr)
		return nullptr;

	buffer = tempBuffer->getHalfSized(buffer);
	delete tempBuffer;

	return buffer;
}



GrainImage *GrainImage::getOneThirdsSized(GrainImage *buffer)
{
	int32_t newWidth = width / 3;
	int32_t newHeight = height / 3;
	
	
	buffer = GrainImage::useBuffer(buffer, type, newWidth, newHeight);
	if (buffer == nullptr || !buffer->usable())
		return nullptr;
	
	
	real32_t *d = buffer->getPtr();
	
	if (depth == 1)
	{
		for (int32_t yi = 0; yi < height - 2; yi += 3)
		{
			real32_t *s0 = getPtrAtPos(0, yi);
			real32_t *s1 = getPtrAtPos(0, yi + 1);
			real32_t *s2 = getPtrAtPos(0, yi + 2);
			
			for (int32_t xi = 0; xi < width - 2; xi += 3)
			{
				*d++ = (s0[0] + s0[1] + s0[2] +
						s1[0] + s1[1] + s1[2] +
						s2[0] + s2[1] + s2[2]) / 9.0f;
				s0 += 3; s1 += 3; s2 += 3;
			}
		}
	}
	else if (depth == 3)
	{
		for (int32_t yi = 0; yi < height - 2; yi += 3)
		{
			real32_t *s0 = getPtrAtPos(0, yi);
			real32_t *s1 = getPtrAtPos(0, yi + 1);
			real32_t *s2 = getPtrAtPos(0, yi + 2);
			
			for (int32_t xi = 0; xi < width - 2; xi += 3)
			{
				*d++ = (s0[0] + s0[3] + s0[6] +
						s1[0] + s1[3] + s1[6] +
						s2[0] + s2[3] + s2[6]) / 9.0f;
				*d++ = (s0[1] + s0[4] + s0[7] +
						s1[1] + s1[4] + s1[7] +
						s2[1] + s2[4] + s2[7]) / 9.0f;
				*d++ = (s0[2] + s0[5] + s0[8] +
						s1[2] + s1[5] + s1[8] +
						s2[2] + s2[5] + s2[8]) / 9.0f;
				s0 += 9; s1 += 9; s2 += 9;
			}
		}
	}
	
	return buffer;
}



GrainImage *GrainImage::getQuarterSized(GrainImage *buffer)
{
	int32_t newWidth = width / 4;
	int32_t newHeight = height / 4;


	buffer = GrainImage::useBuffer(buffer, type, newWidth, newHeight);
	if (buffer == nullptr || !buffer->usable())
		return nullptr;

	
	real32_t *d = buffer->getPtr();
	
	if (depth == 1)
	{
		for (int32_t yi = 0; yi < height - 3; yi += 4)
		{
			real32_t *s0 = getPtrAtPos(0, yi);
			real32_t *s1 = getPtrAtPos(0, yi + 1);
			real32_t *s2 = getPtrAtPos(0, yi + 2);
			real32_t *s3 = getPtrAtPos(0, yi + 3);

			for (int32_t xi = 0; xi < width - 3; xi += 4)
			{
				*d++ = (s0[0] + s0[1] + s0[2] + s0[3] +
						s1[0] + s1[1] + s1[2] + s1[3] +
						s2[0] + s2[1] + s2[2] + s2[3] +
						s3[0] + s3[1] + s3[2] + s3[3]) / 16.0f;
				s0 += 4; s1 += 4; s2 += 4; s3 += 4;
			}
		}
	}
	else if (depth == 3)
	{
		for (int32_t yi = 0; yi < height - 3; yi += 4)
		{
			real32_t *s0 = getPtrAtPos(0, yi);
			real32_t *s1 = getPtrAtPos(0, yi + 1);
			real32_t *s2 = getPtrAtPos(0, yi + 2);
			real32_t *s3 = getPtrAtPos(0, yi + 3);

			for (int32_t xi = 0; xi < width - 3; xi += 4)
			{
				*d++ = (s0[0] + s0[3] + s0[6] + s0[9] +
						s1[0] + s1[3] + s1[6] + s1[9] +
						s2[0] + s2[3] + s2[6] + s2[9] +
						s3[0] + s3[3] + s3[6] + s3[9]) / 16.0f;
				*d++ = (s0[1] + s0[4] + s0[7] + s0[10] +
						s1[1] + s1[4] + s1[7] + s1[10] +
						s2[1] + s2[4] + s2[7] + s2[10] +
						s3[1] + s3[4] + s3[7] + s3[10]) / 16.0f;
				*d++ = (s0[2] + s0[5] + s0[8] + s0[11] +
						s1[2] + s1[5] + s1[8] + s1[11] +
						s2[2] + s2[5] + s2[8] + s2[11] +
						s3[2] + s3[5] + s3[8] + s3[11]) / 16.0f;
				s0 += 12; s1 += 12; s2 += 12; s3 += 12;
			}
		}
	}
	
	return buffer;
}



GrainImage *GrainImage::getOneFifthSized(GrainImage *buffer)
{
	int32_t newWidth = width / 5;
	int32_t newHeight = height / 5;
	
	
	buffer = GrainImage::useBuffer(buffer, type, newWidth, newHeight);
	if (buffer == nullptr || !buffer->usable())
		return nullptr;
	
	
	real32_t *d = buffer->getPtr();
	
	if (depth == 1)
	{
		for (int32_t yi = 0; yi < height - 4; yi += 5)
		{
			real32_t *s0 = getPtrAtPos(0, yi);
			real32_t *s1 = getPtrAtPos(0, yi + 1);
			real32_t *s2 = getPtrAtPos(0, yi + 2);
			real32_t *s3 = getPtrAtPos(0, yi + 3);
			real32_t *s4 = getPtrAtPos(0, yi + 4);
			
			for (int32_t xi = 0; xi < width - 4; xi += 5)
			{
				*d++ = (s0[0] + s0[1] + s0[2] + s0[3] + s0[4] +
						s1[0] + s1[1] + s1[2] + s1[3] + s1[4] +
						s2[0] + s2[1] + s2[2] + s2[3] + s2[4] +
						s3[0] + s3[1] + s3[2] + s3[3] + s3[4] +
						s4[0] + s4[1] + s4[2] + s4[3] + s4[4]) / 25.0f;
				s0 += 5; s1 += 5; s2 += 5; s3 += 5; s4 += 5;
			}
		}
	}
	else if (depth == 3)
	{
		for (int32_t yi = 0; yi < height - 4; yi += 5)
		{
			real32_t *s0 = getPtrAtPos(0, yi);
			real32_t *s1 = getPtrAtPos(0, yi + 1);
			real32_t *s2 = getPtrAtPos(0, yi + 2);
			real32_t *s3 = getPtrAtPos(0, yi + 3);
			real32_t *s4 = getPtrAtPos(0, yi + 4);
			
			for (int32_t xi = 0; xi < width - 4; xi += 5)
			{
				*d++ = (s0[0] + s0[3] + s0[6] + s0[9] + s0[12] +
						s1[0] + s1[3] + s1[6] + s1[9] + s1[12] +
						s2[0] + s2[3] + s2[6] + s2[9] + s2[12] +
						s3[0] + s3[3] + s3[6] + s3[9] + s3[12] +
						s4[0] + s4[3] + s4[6] + s4[9] + s4[12]) / 25.0f;
				*d++ = (s0[1] + s0[4] + s0[7] + s0[10] + s0[13] +
						s1[1] + s1[4] + s1[7] + s1[10] + s1[13] +
						s2[1] + s2[4] + s2[7] + s2[10] + s2[13] +
						s3[1] + s3[4] + s3[7] + s3[10] + s3[13] +
						s4[1] + s4[4] + s4[7] + s4[10] + s4[13]) / 25.0f;
				*d++ = (s0[2] + s0[5] + s0[8] + s0[11] + s0[14] +
						s1[2] + s1[5] + s1[8] + s1[11] + s1[14] +
						s2[2] + s2[5] + s2[8] + s2[11] + s2[14] +
						s3[2] + s3[5] + s3[8] + s3[11] + s3[14] +
						s4[2] + s4[5] + s4[8] + s4[11] + s4[14]) / 25.0f;
				s0 += 15; s1 += 15; s2 += 15; s3 += 15; s4 += 15;
			}
		}
	}

	return buffer;
}



GrainImage *GrainImage::resize(GrainImage *buffer, int32_t newWidth, int32_t newHeight)
{
	if (!usable())
		return nullptr;

	if (newWidth < 1 && newHeight < 1)
		return nullptr;

	if (newWidth < 1)	// Compute newWidth by height
	{
		int64_t w = (int64_t)((real32_t)width / height * newHeight + 0.5f);
		if (w > INT32_MAX)
			return nullptr;
		newWidth = (int32_t)w;
	}
	else if (newHeight < 0)	// Compute newHeight by width
	{
		int64_t h = (int64_t)((real32_t)height / width * newWidth + 0.5f);
		if (h > INT32_MAX)
			return nullptr;
		newHeight = (int32_t)h;
	}

	
	buffer = GrainImage::useBuffer(buffer, type, newWidth, newHeight);
	if (buffer == nullptr || !buffer->usable())
		return nullptr;

	
	real32_t xStep = (real32_t)(width - 1) / (newWidth - 1);
	real32_t yStep = (real32_t)(height - 1) / (newHeight - 1);
	int32_t dStep = buffer->getDepth();
	for (int32_t yi = 0; yi < newHeight; yi++)
	{
		GrainVec2 samplePos(0.0f, (real32_t)yi * yStep);
		real32_t *d = buffer->getPtrAtPos(0, yi);

		for (int32_t xi = 0; xi < newWidth; xi++)
		{
			sample(&samplePos, d);
			samplePos.x += xStep;
			d += dStep;
		}
	}
	
	return buffer;
}



// <<<<<<<<<<<<<<<<<<<

GrainImage *GrainImage::extendFrame(GrainImage *buffer, int32_t borderSize)
{
	//	Todo
	//	Check necessity and implementation
	//	Test run

	
	if (type != TYPE_GREY)
		return nullptr;
	
	if (buffer != nullptr)
	{
		buffer->setTypeAndSize(type, width + 2 * borderSize, height + 2 * borderSize);
	}
	else
	{
		buffer = new GrainImage(TYPE_GREY, width + 2 * borderSize, height + 2 * borderSize);
	}
	
	
	// Copy pixels
	
	size_t rowBytes = (size_t)getBytesPerRow();
	
	for (int32_t yi = 0; yi < height; yi++)
	{
		real32_t *s = getPtrAtPos(0, yi);
		real32_t *d = buffer->getPtrAtPos(borderSize, yi + borderSize);
		memcpy(d, s, rowBytes);
	}

	// Top and bottom
	
	for (int32_t yi = 0; yi < borderSize; yi++)
	{
		real32_t *s = getPtrAtPos(0, 1 - (yi & 0x1));
		real32_t *d = buffer->getPtrAtPos(borderSize, (borderSize - 1) - yi);
		memcpy(d, s, rowBytes);

		s = getPtrAtPos(0, (height - 2) + (yi & 0x1));
		d = buffer->getPtrAtPos(borderSize, (buffer->height - borderSize) + yi);
		memcpy(d, s, rowBytes);
	}

	// Left and right

	size_t sWidth = (size_t)getWidth();
	size_t dWidth = (size_t)buffer->getWidth();
	
	for (int32_t xi = 0; xi < borderSize; xi++)
	{
		real32_t *s = getPtrAtPos(1 - (xi & 0x1), 0);
		real32_t *d = buffer->getPtrAtPos((borderSize - 1) - xi, borderSize);
		for (int32_t yi = 0; yi < height; yi++)
		{
			*d = *s;
			s += sWidth;
			d += dWidth;
		}

		s = getPtrAtPos((width - 2) + (xi & 0x1), 0);
		d = buffer->getPtrAtPos((buffer->width - borderSize) + xi, borderSize);
		for (int32_t yi = 0; yi < height; yi++)
		{
			*d = *s;
			s += sWidth;
			d += dWidth;
		}
	}
	
	return buffer;
}



void GrainImage::scale(real32_t scale)
{
	if (!usable())
		return;

	real32_t *d = getPtr();
	int32_t n = getValuesCount();
	while (n--)
	{
		*d *= scale;
		d++;
	}
}



void GrainImage::scale(real32_t scale0, real32_t scale1, real32_t scale2)
{
	if (!usable() || depth != 3)
		return;

	real32_t *d = getPtr();
	int32_t n = getPixelCount();
	while (n--)
	{
		d[0] *= scale0;
		d[1] *= scale1;
		d[2] *= scale2;
		d += depth;
	}
}



void GrainImage::scale(real32_t min, real32_t max, real32_t newMin, real32_t newMax)
{
	//	Todo
	//	Test run

	
	if (!usable())
		return;

//	real32_t offset = newMin - min;
	real32_t delta = (max - min);


	// Limit delta to avoid division with 0
	
	if (fabsf(delta) < 0.0001f)
		delta = delta > 0.0 ? 0.0001f : -0.0001f;

	real32_t scale = (newMax - newMin) / delta;
	
	real32_t *d = getPtr();
	int32_t n = getValuesCount();
	for (int i = 0; i < n; i++)
	{
		*d *= scale;
		d++;
	}	
}



void GrainImage::scaleChannel(int16_t channelIndex, real32_t scale)
{
	if (!usable() || channelIndex < 0 || channelIndex >= depth)
		return;
	
	real32_t *d = getPtr();
	d += channelIndex;
	int32_t n = getPixelCount();
	while (n--)
	{
		*d *= scale;
		d += depth;
	}
}



void GrainImage::translateChannel(int16_t channelIndex, real32_t offset)
{
	if (!usable() || channelIndex < 0 || channelIndex >= depth)
		return;

	real32_t *d = getPtr();
	d += channelIndex;
	int32_t n = getPixelCount();
	while (n--)
	{
		*d += offset;
		d += depth;
	}
}



void GrainImage::scaleSaturation(real32_t scale)
{
	GrainMatrix3 matrix;
	matrix.colorSaturation(scale);
	transform(&matrix);
}



void GrainImage::normalize()
{
	if (!usable())
		return;

	real32_t max = 0.0f;
	real32_t *d = getPtr();
	int32_t n = getValuesCount();
	while (n--)
	{
		if (*d > max)
			max = *d;
		d++;
	}

	if (max > 0.0001f)
	{
		d = getPtr();
		real32_t f = 1.0f / max;
		int32_t n = getValuesCount();
		while (n--)
			*d++ *= f;
	}
}



void GrainImage::limit(real32_t min, real32_t max)
{
	if (!usable())
		return;

	real32_t *d = getPtr();
	int32_t n = getValuesCount();
	while (n--)
	{
		GRAIN_CLAMP(*d, min, max);
		d++;
	}
}



void GrainImage::limit(real32_t min0, real32_t max0, real32_t min1, real32_t max1, real32_t min2, real32_t max2)
{
	if (!usable() || depth != 3)
		return;

	real32_t *d = getPtr();
	int32_t n = getPixelCount();
	while (n--)
	{
		GRAIN_CLAMP(*d, min0, max0);
		d++;
		
		GRAIN_CLAMP(*d, min1, max1);
		d++;

		GRAIN_CLAMP(*d, min2, max2);
		d++;
	}
}



void GrainImage::difference(GrainImage *image)
{
	if (!usable() || !sameFormat(image))
		return;

	real32_t *d = getPtr();
	real32_t *s = image->getPtr();
	int32_t n = getValuesCount();
	while (n--)
	{
		*d = *d - *s;
		s++, d++;
	}
}



void GrainImage::difference(GrainImage *image0, GrainImage *image1)
{
	if (!usable() || !sameFormat(image0) || !sameFormat(image1))
		return;
	
	real32_t *a = image0->getPtr();
	real32_t *b = image1->getPtr();
	real32_t *d = getPtr();
	int32_t n = getValuesCount();
	while (n--)
	{
		*d = *a - *b;
		a++, b++; d++;
	}
}



bool GrainImage::combineDiffSoftLight(GrainImage *input, real32_t amount, GrainImage *output)
{
	if (!usable() || !sameFormat(input))
		return false;
	
	if (output != nullptr)
	{
		if (!sameFormat(output))
			return false;
	}

	real32_t *s0 = getPtr();
	real32_t *s1 = input->getPtr();
	real32_t *d = output != nullptr ? output->getPtr() : getPtr();
	int32_t n = getValuesCount();
	while (n--)
	{
		*d = _grainColorSoftLight(*s0, 0.5f + amount * (*s0 - *s1));
		s0++, s1++, d++;
	}
	
	return true;
}



bool GrainImage::applyCDL(GrainCDL *cdl)
{
	if (cdl == nullptr)
		return false;


	GrainCDL_RGB cdlRGB;
	cdl->getCDL_RGB(&cdlRGB);
	
	return applyCDL(cdl->blackPoint,
					cdlRGB.lift.r, cdlRGB.gamma.r, cdlRGB.gain.r,
			 		cdlRGB.lift.g, cdlRGB.gamma.g, cdlRGB.gain.g,
			 		cdlRGB.lift.b, cdlRGB.gamma.b, cdlRGB.gain.b);
}



bool GrainImage::applyCDL(real32_t blackPoint, real32_t lift, real32_t *gammaSamples, real32_t gain, int32_t gammaSamplesLength)
{
	if (!usable() || gammaSamples == nullptr || gammaSamplesLength < 1)
		return false;

	
	real32_t shift1 = blackPoint - lift;
	real32_t shift2 = lift + shift1;

	int32_t maxIndex = gammaSamplesLength - 1;
	
	real32_t *d = getPtr();
	int32_t n = getValuesCount();
	while (n--)
	{
		int32_t index = (int32_t)(*d * maxIndex);
		*d++ = (gammaSamples[GRAIN_IN_RANGE(index, 0, maxIndex)] - shift1) * gain + shift2;
	}
	
	return true;
}



bool GrainImage::applyCDL(real32_t blackPoint, real32_t lift, real32_t gamma, real32_t gain)
{
	//	This implementation differs from the original
	//	American Society of Cinematographers Color Decision List (ASC CDL)
	//
	// 	Original formula: o = pow(i * slope + value, power)
	//
	//	In this version power is done first and slope is done around a blackPoint

	
	if (!usable())
		return false;
	
	// Build look up table for pow
	
	real32_t gammaSamples[4096];
	Grain::buildPowLookUpTable(gamma, 4096, gammaSamples);

	return applyCDL(blackPoint, lift, gammaSamples, gain, 4096);
}



bool GrainImage::applyCDL(real32_t blackPoint,
						  real32_t rLift, real32_t rGamma, real32_t rGain,
						  real32_t gLift, real32_t gGamma, real32_t gGain,
						  real32_t bLift, real32_t bGamma, real32_t bGain)
{
	if (type != TYPE_RGB || !usable())
		return false;
	
	
	// Build look up table for pow
	
	real32_t rGammaSamples[4096];
	real32_t gGammaSamples[4096];
	real32_t bGammaSamples[4096];

	Grain::buildPowLookUpTable(rGamma, 4096, rGammaSamples);
	Grain::buildPowLookUpTable(gGamma, 4096, gGammaSamples);
	Grain::buildPowLookUpTable(bGamma, 4096, bGammaSamples);
	
	return applyCDL(blackPoint,
					rLift, rGammaSamples, rGain,
					gLift, gGammaSamples, gGain,
					bLift, bGammaSamples, bGain,
					4096);
}



bool GrainImage::applyCDL(real32_t blackPoint,
						  real32_t rLift, real32_t *rGammaSamples, real32_t rGain,
						  real32_t gLift, real32_t *gGammaSamples, real32_t gGain,
						  real32_t bLift, real32_t *bGammaSamples, real32_t bGain,
						  int32_t gammaSamplesLength)
{
	if (type != TYPE_RGB || !usable() ||
		rGammaSamples == nullptr || gGammaSamples == nullptr || bGammaSamples == nullptr || gammaSamplesLength < 1)
		return false;


	real32_t rShift1 = blackPoint - rLift;
	real32_t rShift2 = rLift + rShift1;
	real32_t gShift1 = blackPoint - gLift;
	real32_t gShift2 = gLift + gShift1;
	real32_t bShift1 = blackPoint - bLift;
	real32_t bShift2 = bLift + bShift1;
	
	printf("blackPoint: %f, rShift1: %f, rShift2: %f\n", blackPoint, rShift1, rShift2);
	
	int32_t maxIndex = gammaSamplesLength - 1;

	real32_t *d = getPtr();
	int32_t index;
	int32_t n = getPixelCount();
	for (int i = 0; i < n; i++)
	{
		// Red
		index = (int32_t)(*d * maxIndex);
		*d++ = (rGammaSamples[GRAIN_IN_RANGE(index, 0, maxIndex)] - rShift1) * rGain + rShift2;

		// Green
		index = (int32_t)(*d * maxIndex);
		*d++ = (gGammaSamples[GRAIN_IN_RANGE(index, 0, maxIndex)] - gShift1) * gGain + gShift2;

		// Blue
		index = (int32_t)(*d * maxIndex);
		*d++ = (bGammaSamples[GRAIN_IN_RANGE(index, 0, maxIndex)] - bShift1) * bGain + bShift2;
	}
	
	return true;
}



bool GrainImage::transform(GrainMatrix3 *matrix)
{
	if (depth != 3 || !usable() || matrix == nullptr)
		return false;


	real32_t f00 = matrix->values[0][0];
	real32_t f01 = matrix->values[0][1];
	real32_t f02 = matrix->values[0][2];
	real32_t f10 = matrix->values[1][0];
	real32_t f11 = matrix->values[1][1];
	real32_t f12 = matrix->values[1][2];
	real32_t f20 = matrix->values[2][0];
	real32_t f21 = matrix->values[2][1];
	real32_t f22 = matrix->values[2][2];

	real32_t r, g, b;
	real32_t *d = getPtr();
	int32_t n = getPixelCount();
	while (n--)
	{
		r = f00 * d[0] + f01 * d[1] + f02 * d[2];
		g = f10 * d[0] + f11 * d[1] + f12 * d[2];
		b = f20 * d[0] + f21 * d[1] + f22 * d[2];
		*d++ = r;
		*d++ = g;
		*d++ = b;
	}
	
	return true;
}



bool GrainImage::applyLevelCurve(GrainLevelCurveComputer *curveComputer)
{
	if (!usable() || curveComputer == nullptr)
		return false;

	int32_t resolution = 8192;
	int32_t maxIndex = resolution - 1;

	real32_t *lut = curveComputer->buildLUT(nullptr, resolution);
	if (lut == nullptr)
		return false;

	real32_t *d = getPtr();
	int32_t n = getValuesCount();
	while (n--)
	{
		real32_t v = *d;
		int32_t index = v <= 0.0f ? 0 : (v >= 1.0f ? maxIndex : (int32_t)(v * maxIndex));
		*d++ = lut[index];
	}
	
	free(lut);
	return true;
}



bool GrainImage::applyLUT(real32_t *redLUT, real32_t *greenLUT, real32_t *blueLUT, int32_t resolution)
{
	if (!usable() || type != TYPE_RGB ||
		redLUT == nullptr || greenLUT == nullptr || blueLUT == nullptr || resolution < 2)
		return false;


	int32_t maxIndex = resolution - 1;

	real32_t *d = getPtr();
	int32_t n = getPixelCount();
	while (n--)
	{
		int32_t index = (int32_t)(*d * maxIndex);
		index = index <= 0 ? 0 : (index >= maxIndex ? maxIndex : index);
		*d++ = redLUT[index];

		index = (int32_t)(*d * maxIndex);
		index = index <= 0 ? 0 : (index >= maxIndex ? maxIndex : index);
		*d++ = greenLUT[index];

		index = (int32_t)(*d * maxIndex);
		index = index <= 0 ? 0 : (index >= maxIndex ? maxIndex : index);
		*d++ = blueLUT[index];
	}

	return true;
}



void GrainImage::applyLUT3(GrainLUT3 *lut)
{
	if (lut == nullptr)
		return;
	
	if (type != TYPE_RGB)
		return;
	
	GrainRGB *c = getRGBPtr();
	int32_t n = getPixelCount();
	while (n--)
	{
		lut->lookUp(c);
		c++;
	}
}



void GrainImage::highlightClipping(real32_t bottomLevel, real32_t topLevel, GrainRGB *bottomColor, GrainRGB *topColor)
{
	if (bottomColor == nullptr || topColor == nullptr)
		return;

	if (type == TYPE_RGB)
	{
		GrainRGB *c = getRGBPtr();
		int32_t n = getPixelCount();
		while (n--)
		{
			real32_t y = c->getY709();
			if (y < bottomLevel)
				c->set(bottomColor);
			else if (y > topLevel)
				c->set(topColor);
			c++;
		}
	}
	else if (type == TYPE_YUV)
	{
		// Todo, implementation
	}
	else if (type == TYPE_GREY)
	{
		// Todo, implementation
	}
}



GrainImage *GrainImage::buildUVLuminaCombination(
	GrainImage *uImage, GrainImage *vImage, GrainRect_i32 *region, GrainImage *combinedImage)
{
	if (region == nullptr)
		return nullptr;

	region->makeValidForImage(this);
	if (!region->usable())
		return nullptr;
	
	combinedImage = GrainImage::useBuffer(combinedImage, TYPE_RGB, region->width, region->height);
	if (combinedImage == nullptr || !combinedImage->usable())
		return nullptr;
	
	for (int32_t yi = 0; yi < region->height; yi++)
	{
		real32_t *l = getPtrAtPos(region->x, region->y + yi);
		real32_t *u = uImage->getPtrAtPos(region->x, region->y + yi);
		real32_t *v = vImage->getPtrAtPos(region->x, region->y + yi);
		GrainRGB *d = combinedImage->getRGBPtrAtPos(0, yi);
		
		for (int32_t xi = 0; xi < region->width; xi++)
		{
			GrainYUV yuv(*l, *u, *v);
			d->setYUV709(&yuv);
			l++; u++; v++; d++;
		}
	}
	
	return combinedImage;
}


GrainImage *GrainImage::buildUVLuminaCombination(
	GrainImage *uImage, GrainImage *vImage,
	int32_t regionX, int32_t regionY, int32_t regionWidth, int32_t regionHeight,
	GrainImage *combinedImage)
{
	GrainRect_i32 region(regionX, regionY, regionWidth, regionHeight);
	return buildUVLuminaCombination(uImage, vImage, &region, combinedImage);
}



void GrainImage::getFilmGrainPos(GrainImage *filmGrainImage, int32_t *xOffs, int32_t *yOffs)
{
	if (xOffs != nullptr)
		*xOffs = (int32_t)(Grain::random() * (filmGrainImage->width - width));
	if (yOffs != nullptr)
		*yOffs = (int32_t)(Grain::random() * (filmGrainImage->height - height));
}



bool GrainImage::addFilmGrain(GrainImage *filmGrainImage, int16_t mode, real32_t f, int32_t xOffs, int32_t yOffs)
{
	//	Todo
	//	Support YUV type
	//	mode (overlay, softlight ...)
	
	if (filmGrainImage == nullptr)
		return false;

	if (width > filmGrainImage->width || height > filmGrainImage->height || filmGrainImage->type != TYPE_GREY)
		return false;

	real32_t fInv = 1.0f - f;

	if (type == TYPE_RGB)
	{
		real32_t *d = getPtr();

		for (int32_t yi = 0; yi < height; yi++)
		{
			real32_t *s = filmGrainImage->getPtrAtPos(xOffs, yOffs + yi);

			for (int32_t xi = 0; xi < width; xi++)
			{
				d[0] = _grainColorOverlay(d[0], *s) * f + d[0] * fInv;
				d[1] = _grainColorOverlay(d[1], *s) * f + d[1] * fInv;
				d[2] = _grainColorOverlay(d[2], *s) * f + d[2] * fInv;
				s++;
				d += 3;
			}
		}				
	}
	else if (type == TYPE_GREY)
	{
		real32_t *d = getPtr();
		
		for (int32_t yi = 0; yi < height; yi++)
		{
			real32_t *s = filmGrainImage->getPtrAtPos(xOffs, yOffs + yi);
			
			for (int32_t xi = 0; xi < width; xi++)
			{
				*d = _grainColorOverlay(*d, *s) * f + *d * fInv;
				s++;
				d++;
			}
		}
	}
	else
		return false;
	
	return true;
}



grain_err_t GrainImage::buildRGBWaveformScope(GrainImage *image, real32_t scale)
{
	if (image == nullptr)
		return Grain::ERR_NULL_DATA;
	if (image->type != TYPE_RGB)
		return Grain::ERR_IMAGE_UNSUPPORTED_TYPE;
	if (!sameFormat(image))
		return Grain::ERR_IMAGE_UNSUPPORTED_TYPE;

	clear();

	real32_t *d;
	real32_t y;
	real32_t yMax = height - 1;

	for (int32_t yi = 1; yi < height - 1; yi++)
	{
		real32_t *s = image->getPtrAtPos(1, yi);
		for (int32_t xi = 1; xi < width - 1; xi++)
		{
			for (int32_t ci = 0; ci < 3; ci++)	// RGB
			{
				y = yMax - *s * yMax;
				if (y >= 0 && y < yMax)
				{
					int32_t intY = (int32_t)y;
					d = getPtrAtPos(xi, intY);
					real32_t v = 0.15f * scale;
					real32_t v2 = v * 0.5f;
					real32_t v4 = v * 0.25f;
					
					d[ci] += v;
					d[ci + 3] += v2;
					d[ci - 3] += v2;

					if (y > 1)
					{
						d = getPtrAtPos(xi, intY - 1);
						d[ci] += v2;
						d[ci + 3] += v4;
						d[ci - 3] += v4;
					}
					if (y < yMax - 1)
					{
						d = getPtrAtPos(xi, intY + 1);
						d[ci] += v2;
						d[ci + 3] += v4;
						d[ci - 3] += v4;
					}
				}				
				s++;
			}
		}
	}

	return Grain::ERR_NONE;
}



grain_err_t GrainImage::buildRGBVectorScope(GrainImage *image, GrainRect_i32 *region, real32_t scale)
{
	//	Todo:
	//	Scale
	
	if (image == nullptr)
		return Grain::ERR_NULL_DATA;

	if (image->type != TYPE_RGB)
		return Grain::ERR_IMAGE_UNSUPPORTED_TYPE;
	
	if (type != TYPE_RGB)
		return Grain::ERR_IMAGE_UNSUPPORTED_TYPE;
	

	clear();

	GrainRect_i32 imageRect;
	if (region == nullptr)
		imageRect.set(image);	// Full image
	else
		imageRect.set(region);	// Region of image

	imageRect.makeValidForImage(image);
	if (!imageRect.usable())
		return Grain::ERR_NONE;


//	real32_t maxLength = 0.0;

	int32_t halfWidth = width / 2;
	int32_t halfHeight = height / 2;
	
	for (int32_t yi = imageRect.y; yi < imageRect.height; yi++)
	{
		GrainRGB *color = image->getRGBPtrAtPos(imageRect.x, yi);

		for (int32_t xi = imageRect.x; xi < imageRect.width; xi++)
		{
			GrainYUV yuv = color->getYUV709();

			real32_t x = halfWidth + (yuv.u * scale) * width;
			real32_t y = halfHeight - (yuv.v * scale) * width;
			real32_t r = Grain::random(10);

			x += (Grain::random() * r) - (r / 2.0f);
			y += (Grain::random() * r) - (r / 2.0f);
			
			addScaledColorAt((int32_t)x, (int32_t)y, color, 0.02f);
			
			color++;
		}
	}
	
	return Grain::ERR_NONE;
}



// <<<<<<<<<<<<<<<<<<<<<<<

real32_t *GrainImage::getRGBHistogram(int32_t resolution, real32_t *buffer)
{
	if (resolution < 1 || depth != 3)
		return nullptr;


	// Memory
	
	real32_t *histogram = buffer;
	if (histogram == nullptr)
	{
		histogram = (real32_t *)malloc((size_t)resolution * sizeof(real32_t) * 3);
		if (histogram == nullptr)
			return nullptr;
	}

	
	// Clear histogram values

	for (int32_t i = 0; i < resolution * 3; i++)
		histogram[i] = 0.0f;

	
	// Build histogram
	
	real32_t *s = getPtr();
	for (int32_t yi = 0; yi < height; yi++)
	{
		for (int32_t xi = 0; xi < width; xi++)
		{
			for (int32_t i = 0; i < 3; i++)
			{
				real32_t v = *s;
				if (v >= 0.0f && v <= 1.0f)
				{
					real32_t pos = v * (resolution - 1);
					int32_t index = (int32_t)pos;
					real32_t f2 = (pos - index);
					real32_t f1 = 1.0f - f2;
					
					if (index >= 0 && index < resolution - 2)
					{
						histogram[index * 3 + i] += f1 * *s;
						if (index + 1 < resolution)
							histogram[index * 3 + i + 3] += f2 * *s;
					}
				}
				s++;
			}
		}
	}


	// Normalize values

	real32_t maxValue = 0.0f;
	for (int32_t i = 0; i < resolution * 3; i++)
	{
		if (histogram[i] > maxValue)
			maxValue = histogram[i];
	}
	
	if (maxValue > 0.001f)
	{
		for (int32_t i = 0; i < resolution * 3; i++)
			histogram[i] /= maxValue;
	}
	
	
	return histogram;
}



/*
 
 American Society of Cinematographers Color Decision List (ASC CDL)
 
 CDL		((input * slope) + offset) ^ (1 / gamma)
 
 out = (i * s + o) ^ p
 where
 out is the color graded pixel code value
 i is the input pixel code value (0 = black, 1 = white)
 s is slope (any number 0 or greater, nominal value is 1.0)
 o is offset (any number, nominal value is 0)
 p is power (any number greater than 0, nominal value is 1.0)
 The formula is applied to the three color values for each pixel using the corresponding slope, offset, and power numbers for each color channel.
 
 */

real32_t GrainImage::cdl(real32_t value, real32_t offset, real32_t slope, real32_t power)
{
	real32_t result = powf(value * slope + offset, power);
	return result > 1.0 ? 1.0 : result < 0.0 ? 0.0 : result;
}


real32_t GrainImage::lift(real32_t value, real32_t lift, real32_t gain, real32_t gamma)
{
	real32_t result = powf(gain * (value + lift * (1.0f - value)), gamma);
	return result > 1.0 ? 1.0 : result < 0.0 ? 0.0 : result;
}

	



NSBitmapImageRep *GrainImage::getNSBitmapImageRep(int16_t bitsPerSample)
{
	//	Todo
	//	Error with unequal sizes
	
	if (!usable())
		return nil;

	if (bitsPerSample != 8 && bitsPerSample != 16)
		return nil;

	if (type != TYPE_GREY && type != TYPE_RGB && type != TYPE_RGBA)
		return nil;
	

	int samplesPerPixel = depth;
	unsigned bytesPerRow = 0;
	NSString *colorSpaceName = nil;
	int bitsPerPixel = bitsPerSample * depth;
	BOOL hasAlpha = NO;
	
	switch (bitsPerSample)
	{
		case 8:
			bytesPerRow = (unsigned)(width * depth) * sizeof(uint8_t);
			break;
			
		case 16:
			bytesPerRow = (unsigned)(width * depth) * sizeof(uint16_t);
			break;
	}
	
	switch (type)
	{
		case TYPE_GREY:
			colorSpaceName = NSCalibratedWhiteColorSpace;
			break;
			
		case TYPE_RGB:
			colorSpaceName = NSCalibratedRGBColorSpace;
			break;

		case TYPE_RGBA:
			colorSpaceName = NSCalibratedRGBColorSpace;
			hasAlpha = YES;
			break;
	}

	NSBitmapImageRep *bitmapRep =
		[[NSBitmapImageRep alloc] initWithBitmapDataPlanes:nullptr
												pixelsWide:width
												pixelsHigh:height
											 bitsPerSample:bitsPerSample
										   samplesPerPixel:samplesPerPixel
												  hasAlpha:hasAlpha
												  isPlanar:NO
											colorSpaceName:colorSpaceName
											   bytesPerRow:bytesPerRow
											  bitsPerPixel:bitsPerPixel];
	if (bitmapRep != nil)
		copyToNSBitmapImageRep(bitmapRep);	// Copy pixels
	

	return bitmapRep;
}



NSBitmapImageRep *GrainImage::getNSBitmapImageRepReuseData()
{
	//	TODO: Error with unequal sizes
	
	if (!usable())
		return nil;
	
	if (depth != 1 && depth != 4)
		return nil;

	int samplesPerPixel = depth;
	unsigned bytesPerRow = (unsigned)(width * depth) * sizeof(real32_t);
	NSString *colorSpaceName = nil;
	int bitsPerPixel = 32 * depth;
	
	
	switch (depth)
	{
		case 1:
			colorSpaceName = NSCalibratedWhiteColorSpace;
			break;
			
		case 4:
			colorSpaceName = NSCalibratedRGBColorSpace;
			break;
	}

	NSBitmapImageRep *bitmapRep =
		[[NSBitmapImageRep alloc] initWithBitmapDataPlanes:(unsigned char **)&data
												pixelsWide:width
												pixelsHigh:height
											 bitsPerSample:32
										   samplesPerPixel:samplesPerPixel
												  hasAlpha:YES
												  isPlanar:NO
											colorSpaceName:colorSpaceName
											  bitmapFormat:NSFloatingPointSamplesBitmapFormat
											   bytesPerRow:bytesPerRow
											  bitsPerPixel:bitsPerPixel];
	return bitmapRep;
}



void GrainImage::copyToNSBitmapImageRep(NSBitmapImageRep *bitmapRep)
{
	//	TODO: Compare pixelsWide, pixelsHigh, bitsPerSample, samplesPerPixel, isPlanar, hasAlpha

	if ([bitmapRep bitmapData] == nullptr)
		return;
	if (depth != 1 && depth != 3 && depth != 4)
		return;

	if ([bitmapRep bitsPerSample] == 16)
	{
		real32_t *s = getPtr();
		uint16_t *d = (uint16_t *)([bitmapRep bitmapData]);

		int32_t n = getValuesCount();
		while (n--)
		{
			*d++ = (uint16_t)(Grain::clampReal32(*s) * UINT16_MAX);
			s++;
		}
	}
	else if ([bitmapRep bitsPerSample] == 8)
	{
		real32_t *s = getPtr();
		uint8_t *d = (uint8_t *)([bitmapRep bitmapData]);
		
		int32_t n = getValuesCount();
		while (n--)
		{
			*d++ = (uint8_t)(Grain::clampReal32(*s) * UINT8_MAX);
			s++;
		}
	}
}



bool GrainImage::saveJPEG(const char *path)
{
	// Todo: Return error code

	NSBitmapImageRep *bitmapRep = getNSBitmapImageRep(8);
	if (bitmapRep == nil)
		return false;

	NSString *filePath = [[[NSString alloc] initWithUTF8String:path] autorelease];
	NSData *data = [bitmapRep representationUsingType:NSJPEGFileType properties: nil];	// Autoreleased
	[data writeToFile:filePath atomically: NO];
	[bitmapRep release];

	return true;
}



GrainImage *GrainImage::fromFile(const char *path, int16_t type)
{
	//	Todo
	//	Check planar, floatingPoint etc ...
	//	Return error code
	// 	!!! release image, imageData, bitmapRep?


	NSString *filePath = [[[NSString alloc] initWithUTF8String:path] autorelease];
	NSImage *image = [[NSImage alloc] initWithContentsOfFile:filePath];
	if (image == nil)
		return nullptr;
	NSData *imageData = [[NSData alloc] initWithData:[image TIFFRepresentation]];
	NSBitmapImageRep *bitmapRep = [[NSBitmapImageRep alloc] initWithData:imageData];

	int32_t width = (int32_t)[bitmapRep pixelsWide];
	int32_t height = (int32_t)[bitmapRep pixelsHigh];
	int16_t bitsPerPixel = (int16_t)[bitmapRep bitsPerPixel];
//	int16_t numberOfPlanes = (int16_t)[bitmapRep numberOfPlanes];	// Todo: check!
	int16_t samplesPerPixel = (int16_t)[bitmapRep samplesPerPixel];
	bool isPlanar = (int)[bitmapRep isPlanar];
	
	if (width < 1 || height < 1)
		return nullptr;

	if (samplesPerPixel != 1 && samplesPerPixel != 3)
		return nullptr;
	
	// Create image
	
	GrainImage *output = new GrainImage(type, width, height);
	if (output == nullptr)
		return nullptr;

	output->copyData((void *)[bitmapRep bitmapData], width, height, samplesPerPixel, bitsPerPixel, isPlanar, false);
	return output;
}



bool GrainImage::saveTIFF(const char *path, int16_t bitsPerSample)
{
	// Todo: Return error code

	NSBitmapImageRep *bitmapRep = getNSBitmapImageRep(bitsPerSample);
	if (bitmapRep == nil)
		return false;

	NSString *filePath = [[[NSString alloc] initWithUTF8String:path] autorelease];
	NSData *data = [bitmapRep representationUsingType:NSTIFFFileType properties: nil];	// Autoreleased!
	[data writeToFile:filePath atomically: NO];
	[bitmapRep release];

	return true;
}



void GrainImage::renderVignette()
{
	// Todo: Noise

	if (type != TYPE_GREY)
		return;

	real32_t cx = width / 2;
	real32_t cy = height / 2;

	real32_t r1 = 0.3f;
	real32_t r2 = 1.2f;
	if (r2 <= r1)
		r2 = r1 + 0.0001f;
	
	real32_t range = r2 - r1;
	real32_t gamma = 2.0f;
	real32_t ratio = 1.0f;

	real32_t *p = getPtr();
	for (int32_t yi = 0; yi < height; yi++)
	{
		real32_t vy = ratio * fabsf(yi - cy);
		
		for (int32_t xi = 0; xi < width; xi++)
		{
			real32_t vx = fabsf(xi - cx);
			
			real32_t d = sqrtf(vx * vx + vy * vy) / cx;
			real32_t f = 0.0f;
			if (d <= r1)
				f = 0.0f;
			else if (d >= r2)
				f = 1.0f;
			else
				f = (d - r1) / range;
			
			f = powf(f, gamma);
			f = 1.0f - 0.4f * (1.0f - f);
			f = 1.0f - f;
			
			*p++ *= f;
		}
	}
}


void GrainImage::getAverageColor(GrainVec2_i32 *point, int32_t size, GrainRGB *color)
{
	if (point == nullptr || color == nullptr)
		return;

	if (size < 1)
		size = 1;

	int32_t x1 = GRAIN_MAX(point->x - (size - 1), 0);
	int32_t x2 = GRAIN_MIN(point->x + (size - 1), width - 1);
	int32_t y1 = GRAIN_MAX(point->y - (size - 1), 0);
	int32_t y2 = GRAIN_MIN(point->y + (size - 1), height - 1);
	
	if (x1 >= x2 || y1 >= y2)
		return;
	
	color->black();

	int32_t n = (x2 - x1 + 1) * (y2 - y1 + 1);
	if (n < 1)
		return;

	if (type == TYPE_RGB)
	{
		for (int32_t yi = y1; yi <= y2; yi++)
		{
			real32_t *s = getPtrAtPos(x1, yi);
			for (int32_t xi = x1; xi <= x2; xi++)
			{
				color->r += *s++;
				color->g += *s++;
				color->b += *s++;
			}
		}
	}
	if (type == TYPE_GREY)
	{
		for (int32_t yi = y1; yi <= y2; yi++)
		{
			real32_t *s = getPtrAtPos(x1, yi);
			for (int32_t xi = x1; xi <= x2; xi++)
			{
				color->r += *s++;
			}
		}

		color->g = color->r;
		color->b = color->r;
	}
	
	color->r /= n;	
	color->g /= n;	
	color->b /= n;	
}



void GrainImage::copyMosaicValues(GrainImage *cfaImage, int16_t cfaPattern)
{
	if (type != TYPE_RGB || cfaImage->type != TYPE_GREY)
		return;

	if (!sameSize(cfaImage))
		return;


	GrainCFAPixelLoop loop;
	loop.set(cfaPattern, Grain::CFA_PIXEL_ALL, width, height, 0, 0);


	real32_t *s = cfaImage->getPtr();
	GrainRGB *d = getRGBPtr();

	GRAIN_CFA_PIXEL_LOOP_Y
	{
		loop.startRow(yi);
		GRAIN_CFA_PIXEL_LOOP_X
		{
			switch (loop.getPixelType(xi, yi))
			{
				case Grain::CFA_G_R:
				case Grain::CFA_G_B:
					d->g = *s;
					break;
				case Grain::CFA_R:
					d->r = *s;
					break;
				case Grain::CFA_B:
					d->b = *s;
					break;
			}

			s += loop.xStep, d += loop.xStep;
		}
	}
}



bool GrainImage::getMosaicRGBSample(int16_t cfaPattern, GrainVec2_i32 *point, int32_t size, GrainRGB *sample)
{
	// Todo: Check with all cfaPattern and x, y positions and sizes
	
	if (size < 1 || sample == nullptr)
		return false;

	
	bool startRowIsRed = false;
	bool upperLeftIsGreen = false;
	

	int32_t xOffs = MAX(point->x - size, 0);
	int32_t yOffs = MAX(point->y - size, 0);
	int32_t xEnd = MIN(point->x + size, width - 1);
	int32_t yEnd = MIN(point->y + size, height - 1);

	bool hBit = xOffs % 2;
	bool vBit = yOffs % 2;
	
	if (cfaPattern == Grain::CFA_PATTERN_GRBG)
	{
		if ((!hBit && !vBit) || (hBit & vBit))	upperLeftIsGreen = true;
		if (!vBit)	startRowIsRed = true;
	}
	else if (cfaPattern == Grain::CFA_PATTERN_GBRG)
	{
		if ((!hBit && !vBit) || (hBit & vBit))	upperLeftIsGreen = true;
		if (vBit)	startRowIsRed = true;
	}
	else if (cfaPattern == Grain::CFA_PATTERN_RGGB)
	{
		if ((!hBit && vBit) || (hBit & !vBit))	upperLeftIsGreen = true;
		if (!vBit)	startRowIsRed = true;
	}
	else if (cfaPattern == Grain::CFA_PATTERN_BGGR)
	{
		if ((!hBit && vBit) || (hBit & !vBit))	upperLeftIsGreen = true;
		if (vBit)	startRowIsRed = true;
	}

	real32_t r = 0.0f;
	real32_t g = 0.0f;
	real32_t b = 0.0f;
	int32_t rCount = 0;
	int32_t gCount = 0;
	int32_t bCount = 0;

	bool currentRowIsRed = startRowIsRed;
	bool currentRowStartIsGreen = upperLeftIsGreen;

	for (int yi = yOffs; yi <= yEnd; yi++)
	{
		bool currentPixelIsGreen = currentRowStartIsGreen;
		real32_t *s = getPtrAtPos(xOffs, yi);
		for (int xi = xOffs; xi <= xEnd; xi++)
		{
			if (currentPixelIsGreen)
			{
				g += *s; gCount++;
			}
			else if (currentRowIsRed)
			{
				r += *s; rCount++;
			}
			else
			{
				b += *s; bCount++;
			}
			s++;

			currentPixelIsGreen = !currentPixelIsGreen;
		}
		
		currentRowIsRed = !currentRowIsRed;
		currentRowStartIsGreen = !currentRowStartIsGreen;
	}
	
	if (rCount > 1)	sample->r = r / rCount;
	if (gCount > 1)	sample->g = g / gCount;
	if (bCount > 1)	sample->b = b / bCount;
	
	return rCount > 1 && gCount > 1 & bCount > 1;
}



GrainImage *GrainImage::getMosaicVersion(int16_t cfaPattern)
{
	if (type != TYPE_RGB)
		return nullptr;

	GrainImage *output = new GrainImage(TYPE_GREY, width, height);
	if (output == nullptr)
		return nullptr;

	// Todo: build a function for this
	int32_t cGRBG[4] = { 1, 0, 2, 1 };
	int32_t cRGGB[4] = { 0, 1, 1, 2 };
	int32_t cGBRG[4] = { 1, 2, 0, 1 };
	int32_t cBGGR[4] = { 2, 1, 1, 0 };
	int32_t *c = cGRBG;
	
	switch (cfaPattern)
	{
		case Grain::CFA_PATTERN_GRBG: c = cGRBG; break;
		case Grain::CFA_PATTERN_RGGB: c = cRGGB; break;
		case Grain::CFA_PATTERN_GBRG: c = cGBRG; break;
		case Grain::CFA_PATTERN_BGGR: c = cBGGR; break;
	}
	//
	
	real32_t *s = getPtr();
	real32_t *d = output->getPtr();
	for (int32_t yi = 0; yi < height; yi++)
	{
		for (int32_t xi = 0; xi < width; xi++)
		{
			*d++ = s[c[((yi & 0x1) << 1) + (xi & 0x1)]];
			s += 3;
		}
	}
	
	return output;
}



GrainImageUInt16 *GrainImage::getMosaicVersionUInt16(int16_t cfaPattern, GrainRGB *cfaMin, GrainRGB *cfaMax, real32_t gamma, int16_t bitDepth)
{
	if (depth != 3)
		return nullptr;
	
	GrainImageUInt16 *output = new GrainImageUInt16(1, width, height);
	if (output == nullptr)
		return nullptr;
	

	bitDepth = GRAIN_IN_RANGE(bitDepth, 8, 16);
	real32_t cfaMaxLevel = (0x1 << bitDepth) - 1;
	

	// Todo: build a function for this
	int32_t cGRBG[4] = { 1, 0, 2, 1 };
	int32_t cRGGB[4] = { 0, 1, 1, 2 };
	int32_t cGBRG[4] = { 1, 2, 0, 1 };
	int32_t cBGGR[4] = { 2, 1, 1, 0 };
	int32_t *c = cGRBG;

	switch (cfaPattern)
	{
		case Grain::CFA_PATTERN_GRBG: c = cGRBG; break;
		case Grain::CFA_PATTERN_RGGB: c = cRGGB; break;
		case Grain::CFA_PATTERN_GBRG: c = cGBRG; break;
		case Grain::CFA_PATTERN_BGGR: c = cBGGR; break;
	}
	//
	

	real32_t offsValues[3] = { 0.0f, 0.0f, 0.0f };
	real32_t scaleValues[3] = { cfaMaxLevel, cfaMaxLevel, cfaMaxLevel };

	if (cfaMin != nullptr)
	{
		offsValues[0] = cfaMin->r / cfaMaxLevel;
		offsValues[1] = cfaMin->g / cfaMaxLevel;
		offsValues[2] = cfaMin->b / cfaMaxLevel;
		scaleValues[0] = 1.0f - offsValues[0];
		scaleValues[1] = 1.0f - offsValues[1];
		scaleValues[2] = 1.0f - offsValues[2];
	}
	if (cfaMax != nullptr)
	{
		scaleValues[0] *= cfaMax->r / cfaMaxLevel;
		scaleValues[1] *= cfaMax->g / cfaMaxLevel;
		scaleValues[2] *= cfaMax->b / cfaMaxLevel;
	}
	
	scaleValues[0] *= cfaMaxLevel;
	scaleValues[1] *= cfaMaxLevel;
	scaleValues[2] *= cfaMaxLevel;

	real32_t *s = getPtr();
	uint16_t *d = output->getPtr();
	for (int32_t yi = 0; yi < height; yi++)
	{
		for (int32_t xi = 0; xi < width; xi++)
		{
			int32_t ci = c[((yi & 0x1) << 1) + (xi & 0x1)];
			real32_t v = Grain::clampReal32(s[ci]);
			v = powf(v, 1.0f / gamma);
			v = v * scaleValues[ci] + offsValues[ci];
			*d++ = (uint16_t)v;
			s += 3;
		}
	}
	
	return output;
}




bool GrainImage::cfaSimpleGreenInterpolation(int16_t cfaPattern)
{
	if (depth != 1 && depth != 3)		// Executes only for single plane (GREY) and three planes (RGB) images
		return false;

	
	GrainCFAPixelLoop pixelLoopVars;
	pixelLoopVars.set(cfaPattern, Grain::CFA_PIXEL_R_AND_B, getWidth(), getHeight(), 1, 1);


	int32_t greenOffset = depth == 3 ? 1 : 0;
	int32_t o0 = -width * depth + greenOffset;
	int32_t o1 = -depth + greenOffset;
	int32_t o2 = depth + greenOffset;
	int32_t o3 = width * depth + greenOffset;

	for (int32_t yi = pixelLoopVars.yStart; yi <= pixelLoopVars.yEnd; yi += pixelLoopVars.yStep)
	{
		bool oddRow = yi & 1;
		
		int32_t xStart = pixelLoopVars.xStarts[oddRow];
		int32_t xEnd = pixelLoopVars.xEnds[oddRow];
		int32_t xStep = pixelLoopVars.xSteps[oddRow];

		real32_t *p = getPtrAtPos(xStart, yi);
		int32_t pStep = xStep * depth;
		for (int32_t xi = xStart; xi <= xEnd; xi += xStep)
		{
			p[greenOffset] = (p[o0] + p[o1] + p[o2] + p[o3]) / 4.0f;
			p += pStep;
		}
	}
	
	return true;
}







inline real32_t _hueTransit(real32_t l1, real32_t l2, real32_t l3, real32_t v1, real32_t v3);	// Todo, unused?
int _sort(real32_t *array, int32_t *indexArray);	// Todo, unused?

inline real32_t _hueTransit(real32_t l1, real32_t l2, real32_t l3, real32_t v1, real32_t v3)
{
	if ((l1 < l2 && l2 < l3) || (l1 > l2 && l2 > l3))
		return v1 + (v3 - v1) * (l2 - l1) / (l3 - l1);
	return (v1 + v3) / 2.0f + (l2 * 2 - l1 - l3) / 4.0f;
}

int _sort(real32_t *array, int32_t *indexArray)
{
	indexArray[0] = 0;
	indexArray[1] = 1;
	indexArray[2] = 1;
	indexArray[3] = 2;
	
	real32_t temp;
	int32_t indexTemp;
	
	int32_t i, j;
	int32_t n = 4;

	for (i = 0; i < n - 1; ++i)
	{
		for (j = 0; j < n - 1 - i; ++j )
		{
			if (array[j] > array[j + 1])
			{
				temp = array[j + 1];
				array[j + 1] = array[j];
				array[j] = temp;

				indexTemp = indexArray[j + 1];
				indexArray[j + 1] = indexArray[j];
				indexArray[j] = indexTemp;
			}
		}
	}

	return indexArray[0];
}



// Todo!!! Median ist provisorisch!

inline real32_t _median3sort(real32_t a, real32_t b, real32_t c)
{
	if ((a < b && a > c) || (a > b && a < c))
		return a;
	if ((b < a && b > c) || (b > a && b < c))
		return b;
	return c;
}

GrainImage *GrainImage::median3x3(GrainImage *output)
{
	if (type == TYPE_GREY)
	{
		output = GrainImage::useBuffer(output, TYPE_GREY, width, height);
		if (output == nullptr || !output->usable())
			return nullptr;

		for (int32_t yi = 1; yi < height - 1; yi++)
		{
			real32_t *s0 = getPtrAtPos(1, yi - 1);
			real32_t *s1 = getPtrAtPos(1, yi);
			real32_t *s2 = getPtrAtPos(1, yi + 1);
			real32_t *d = output->getPtrAtPos(1, yi);
			
			for (int32_t xi = 1; xi < width - 1; xi++)
			{
				real32_t m1 = _median3sort(s1[-1], s1[0], s1[1]);
				real32_t m2 = _median3sort(s0[0], s1[0], s2[0]);
				real32_t m3 = _median3sort(s0[-1], s1[0], s2[1]);
				real32_t m4 = _median3sort(s0[1], s1[0], s2[-1]);
				
				*d++ = (m1 + m2 + m3 + m4) / 4.0f;
				s0++;
				s1++;
				s2++;
			}
		}
	}
	
	return output;
}



GrainImage *GrainImage::blur5(GrainImage *output)
{
	return this->blur5(output, nullptr);
}


GrainImage *GrainImage::blur5(GrainImage *output, real32_t *kernelValues)
{
	real32_t v;
	real32_t f0, f1, f2, f3, f4, f5;

	if (kernelValues == nullptr)
	{
		// Default kernel

		f0 = 0.162103f;
		f1 = 0.0983203f;
		f2 = 0.0596343f;
		f3 = 0.0219382f;
		f4 = 0.0133062f;
		f5 = 0.00296902f;
	}
	else
	{
		f0 = kernelValues[0];
		f1 = kernelValues[1];
		f2 = kernelValues[2];
		f3 = kernelValues[3];
		f4 = kernelValues[4];
		f5 = kernelValues[5];

		real32_t sum = f0 + 4 * f1 + 4 * f2 + 4 * f3 + 8 * f4 + 4 * f5;
		if (sum > 0.000001)
		{
			f0 /= sum;
			f1 /= sum;
			f2 /= sum;
			f3 /= sum;
			f4 /= sum;
			f5 /= sum;
		}
	}

	
	if (type == TYPE_GREY)
	{
		output = GrainImage::useBuffer(output, TYPE_GREY, width, height);
		if (output == nullptr || !output->usable())
			return nullptr;

		output->clear();
		
		for (int32_t yi = 2; yi < height - 2; yi++)
		{
			real32_t *s = getPtrAtPos(2, yi);
			real32_t *d0 = output->getPtrAtPos(2, yi - 2);
			real32_t *d1 = output->getPtrAtPos(2, yi - 1);
			real32_t *d2 = output->getPtrAtPos(2, yi);
			real32_t *d3 = output->getPtrAtPos(2, yi + 1);
			real32_t *d4 = output->getPtrAtPos(2, yi + 2);
			for (int32_t xi = 2; xi < width - 2; xi++)
			{
				v = *s * f5;
				d0[-2] += v; d0[2] += v; d4[-2] += v; d4[2] += v;
	
				v = *s * f4;
				d0[-1] += v; d0[1] += v; d4[-1] += v; d4[1] += v;
				d1[-2] += v; d1[2] += v; d3[-2] += v; d3[2] += v;
				
				v = *s * f3;
				d0[0] += v; d4[0] += v; d2[-2] += v; d2[2] += v;

				v = *s * f2;
				d1[-1] += v; d1[1] += v; d3[-1] += v; d3[1] += v;

				v = *s * f1;
				d1[0] += v; d3[0] += v; d2[-1] += v; d2[1] += v;

				d2[0] += *s * f0;

				d0++; d1++; d2++; d3++; d4++;
				s++;
			}
 		}
	}
	
	return output;
}



GrainImage *GrainImage::blur3(GrainImage *buffer, real32_t *kernelValues)
{
	//	Todo
	//	Support other than TYPE_GREY


	real32_t v;
	real32_t f0, f1, f2;
	
	if (kernelValues == nullptr)
	{
		// Default kernel
		
		f0 = 4.0f / 16;
		f1 = 2.0f / 16;
		f2 = 1.0f / 16;
	}
	else
	{
		f0 = kernelValues[0];
		f1 = kernelValues[1];
		f2 = kernelValues[2];
		
		real32_t sum = f0 + 4.0f * f1 + 4.0f * f2;
		if (sum > 0.000001f)
		{
			f0 /= sum;
			f1 /= sum;
			f2 /= sum;
		}
	}
	
	int32_t ot[9];	// Offset table
	getOffsets(-1, 1, -1, 1, false, 0, 0, -1, 9, ot);
	int32_t ot0 = ot[0];
	int32_t ot1 = ot[1];
	int32_t ot2 = ot[2];
	int32_t ot3 = ot[3];
	int32_t ot5 = ot[5];
	int32_t ot6 = ot[6];
	int32_t ot7 = ot[7];
	int32_t ot8 = ot[8];

	if (type == TYPE_GREY)
	{
		buffer = GrainImage::useBuffer(buffer, TYPE_GREY, width, height);
		if (buffer == nullptr || !buffer->usable())
			return nullptr;
		
		
		buffer->clear();
		
		for (int32_t yi = 1; yi < height - 1; yi++)
		{
			real32_t *s = getPtrAtPos(1, yi);
			real32_t *d = buffer->getPtrAtPos(1, yi);
			for (int32_t xi = 1; xi < width - 1; xi++)
			{
				v = *s * f2;
				d[ot0] += v; d[ot2] += v; d[ot6] += v; d[ot8] += v;
				
				v = *s * f1;
				d[ot3] += v; d[ot5] += v; d[ot1] += v; d[ot7] += v;
				
				*d += *s * f0;
				
				s++, d++;
			}
 		}

		buffer->copyBorder(this, 1);
	}
	
	return buffer;
}



GrainImage *GrainImage::blur3Fine(GrainImage *output, real32_t *kernelValues)
{
	//	Todo
	//	Support other than TYPE_GREY

	
	real32_t f0, f1, f2;
	
	if (kernelValues == nullptr)
	{
		// Default kernel
		
		f0 = 4.0f / 16;
		f1 = 2.0f / 16;
		f2 = 1.0f / 16;
	}
	else
	{
		f0 = kernelValues[0];
		f1 = kernelValues[1];
		f2 = kernelValues[2];
		
		real32_t sum = f0 + 4 * f1 + 4 * f2;
		if (sum > 0.000001f)
		{
			f0 /= sum;
			f1 /= sum;
			f2 /= sum;
		}
	}
	

	if (type == TYPE_GREY)
	{
		output = GrainImage::useBuffer(output, TYPE_GREY, width, height);
		if (output == nullptr || !output->usable())
			return nullptr;
		
		
		real32_t values[9];
		
		for (int32_t yi = 1; yi < height - 1; yi++)
		{
			real32_t *s = getPtrAtPos(1, yi);
			real32_t *d = output->getPtrAtPos(1, yi);
			for (int32_t xi = 1; xi < width - 1; xi++)
			{
				cell(s, values);
				
				*d = f0 * values[4] +
					 f1 * (values[1] + values[7] + values[3] + values[5]) +
					 f2 * (values[0] + values[2] + values[6] + values[8]);
				
				s++, d++;
			}
 		}
		
		output->copyBorder(this, 1);
	}
	
	return output;
}



//	Helper function for GrainImage::blurWeighted()

void inline _GrainImage_blurWeighted(real32_t v0, real32_t v1, real32_t v2, real32_t scale1, real32_t scale2, real32_t low, real32_t high, real32_t *d, real32_t *weight)
{
	real32_t f0 = v0 - v1; if (f0 < 0.0) f0 = -f0;
	real32_t f1 = v0 - v2; if (f1 < 0.0) f1 = -f1;
	real32_t f2 = v1 - v2; if (f2 < 0.0) f2 = -f2;
	real32_t f = GRAIN_MAX3(f0, f1, f2);

	if (f >= low && f <= high)
	{
		f = 1.0f - f / high;
		if (low > 0.001f && f < low)
			f *= f / low;

		*d += f * ((v1 + v2) * scale2 + v0 * scale1);
		*weight += f;
	}
}



GrainImage *GrainImage::blurWeighted(GrainImage *output, real32_t low, real32_t high)
{
	if (type == TYPE_GREY)
	{
		output = GrainImage::useBuffer(output, TYPE_GREY, width, height);
		if (output == nullptr || !output->usable())
			return nullptr;

		int32_t ot[9];	// Offset table
		getOffsets(-1, 1, -1, 1, false, 0, 0, -1, 9, ot);
//		int32_t ot0 = ot[0];	// variable is unused
		int32_t ot1 = ot[1];
//		int32_t ot2 = ot[2];	// variable is unused
		int32_t ot3 = ot[3];
		int32_t ot5 = ot[5];
//		int32_t ot6 = ot[6];	// variable is unused
		int32_t ot7 = ot[7];
//		int32_t ot8 = ot[8];	// variable is unused
		
		real32_t weight;
		for (int32_t yi = 1; yi < height - 1; yi++)
		{
			real32_t *s = getPtrAtPos(1, yi);
			real32_t *d = output->getPtrAtPos(1, yi);

			for (int32_t xi = 1; xi < width - 1; xi++)
			{
				*d = *s;
				weight = 1.0f;
				_GrainImage_blurWeighted(*s, s[ot3], s[ot5], 0.5, 0.25, low, high, d, &weight);
				_GrainImage_blurWeighted(*s, s[ot1], s[ot7], 0.5, 0.25, low, high, d, &weight);
//				_GrainImage_blurWeighted(*s, s[ot0], s[ot8], 0.668, 0.166, low, high, d, &weight);
//				_GrainImage_blurWeighted(*s, s[ot6], s[ot2], 0.668, 0.166, low, high, d, &weight);
				*d /= weight;

				s++, d++;
			}
 		}

		output->copyBorder(this, 2);
	}
	
	return output;
}



GrainImage *GrainImage::blurRoald2(GrainImage *output, GrainImage *buffer, real32_t low, real32_t high)
{
	//	Todo
	//	This is a test implementation
	
	if (!usable())
		return nullptr;
	
	output = GrainImage::useBuffer(output, type, width, height);
	if (output == nullptr || !output->usable())
		return nullptr;
	
	buffer = GrainImage::useBuffer(buffer, type, width, height);
	if (buffer == nullptr || !buffer->usable())
		return nullptr;
	
	
	if (type == TYPE_GREY)
	{
		for (int32_t yi = 0; yi < height; yi++)
		{
			real32_t *s = getPtrAtPos(2, yi);
			real32_t *d = buffer->getPtrAtPos(2, yi);
			
			for (int32_t xi = 2; xi < width - 2; xi++)
			{
				real32_t *t = &s[-2];
				real32_t min = FLT_MAX;
				real32_t max = FLT_MIN;
				for (int32_t i = -2; i <= 2; i++)
				{
					if (*t < min) min = *t;
					if (*t > max) max = *t;
					t++;
				}
				
				*d = fabsf(*s - (s[-2] + s[-1] + s[1] + s[2]) / 4.0f);
				s++, d++;
			}
 		}
		
		int32_t negOffs1 = -width;
		int32_t negOffs2 = -width * 2;
		int32_t posOffs1 = width;
		int32_t posOffs2 = width * 2;
		for (int32_t yi = 2; yi < height - 2; yi++)
		{
			real32_t *s = getPtrAtPos(0, yi);
			real32_t *b = buffer->getPtrAtPos(0, yi);
			real32_t *d = output->getPtrAtPos(0, yi);
			
			for (int32_t xi = 0; xi < width; xi++)
			{
				real32_t *t = &s[negOffs2];
				real32_t min = FLT_MAX;
				real32_t max = FLT_MIN;
				for (int32_t i = -2; i <= 2; i++)
				{
					if (*t < min) min = *t;
					if (*t > max) max = *t;
					t += width;
				}
				
				real32_t range = fabsf(*s - (s[negOffs2] + s[negOffs1] + s[posOffs1] + s[posOffs2]) / 4.0f);
				*d = MAX(range, *b);
				s++, d++, b++;
			}
 		}

	}
	
	return output;
}



// TODO: Test
void GrainImage::denoiseRoald(GrainImage *buffer, real32_t low, real32_t high)
{
	if (type != TYPE_GREY || !usable() || !sameFormat(buffer) || high < 0.0001f)
		return;

	if (low > high)
		low = high - 0.0001f;


	GrainImage *tempImage = new GrainImage(buffer);
	GrainImage *tempImage2 = new GrainImage(buffer);
	
	for (int32_t yi = 0; yi < height; yi++)
	{
		real32_t *s = getPtrAtPos(2, yi);
		real32_t *d = buffer->getPtrAtPos(2, yi);
		for (int32_t xi = 2; xi < width - 2; xi++)
		{
			real32_t v0 = (*s + (s[1] + s[-1]) / 2.0f);
			real32_t v1 = (*s + (s[2] + s[-2]) / 2.0f);
			real32_t v2 = (*s + (s[1] + s[-2]) / 2.0f);
			real32_t v3 = (*s + (s[2] + s[-1]) / 2.0f);
			*d = (v0 + v1 + v2 + v3) / 8.0f;
			s++, d++;
		}
	}
	

	int32_t negOffs1 = -width;
	int32_t negOffs2 = -width * 2;
	int32_t posOffs1 = width;
	int32_t posOffs2 = width * 2;

	for (int32_t yi = 2; yi < height - 2; yi++)
	{
		real32_t *s = buffer->getPtrAtPos(0, yi);
		real32_t *d = tempImage->getPtrAtPos(0, yi);
		for (int32_t xi = 0; xi < width; xi++)
		{
			real32_t v0 = (*s + (s[posOffs1] + s[negOffs1]) / 2.0f);
			real32_t v1 = (*s + (s[posOffs2] + s[negOffs2]) / 2.0f);
			real32_t v2 = (*s + (s[posOffs1] + s[negOffs2]) / 2.0f);
			real32_t v3 = (*s + (s[posOffs2] + s[negOffs1]) / 2.0f);
			*d = (v0 + v1 + v2 + v3) / 8.0f;
			s++, d++;
		}
	}

	
	real32_t *s = getPtr();
	real32_t *d = buffer->getPtr();
	for (int32_t n = getValuesCount(); --n; )
	{
		real32_t distance = fabsf(*s - *d);
	//	if (distance < high)
		*d = distance * low;
	//	*d = *s * low;
		s++, d++;
	}

	
	buffer->blur3(tempImage2, nullptr);
	tempImage2->blur3(buffer, nullptr);
	buffer->limit(0.0, 1.0);
	
	real32_t *m = buffer->getPtr();		// mask
	real32_t *b = tempImage->getPtr();	// blurry image
	d = getPtr();
	for (int32_t n = getValuesCount(); --n; )
	{
		*d = (1.0f - *m) * *b + *m * *d;
		m++, b++, d++;
	}
	
	delete tempImage;
	delete tempImage2;
}



void GrainImage::buildMaskRoald(GrainImage *image, real32_t threshold)
{
	//	Todo
	//	This is a test method


	if (type != TYPE_GREY || !sameFormat(image))
		return;

	
	clear();
	
	// 5 x 5 gaussian factors
	
	real32_t f0 = 0.162103f;
	real32_t f1 = 0.0983203f / f0 * 10.0f;
	real32_t f2 = 0.0596343f / f0 * 10.0f;
	real32_t f3 = 0.0219382f / f0 * 10.0f;
	real32_t f4 = 0.0133062f / f0 * 10.0f;
	real32_t f5 = 0.00296902f / f0 * 10.0f;
	f0 = 10.0f;
		
	
	for (int32_t yi = 2; yi < height - 2; yi++)
	{
		real32_t *d0 = getPtrAtPos(2, yi - 2);
		real32_t *d1 = getPtrAtPos(2, yi - 1);
		real32_t *d2 = getPtrAtPos(2, yi);
		real32_t *d3 = getPtrAtPos(2, yi + 1);
		real32_t *d4 = getPtrAtPos(2, yi + 2);
		real32_t *s = image->getPtrAtPos(2, yi);
		
		for (int32_t xi = 2; xi < width - 2; xi++)
		{
			if (*s > threshold)
			{
				real32_t v0 = (*s - threshold) / (1.0f - threshold);
				real32_t v1 = v0 * f1;
				real32_t v2 = v0 * f2;
				real32_t v3 = v0 * f3;
				real32_t v4 = v0 * f4;
				real32_t v5 = v0 * f5;
				
				if (v0 > d2[0])  d2[0]  = v0;
				
				if (v1 > d1[0])  d1[0]  = v1;
				if (v1 > d2[1])  d2[1]  = v1;
				if (v1 > d3[0])  d3[0]  = v1;
				if (v1 > d2[-1]) d2[-1] = v1;
				
				if (v2 > d1[1])  d1[1]  = v2;
				if (v2 > d3[1])  d3[1]  = v2;
				if (v2 > d3[-1]) d3[-1] = v2;
				if (v2 > d1[-1]) d1[-1] = v2;
				
				if (v3 > d0[0])  d0[0]  = v3;
				if (v3 > d2[2])  d2[2]  = v3;
				if (v3 > d4[0])  d4[0]  = v3;
				if (v3 > d2[-2]) d2[-2] = v3;
				
				if (v4 > d0[1])  d0[1]  = v4;
				if (v4 > d1[2])  d1[2]  = v4;
				if (v4 > d3[2])  d3[2]  = v4;
				if (v4 > d4[1])  d4[1]  = v4;
				if (v4 > d4[-1]) d4[-1] = v4;
				if (v4 > d3[-2]) d3[-2] = v4;
				if (v4 > d1[-2]) d1[-2] = v4;
				if (v4 > d0[-1]) d0[-1] = v4;
				
				if (v5 > d0[2])  d0[2]  = v5;
				if (v5 > d4[2])  d4[2]  = v5;
				if (v5 > d4[-2]) d4[-2] = v5;
				if (v5 > d0[-2]) d0[-2] = v5;
			}
			
			d0++, d1++, d2++, d3++, d4++;
			s++;
		}
	}
}



void GrainImage::buildContrastMask3(GrainImage *image)
{
	//	Todo
	//	This is a test method
	
	
	if (type != TYPE_GREY || !sameFormat(image))
		return;
	
	int32_t ot[8];
	int32_t n = getOffsets(-1, 1, -1, 1, true, 0, 0, -1, 8, ot);
	if (n != 8)
	{
		// Todo, error handling
		return;
	}

	
	for (int32_t yi = 1; yi < height - 1; yi++)
	{
		real32_t *s = image->getPtrAtPos(1, yi);
		real32_t *d = getPtrAtPos(1, yi);
		
		real32_t c, v, t;
		for (int32_t xi = 1; xi < width - 1; xi++)
		{
			c = *s;
			v = 0.0;
			for (int32_t i = 0; i < 8; i++)
			{
				t = fabsf(s[ot[i]] - c);
				if (t > v)
					v = t;
			}
			
			*d = v;
			
			s++; d++;
		}
	}
}



void GrainImage::buildContrastMask5(GrainImage *image)
{
	//	Todo
	//	This is a test method


	if (type != TYPE_GREY || !sameFormat(image))
		return;

	int32_t ot[24];
	int32_t n = getOffsets(-2, 2, -2, 2, true, 0, 0, -1, 24, ot);
	if (n != 24)
	{
		// Todo, error handling
		return;
	}
	

	for (int32_t yi = 2; yi < height - 2; yi++)
	{
		real32_t *s = image->getPtrAtPos(2, yi);
		real32_t *d = getPtrAtPos(2, yi);
		
		real32_t c, v, t;
		for (int32_t xi = 2; xi < width - 2; xi++)
		{
			c = *s;
			v = 0.0f;
			for (int32_t i = 0; i < 24; i++)
			{
				t = fabsf(s[ot[i]] - c);
				if (t > v)
					v = t;
			}
			
			*d = v;
			
			s++; d++;
		}
	}
}


#define _DENOISE2_POW_SAMPLES_COUNT 2048


static inline real32_t _denoise2weight(real32_t threshold, real32_t center, real32_t value);

static inline real32_t _denoise2weight(real32_t threshold, real32_t center, real32_t value)
{
	real32_t diff = fabsf(value - center);
	if (diff < threshold)
		return (threshold - diff) / threshold;

	return 0.0;
}


GrainImage *GrainImage::denoise(GrainImage *output, GrainImage *buffer, real32_t threshold, real32_t offset, real32_t slope, real32_t power, real32_t exponent)
{
	//	Todo
	//	Denoise is a test implementation
	
	if (type != TYPE_GREY)
		return nullptr;

	output = GrainImage::useBuffer(output, TYPE_GREY, width, height);
	if (output == nullptr || !output->usable())
		return nullptr;
	

	GrainImage *tempImage = GrainImage::useBuffer(buffer, TYPE_GREY, width, height);
	if (tempImage == nullptr)
		return nullptr;

	
	if (threshold < 0.001f)
	{
		output->copyData(this);	// Todo: Optimization possible, don´t copy if not needed 
		return output;
	}
	
	
	real32_t powSamples[_DENOISE2_POW_SAMPLES_COUNT];
	for (int32_t i = 0; i < _DENOISE2_POW_SAMPLES_COUNT; i++)
		powSamples[i] = powf((real32_t)i / (_DENOISE2_POW_SAMPLES_COUNT - 1), exponent);

	
	for (int32_t yi = 1; yi < height - 1; yi++)
	{
		real32_t *s0 = getPtrAtPos(1, yi - 1);
		real32_t *s1 = getPtrAtPos(1, yi);
		real32_t *s2 = getPtrAtPos(1, yi + 1);
		real32_t *d = output->getPtrAtPos(1, yi);

		for (int32_t xi = 1; xi < width - 1; xi++)
		{
			real32_t v = s1[0];
			real32_t n = 0.0f;

			n += _denoise2weight(threshold, v, s0[-1]);
			n += _denoise2weight(threshold, v, s0[0]);
			n += _denoise2weight(threshold, v, s0[1]);
			n += _denoise2weight(threshold, v, s1[-1]);
			n += _denoise2weight(threshold, v, s1[1]);
			n += _denoise2weight(threshold, v, s2[-1]);
			n += _denoise2weight(threshold, v, s2[0]);
			n += _denoise2weight(threshold, v, s2[1]);
			
			int32_t index = (int32_t)(n / 8 * _DENOISE2_POW_SAMPLES_COUNT);
			if (index < 0)
				index = 0;
			else if (index >= _DENOISE2_POW_SAMPLES_COUNT)
				index = _DENOISE2_POW_SAMPLES_COUNT - 1;
			*d = powSamples[index];
			
			d++; s0++; s1++; s2++;
		}
	}
	

/* Todo
	for (int yi = 1; yi < height - 1; yi++)
	{
		real32_t *s0 = getPtrAtPos(1, yi - 1);
		real32_t *s1 = getPtrAtPos(1, yi);
		real32_t *s2 = getPtrAtPos(1, yi + 1);
		real32_t *d = tempImage->getPtrAtPos(1, yi);
		
		for (int xi = 1; xi < width - 1; xi++)
		{
			real32_t v = s1[0];
			real32_t n = 0.0;
			
			real32_t th = threshold;
			if (fabs(s0[-1] - v) > th ||
				fabs(s0[0] - v) > th ||
				fabs(s0[1] - v) > th ||
				fabs(s1[-1] - v) > th ||
				fabs(s1[1] - v) > th ||
				fabs(s2[-1] - v) > th ||
				fabs(s2[0] - v) > th ||
				fabs(s2[1] - v) > th)
				*d = 0.0;
			
			d++; s0++; s1++; s2++;
		}
	}
*/
	output->applyCDL(0.0f, offset, power, slope);
	output->blur5(tempImage);


	for (int32_t yi = 1; yi < height - 1; yi++)
	{
		real32_t *s0 = getPtrAtPos(1, yi - 1);
		real32_t *s1 = getPtrAtPos(1, yi);
		real32_t *s2 = getPtrAtPos(1, yi + 1);
		real32_t *d = output->getPtrAtPos(1, yi);
		real32_t *m = tempImage->getPtrAtPos(1, yi);
		
		for (int32_t xi = 1; xi < width - 1; xi++)
		{
			real32_t mv = Grain::clampReal32(*m);
			real32_t v = s1[0];
			real32_t acc = v;
			int32_t n = 1;
			if (fabsf(s0[-1] - v) < threshold)	{ acc += s0[-1]; n++; }
			if (fabsf(s0[0] - v) < threshold)	{ acc += s0[0]; n++; }
			if (fabsf(s0[1] - v) < threshold)	{ acc += s0[1]; n++; }
			if (fabsf(s1[-1] - v) < threshold)	{ acc += s1[-1]; n++; }
			if (fabsf(s1[1] - v) < threshold)	{ acc += s1[1]; n++; }
			if (fabsf(s2[-1] - v) < threshold)	{ acc += s2[-1]; n++; }
			if (fabsf(s2[0] - v) < threshold)	{ acc += s2[0]; n++; }
			if (fabsf(s2[1] - v) < threshold)	{ acc += s2[1]; n++; }
			
			*d = mv * acc / n + (1.0f - mv) * v;
			d++; s0++; s1++; s2++, m++;
		}
	}
	

	if (tempImage != buffer)
		delete tempImage;

	return output;
}


GrainImage *GrainImage::edges(GrainImage *output)
{
	if (type != TYPE_GREY)
		return nullptr;
	

	output = GrainImage::useBuffer(output, TYPE_GREY, width, height);
	if (output == nullptr || !output->usable())
		return nullptr;
	

	for (int32_t yi = 1; yi < height - 1; yi++)
	{
		real32_t *s0 = getPtrAtPos(1, yi - 1);
		real32_t *s1 = getPtrAtPos(1, yi);
		real32_t *s2 = getPtrAtPos(1, yi + 1);
		real32_t *d = output->getPtrAtPos(1, yi);

		for (int32_t xi = 1; xi < width - 1; xi++)
		{
			*d = fabsf(s0[-1] - s2[1]) / 2.0f + fabsf(s0[1] - s2[-1]) / 2.0f + fabsf(s0[0] - s2[0]) + fabsf(s1[-1] - s1[2]);
			d++;
			s0++; s1++; s2++;
		}
	}

	return output;
}



bool GrainImage::blend(GrainImage *image, GrainImage *mask)
{
	if (image->type != type || image->width != width || image->height != height)
		return false;

	if (mask->type != TYPE_GREY)
		return false;


	if (type == TYPE_GREY)
	{
		real32_t *s = image->getPtr();
		real32_t *d = this->getPtr();
		real32_t *m = mask->getPtr();

		int32_t n = this->getPixelCount();
		while (n--)
		{
			float f = *m < 0.0f ? 0.0f : (*m > 1.0f ? 1.0f : *m);
			float fInv = 1.0f - f;

			*d = *d * fInv + *s * f;
			s++, d++, m++;
		}
	}
	else if (type == TYPE_RGB)
	{
		real32_t *s = image->getPtr();
		real32_t *d = this->getPtr();
		real32_t *m = mask->getPtr();

		int32_t n = this->getPixelCount();
		while (n--)
		{
			float fInv = *m < 0.0f ? 0.0f : (*m > 1.0f ? 1.0f : *m);
			float f = 1.0f - fInv;

			*d = *d * fInv + *s * f;
			d++; s++;
			*d = *d * fInv + *s * f;
			d++; s++;
			*d = *d * fInv + *s * f;
			d++; s++;
			m++;
		}
	}

	
	return true;
}



int32_t GrainImage::getOffsets(int32_t left, int32_t right, int32_t top, int32_t bottom, bool exclFlag, int32_t exclX, int32_t exclY, int32_t plane, int32_t size, int32_t *output)
{
	return GrainImage_getOffsets(width, height, depth, left, right, top, bottom, exclFlag, exclX, exclY, plane, size, output);
}



GLenum GrainImage::glGetFormat()
{
	switch (getDepth())
	{
		case 1: return GL_RED;
		case 2: return GL_RG;
		case 3: return GL_RGB;
		case 4: return GL_RGBA;
	}
	
	return 0;
}



GLenum GrainImage::glGetType() { return GL_FLOAT; }



void GrainImage::buildLUT3Slice(GrainLUT3 *lut, int32_t sliceIndex)
{
	int32_t resolution = lut->getResolution();
	sliceIndex = GRAIN_IN_RANGE(sliceIndex, 0, resolution - 1);

	GrainRGB color;
	
	for (int32_t ri = 0; ri < resolution; ri++)
	{
		for (int32_t gi = 0; gi < resolution; gi++)
		{
			lut->getColor(ri, gi, sliceIndex, &color);
			
			int32_t xStart = (int)((real32_t)width / resolution * ri);
			int32_t xEnd = ri == (resolution - 1) ? width - 1 : (int32_t)((real32_t)width / resolution * (ri + 1)) - 1;
			int32_t yStart = (int)((real32_t)height / resolution * gi);
			int32_t yEnd = gi == (resolution - 1) ? height - 1 : (int32_t)((real32_t)height / resolution * (gi + 1)) - 1;
			
			for (int32_t yi = yStart; yi <= yEnd; yi++)
			{
				GrainRGB *d = getRGBPtrAtPos(xStart, yi);
				for (int32_t xi = xStart; xi <= xEnd; xi++)
				{
					*d++ = color;
				}
			}
		}
	}
	
}





/*
 *	Helper functions
 *
 ********************************************************************************/


NSImage *Grain_NSImageFromBundle(NSBundle *bundle, const char *name)
{
	NSString *nsName = [[[NSString alloc] initWithUTF8String:name] autorelease];
	return [NSImage imageNamed:nsName];
}




int32_t GrainImage_getOffsets(int32_t width, int32_t height, int32_t depth,
							  int32_t left, int32_t right, int32_t top, int32_t bottom,
							  bool exclFlag, int32_t exclX, int32_t exclY, int32_t plane,
							  int32_t size, int32_t *output)
{
	plane = MIN(plane, depth - 1);
	
	for (int32_t i = 0; i < size; i++)
		output[i] = 0;
	
	int32_t n = 0;
	int32_t *o = output;
	for (int32_t yi = top; yi <= bottom; yi++)
	{
		for (int32_t xi = left; xi <= right; xi++)
		{
			if (exclFlag && (xi == exclX && yi == exclY))
				continue;
			if (n < size)
			{
				if (plane < 0)
					*o++ = (yi * width + xi);
				else
					*o++ = (yi * width + xi) * depth + plane;
			}
			n++;
		}
	}
	
	return n;
}


grain_err_t GrainImage_getCFAOffsets(int16_t cfaPattern, int32_t width, int32_t height, int32_t blockWidth, int32_t blockHeight,
									 int32_t *redLength, int32_t *greenLength, int32_t *blueLength,
									 int32_t **redOffsets, int32_t **greenOffsets, int32_t **blueOffsets)
{
	if (blockWidth < 2 || blockHeight < 2)	// No pixels
		return Grain::ERR_SPECIFIC;

	if (blockWidth % 2 || blockHeight % 2)	// Must be multiple of 2
		return Grain::ERR_SPECIFIC;
	
	if (redLength == nullptr || greenLength == nullptr || blueLength == nullptr ||
		redOffsets == nullptr || greenOffsets == nullptr || blueOffsets == nullptr)
		return Grain::ERR_SPECIFIC;

	int32_t pixelCount = blockWidth * blockHeight;

	*redLength   = pixelCount / 4;
	*greenLength = pixelCount / 2;
	*blueLength  = pixelCount / 4;
	
	*redOffsets   = (int32_t *)malloc((size_t)*redLength * sizeof(int32_t));
	*greenOffsets = (int32_t *)malloc((size_t)*greenLength * sizeof(int32_t));
	*blueOffsets  = (int32_t *)malloc((size_t)*blueLength * sizeof(int32_t));

	if (*redOffsets == nullptr || *greenOffsets == nullptr || *blueOffsets == nullptr)
		return Grain::ERR_MEM_CANT_ALLOCATE;
	

	GrainCFAPixelLoop loop;
	loop.set(cfaPattern, Grain::CFA_PIXEL_ALL, width, height, 0, 0);

	int32_t ri = 0;
	int32_t gi = 0;
	int32_t bi = 0;
	int32_t blockY = 0;
	GRAIN_CFA_PIXEL_LOOP_Y
	{
		loop.startRow(yi);
		
		int32_t blockX = 0;
		GRAIN_CFA_PIXEL_LOOP_X
		{
			int32_t offset = blockX + blockY * width;
			int16_t pixelType = loop.getPixelType(xi, yi);

			switch (pixelType)
			{
				case Grain::CFA_R:
					(*redOffsets)[ri] = offset; ri++; break;
				case Grain::CFA_G_R:
				case Grain::CFA_G_B:
					(*greenOffsets)[gi] = offset; gi++; break;
				case Grain::CFA_B:
					(*blueOffsets)[bi] = offset; bi++; break;
			}
			
			blockX++;
			if (blockX >= blockWidth)
				break;
		}
		blockY++;
		if (blockY >= blockHeight)
			break;
	}
	

	return Grain::SUCCESS;
}




// TODO: nlMeansInterpolation is a Test implementation



#define dTiny 1e-10
#define fTiny 0.00000001f
#define fLarge 100000000.0f


using namespace std;





///// LUT tables
#define LUTMAX 30.0f
#define LUTMAXM1 29.0f
#define LUTPRECISION 1000.0f

void  wxFillExpLut(float *lut,int size);        // Fill exp(-x) lut
float wxSLUT(float dif,float *lut);                     // look at LUT
void fpClear(float *fpI,float fValue, int iLength);
float fiL2FloatDist ( float * u0, float *u1, int i0, int j0,int i1,int j1,int radius, int width0, int width1);
float fiL2FloatDist (float **u0, float **u1,int i0,int j0,int i1,int j1,int radius,int channels, int width0, int width1);
void fiAddNoise(float *u, float *v, float std, long int randinit, int size);


void fpClear(float *fpI,float fValue, int iLength)
{
    for (int ii=0; ii < iLength; ii++) fpI[ii] = fValue;
}


// LUT tables
void  wxFillExpLut(float *lut, int size) {
    for (int i=0; i< size; i++)   lut[i]=   expf( - (float) i / LUTPRECISION);
}


float wxSLUT(float dif, float *lut) {
	
    if (dif >= (float) LUTMAXM1) return 0.0;
	
    int  x= (int) floor( (double) dif * (float) LUTPRECISION);
	
    float y1=lut[x];
    float y2=lut[x+1];
	
    return y1 + (y2-y1)*(dif*LUTPRECISION -  x);
}


float fiL2FloatDist(float *u0,float *u1,int i0,int j0,int i1,int j1,int radius,int width0, int width1) {
	
    float dist=0.0;
    for (int s=-radius; s<= radius; s++) {
		
        int l = (j0+s)*width0 + (i0-radius);
        float *ptr0 = &u0[l];
		
        l = (j1+s)*width1 + (i1-radius);
        float *ptr1 = &u1[l];
		
        for (int r=-radius; r<=radius; r++,ptr0++,ptr1++) {
            float dif = (*ptr0 - *ptr1);
            dist += (dif*dif);
        }
		
    }
	
    return dist;
}




float fiL2FloatDist(float **u0,float **u1,int i0,int j0,int i1,int j1,int radius,int channels, int width0, int width1) {
	
    float dif = 0.0f;
	
	
    for (int ii=0; ii < channels; ii++) {
		
        dif += fiL2FloatDist(u0[ii],u1[ii],i0,j0,i1,j1,radius,width0, width1);
		
    }
	
	
    return dif;
}




void fiAddNoise(float *u, float *v, float std, long int randinit, int size)
{
/*
    //srand48( (long int) time (nullptr) + (long int) getpid()  + (long int) randinit);
    mt_init_genrand((unsigned long int) time (nullptr) + (unsigned long int) getpid()  + (unsigned long int) randinit);
	
    for (int i=0; i< size; i++) {
		
        //double a = drand48();
        //double b = drand48();
        double a=mt_genrand_res53();
        double b=mt_genrand_res53();
        double z = (double)(std)*sqrt(-2.0*log(a))*cos(2.0*M_PI*b);
		
        v[i] =  u[i] + (float) z;
		
    }
*/
}




void GrainImage::nlMeansInterpolation(
	int32_t iDWin,			// Half size of patch
	int32_t iDBloc,			// Half size of research window
	real32_t fSigma,		// Noise parameter
	real32_t fFiltPar,		// Filtering parameter
	GrainImage *denoisedImage)
{
	if (denoisedImage == nullptr)
		return;
	if (!sameFormat(denoisedImage))
		return;
	
	int32_t iChannels = 1;
	real32_t *fpI = getPtr();
	real32_t *fpO = denoisedImage->getPtr();

	
    // length of each channel
    int32_t iwxh = width * height;

    //  length of comparison window
    int32_t ihwl = (2 * iDWin + 1);
    int32_t iwl = (2 * iDWin + 1) * (2 * iDWin + 1);
    int32_t icwl = iChannels * iwl;
	
	
	
    // filtering parameter
    real32_t fSigma2 = fSigma * fSigma;
    real32_t fH = fFiltPar * fSigma;
    real32_t fH2 = fH * fH;
	
    // multiply by size of patch, since distances are not normalized
    fH2 *= (real32_t)icwl;
	
	
	
    // tabulate exp(-x), faster than using directly function expf
    int32_t iLutLength = (int32_t)rintf((real32_t)LUTMAX * (real32_t)LUTPRECISION);
    real32_t *fpLut = new float[iLutLength];
    wxFillExpLut(fpLut, iLutLength);

    
	// auxiliary variable
    // number of denoised values per pixel
    real32_t *fpCount = new real32_t[iwxh];
    fpClear(fpCount, 0.0f, iwxh);

    
	
	// clear output
	denoisedImage->clear();
	
	
	
    // PROCESS STARTS
    // for each pixel (x,y)
#pragma omp parallel shared(fpI, fpO)
    {
		
		
#pragma omp for schedule(dynamic) nowait
		
        for (int32_t y = 0; y < height ; y++)
		{
            // auxiliary variable
            // denoised patch centered at a certain pixel
            real32_t *fpODenoised = new real32_t[iwl];

			
			for (int32_t x = 0 ; x < width;  x++)
			{
                // reduce the size of the comparison window if we are near the boundary
                int32_t iDWin0 = MIN(iDWin, MIN(width - 1 - x, MIN(height - 1 - y, MIN(x, y))));
				
				
                // research zone depending on the boundary and the size of the window
                int32_t imin = MAX(x - iDBloc, iDWin0);
                int32_t jmin = MAX(y - iDBloc, iDWin0);
				
                int32_t imax = MIN(x + iDBloc, width - 1 - iDWin0);
                int32_t jmax = MIN(y + iDBloc, height -1 - iDWin0);
				

                //  clear current denoised patch
				fpClear(fpODenoised, 0.0f, iwl);
				
                // maximum of weights. Used for reference patch
                real32_t fMaxWeight = 0.0f;
				
				
                // sum of weights
                real32_t fTotalWeight = 0.0f;
				
				
                for (int32_t j = jmin; j <= jmax; j++)
                    for (int32_t i = imin ; i <= imax; i++)
                        if (i != x || j !=y )
						{
                            real32_t fDif = fiL2FloatDist(fpI, fpI, x, y, i, j, iDWin0, width, width);
							
                            // dif^2 - 2 * fSigma^2 * N      dif is not normalized
                            fDif = MAX(fDif - 2.0f * (real32_t) icwl *  fSigma2, 0.0f);
                            fDif = fDif / fH2;
							
                            real32_t fWeight = wxSLUT(fDif,fpLut);
							
                            if (fWeight > fMaxWeight)
								fMaxWeight = fWeight;
							
                            fTotalWeight += fWeight;
							
							
                            for (int32_t is = -iDWin0; is <= iDWin0; is++)
							{
                                int32_t aiindex = (iDWin+is) * ihwl + iDWin;
                                int32_t ail = (j+is) * width + i;
								
                                for (int32_t ir = -iDWin0; ir <= iDWin0; ir++)
								{
                                    int32_t iindex = aiindex + ir;
                                    int32_t il= ail +ir;

									fpODenoised[iindex] += fWeight * fpI[il];
                                }
                            }
                        }
				
				
				
				
                // current patch with fMaxWeight
                for (int32_t is = -iDWin0; is <= iDWin0; is++)
				{
                    int32_t aiindex = (iDWin + is) * ihwl + iDWin;
                    int32_t ail = (y + is) * width + x;
					
                    for (int32_t ir = -iDWin0; ir <= iDWin0; ir++)
					{
                        int32_t iindex = aiindex + ir;
                        int32_t il = ail + ir;
						
						fpODenoised[iindex] += fMaxWeight * fpI[il];
                    }
                }

                fTotalWeight += fMaxWeight;

                
				// normalize average value when fTotalweight is not near zero
                if (fTotalWeight > fTiny)
				{
                    for (int32_t is = -iDWin0; is <= iDWin0; is++)
					{
                        int32_t aiindex = (iDWin + is) * ihwl + iDWin;
                        int32_t ail = (y + is) * width + x;
						
                        for (int32_t ir = -iDWin0; ir <= iDWin0; ir++)
						{
                            int32_t iindex = aiindex + ir;
                            int32_t il = ail + ir;
							
                            fpCount[il]++;
							
							fpO[il] += fpODenoised[iindex] / fTotalWeight;
                        }
                    }
                }
            }
			
			delete[] fpODenoised;
        }
    }

	
	
    for (int ii = 0; ii < iwxh; ii++)
        if (fpCount[ii] > 0.0)
		{
			fpO[ii] /= fpCount[ii];
        }
		else
		{
			fpO[ii] = fpI[ii];
        }
	
	
    // delete memory
    delete[] fpLut;
    delete[] fpCount;
}
