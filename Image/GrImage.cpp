//
//  GrImage.cpp
//  GrLib
//
//  Created by Roald Christesen on 11.11.15.
//

#include "Gr.h"
#include "GrMath.h"
#include "GrImage.h"
#include "GrRect.h"
#include "GrGraphicContext.h"
#include "GrGradient.h"
#include "GrRGBLUT1.h"
#include "GrApp.h"
#include "GrArray.h"
#include "GrTiffFile.h"

#include <stdlib.h>
#include <math.h>
#include <iostream>
#include <queue>

#import <OpenGL/gl3.h>
#import <Cocoa/Cocoa.h>
#import <Accelerate/Accelerate.h>



/*
 *	GrImageAccess
 *
 ********************************************************************************/


GrImageAccess::GrImageAccess(GrImage *image, r32_t *transferPtr) {
	
	undefine();

	if (image && image->isUsable()) {
	
		mImage = image;
		mColorModel = image->mColorModel;
		mDataType = image->mDataType;
        mComponentCount = image->componentCount();
		mPlaneCount = image->planeCount();

		mWidth = image->mWidth;
		mHeight = image->mHeight;
		
		_mPixelDataPtr = image->pixelDataPtr();
		_mCurrPtr = image->pixelDataPtr();
		_mPixelDataStep = image->pixelDataStep();
		_mRowDataStep = image->rowDataStep();
		_mPlaneDataStep = _mRowDataStep * mHeight;
		
		_mCompStep1 = image->mInterleaved ? 1 : image->_mPixelCount;
		_mCompStep2 = _mCompStep1 * 2;
		_mCompStep3 = _mCompStep1 * 3;

		setRegion(0, 0, mWidth, mHeight);

        setTransferPtr_r32(transferPtr ? transferPtr : _mComponentValues_r32);

		mUsable = true;
	}
}



GrImageAccess::GrImageAccess(NSBitmapImageRep *bitmapRep) {

	undefine();

	mWidth = (u32_t)[bitmapRep pixelsWide];
	mHeight = (u32_t)[bitmapRep pixelsHigh];
	
	if (mWidth < 1 || mHeight < 1)
		return;
	
	NSColorSpace *sColorSpace = [bitmapRep colorSpace];
	if (sColorSpace == nil)
		return;

	NSInteger sBitsPerPixel = [bitmapRep bitsPerPixel];
	NSInteger sBitsPerSample = [bitmapRep bitsPerSample];
	NSInteger sNumberOfPlanes = [bitmapRep numberOfPlanes];
//	NSInteger sSamplesPerPixel = [bitmapRep samplesPerPixel];	// Unused
	NSBitmapFormat sBitmapFormat = [bitmapRep bitmapFormat];
	BOOL sHasAlpha = [bitmapRep hasAlpha];
	NSInteger sBytesPerRow = [bitmapRep bytesPerRow];

	NSColorSpaceModel sColorSpaceModel = [sColorSpace colorSpaceModel];
	
	bool sInterleaved = sNumberOfPlanes == 1;
	
	switch (sColorSpaceModel) {
		case NSColorSpaceModelGray:
			mColorModel = sHasAlpha ? GrColorModel::LuminaAlpha : GrColorModel::Lumina;
            mComponentCount = sHasAlpha ? 2 : 1;
			break;
			
		case NSColorSpaceModelRGB:
			mColorModel = sHasAlpha ? GrColorModel::RGBA : GrColorModel::RGB;
            mComponentCount = sHasAlpha ? 4 : 3;
			break;
			
		case NSColorSpaceModelCMYK:
			mColorModel = GrColorModel::CMYK;
            mComponentCount = 4;
			if (sHasAlpha)
				return;
			break;
			
		case NSColorSpaceModelLAB:
			mColorModel = GrColorModel::L_a_b;
            mComponentCount = 3;
			if (sHasAlpha)
				return;
			break;
			
		default:
			return;
	}
	
	
	switch (sBitsPerSample) {
		case 8:
			mDataType = GrDataType::UInt8;
			break;
			
		case 16:
			mDataType = GrDataType::UInt16;
			break;
			
		case 32:
			if (sBitmapFormat & NSBitmapFormatFloatingPointSamples)
				mDataType = GrDataType::Real32;
			else
				return;
			break;
			
		default:
			return;
	}

	
	mPlaneCount = sNumberOfPlanes;

	_mPixelDataPtr = (u8_t *)[bitmapRep bitmapData];
	_mPixelDataStep = (u32_t)sBitsPerPixel / 8;
	_mRowDataStep = sBytesPerRow > 0 ? (u32_t)sBytesPerRow : _mPixelDataStep * mWidth;
	_mPlaneDataStep = _mRowDataStep * mHeight;

	_mCompStep1 = sInterleaved ? 1 : _mPlaneDataStep / _mPixelDataStep;
	_mCompStep2 = _mCompStep1 * 2;
	_mCompStep3 = _mCompStep1 * 3;
	
	setRegion(0, 0, mWidth, mHeight);
	setTransferPtr_r32(_mComponentValues_r32);

	mUsable = true;
}



void GrImageAccess::undefine() {

	mUsable = false;
	mImage = nullptr;
	
	_mTransferReadFunction = &GrImageAccess::_transfer_dummy;
	_mTransferWriteFunction = &GrImageAccess::_transfer_dummy;

	mX = mY = mWidth = mHeight = 0;
}



bool GrImageAccess::setPos(u32_t x, u32_t y) {

	mX = GR_IN_RANGE(x, mRegionX1, mRegionX2);
	mY = GR_IN_RANGE(y, mRegionY1, mRegionY2);

	_mXLoopStart = true;
	_mYLoopStart = true;
	
	_updatePtr();
	
	return true;
}



void GrImageAccess::resetRegion() {
	
	setRegion(0, 0, mWidth, mHeight);
}



void GrImageAccess::setRegion(i32_t x, i32_t y, u32_t width, u32_t height) {
	
	mRegionX1 = Gr::clampInt32(x, 0, mWidth - 1);
	mRegionY1 = Gr::clampInt32(y, 0, mHeight - 1);
	mRegionX2 = Gr::clampInt32(x + width - 1, mRegionX1, mWidth - 1);
	mRegionY2 = Gr::clampInt32(y + height - 1, mRegionY1, mHeight - 1);
	
	mRegionWidth = mRegionX2 - mRegionX1 + 1;
	mRegionHeight = mRegionY2 - mRegionY1 + 1;
		
	setPos(mRegionX1, mRegionY1);
}



bool GrImageAccess::stepX() {

	if (mX >= mRegionX2) {
		mX = mRegionX1;
		_mXLoopStart = true;
		_updatePtr();
		return false;
	}

	if (_mXLoopStart)
		_mXLoopStart = false;
	else {
		mX++;
		_mCurrPtr += _mPixelDataStep;
	}
    
	return true;
}



bool GrImageAccess::stepY() {

	if (mY >= mRegionY2) {
		mY = mRegionY1;
		_mYLoopStart = true;
		_updatePtr();
		return false;
	}

	if (_mYLoopStart) {
		_mYLoopStart = false;
	}
	else {
		mY++;
		_mCurrPtr += _mRowDataStep;
	}
    
	return true;
}



void GrImageAccess::setTransferPtr_u8(u8_t *ptr) {
	
	_mValuePtr_u8 = ptr;
	
	_mTransferReadFunction = &GrImageAccess::_transfer_dummy;
	_mTransferWriteFunction = &GrImageAccess::_transfer_dummy;
	
	switch (mColorModel) {
			
		case GrColorModel::Lumina:
			
			switch (mDataType) {
				case GrDataType::UInt8:
					_mTransferReadFunction = &GrImageAccess::_transfer_r1_u8_to_u8;
					_mTransferWriteFunction = &GrImageAccess::_transfer_w1_u8_to_u8;
					break;

				case GrDataType::UInt16:
					_mTransferReadFunction = &GrImageAccess::_transfer_r1_u16_to_u8;
					_mTransferWriteFunction = &GrImageAccess::_transfer_w1_u8_to_u16;
					break;
				
				case GrDataType::Real32:
					_mTransferReadFunction = &GrImageAccess::_transfer_r1_r32_to_u8;
					_mTransferWriteFunction = &GrImageAccess::_transfer_w1_u8_to_r32;
					break;
				
				default:
					break;
			}
			
			break;

		case GrColorModel::LuminaAlpha:

            switch (mDataType) {
                case GrDataType::UInt8:
                    _mTransferReadFunction = &GrImageAccess::_transfer_r2_u8_to_u8;
                    _mTransferWriteFunction = &GrImageAccess::_transfer_w2_u8_to_u8;
                    break;

                case GrDataType::UInt16:
                    _mTransferReadFunction = &GrImageAccess::_transfer_r2_u16_to_u8;
                    _mTransferWriteFunction = &GrImageAccess::_transfer_w2_u8_to_u16;
                    break;
                
                case GrDataType::Real32:
                    _mTransferReadFunction = &GrImageAccess::_transfer_r2_r32_to_u8;
                    _mTransferWriteFunction = &GrImageAccess::_transfer_w2_u8_to_r32;
                    break;
                
                default:
                    break;
            }

            break;

			
		case GrColorModel::RGB:
		case GrColorModel::HSV:
		case GrColorModel::XYZ:
		case GrColorModel::YUV:
		case GrColorModel::L_a_b:
			
			switch (mDataType) {
				case GrDataType::UInt8:
					_mTransferReadFunction = &GrImageAccess::_transfer_r3_u8_to_u8;
					_mTransferWriteFunction = &GrImageAccess::_transfer_w3_u8_to_u8;
					break;
				case GrDataType::UInt16:
					_mTransferReadFunction = &GrImageAccess::_transfer_r3_u16_to_u8;
					_mTransferWriteFunction = &GrImageAccess::_transfer_w3_u8_to_u16;
					break;
				case GrDataType::Real32:
					_mTransferReadFunction = &GrImageAccess::_transfer_r3_r32_to_u8;
					_mTransferWriteFunction = &GrImageAccess::_transfer_w3_u8_to_r32;
					break;
				default: break;
			}
			
			break;
			
		case GrColorModel::CMYK:
		case GrColorModel::RGBA:
			
			switch (mDataType) {
				case GrDataType::UInt8:
					_mTransferReadFunction = &GrImageAccess::_transfer_r4_u8_to_u8;
					_mTransferWriteFunction = &GrImageAccess::_transfer_w4_u8_to_u8;
					break;
				case GrDataType::UInt16:
					_mTransferReadFunction = &GrImageAccess::_transfer_r4_u16_to_u8;
					_mTransferWriteFunction = &GrImageAccess::_transfer_w4_u8_to_u16;
					break;
				case GrDataType::Real32:
					_mTransferReadFunction = &GrImageAccess::_transfer_r4_r32_to_u8;
					_mTransferWriteFunction = &GrImageAccess::_transfer_w4_u8_to_r32;
					break;
				default: break;
			}
			
			break;
			
		case GrColorModel::Bayer:
			// TODO:
			break;
			
		default:
			break;
	}
}



