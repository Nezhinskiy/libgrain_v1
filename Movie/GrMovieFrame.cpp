//
//  GrMovieFrame.cpp
//  GrLib
//
//  Created by Roald Christesen on 19.02.16.
//

#include "GrMovieFrame.h"
#include "GrImage.h"
#include "GrRGB.h"
#include "GrYUV.h"



GrMovieFrame::GrMovieFrame() : GrRefOb() {
    
}



GrMovieFrame::~GrMovieFrame() {

//	free(mDataPtr);
}



/* TODO: 
void GrMovieFrame::writeLog(const char *name, i16_t indent, FILE *stream) const noexcept {
	
	GrRefOb::writeLog(name ? name : className(), indent, stream);

	GrLog log(stream, indent + 1);
	
	log.int32("mWidth", mWidth);
	log.int32("mHeight", mHeight);
	log.int32("mPlaneCount", mPlaneCount);

	mPixelFormat.writeLog("pixelFormat", indent, stream);

	log.int32("mDataSize", mDataSize);
	log.boolean("has mDataPtr", mDataPtr);

	for (i32_t i = 0; i < mPlaneCount; i++) {

		log.int32("plane", i);
		log.int32("mLineSize", mLineSize[i]);
		log.int32("mPlaneSize", mPlaneSize[i]);
		log.boolean("has mPlanePtr", mPlanePtr[i]);
	}
}
*/



void *GrMovieFrame::linePtr(i32_t planeIndex, i32_t y) const noexcept {

    planeIndex = Gr::clampInt32(planeIndex, 0, mPlaneCount);
	y = Gr::clampInt32(y, 0, mHeight - 1);
	return (void *)(mPlanePtr[planeIndex] + y * mLineSize[planeIndex]);
}



void GrMovieFrame::setUpByCVImageBuffer(CVImageBufferRef imageBuffer) noexcept {
    
    mPixelFormatType = CVPixelBufferGetPixelFormatType(imageBuffer);
    mDataPtr = (u8_t *)CVPixelBufferGetBaseAddress(imageBuffer);
    mDataSize = CVPixelBufferGetDataSize(imageBuffer);
    mIsPlanar = CVPixelBufferIsPlanar(imageBuffer);
    mBytesPerRow = CVPixelBufferGetBytesPerRow(imageBuffer);
    mPlaneCount = (i32_t)CVPixelBufferGetPlaneCount(imageBuffer);
    mHeight = (i32_t)CVPixelBufferGetHeight(imageBuffer);
    mWidth = (i32_t)CVPixelBufferGetWidth(imageBuffer);

    
    for (i32_t i = 0; i < MAX_PLANE_COUNT; i++) {
        mPlaneDataPtr[i] = nullptr;
        mBytesPerRowOfPlane[i] = 0;
        mWidthOfPlane[i] = 0;
        mHeightOfPlane[i] = 0;

    }

    for (i32_t i = 0; i < mPlaneCount; i++) {
        mPlaneDataPtr[i] = (u8_t *)CVPixelBufferGetBaseAddressOfPlane(imageBuffer, i);
        mBytesPerRowOfPlane[i] = CVPixelBufferGetBytesPerRowOfPlane(imageBuffer, i);
        mWidthOfPlane[i] = (i32_t)CVPixelBufferGetWidthOfPlane(imageBuffer, i);
        mHeightOfPlane[i] = (i32_t)CVPixelBufferGetHeightOfPlane(imageBuffer, i);
    }

    CVPixelBufferGetExtendedPixels(imageBuffer, &mPaddingLeft, &mPaddingLeft, &mPaddingTop, &mPaddingBottom);
    
    
    char fourCCText[GR_FOURCC_STRING_LENGTH];
    Gr::fourCCToStr(mPixelFormatType, fourCCText);

    printf("mPixelFormatType = %s\n", fourCCText);
    printf("mDataPtr = %ld\n", (long)mDataPtr);
    printf("mDataSize = %ld\n", (long)mDataSize);
    printf("mPlaneCount = %d\n", mPlaneCount);
    printf("mPadding left = %zu, right = %zu, top = %zu, bottom = %zu\n", mPaddingLeft, mPaddingLeft, mPaddingTop, mPaddingBottom);
    for (i32_t i = 0; i < mPlaneCount; i++) {
        printf("mDataPtr[%d] = %ld\n", i, (long)mPlaneDataPtr[i]);
        printf("mBytesPerRowOfPlane[%d] = %ld\n", i, (long)mBytesPerRowOfPlane[i]);
        printf("mWidthOfPlane[%d] = %ld\n", i, (long)mWidthOfPlane[i]);
        printf("mHeightOfPlane[%d] = %ld\n", i, (long)mHeightOfPlane[i]);
    }
}



void GrMovieFrame::setFrameTime(r64_t frameTime) noexcept {
    
    mFrameTime = frameTime;
}



