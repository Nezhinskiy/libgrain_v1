//
//  GrMovieFrame.h
//  GrLib
//
//  Created by Roald Christesen on 19.02.16.
//

#ifndef __GrMovieFrame_h__
#define __GrMovieFrame_h__

#include "GrRefOb.h"
#include "GrDimension.h"
#include "GrPixelFormat.h"



class GrImage;



class GrMovieFrame : public GrRefOb {

public:
	enum {
		ERR_WRONG_IMAGE_DIMENSIONS = Gr::ERR_SPECIFIC,
		ERR_UNSUPPORTED_PIXEL_LAYOUT

	};

	enum {
		MAX_PLANE_COUNT = 4
	};
	
protected:
    fourcc_t mPixelFormatType = '    ';
    u8_t *mDataPtr = nullptr;
    size_t mDataSize = 0;
    bool mIsPlanar = false;
    i32_t mPlaneCount = 0;
    u8_t *mPlaneDataPtr[MAX_PLANE_COUNT] = { nullptr };
    size_t mBytesPerRow = 0;
    size_t mBytesPerRowOfPlane[MAX_PLANE_COUNT] = { 0 };
    i32_t mWidth;
	i32_t mHeight;
    i32_t mWidthOfPlane[MAX_PLANE_COUNT] = { 0 };
    i32_t mHeightOfPlane[MAX_PLANE_COUNT] = { 0 };
    size_t mPaddingLeft = 0;
    size_t mPaddingRight = 0;
    size_t mPaddingTop = 0;
    size_t mPaddingBottom = 0;
    r64_t mFrameTime = 0.0;

    GrPixelFormat mPixelFormat;

	i32_t mLineSize[MAX_PLANE_COUNT];
	i32_t mPlaneSize[MAX_PLANE_COUNT];
	u8_t *mPlanePtr[MAX_PLANE_COUNT];

public:
	GrMovieFrame();
	virtual ~GrMovieFrame();

	virtual const char *className() const noexcept { return "GrMovieFrame"; }

	i32_t width() const noexcept { return mWidth; }
	i32_t height() const noexcept { return mHeight; }
	i32_t planeCount() const noexcept { return mPlaneCount; }
	u8_t *dataPtr() const noexcept { return mDataPtr; }

	u8_t *planePtr(i32_t planeIndex) const noexcept {
		return planeIndex < 0 || planeIndex >= mPlaneCount ? nullptr : mPlanePtr[planeIndex];
	}

	i32_t planeSize(i32_t planeIndex) const noexcept {
		return planeIndex < 0 || planeIndex >= mPlaneCount ? 0 : mPlaneSize[planeIndex];
	}

	i32_t lineSize(i32_t planeIndex) const noexcept {
		return planeIndex < 0 || planeIndex >= mPlaneCount ? 0 : mLineSize[planeIndex];
		
	}

	GrDimensiond dimension() const noexcept { return GrDimensiond(mWidth, mHeight); }
	GrPixelFormat pixelFormat() const noexcept { return mPixelFormat; }
	i32_t chromaSubsampleMode() const noexcept { return mPixelFormat.chromaSubsampleMode(); }
	GrPixelLayout pixelLayout() const noexcept { return mPixelFormat.pixelLayout(); }
	bool isFullRange() const noexcept { return mPixelFormat.isFullRange(); }

    i32_t dataSize() const noexcept { return (i32_t)mDataSize; }
	void *linePtr(i32_t planeIndex, i32_t y) const noexcept;
	
    void setUpByCVImageBuffer(CVImageBufferRef imageBuffer) noexcept;
    void setFrameTime(r64_t frameTime) noexcept;
    
	
	gr_err_t fillImage(GrImage *image) noexcept;
};



#endif  /* __GrMovieFrame_h__ */