void GrImageAccess::setTransferPtr_r32(r32_t *ptr) {

	_mValuePtr_r32 = ptr;

	_mTransferReadFunction = &GrImageAccess::_transfer_dummy;
	_mTransferWriteFunction = &GrImageAccess::_transfer_dummy;

	switch (mColorModel) {

		case GrColorModel::Lumina:
			
			switch (mDataType) {
				case GrDataType::UInt8:
					_mTransferReadFunction = &GrImageAccess::_transfer_r1_u8_to_r32;
					_mTransferWriteFunction = &GrImageAccess::_transfer_w1_r32_to_u8;
					break;
				
				case GrDataType::UInt16:
					_mTransferReadFunction = &GrImageAccess::_transfer_r1_u16_to_r32;
					_mTransferWriteFunction = &GrImageAccess::_transfer_w1_r32_to_u16;
					break;
				
				case GrDataType::Real32:
					_mTransferReadFunction = &GrImageAccess::_transfer_r1_r32_to_r32;
					_mTransferWriteFunction = &GrImageAccess::_transfer_w1_r32_to_r32;
					break;
				
				default:
					break;
			}
			
			break;

		case GrColorModel::LuminaAlpha:

            switch (mDataType) {
                case GrDataType::UInt8:
                    _mTransferReadFunction = &GrImageAccess::_transfer_r2_u8_to_r32;
                    _mTransferWriteFunction = &GrImageAccess::_transfer_w2_r32_to_u8;
                    break;
                
                case GrDataType::UInt16:
                    _mTransferReadFunction = &GrImageAccess::_transfer_r2_u16_to_r32;
                    _mTransferWriteFunction = &GrImageAccess::_transfer_w2_r32_to_u16;
                    break;
                
                case GrDataType::Real32:
                    _mTransferReadFunction = &GrImageAccess::_transfer_r2_r32_to_r32;
                    _mTransferWriteFunction = &GrImageAccess::_transfer_w2_r32_to_r32;
                    break;
                
                default:
                    break;
            }
            
            break;

		case GrColorModel::RGB:
		case GrColorModel::HSV:
		case GrColorModel::XYZ:
		case GrColorModel::YUV:
		case GrColorModel::L_a_b:

			switch (mDataType) {
				case GrDataType::UInt8:
					_mTransferReadFunction = &GrImageAccess::_transfer_r3_u8_to_r32;
					_mTransferWriteFunction = &GrImageAccess::_transfer_w3_r32_to_u8;
					break;
				
				case GrDataType::UInt16:
					_mTransferReadFunction = &GrImageAccess::_transfer_r3_u16_to_r32;
					_mTransferWriteFunction = &GrImageAccess::_transfer_w3_r32_to_u16;
					break;
				
				case GrDataType::Real32:
					_mTransferReadFunction = &GrImageAccess::_transfer_r3_r32_to_r32;
					_mTransferWriteFunction = &GrImageAccess::_transfer_w3_r32_to_r32;
					break;
				
				default:
					break;
			}

			break;
			
		case GrColorModel::CMYK:
		case GrColorModel::RGBA:

			switch (mDataType) {
				case GrDataType::UInt8:
					_mTransferReadFunction = &GrImageAccess::_transfer_r4_u8_to_r32;
					_mTransferWriteFunction = &GrImageAccess::_transfer_w4_r32_to_u8;
					break;
				
				case GrDataType::UInt16:
					_mTransferReadFunction = &GrImageAccess::_transfer_r4_u16_to_r32;
					_mTransferWriteFunction = &GrImageAccess::_transfer_w4_r32_to_u16;
					break;

				case GrDataType::Real32:
					_mTransferReadFunction = &GrImageAccess::_transfer_r4_r32_to_r32;
					_mTransferWriteFunction = &GrImageAccess::_transfer_w4_r32_to_r32;
					break;

				default:
					break;
			}
			
			break;

		case GrColorModel::Bayer:
			// TODO:
			break;
			
		default:
			break;
	}
}



u8_t *GrImageAccess::ptrAt(i32_t x, i32_t y) {
	
    if (x < 0 || x >= mWidth || y < 0 || y >= mHeight) {
        return nullptr;
    }
    else {
        return &_mPixelDataPtr[x * _mPixelDataStep + y * _mRowDataStep];
    }
}



u8_t *GrImageAccess::ptrAt(i32_t x, i32_t y, i16_t planeIndex) {
	
    if (x < 0 || x >= mWidth || y < 0 || y >= mHeight || planeIndex < 0 || planeIndex >= mPlaneCount) {
        return nullptr;
    }
    else {
        return &_mPixelDataPtr[x * _mPixelDataStep + y * _mRowDataStep + (u32_t)planeIndex * _mPlaneDataStep];
    }
}



void GrImageAccess::read() {
	
	(this->*_mTransferReadFunction)();
}



void GrImageAccess::write() {

	(this->*_mTransferWriteFunction)();
}