gr_err_t GrMovieFrame::fillImage(GrImage *image) noexcept {

	if (!mDataPtr)
		return Gr::ERR_NO_DATA;

	if (!image)
		return Gr::ERR_NULL_DATA;
		
	if (image->width() != mWidth || image->height() != mHeight)
		return ERR_WRONG_IMAGE_DIMENSIONS;
	
	r32_t yuvValues[3] = { 0, 0, 0 };
    r32_t rgbValues[4] = { 0, 0, 0, 1 };
	GrImageAccess imageAccess(image, rgbValues);

    
    printf("getPixelLayout() = %d\n", pixelLayout());
    
    if (pixelLayout() == GrPixelLayout::ARGB64) {

        u16_t *s = (u16_t *)planePtr(0);
        // r32_t scale = 1.0f / MAX_U16;
        r32_t scale = 1.0f / GR_MAX_U16;

        while (imageAccess.stepY()) {
            
            while (imageAccess.stepX()) {

                rgbValues[3] = scale * (r32_t)(*s++);
                rgbValues[0] = scale * (r32_t)(*s++);
                rgbValues[1] = scale * (r32_t)(*s++);
                rgbValues[2] = scale * (r32_t)(*s++);

                GR_CLAMP_MAX(rgbValues[3], 1.0f);
                GR_CLAMP_MAX(rgbValues[0], 1.0f);
                GR_CLAMP_MAX(rgbValues[1], 1.0f);
                GR_CLAMP_MAX(rgbValues[2], 1.0f);

                imageAccess.write();
            }
        }
    }
    else if (pixelLayout() == GrPixelLayout::YUV420P8) {

		u8_t *sy = planePtr(0);
		u8_t *su = planePtr(1);
		u8_t *sv = planePtr(2);
		i32_t uvLineStep = lineSize(1);
		
		r32_t scale = 1.0f / 255;
		
		while (imageAccess.stepY()) {
			
			i32_t y = imageAccess.y();
			i32_t uv_offset = imageAccess.y() / 2 * uvLineStep;

			while (imageAccess.stepX()) {

				i32_t x = imageAccess.x();
				i32_t uv = uv_offset + x / 2;

				yuvValues[0] = scale * sy[y * mWidth + x];
				yuvValues[1] = scale * (su[uv] - 128);
				yuvValues[2] = scale * (sv[uv] - 128);
				GrColor::yuv601_to_rgb(yuvValues, rgbValues);


//				r32_t Y = sy[y * mWidth + x];
//				r32_t U = su[uv] - 128;
//				r32_t V = sv[uv] - 128;
//				GrYUV yuv(Y / 255, U / 255, V / 255);
//				rgb.setYUV709(yuv);

//				r32_t R = Y + 1.402f * V;
//				r32_t G = Y - 0.344f * U - 0.714f * V;
//				r32_t B = Y + 1.772f * U;
/*
				pixelValues[0] = R / 255;
				pixelValues[1] = G / 255;
				pixelValues[2] = B / 255;
				if (R < 0) { R = 0; } if (G < 0) { G = 0; } if (B < 0) { B = 0; }
				if (R > 1) { R = 1; } if (G > 1) { G = 1; } if (B > 1) { B = 1; }

				pixelValues[0] = rgb.mData[0];
				pixelValues[1] = rgb.mData[1];
				pixelValues[2] = rgb.mData[2];
*/
				imageAccess.write();
			}
		}
	}
	else if (pixelLayout() == GrPixelLayout::YUV422P10_16) {

		u16_t *sy = (u16_t *)planePtr(0);
		u16_t *su = (u16_t *)planePtr(1);
		u16_t *sv = (u16_t *)planePtr(2);
		i32_t uvLineStep = lineSize(1);
		
		r32_t scale = 1.0f / 1023;
		
		while (imageAccess.stepY()) {
			
			i32_t y = imageAccess.y();
			i32_t uv_offset = imageAccess.y() / 2 * uvLineStep;

			while (imageAccess.stepX()) {

				i32_t x = imageAccess.x();
				i32_t uv = uv_offset + x / 2;

				yuvValues[0] = scale * sy[y * mWidth + x];
				yuvValues[1] = scale * (su[uv] - 512);
				yuvValues[2] = scale * (sv[uv] - 512);
				GrColor::yuv601_to_rgb(yuvValues, rgbValues);

				imageAccess.write();
			}
		}
	}
    else if (mPixelFormatType == 'y416') {

        printf("y416 mWidth = %d\n", mWidth);
        u16_t *s = (u16_t *)(mDataPtr + 2);
        
        r32_t scale = 1.0f / GR_MAX_U16;
                
        while (imageAccess.stepY()) {
            
            while (imageAccess.stepX()) {

                yuvValues[0] = (scale * (*s++ - 4096)) * 1.16438356164384f;
                yuvValues[1] = (scale * (*s++ - 32768)) * 1.16438356164384f;
                yuvValues[2] = (scale * (*s++ - 32768)) * 1.16438356164384f;
                // GrColor::yuv601_to_rgb(yuvValues, rgbValues);    // TODO
                GrColor::yuv709_to_rgb(yuvValues, rgbValues);

                s++;
                
                imageAccess.write();
            }
        }
    }
	else
		return ERR_UNSUPPORTED_PIXEL_LAYOUT;

	return Gr::SUCCESS;
}