void GrImageAccess::readInterpolated(GrVec2d pos) {

    auto savedPtr = _mCurrPtr;
    auto vp = _mValuePtr_r32;

    i32_t x0 = (i32_t)pos.mX;
    i32_t y0 = (i32_t)pos.mY;
    
    r32_t xf1 = pos.mX - x0;
    r32_t xf0 = 1.0f - xf1;
    r32_t yf1 = pos.mY - y0;
    r32_t yf0 = 1.0f - yf1;

    r32_t cooef[2][2] = {
        { xf0 * yf0, xf1 * yf0 },
        { xf0 * yf1, xf1 * yf1 }
    };
    
    
    r32_t sum[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    for (i32_t yi = 0; yi < 2; yi++) {
        for (i32_t xi = 0; xi < 2; xi++) {
            if ((_mCurrPtr = ptrAt(x0 + xi, y0 + yi))) {
                read();
                auto c = cooef[yi][xi];
                for (i32_t i = 0; i < mComponentCount; i++)
                    sum[i] += vp[i] * c;
            }
        }
    }

    for (i32_t i = 0; i < mComponentCount; i++)
        vp[i] = sum[i];

    _mCurrPtr = savedPtr;
}



void GrImageAccess::setRGB(const GrVec2d &pos, const GrRGB &rgbColor, r32_t alpha) noexcept {

	bool xNeg = pos.mX < 0;
	bool yNeg = pos.mY < 0;
		
	i32_t x0 = (i32_t)pos.mX; if (xNeg) x0 -= 1;
	i32_t x1 = x0 + 1;
	i32_t y0 = (i32_t)pos.mY; if (yNeg) y0 -= 1;
	i32_t y1 = y0 + 1;

	if (x0 >= mWidth || x1 < 0 || y0 >= mHeight || y1 < 0)
		return;

	r32_t xf1 = pos.mX - x0;
	r32_t xf0 = 1.0f - xf1;
	r32_t yf1 = pos.mY - y0;
	r32_t yf0 = 1.0f - yf1;

	GrRGB *d = (GrRGB *)_mValuePtr_r32;
		
	auto savedPtr = _mCurrPtr;

	_mCurrPtr = ptrAt(x0, y0);
	if (_mCurrPtr) {
		read();
		d->setBlend(rgbColor, xf0 * yf0 * alpha);
		write();
	}
		
	_mCurrPtr = ptrAt(x1, y0);
	if (_mCurrPtr) {
		read();
		d->setBlend(rgbColor, xf1 * yf0 * alpha);
		write();
	}
		
	_mCurrPtr = ptrAt(x0, y1);
	if (_mCurrPtr) {
		read();
		d->setBlend(rgbColor, xf0 * yf1 * alpha);
		write();
	}
		
	_mCurrPtr = ptrAt(x1, y1);
	if (_mCurrPtr) {
		read();
		d->setBlend(rgbColor, xf1 * yf1 * alpha);
		write();
	}

	_mCurrPtr = savedPtr;
}



void GrImageAccess::_updatePtr() {
	_mCurrPtr = &_mPixelDataPtr[mX * _mPixelDataStep + mY * _mRowDataStep];
}




void GrImageAccess::_transfer_dummy() {
}



// Transfer read u8_t

void GrImageAccess::_transfer_r1_u8_to_u8() {
	*_mValuePtr_u8 = *((u8_t *)_mCurrPtr);
}



void GrImageAccess::_transfer_r1_u16_to_u8() {
	*_mValuePtr_u8 = (u8_t)(*((u16_t *)_mCurrPtr) >> 8);
}



void GrImageAccess::_transfer_r1_r32_to_u8() {
	*_mValuePtr_u8 = (u8_t)(*((r32_t *)_mCurrPtr) * UINT8_MAX);
}



void GrImageAccess::_transfer_r2_u8_to_u8() {

    u8_t *s = (u8_t *)_mCurrPtr;
    u8_t *d = _mValuePtr_u8;
    
    *d++ = *s;
    *d = s[_mCompStep1];
}



void GrImageAccess::_transfer_r2_u16_to_u8() {
    
    u16_t *s = (u16_t *)_mCurrPtr;
    u8_t *d = _mValuePtr_u8;
    
    *d++ = (u8_t)(*s >> 8);
    *d = (u8_t)(s[_mCompStep1] >> 8);
}



void GrImageAccess::_transfer_r2_r32_to_u8() {
    
    r32_t *s = (r32_t *)_mCurrPtr;
    u8_t *d = _mValuePtr_u8;
    
    *d++ = (u8_t)(*s * UINT8_MAX);
    *d = (u8_t)(s[_mCompStep1] * UINT8_MAX);
}



void GrImageAccess::_transfer_r3_u8_to_u8() {

	u8_t *s = (u8_t *)_mCurrPtr;
	u8_t *d = _mValuePtr_u8;
	
	*d++ = *s;
	*d++ = s[_mCompStep1];
	*d = s[_mCompStep2];
}



void GrImageAccess::_transfer_r3_u16_to_u8() {
	
	u16_t *s = (u16_t *)_mCurrPtr;
	u8_t *d = _mValuePtr_u8;
	
	*d++ = (u8_t)(*s >> 8);
	*d++ = (u8_t)(s[_mCompStep1] >> 8);
	*d = (u8_t)(s[_mCompStep2] >> 8);
}



void GrImageAccess::_transfer_r3_r32_to_u8() {
	
	r32_t *s = (r32_t *)_mCurrPtr;
	u8_t *d = _mValuePtr_u8;
	
	*d++ = (u8_t)(*s * UINT8_MAX);
	*d++ = (u8_t)(s[_mCompStep1] * UINT8_MAX);
	*d = (u8_t)(s[_mCompStep2] * UINT8_MAX);
}



void GrImageAccess::_transfer_r4_u8_to_u8() {
	
	u8_t *s = (u8_t *)_mCurrPtr;
	u8_t *d = _mValuePtr_u8;
	
	*d++ = *s;
	*d++ = s[_mCompStep1];
	*d = s[_mCompStep2];
}



void GrImageAccess::_transfer_r4_u16_to_u8() {
	
	u16_t *s = (u16_t *)_mCurrPtr;
	u8_t *d = _mValuePtr_u8;
	
	*d++ = (u8_t)(*s >> 8);
	*d++ = (u8_t)(s[_mCompStep1] >> 8);
	*d = (u8_t)(s[_mCompStep2] >> 8);
}



void GrImageAccess::_transfer_r4_r32_to_u8() {
	
	r32_t *s = (r32_t *)_mCurrPtr;
	u8_t *d = _mValuePtr_u8;
	
	*d++ = (u8_t)(*s * UINT8_MAX);
	*d++ = (u8_t)(s[_mCompStep1] * UINT8_MAX);
	*d = (u8_t)(s[_mCompStep2] * UINT8_MAX);
}




// Transfer read r32_t

void GrImageAccess::_transfer_r1_u8_to_r32() {

    *_mValuePtr_r32 = ((r32_t)*((u8_t *)_mCurrPtr)) / UINT8_MAX;
}



void GrImageAccess::_transfer_r1_u16_to_r32() {
	
    *_mValuePtr_r32 = ((r32_t)*((u16_t *)_mCurrPtr)) / UINT16_MAX;
}



void GrImageAccess::_transfer_r1_r32_to_r32() {
	
    *_mValuePtr_r32 = *((r32_t *)_mCurrPtr);
}



void GrImageAccess::_transfer_r2_u8_to_r32() {
    
    u8_t *s = (u8_t *)_mCurrPtr;
    r32_t *d = _mValuePtr_r32;
    *d++ = (r32_t)*s / UINT8_MAX;
    *d = (r32_t)s[_mCompStep1] / UINT8_MAX;
}



void GrImageAccess::_transfer_r2_u16_to_r32() {
    
    u16_t *s = (u16_t *)_mCurrPtr;
    r32_t *d = _mValuePtr_r32;
    *d++ = (r32_t)*s / UINT16_MAX;
    *d = (r32_t)s[_mCompStep1] / UINT16_MAX;
}



void GrImageAccess::_transfer_r2_r32_to_r32() {
    
    r32_t *s = (r32_t *)_mCurrPtr;
    r32_t *d = _mValuePtr_r32;
    *d++ = *s;
    *d = s[_mCompStep1];
}



void GrImageAccess::_transfer_r3_u8_to_r32() {
	
	u8_t *s = (u8_t *)_mCurrPtr;
	r32_t *d = _mValuePtr_r32;
	*d++ = (r32_t)*s / UINT8_MAX;
	*d++ = (r32_t)s[_mCompStep1] / UINT8_MAX;
	*d = (r32_t)s[_mCompStep2] / UINT8_MAX;
}



void GrImageAccess::_transfer_r3_u16_to_r32() {
	
	u16_t *s = (u16_t *)_mCurrPtr;
	r32_t *d = _mValuePtr_r32;
	*d++ = (r32_t)*s / UINT16_MAX;
	*d++ = (r32_t)s[_mCompStep1] / UINT16_MAX;
	*d = (r32_t)s[_mCompStep2] / UINT16_MAX;
}



void GrImageAccess::_transfer_r3_r32_to_r32() {
	
	r32_t *s = (r32_t *)_mCurrPtr;
	r32_t *d = _mValuePtr_r32;
	*d++ = *s;
	*d++ = s[_mCompStep1];
	*d = s[_mCompStep2];
}



void GrImageAccess::_transfer_r4_u8_to_r32() {
	
	u8_t *s = (u8_t *)_mCurrPtr;
	r32_t *d = _mValuePtr_r32;
	*d++ = (r32_t)*s / UINT8_MAX;
	*d++ = (r32_t)s[_mCompStep1] / UINT8_MAX;
	*d++ = (r32_t)s[_mCompStep2] / UINT8_MAX;
	*d = (r32_t)s[_mCompStep3] / UINT8_MAX;
}



void GrImageAccess::_transfer_r4_u16_to_r32() {
	
	u16_t *s = (u16_t *)_mCurrPtr;
	r32_t *d = _mValuePtr_r32;
	*d++ = (r32_t)*s / UINT16_MAX;
	*d++ = (r32_t)s[_mCompStep1] / UINT16_MAX;
	*d++ = (r32_t)s[_mCompStep2] / UINT16_MAX;
	*d = (r32_t)s[_mCompStep3] / UINT16_MAX;
}



void GrImageAccess::_transfer_r4_r32_to_r32() {
	
	r32_t *s = (r32_t *)_mCurrPtr;
	r32_t *d = _mValuePtr_r32;
	*d++ = *s;
	*d++ = s[_mCompStep1];
	*d++ = s[_mCompStep2];
	*d = s[_mCompStep3];
}




// Transfer write u8_t

void GrImageAccess::_transfer_w1_u8_to_u8() {

    *((u8_t *)_mCurrPtr) = *_mValuePtr_u8;
}



void GrImageAccess::_transfer_w1_u8_to_u16() {
	
    *((u16_t *)_mCurrPtr) = ((u16_t)*_mValuePtr_u8) << 8;
}



void GrImageAccess::_transfer_w1_u8_to_r32() {
	
    *((r32_t *)_mCurrPtr) = ((r32_t)*_mValuePtr_u8) / UINT8_MAX;
}



void GrImageAccess::_transfer_w2_u8_to_u8() {
    
    u8_t *s = _mValuePtr_u8;
    u8_t *d = (u8_t *)_mCurrPtr;
    *d = *s++;
    d[_mCompStep1] = *s;
}



void GrImageAccess::_transfer_w2_u8_to_u16() {
    
    u8_t *s = _mValuePtr_u8;
    u16_t *d = (u16_t *)_mCurrPtr;
    *d = (u16_t)(*s++) << 8;
    d[_mCompStep1] = (u16_t)(*s) << 8;
}



void GrImageAccess::_transfer_w2_u8_to_r32() {
    
    u8_t *s = _mValuePtr_u8;
    r32_t *d = (r32_t *)_mCurrPtr;
    *d = (r32_t)(*s++) / UINT8_MAX;
    d[_mCompStep1] = (r32_t)(*s) / UINT8_MAX;
}



void GrImageAccess::_transfer_w3_u8_to_u8() {
	
	u8_t *s = _mValuePtr_u8;
	u8_t *d = (u8_t *)_mCurrPtr;
	*d = *s++;
	d[_mCompStep1] = *s++;
	d[_mCompStep2] = *s;
}



void GrImageAccess::_transfer_w3_u8_to_u16() {
	
	u8_t *s = _mValuePtr_u8;
	u16_t *d = (u16_t *)_mCurrPtr;
	*d = (u16_t)(*s++) << 8;
	d[_mCompStep1] = (u16_t)(*s++) << 8;
	d[_mCompStep2] = (u16_t)(*s) << 8;
}



void GrImageAccess::_transfer_w3_u8_to_r32() {
	
	u8_t *s = _mValuePtr_u8;
	r32_t *d = (r32_t *)_mCurrPtr;
	*d = (r32_t)(*s++) / UINT8_MAX;
	d[_mCompStep1] = (r32_t)(*s++) / UINT8_MAX;
	d[_mCompStep2] = (r32_t)(*s) / UINT8_MAX;
}



void GrImageAccess::_transfer_w4_u8_to_u8() {
	
	u8_t *s = _mValuePtr_u8;
	u8_t *d = (u8_t *)_mCurrPtr;
	*d = *s++;
	d[_mCompStep1] = *s++;
	d[_mCompStep2] = *s++;
	d[_mCompStep3] = *s;
}



void GrImageAccess::_transfer_w4_u8_to_u16() {
	
	u8_t *s = _mValuePtr_u8;
	u16_t *d = (u16_t *)_mCurrPtr;
	*d = (u16_t)(*s++) << 8;
	d[_mCompStep1] = (u16_t)(*s++) << 8;
	d[_mCompStep2] = (u16_t)(*s++) << 8;
	d[_mCompStep3] = (u16_t)(*s) << 8;
}



void GrImageAccess::_transfer_w4_u8_to_r32() {
	
	u8_t *s = _mValuePtr_u8;
	r32_t *d = (r32_t *)_mCurrPtr;
	*d = (r32_t)(*s++) / UINT8_MAX;
	d[_mCompStep1] = (r32_t)(*s++) / UINT8_MAX;
	d[_mCompStep2] = (r32_t)(*s++) / UINT8_MAX;
	d[_mCompStep3] = (r32_t)(*s) / UINT8_MAX;
}



// Transfer write r32_t

void GrImageAccess::_transfer_w1_r32_to_u8() {

    *((u8_t *)_mCurrPtr) = (u8_t)(*_mValuePtr_r32 * UINT8_MAX);
}



void GrImageAccess::_transfer_w1_r32_to_u16() {
	
    *((u16_t *)_mCurrPtr) = (u8_t)(*_mValuePtr_r32 * UINT16_MAX);
}


void GrImageAccess::_transfer_w1_r32_to_r32() {
	
    *((r32_t *)_mCurrPtr) = *_mValuePtr_r32;
}



void GrImageAccess::_transfer_w2_r32_to_u8() {
    
    r32_t *s = _mValuePtr_r32;
    u8_t *d = (u8_t *)_mCurrPtr;
    *d = (u8_t)(*s++ * UINT8_MAX);
    d[_mCompStep1] = (u8_t)(*s * UINT8_MAX);
}



void GrImageAccess::_transfer_w2_r32_to_u16() {
    
    r32_t *s = _mValuePtr_r32;
    u16_t *d = (u16_t *)_mCurrPtr;
    *d = (u16_t)(*s++ * UINT16_MAX);
    d[_mCompStep1] = (u16_t)(*s * UINT16_MAX);
}



void GrImageAccess::_transfer_w2_r32_to_r32() {
    
    r32_t *s = _mValuePtr_r32;
    r32_t *d = (r32_t *)_mCurrPtr;
    *d = *s++;
    d[_mCompStep1] = *s;
}



void GrImageAccess::_transfer_w3_r32_to_u8() {
	
	r32_t *s = _mValuePtr_r32;
	u8_t *d = (u8_t *)_mCurrPtr;
	*d = (u8_t)(*s++ * UINT8_MAX);
	d[_mCompStep1] = (u8_t)(*s++ * UINT8_MAX);
	d[_mCompStep2] = (u8_t)(*s * UINT8_MAX);
}



void GrImageAccess::_transfer_w3_r32_to_u16() {
	
	r32_t *s = _mValuePtr_r32;
	u16_t *d = (u16_t *)_mCurrPtr;
	*d = (u16_t)(*s++ * UINT16_MAX);
	d[_mCompStep1] = (u16_t)(*s++ * UINT16_MAX);
	d[_mCompStep2] = (u16_t)(*s * UINT16_MAX);
}



void GrImageAccess::_transfer_w3_r32_to_r32() {
	
	r32_t *s = _mValuePtr_r32;
	r32_t *d = (r32_t *)_mCurrPtr;
	*d = *s++;
	d[_mCompStep1] = *s++;
	d[_mCompStep2] = *s;
}



void GrImageAccess::_transfer_w4_r32_to_u8() {
	
	r32_t *s = _mValuePtr_r32;
    u8_t *d = (u8_t *)_mCurrPtr;
	*d = (u8_t)(*s++ * UINT8_MAX);
	d[_mCompStep1] = (u8_t)(*s++ * UINT8_MAX);
	d[_mCompStep2] = (u8_t)(*s++ * UINT8_MAX);
	d[_mCompStep3] = (u8_t)(*s * UINT8_MAX);
}



void GrImageAccess::_transfer_w4_r32_to_u16() {
	
	r32_t *s = _mValuePtr_r32;
	u16_t *d = (u16_t *)_mCurrPtr;
	*d = (u16_t)(*s++ * UINT16_MAX);
	d[_mCompStep1] = (u16_t)(*s++ * UINT16_MAX);
	d[_mCompStep2] = (u16_t)(*s++ * UINT16_MAX);
	d[_mCompStep3] = (u16_t)(*s * UINT16_MAX);
}



void GrImageAccess::_transfer_w4_r32_to_r32() {
	
	r32_t *s = _mValuePtr_r32;
	r32_t *d = (r32_t *)_mCurrPtr;
	*d = *s++;
	d[_mCompStep1] = *s++;
	d[_mCompStep2] = *s++;
	d[_mCompStep3] = *s;
}



/*
 *	GrImage
 *
 ********************************************************************************/


/**
 *  @brief Create a new image object with the same settings as a given source image.
 *
 *  This constructor initializes a new GrImage object based on the settings and configuration
 *  of an existing source image. It provides a convenient way to duplicate the settings of
 *  an image without duplicating the image data itself.
 *
 *  @param [in,out] image A pointer to the source image from which settings are copied.
 */
GrImage::GrImage(const GrImage *image) noexcept : GrRefOb() {
	
	if (image) {
		_set(image->mColorModel, image->mWidth, image->mHeight, image->mDataType, image->mInterleaved);
		_malloc();
		_formatChanged();
	}
}



/**
 *  @brief Create a new image object with custom dimensions, based on a source image.
 *
 *  This constructor initializes a new GrImage object with the specified width and height, using
 *  settings and configuration from the provided source image. It allows you to create a new
 *  image with custom dimensions while inheriting settings from the source image.
 *
 *  @param [in,out] image A pointer to the source image from which settings are copied.
 *  @param width The width of the new image.
 *  @param height The height of the new image.
 */
GrImage::GrImage(GrImage *image, u32_t width, u32_t height) noexcept : GrRefOb() {
	
	if (image) {
		_set(image->mColorModel, width, height, image->mDataType, image->mInterleaved);
		_malloc();
		_formatChanged();
	}
}



GrImage::GrImage(GrImage *image, GrDimensiond dimension) noexcept : GrRefOb() {
    
    if (image) {
        _set(image->mColorModel, (u32_t)std::round(dimension.mWidth), (u32_t)std::round(dimension.mHeight), image->mDataType, image->mInterleaved);
        _malloc();
        _formatChanged();
    }
}



GrImage::GrImage(u32_t width, u32_t height) noexcept {
    
    _set(GrColorModel::RGBA, width, height, GrDataType::Real32, true);
    _malloc();
    _formatChanged();
}



GrImage::GrImage(GrColorModel colorModel, u32_t width, u32_t height, GrDataType dataType, bool interleaved) noexcept : GrRefOb() {

	_set(colorModel, width, height, dataType, interleaved);
	_malloc();
	_formatChanged();
}



GrImage::GrImage(GrColorModel colorModel, GrDimensiond dimension, GrDataType dataType, bool interleaved) noexcept : GrRefOb() {
	
	_set(colorModel,
		 (u32_t)std::round(GR_MAX(dimension.mWidth, 1)),
		 (u32_t)std::round(GR_MAX(dimension.mHeight, 1)),
		 dataType, interleaved);
	_malloc();
	_formatChanged();
}



GrImage::GrImage(NSImage *nsImage, GrDataType dataType) noexcept : GrRefOb() {

	_mPixelData = nullptr;
	_mMemSize = 0;


	NSData *nsImageData = [[NSData alloc] initWithData:[nsImage TIFFRepresentation]];
	NSBitmapImageRep *bitmapRep = [[NSBitmapImageRep alloc] initWithData:nsImageData];
	
	NSColorSpace *sColorSpace = [bitmapRep colorSpace];
	if (sColorSpace == nil)
		return;
	
	NSInteger sWidth = [bitmapRep pixelsWide];
	NSInteger sHeight = [bitmapRep pixelsHigh];
//	NSInteger sBitsPerPixel = [bitmapRep bitsPerPixel];	// Unused
	NSInteger sBitsPerSample = [bitmapRep bitsPerSample];
	NSInteger sNumberOfPlanes = [bitmapRep numberOfPlanes];
//	NSInteger sSamplesPerPixel = [bitmapRep samplesPerPixel];	// Unused
	NSBitmapFormat sBitmapFormat = [bitmapRep bitmapFormat];
	BOOL sHasAlpha = [bitmapRep hasAlpha];
//	NSInteger sBytesPerRow = [bitmapRep bytesPerRow];	// Unused
	
	NSColorSpaceModel sColorSpaceModel = [sColorSpace colorSpaceModel];
	
	bool sInterleaved = sNumberOfPlanes == 1;
	GrColorModel sColorModel;
	GrDataType sDataType = GrDataType::Undefined;

//	printf("sColorSpaceModel: %ld\n", (long)sColorSpaceModel);
	
	switch (sColorSpaceModel) {
		case NSColorSpaceModelGray:
			sColorModel = sHasAlpha ? GrColorModel::LuminaAlpha : GrColorModel::Lumina;
			break;
			
		case NSColorSpaceModelRGB:
			sColorModel = sHasAlpha ? GrColorModel::RGBA : GrColorModel::RGB;
			break;
			
		case NSColorSpaceModelCMYK:
			sColorModel = GrColorModel::CMYK;
			if (sHasAlpha)
				return;
			break;
			
		case NSColorSpaceModelLAB:
			sColorModel = GrColorModel::L_a_b;
			if (sHasAlpha)
				return;
			break;
			
		default:
			return;
	}
	
//	printf("sColorModel: %s\n", Gr::colorModelName(sColorModel));
//	printf("sBitsPerSample: %ld\n", (long)sBitsPerSample);

	switch (sBitsPerSample) {
		case 8:
			sDataType = GrDataType::UInt8;
			break;

		case 16:
			sDataType = GrDataType::UInt16;
			break;

		case 32:
			if (sBitmapFormat & NSBitmapFormatFloatingPointSamples)
				sDataType = GrDataType::Real32;
			else
				return;
			break;

		default:
			return;
	}

	
	_set(sColorModel, (u32_t)sWidth, (u32_t)sHeight, dataType, sInterleaved);
	_malloc();
	

	copyFromNSBitmapImageRep(bitmapRep);
	
	[bitmapRep release];
	[nsImageData release];
	
	_formatChanged();
}



GrImage::~GrImage() noexcept {

	if (_mPixelData)
		_free();
	
	if (_mNSBitmapRep != nil)
		[_mNSBitmapRep release];
	
	if (_mCGContextRef)
		CGContextRelease(_mCGContextRef);
		
	if (_mCGImageRef)
		CGImageRelease(_mCGImageRef);
}



void GrImage::print(FILE *stream) const {
    
    fprintf(stream, "GrImage:\n");
    fprintf(stream, "  color model: %s\n", Gr::colorModelName(colorModel()));
    fprintf(stream, "  dimensions: %d x %d, ratio: %f\n", width(), height(), aspectRatio());

    fprintf(stream, "  components: %d\n", componentCount());
    fprintf(stream, "  planes: %d\n", planeCount());

    fprintf(stream, "  bits per component: %d\n", bitsPerComponent());
    fprintf(stream, "  bits per pixel: %d\n", bitsPerPixel());

    fprintf(stream, "  bytes per component: %d\n", bytesPerComponent());
    fprintf(stream, "  bytes per pixel: %d\n", bytesPerPixel());
    fprintf(stream, "  bytes per row: %d\n", bytesPerRow());

    fprintf(stream, "  pixel data step: %d\n", pixelDataStep());
    fprintf(stream, "  row data step: %d\n", rowDataStep());
    fprintf(stream, "  memory size: %ld\n", memSize());

    fprintf(stream, "  is float: %s\n", Gr::toBoolStr(isFloat()));
    fprintf(stream, "  is interleaved: %s\n", Gr::toBoolStr(isInterleaved()));
}



CGBitmapInfo GrImage::cgBitmapInfo() const noexcept {

	CGBitmapInfo bitmapInfo = 0x0;
	
    if (isFloat()) {
        bitmapInfo |= kCGBitmapFloatComponents;
    }
		
    if (hasAlpha()) {
        bitmapInfo |= kCGImageAlphaPremultipliedLast;
    }
    else {
        bitmapInfo |= kCGImageAlphaNone;
    }


	switch (bitsPerComponent()) {

        case 16:
			bitmapInfo |= GrApp::isBigEndian() ? kCGBitmapByteOrder16Big : kCGBitmapByteOrder16Little;
			break;

        case 32:
			bitmapInfo |= GrApp::isBigEndian() ? kCGBitmapByteOrder32Big : kCGBitmapByteOrder32Little;
			break;
	}

	return bitmapInfo;
}



bool GrImage::sameSize(const GrImage *image) const noexcept {
	return image && mWidth == image->mWidth && mHeight == image->mHeight;
}



bool GrImage::sameFormat(const GrImage *image) const noexcept {
	return image && mDataType == image->mDataType && mColorModel == image->mColorModel;
}



bool GrImage::beginDrawing() noexcept {
	
	if (!mInterleaved ||
		(mColorModel != GrColorModel::RGB && mColorModel != GrColorModel::RGBA) ||
		bitsPerComponent() > 32)
		return false;

	return true;
}



void GrImage::endDrawing() noexcept {
}




bool GrImage::graphicContext(GrGraphicContext *outGraphicContext) noexcept {
	
    try {
        Gr::exc(!outGraphicContext, Gr::ERR_SPECIFIC + 0);
        Gr::exc(!mInterleaved, Gr::ERR_SPECIFIC + 1);
        Gr::exc(bitsPerComponent() > 32, Gr::ERR_SPECIFIC + 2);

        if (mColorModel != GrColorModel::RGB &&
            mColorModel != GrColorModel::RGBA &&
            mColorModel != GrColorModel::Lumina &&
            mColorModel != GrColorModel::LuminaAlpha) {
            Gr::exc(Gr::ERR_SPECIFIC + 3);
        }
        
        if (!_mCGContextRef) {
            
            CGColorSpaceRef colorSpace = nil;

            if (mColorModel == GrColorModel::RGB || mColorModel == GrColorModel::RGBA) {
                colorSpace= CGColorSpaceCreateDeviceRGB();

            }
            else if (mColorModel == GrColorModel::Lumina || mColorModel == GrColorModel::LuminaAlpha) {
                colorSpace= CGColorSpaceCreateDeviceGray();
            }

            Gr::exc(colorSpace == nil, Gr::ERR_SPECIFIC + 4);

            CGBitmapInfo bitmapInfo = cgBitmapInfo();
            _mCGContextRef = CGBitmapContextCreate((void *)_mPixelData, mWidth, mHeight,
                                                    bitsPerComponent(), bytesPerRow(), colorSpace, bitmapInfo);
            if (_mCGContextRef) {
                CGColorSpaceRelease(colorSpace);
                CGAffineTransform flipVertical = CGAffineTransformMake(1, 0, 0, -1, 0, mHeight);
                CGContextConcatCTM(_mCGContextRef, flipVertical);
            }
            
            CGColorSpaceRelease(colorSpace);
        }

        if (_mCGContextRef) {
            
            if (outGraphicContext) {
                outGraphicContext->mCGContext = _mCGContextRef;
            }
            
            NSGraphicsContext *nsGraphicsContext = [NSGraphicsContext graphicsContextWithCGContext:(CGContextRef)_mCGContextRef flipped:YES];
            [NSGraphicsContext setCurrentContext:nsGraphicsContext];
        }
    }
    catch (gr_err_t excValue) {
        printf("GrImage::graphicContext failed with excValue: %d\n", excValue);
        // Todo: Messaging!!!
    }

	return _mCGContextRef != nullptr;
}



void GrImage::clear() noexcept {

	switch (mColorModel) {
		case GrColorModel::RGB:
		case GrColorModel::RGBA:
			clear(0, 0, 0, 1);
			break;

		case GrColorModel::CMYK:
			clear(0, 0, 0, 1);
			break;
			
		default:
			break;
	}
}



void GrImage::clear(const GrRGB &color) noexcept {

    switch (mColorModel) {
        case GrColorModel::RGB:
        case GrColorModel::RGBA:
            clear(color.red(), color.green(), color.blue(), 1);
            break;

        case GrColorModel::CMYK:
            clear(0, 0, 0, 1);  // TODO: Convert RGB to CMYK
            break;
            
        default:
            break;
    }
}



void GrImage::clear(const GrRGBA &color) noexcept {

    switch (mColorModel) {
        case GrColorModel::RGB:
            clear(color.red(), color.green(), color.blue(), 1);
            break;

        case GrColorModel::RGBA:
            clear(color.red(), color.green(), color.blue(), color.alpha());
            break;

        case GrColorModel::CMYK:
            clear(0, 0, 0, 1);  // TODO: Convert RGB to CMYK
            break;
            
        default:
            break;
    }
}



void GrImage::clear(r32_t c0, r32_t c1, r32_t c2, r32_t c3) noexcept {

	if (isUsable()) {

        r32_t pixelValues[4] = { c0, c1, c2, c3 };
		GrImageAccess imageAccess(this, pixelValues);
	
		while (imageAccess.stepY()) {
			while (imageAccess.stepX()) {
				imageAccess.write();
			}
		}
	}
}



bool GrImage::copyData(GrImage *image) {

    if (!image)
        return false;

    if (!isUsable() || !image->isUsable() || !sameSize(image) ||
        componentCount() != image->componentCount())
        return false;

    if (memcpy(pixelDataPtr(), image->pixelDataPtr(), memSize()) != nullptr)
        return true;

    return false;
}



void GrImage::fillVerticalGradient(GrGradient *gradient, r32_t distribution) noexcept {
	
	if (isUsable() && gradient) {
		
		GrRGBLUT1 *lut = gradient->lutPtr();
		if (lut) {
		
			r32_t pixelValues[4] = { 0, 0, 0, 1 };
			GrImageAccess imageAccess(this, pixelValues);

			r32_t pos = 0;
			GrRGB color;
			while (imageAccess.stepY()) {

				while (imageAccess.stepX()) {

					lut->lookUp(pos, color);
					r32_t dither =  Gr::random(distribution);
					pixelValues[0] = color.mData[0] + dither;
					pixelValues[1] = color.mData[1] + dither;
					pixelValues[2] = color.mData[2] + dither;
					imageAccess.write();
				}

				pos += 1.0f / mHeight;
			}
		}
	}
}



void GrImage::fillHueWheelRect(r32_t saturation, r32_t value) noexcept {

	GrHSV hsvColor(0, saturation, value);
	
    r32_t pixelValues[4] = { 0, 0, 0, 1 };
	GrImageAccess imageAccess(this, pixelValues);
	
	while (imageAccess.stepY()) {

		while (imageAccess.stepX()) {

			r32_t x = 0.5f - (r32_t)(mWidth - imageAccess.x() - 1) / (mWidth - 1);
			r32_t y = 0.5f - (r32_t)(mHeight - imageAccess.y() - 1) / (mHeight - 1);

			r32_t angle = (r32_t)(atan2(x, y) * 180 / M_PI);
			hsvColor.setHue(angle / 360);
			GrColor::hsv_to_rgb(hsvColor.dataPtr(), pixelValues);
			
			imageAccess.write();
		}
	}
}



void GrImage::fillAudioLocationRect(const GrRGBRamp &colorRamp) noexcept {
	
    r32_t pixel[4] = { 0, 0, 0, 1 };
	GrImageAccess imageAccess(this, pixel);

	GrVec3d p = { 0.0, 0.0, 0.0 };	// Position as x, y, z
	while (imageAccess.stepY()) {
		p.mY = 2.0 * (r64_t)imageAccess.y() / (mHeight - 1.0) - 1.0;
		while (imageAccess.stepX()) {
			p.mX = 2.0 * (r64_t)imageAccess.x() / (mWidth - 1.0) - 1.0;
			GrVec3d l = p.posToLoc();   // Location as angle, distance, elevation
            colorRamp.lookUpRing(l.locAngle() / 360.0f, pixel);

            // Desaturate color ralated to distance.
            r32_t f = Gr::clampReal32(l.locDistance());
            r32_t fInv = 1.0f - f;
            pixel[0] = f * pixel[0] + fInv;
            pixel[1] = f * pixel[1] + fInv;
            pixel[2] = f * pixel[2] + fInv;

			imageAccess.write();
		}
	}
}



gr_err_t GrImage::drawImage(GrImage *image) noexcept {
    
    return drawImage(image, GrRectd(0, 0, mWidth, mHeight));
}



gr_err_t GrImage::drawImage(GrImage *image, const GrRectd &rect) noexcept {

    gr_err_t result = Gr::SUCCESS;

    try {
        Gr::exc(!image, Gr::ERR_SPECIFIC + 0);
        
        if (mColorModel != GrColorModel::RGB &&
            mColorModel != GrColorModel::RGBA &&
            mColorModel != GrColorModel::Lumina &&
            mColorModel != GrColorModel::LuminaAlpha) {
            Gr::exc(Gr::ERR_SPECIFIC + 1);
        }

        GrGraphicContext gc(this);
        beginDrawing();
        
        gc.drawImage(image, rect);
        
        endDrawing();
    }
    catch (gr_err_t excValue) {
        result = excValue;
    }
    
    return result;
}



void GrImage::flipHorizontal() noexcept {

	if (!isUsable())
		return;

	GrImageAccess imageAccess(this);
	if (!imageAccess.isUsable())
		return;
		
	u32_t byteCount = mInterleaved ? _mBytesPerPixel : _mBytesPerComponent;

	for (u16_t planeIndex = 0; planeIndex < imageAccess.planeCount(); planeIndex++) {

		for (u32_t y = 0; y < mHeight; y++) {

			u8_t *a = imageAccess.ptrAt(0, y, planeIndex);
			u8_t *b = imageAccess.ptrAt(mWidth - 1, y, planeIndex);

			for (u32_t x = 0; x < mWidth / 2; x++) {

				for (u32_t i = 0; i < byteCount; i++) {
					u8_t temp = *a;
					*a++ = *b;
					*b++ = temp;
				}
				b -= byteCount * 2;
			}
		}
	}
}



void GrImage::flipVertical() noexcept {
	
	// TODO:!!!!! Implement
}



gr_err_t GrImage::convolution(i32_t channel, const GrDimensioni &kernelSize, const r32_t *kernelData, GrImage &outImage) noexcept {

    gr_err_t result = Gr::SUCCESS;
    
    try {

        Gr::exc(mDataType != GrDataType::Real32, Gr::ERR_SPECIFIC + 0);
        Gr::exc(_mPlaneCount != 1, Gr::ERR_SPECIFIC + 1);
        Gr::exc(!outImage.sameFormat(this), Gr::ERR_SPECIFIC + 2);
        Gr::exc(!outImage.sameSize(this), Gr::ERR_SPECIFIC + 3);
        Gr::exc(!kernelData, Gr::ERR_SPECIFIC + 4);
        Gr::exc(kernelSize.mWidth < 1 || kernelSize.mHeight < 1, Gr::ERR_SPECIFIC + 5);
        Gr::exc(!(kernelSize.mWidth & 0x1), Gr::ERR_SPECIFIC + 6);
        Gr::exc(!(kernelSize.mHeight & 0x1), Gr::ERR_SPECIFIC + 7);

        i32_t kw = kernelSize.mWidth;
        i32_t kh = kernelSize.mHeight;
        i32_t xo = (kw - 1) / 2;
        i32_t yo = (kh - 1) / 2;
        
        r32_t *srcPixelPtr = (r32_t *)pixelDataPtr();
        r32_t *desPixelPtr = (r32_t *)outImage.pixelDataPtr();

        r32_t *sp[kernelSize.mHeight]; // Source pointers

        i32_t slo = 0;  // Source line offset
        for (i32_t y = yo; y < mHeight - yo; y++) {
            r32_t *dp = &desPixelPtr[y * mWidth + xo]; // Destination pointer
            i32_t cslo = slo; // Current source line offest
            for (i32_t i = 0; i < kernelSize.mHeight; i++) {
                sp[i] = &srcPixelPtr[cslo];
                cslo += mWidth;
            }

            for (i32_t x = xo; x < mWidth - xo; x++) {
                r32_t v = 0.0f;
                const r32_t *k = kernelData;
                for (i32_t ky = 0; ky < kh; ky++) {
                    for (i32_t kx = 0; kx < kw; kx++) {
                        v += sp[ky][kx] * *k++;
                    }
                    sp[ky]++;
                }
                *dp++ = v;
            }

            slo += mWidth;
        }
    }
    catch (gr_err_t excValue) {
        printf("GrImage::convolution excValue: %d\n", excValue);    // TODO: Messaging!
        result = excValue;
    }
    
    return result;
}



// Function that returns true if
// the given pixel is valid
bool isValid(int screen[][8], int m, int n, int x, int y,
            int prevC, int newC)
{
    if (x < 0 || x >= m || y < 0 || y >= n
        || screen[x][y] != prevC || screen[x][y] == newC)
        return false;
    return true;
}



void GrImage::floodFill(const GrVec2i &pos, const GrRGB &color, GrImage &outImage) noexcept {
    
    typedef struct P { i32_t x; i32_t y; P(i32_t x, i32_t y) { this->x = x; this->y = y; } } A;
    GrArray<P> queue(1000, nullptr); // TODO: Replace with FIFO
    
    // Append the position of starting
    // pixel of the component
    P p(pos.mX, pos.mY);
    queue.push(p);
    
    // Color the pixel with the new color
    
    r32_t pixel[4];
    GrImageAccess srcAccess(this, pixel);
    GrImageAccess desAccess(&outImage, pixel);
    
    color.writeToMem(pixel);
    
    desAccess.setPos(pos);
    desAccess.write();

/* TODO: Implement!
    // While the queue is not empty i.e. the
    // whole component having prevC color
    // is not colored with newC color
    while (queue.length() > 0) {
        
        // Dequeue the front node
        pair<int, int> currPixel = queue.front();
        queue.pop();
        
        int posX = currPixel.first;
        int posY = currPixel.second;
        
        // Check if the adjacent
        // pixels are valid
        if (isValid(screen, m, n, posX + 1, posY, prevC,
                    newC)) {
            // Color with newC
            // if valid and enqueue
            screen[posX + 1][posY] = newC;
            p.first = posX + 1;
            p.second = posY;
            queue.push(p);
        }
        
        if (isValid(screen, m, n, posX - 1, posY, prevC,
                    newC)) {
            screen[posX - 1][posY] = newC;
            p.first = posX - 1;
            p.second = posY;
            queue.push(p);
        }
        
        if (isValid(screen, m, n, posX, posY + 1, prevC,
                    newC)) {
            screen[posX][posY + 1] = newC;
            p.first = posX;
            p.second = posY + 1;
            queue.push(p);
        }
        
        if (isValid(screen, m, n, posX, posY - 1, prevC,
                    newC)) {
            screen[posX][posY - 1] = newC;
            p.first = posX;
            p.second = posY - 1;
            queue.push(p);
        }
    }
*/
}



GrImage *GrImage::extractRegion(const GrRecti &region) noexcept {
    
    GrImage *regionImage = nullptr;
    
    GrRecti imageRect(0, 0, mWidth, mHeight);
    auto intersection = imageRect.intersection(region);
    
    // TODO:!!!!
    printf("%d, %d ... %d x %d\n", intersection.x(), intersection.y(), intersection.width(), intersection.height());
    
    if (intersection.usable()) {
        regionImage = new GrImage(this, intersection.width(), intersection.height());
        if (regionImage) {
            r32_t pixel[4];
            GrImageAccess src(this, pixel);
            GrImageAccess des(regionImage, pixel);
//            src.setRegion(intersection);
            while (des.stepY()) {
                while (des.stepX()) {
                    src.setPos(intersection.mX + des.x(), intersection.mY + des.y());
                    src.read();
                    des.write();
                }
            }
        }
    }

    return regionImage;
}



gr_err_t GrImage::downscale(GrImage *desImage) noexcept {
    
    if (!desImage)
        return Gr::ERR_NULL_DATA;
    
    if (desImage == this)
        return Gr::ERR_MEM_POINTS_TO_ITSELF;

    if (mColorModel != GrColorModel::Lumina && mColorModel != GrColorModel::LuminaAlpha &&
        mColorModel != GrColorModel::RGB && mColorModel != GrColorModel::RGBA)
        return Gr::ERR_IMG_UNSUPPORTED_COLOR_MODEL;
    
    if (!sameFormat(desImage))
        return Gr::ERR_IMG_MUST_BE_SAME_FORMAT;


    i32_t srcWidth = width();
    i32_t srcHeight = height();
    i32_t desWidth = desImage->width();
    i32_t desHeight = desImage->height();

    r32_t xRatio = (r32_t)srcWidth / desWidth;
    r32_t yRatio = (r32_t)srcHeight / desHeight;
    i32_t xBlockSize = (i32_t)xRatio;
    i32_t yBlockSize = (i32_t)yRatio;
    i32_t xRest = srcWidth % xBlockSize;
    i32_t yRest = srcHeight % yBlockSize;
    
    i32_t xBlockCount = srcWidth / xBlockSize + (xRest > 0 ? 1 : 0);
    i32_t yBlockCount = srcHeight / yBlockSize + (yRest > 0 ? 1 : 0);
    i32_t blockPixelCount = xBlockSize * yBlockSize;

    // TODO:!!!!
    printf("srcWidth = %d, srcHeight = %d\n", srcWidth, srcHeight);
    printf("desWidth = %d, desHeight = %d\n", desWidth, desHeight);
    printf("xRatio = %f, xBlockSize = %d, xRest = %d, xBlockCount = %d\n", xRatio, xBlockSize, xRest, xBlockCount);
    printf("yRatio = %f, yBlockSize = %d, yRest = %d, yBlockCount = %d\n", yRatio, yBlockSize, yRest, yBlockCount);

    if (xBlockSize < 1 || yBlockSize < 1)
        return Gr::ERR_SPECIFIC;
    
    auto tempImage = new GrImage(desImage, xBlockCount, yBlockCount);
    if (!tempImage)
        return Gr::ERR_MEM_CANT_ALLOCATE;
    
    r32_t srcPixel[4];
    r32_t tempPixel[4];
    GrImageAccess srcAccess(this, srcPixel);
    GrImageAccess tempAccess(tempImage, tempPixel);
    
    i32_t cn = componentCount();
    printf("cn = %d\n", cn);
    r32_t scale = 1.0f / blockPixelCount;
    i32_t yBlockOffs = 0;
    while (tempAccess.stepY()) {
        i32_t xBlockOffs = 0;
        while (tempAccess.stepX()) {
            for (i32_t ci = 0; ci < cn; ci++)
                tempPixel[ci] = 0.0f;
            for (i32_t i = 0; i < yBlockSize; i++) {
                for (i32_t j = 0; j < xBlockSize; j++) {
                    srcAccess.setPos(xBlockOffs + j, yBlockOffs + i);
                    srcAccess.read();
                    for (i32_t ci = 0; ci < cn; ci++)
                        tempPixel[ci] += srcPixel[ci];
                }
            }
            for (i32_t ci = 0; ci < cn; ci++)
                tempPixel[ci] *= scale;
            tempAccess.write();
            xBlockOffs += xBlockSize;
        }
        yBlockOffs += yBlockSize;
    }
    
    r32_t desPixel[4];
    GrImageAccess desAccess(desImage, desPixel);

    GrVec2d pos;
    r32_t yStep = (r32_t)tempImage->height() / (r32_t)desHeight * (r32_t)srcHeight / (r32_t)(yBlockCount * yBlockSize);
    r32_t xStep = (r32_t)tempImage->width() / (r32_t)desWidth * (r32_t)srcWidth / (r32_t)(xBlockCount * xBlockSize);

    while (desAccess.stepY()) {
        pos.mX = 0.0f;
        while (desAccess.stepX()) {
            tempAccess.readInterpolated(pos);
            for (i32_t ci = 0; ci < cn; ci++) {
                r32_t v = tempPixel[ci];
                if (v > 1.0f)
                    v = 1.0f;
                else if (v < 0.0f)
                    v = 0.0f;
                desPixel[ci] = v;
            }
            desAccess.write();
            pos.mX += xStep;
        }
        pos.mY += yStep;
    }

    delete tempImage;

    return Gr::SUCCESS;
}



/*
 *	NSBitmap
 *
 ********************************************************************************/



NSBitmapImageRep *GrImage::createNSBitmapImageRep() {

	//	Todo
	//	Error with odd image dimensions
	
	if (!isUsable())
		return nil;
	
	NSInteger bps = Gr::dataTypeBitCount(mDataType);
	NSInteger spp = _mComponentsPerPixel;
	NSInteger pixelBits = mInterleaved ? _mComponentsPerPixel * bps : bps;
	NSInteger rowBytes = mWidth * (pixelBits / 8);
	NSString *colorSpaceName = nil;

	switch (mColorModel) {
		case GrColorModel::Lumina:
			colorSpaceName = NSCalibratedWhiteColorSpace;
			break;
			
		case GrColorModel::LuminaAlpha:
			colorSpaceName = NSCalibratedWhiteColorSpace;
			break;

		case GrColorModel::RGB:
			colorSpaceName = NSCalibratedRGBColorSpace;
			break;
			
		case GrColorModel::RGBA:
			colorSpaceName = NSCalibratedRGBColorSpace;
			break;

		case GrColorModel::CMYK:
			colorSpaceName = NSDeviceCMYKColorSpace;
			break;
			
		default:
			return nil;
	}
	
	
	NSUInteger bitmapFormat = mDataType == GrDataType::Real32 ? NSBitmapFormatFloatingPointSamples : NSBitmapFormatAlphaFirst;
	

	unsigned char *planePtr[4] = { 0 };
	planePtr[0] = (unsigned char *)_mPixelData;
	if (!mInterleaved) {
		for (i32_t i = 1; i < planeCount(); i++)
			planePtr[i] = (unsigned char *)_mPixelData + _mPixelCount * _mBytesPerComponent * i;
	}
	unsigned char **planes = planePtr;

	NSBitmapImageRep *bitmapRep =
		[[NSBitmapImageRep alloc] initWithBitmapDataPlanes:planes
												pixelsWide:mWidth
												pixelsHigh:mHeight
											 bitsPerSample:bps
										   samplesPerPixel:spp
												  hasAlpha:hasAlpha()
												  isPlanar:!mInterleaved
											colorSpaceName:colorSpaceName
											  bitmapFormat:bitmapFormat
											   bytesPerRow:rowBytes
											  bitsPerPixel:pixelBits];
	
	return bitmapRep;
}



NSBitmapImageRep *GrImage::createNSBitmapImageRep(i16_t bitsPerSample) {

	//	Todo
	//	Error with unequal sizes
	
	if (!isUsable())
		return nil;
	

	bool usePixelData = false;

	switch (bitsPerSample) {
		case 8:
			if (mDataType == GrDataType::UInt8)
				usePixelData = true;
			break;

		case 16:
			if (mDataType == GrDataType::UInt16)
				usePixelData = true;
			break;

        default:
			return nil;
	}

	
	NSInteger spp = _mComponentsPerPixel;
	BOOL hasAlpha = NO;
	NSInteger pixelBits = mInterleaved ? _mComponentsPerPixel * bitsPerSample : bitsPerSample;
	NSInteger rowBytes = mWidth * (pixelBits / 8);
	NSString *colorSpaceName = nil;
	

	switch (mColorModel) {
		case GrColorModel::Lumina:
			colorSpaceName = NSCalibratedWhiteColorSpace;
			break;
			
		case GrColorModel::LuminaAlpha:
			colorSpaceName = NSCalibratedWhiteColorSpace;
			hasAlpha = YES;
			break;

		case GrColorModel::RGB:
			colorSpaceName = NSCalibratedRGBColorSpace;
			break;
			
		case GrColorModel::RGBA:
			colorSpaceName = NSCalibratedRGBColorSpace;
			hasAlpha = YES;
			break;

		case GrColorModel::CMYK:
			colorSpaceName = NSDeviceCMYKColorSpace;
			break;

		default:
			return nil;
	}

	
	unsigned char **planes = nullptr;

    if (usePixelData) {
		unsigned char *planePtr[4] = { 0 };
		planePtr[0] = (unsigned char *)_mPixelData;
		if (!mInterleaved) {
			for (i32_t i = 1; i < planeCount(); i++)
				planePtr[i] = (unsigned char *)_mPixelData + _mPixelCount * _mBytesPerComponent * i;
		}
		planes = planePtr;
	}

    NSBitmapImageRep *bitmapRep = nil;
	
    bitmapRep =
		[[NSBitmapImageRep alloc] initWithBitmapDataPlanes:planes
												pixelsWide:mWidth
												pixelsHigh:mHeight
											 bitsPerSample:bitsPerSample
										   samplesPerPixel:spp
												  hasAlpha:hasAlpha
												  isPlanar:!mInterleaved
											colorSpaceName:colorSpaceName
											   bytesPerRow:rowBytes
											  bitsPerPixel:pixelBits];
    
	if (!planes && bitmapRep != nil)
		copyToNSBitmapImageRep(bitmapRep);	// Copy pixels
	
	
	return bitmapRep;
}



bool GrImage::copyToNSBitmapImageRep(NSBitmapImageRep *bitmapRep) {

	//	TODO: Compare pixelsWide, pixelsHigh, bitsPerSample, samplesPerPixel, isPlanar, hasAlpha
	
	if (![bitmapRep bitmapData])
		return false;

	if (_mComponentsPerPixel != 1 && _mComponentsPerPixel != 3 && _mComponentsPerPixel != 4)
		return false;
	
	if (mDataType == GrDataType::UInt8) {

		if ([bitmapRep bitsPerSample] == 16) {

			u8_t *s = (u8_t *)pixelDataPtr();
			u16_t *d = (u16_t *)([bitmapRep bitmapData]);
		
			i32_t n = totalComponentCount();
			while (n--) {
				*d++ = (u16_t)*s++ << 8;
			}
		}
	}
	else if (mDataType == GrDataType::UInt16) {
		
		if ([bitmapRep bitsPerSample] == 8) {
			
			u16_t *s = (u16_t *)pixelDataPtr();
			u8_t *d = (u8_t *)([bitmapRep bitmapData]);
			
			i32_t n = totalComponentCount();
			while (n--) {
				*d++ = (u16_t)(*s++ >> 8);
			}
		}
	}
	else if (mDataType == GrDataType::Real32) {
		
		r32_t *s = (r32_t *)pixelDataPtr();
		if ([bitmapRep bitsPerSample] == 16) {
			u16_t *d = (u16_t *)([bitmapRep bitmapData]);
			
			i32_t n = totalComponentCount();
			while (n--) {
				*d++ = (u16_t)(Gr::clampReal32(*s) * UINT16_MAX);
				s++;
			}
		}
		else if ([bitmapRep bitsPerSample] == 8) {
			u8_t *d = (u8_t *)([bitmapRep bitmapData]);
			
			i32_t n = totalComponentCount();
			while (n--) {
				*d++ = (u8_t)(Gr::clampReal32(*s) * UINT8_MAX);
				s++;
			}
		}
	}
	
	return true;
}



bool GrImage::copyFromNSBitmapImageRep(NSBitmapImageRep *bitmapRep) {
	
	if (bitmapRep == nil)
		return false;
	
    r32_t pixelValues[4];
	GrImageAccess srcAccess = GrImageAccess(bitmapRep);
	GrImageAccess desAccess = GrImageAccess(this, pixelValues);

	srcAccess.setTransferPtr_r32(pixelValues);

	while (srcAccess.stepY()) {
		while (srcAccess.stepX()) {
			srcAccess.read();
			desAccess.setPos(srcAccess.x(), srcAccess.y());
			desAccess.write();
		}
	}

	return true;
}



bool GrImage::_formatChanged() noexcept {

    if (_mCGImageRef) {
        CGImageRelease(_mCGImageRef);
    }

    
    CGColorSpaceRef colorSpace;
    switch (mColorModel) {
        case GrColorModel::Lumina:
        case GrColorModel::LuminaAlpha:
        case GrColorModel::Bayer:
            colorSpace = CGColorSpaceCreateDeviceGray();
            break;

        default:
            colorSpace = CGColorSpaceCreateDeviceRGB();
            break;
    }

	CFDataRef data = CFDataCreateWithBytesNoCopy(NULL, (const UInt8 *)_mPixelData, _mMemSize, kCFAllocatorNull);
	CGDataProviderRef dataProvider = CGDataProviderCreateWithCFData(data);
	CGBitmapInfo bitmapInfo = cgBitmapInfo();

	_mCGImageRef = CGImageCreate(mWidth, mHeight,
                                 bitsPerComponent(),
                                 bitsPerPixel(),
                                 bytesPerRow(),
                                 colorSpace,
                                 bitmapInfo,
                                 dataProvider,
                                 NULL,
                                 true,
                                 kCGRenderingIntentDefault);
	
	CGDataProviderRelease(dataProvider);
	CFRelease(data);
	CGColorSpaceRelease(colorSpace);
	
	return true;
}



/*
 *	File
 *
 ********************************************************************************/


gr_err_t GrImage::writeTiff(const GrString &filePath, i16_t bitsPerSample) {

    gr_err_t errCode = Gr::SUCCESS;

	NSBitmapImageRep *bitmapRep = createNSBitmapImageRep(bitsPerSample);
	if (bitmapRep != nil) {
	
		NSString *nsFilePath = [[NSString alloc] initWithUTF8String:filePath.utf8()];
		NSData *data = [bitmapRep representationUsingType:NSBitmapImageFileTypeTIFF properties:[NSDictionary dictionary]];	// Autoreleased!
        if (![data writeToFile:nsFilePath atomically: NO]) {
            errCode = Gr::ERR_FILE_CANT_WRITE;
        }

        [bitmapRep release];
		[nsFilePath release];
	}
	
	return errCode;
}



gr_err_t GrImage::writeTypedTiff(const GrString &filePath, GrDataType dataType, bool dropAlpha) {

    gr_err_t errCode = Gr::SUCCESS;
    GrTiffFile *file = nullptr;

    try {
        auto file = new GrTiffFile(filePath);
        Gr::exc(file == nullptr, Gr::ERR_MEM_CANT_ALLOCATE);
        
        file->startWriteOverwrite();
        file->setDropAlpha(dropAlpha);

        // file->createVerboseFile(filePath.filePathWithChangedExtension("txt")); // Todo:
        
        file->writeImage(this, dataType);
    }
    catch (gr_err_t excValue) {
        errCode = excValue;
    }
    
    delete file;

    return errCode;
}



gr_err_t GrImage::writePng(const GrString &filePath, i16_t bitsPerSample) {
	
    gr_err_t errCode = Gr::SUCCESS;

	NSBitmapImageRep *bitmapRep = createNSBitmapImageRep(bitsPerSample);
	if (bitmapRep != nil) {
	
		NSString *nsFilePath = [[NSString alloc] initWithUTF8String:filePath.utf8()];
		NSData *data = [bitmapRep representationUsingType:NSBitmapImageFileTypePNG properties:[NSDictionary dictionary]];	// Autoreleased!
        if (![data writeToFile:nsFilePath atomically: NO]) {
            errCode = Gr::ERR_FILE_CANT_WRITE;
        }
	
		[bitmapRep release];
		[nsFilePath release];
	}

	return errCode;
}



gr_err_t GrImage::writeJpg(const GrString &filePath, i16_t bitsPerSample) {
	
    gr_err_t errCode = Gr::SUCCESS;

	NSBitmapImageRep *bitmapRep = createNSBitmapImageRep(bitsPerSample);
	if (bitmapRep != nil) {
	
		NSString *nsFilePath = [[NSString alloc] initWithUTF8String:filePath.utf8()];
		NSData *data = [bitmapRep representationUsingType:NSBitmapImageFileTypeJPEG properties:[NSDictionary dictionaryWithObjectsAndKeys:[NSNumber numberWithDouble:1.0], NSImageCompressionFactor, nil]];
        if (![data writeToFile:nsFilePath atomically: NO]) {
            errCode = Gr::ERR_FILE_CANT_WRITE;
        }
	
		[bitmapRep release];
		[nsFilePath release];
	}

	return errCode;
}



GrImage *GrImage::createFromFile(const GrString &filePath, GrDataType dataType) {

	//	Todo
	//	Check planar, floatingPoint etc ...
	//	Return error code
	// 	!!! release image, imageData, bitmapRep?

	NSImage *nsImage = [[NSImage alloc] initWithContentsOfFile:[NSString stringWithUTF8String:filePath.utf8()]];
	if (nsImage == nil)
		return nullptr;
	
	GrImage *image = new GrImage(nsImage, dataType);
	[nsImage release];
	
	return image;
}



GrImage *GrImage::createFromRawFile(const GrString &filePath, GrDataType dataType) {

    fprintf(stderr, "createFromRawFile %s\n", filePath.utf8());

    LibRaw RawProcessor;

    fprintf(stderr, "createFromRawFile 1\n");

    int ret;
    if ((ret = RawProcessor.open_file(filePath.utf8())) != LIBRAW_SUCCESS) {
        fprintf(stderr, "Cannot open %s: %s\n", filePath.utf8(), libraw_strerror(ret));
        return nullptr;
    }
    
    fprintf(stderr, "createFromRawFile 2\n");
    if ((ret = RawProcessor.unpack()) != LIBRAW_SUCCESS) {
        fprintf(stderr, "Cannot unpack %s: %s\n", filePath.utf8(), libraw_strerror(ret));
        return nullptr;
    }

    fprintf(stderr, "createFromRawFile 3\n");

    RawProcessor.raw2image();
//    if (black_subtraction) {
//      RawProcessor.subtract_black();
//    }

    
    
    // fprintf(stderr, "createFromRawFile %d\n", RawProcessor.imgdata.color);
    fprintf(stderr, "createFromRawFile %d x %d\n", RawProcessor.imgdata.sizes.width, RawProcessor.imgdata.sizes.height);
    fprintf(stderr, "createFromRawFile i %d x %d\n", RawProcessor.imgdata.sizes.iwidth, RawProcessor.imgdata.sizes.iheight);
    auto image = new GrImage(GrColorModel::Lumina, RawProcessor.imgdata.sizes.width, RawProcessor.imgdata.sizes.height, GrDataType::Real32);

    r32_t *d = (r32_t*)image->pixelDataPtr();
    // ushort *s = &RawProcessor.imgdata.image[0][0];
    
    r32_t scale = 0.6 / std::pow(2, 14);
    
    // i32_t pixelCount = image->pixelCount();
    // i32_t sPixelIndex = 0;

    // RGGB
    i32_t pixelIndex = 0;
    for (i32_t y = 0; y < RawProcessor.imgdata.sizes.height; y++) {
        if (!(y % 2)) {
            for (i32_t x = 0; x < RawProcessor.imgdata.sizes.width; x += 2) {
                *d++ = (r32_t)RawProcessor.imgdata.image[pixelIndex][0] * scale;
                pixelIndex++;
                *d++ = (r32_t)RawProcessor.imgdata.image[pixelIndex][1] * scale;
                pixelIndex++;
            }
        }
        else {
            for (i32_t x = 0; x < RawProcessor.imgdata.sizes.width; x += 2) {
                *d++ = (r32_t)RawProcessor.imgdata.image[pixelIndex][3] * scale;
                pixelIndex++;
                *d++ = (r32_t)RawProcessor.imgdata.image[pixelIndex][2] * scale;
                pixelIndex++;
            }
        }
    }
    
    return image;
}



/* TODO
GLenum GrImage::glGetType() {

	switch (mDataType) {
		case GrDataType::Int8: return GL_BYTE;
		case GrDataType::UInt8: return GL_UNSIGNED_BYTE;
		case GrDataType::Int16: return GL_SHORT;
		case GrDataType::UInt16: return GL_UNSIGNED_SHORT;
		case GrDataType::Int32: return GL_INT;
		case GrDataType::UInt32: return GL_UNSIGNED_INT;
		case GrDataType::Real32: return GL_FLOAT;
		
		default:
			return 0;	// Undefined
	}
}
*/


/* TODO
GLenum GrImage::glGetFormat() {

	switch (getComponentsPerPixel()) {
		case 1: return GL_RED;
		case 2: return GL_RG;
		case 3: return GL_RGB;
		case 4: return GL_RGBA;
		
		default:
			return 0;	// Undefined
	}
}
*/


/* TODO:Metal
bool GrImage::glTexture(GLenum textureUnitID, bool initMode) {

	if (!mInterleaved)
		return false;

 i16_t depth = getPlaneCount();
	GLenum type = glGetType();
	
	return GrGL::set2DTexture(textureUnitID, mWidth, mHeight, depth, getPixelDataPtr(), type, initMode);
}
*/



void GrImage::_set(GrColorModel colorModel, u32_t width, u32_t height, GrDataType dataType, bool interleaved) {
	
	mColorModel = colorModel;
	mWidth = width;
	mHeight = height;
	mDataType = dataType;
	mInterleaved = interleaved;

	_mIntMin = _mIntMax = 0;
	_mFloatMin = 0;
	_mFloatMax = 1;

	_mPixelCount = width * height;
	_mBytesPerComponent = (i32_t)Gr::dataTypeSize(dataType);
	_mBitsPerComponent = Gr::dataTypeBitCount(dataType);
	_mComponentsPerPixel = Gr::colorModelComponentsPerPixel(colorModel);
	_mBytesPerPixel = _mBytesPerComponent * _mComponentsPerPixel;
	_mPlaneCount = interleaved ? 1 : _mComponentsPerPixel;
	_mMemSize = (u64_t)_mPixelCount * _mBytesPerPixel;
	_mPixelDataStep = interleaved ? _mBytesPerPixel : _mBytesPerComponent;
	_mRowDataStep = _mPixelDataStep * width;

	_mPixelData = nullptr;
	_mNSBitmapRep = nil;

	mFloatType = false;

	switch (dataType) {
			
		case GrDataType::Int8:
			_mIntMax = INT8_MAX;
			break;

		case GrDataType::UInt8:
			_mIntMax = UINT8_MAX;
			break;

		case GrDataType::Int16:
			_mIntMax = INT16_MAX;
			break;

		case GrDataType::UInt16:
			_mIntMax = UINT16_MAX;
			break;

		case GrDataType::Real32:
			mFloatType = true;
			break;

		default:
			_mBytesPerComponent = 0;
			_mMemSize = 0;
			break;
	}
	
	
	switch (colorModel) {
			
		case GrColorModel::LuminaAlpha:
		case GrColorModel::RGBA:
			mHasAlpha = true;
			break;

		default:
			mHasAlpha = false;
			break;
	}
}



void GrImage::_malloc() {

	_mPixelData = _mMemSize > 0 ? (u64_t *)malloc(_mMemSize) : nullptr;
}



void GrImage::_free() {

	free(_mPixelData);
	_mPixelData = nullptr;
	_mMemSize = 0;
}



