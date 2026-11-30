//
//	GrPixelFormat.cpp
//  GrLib
//
//  Created by Roald Christesen on 18.02.16.
//


#include "Gr.h"
#include "GrPixelFormat.h"



const GrPixelFormat GrPixelFormat::_mFormatTable[] = {

    { GrTechProvider::AppleCoreVideo, kCVPixelFormatType_32ARGB, "kCVPixelFormatType_32ARGB", GrColorModel::RGBA, 0, 4, 8, true, GrPixelLayout::ARGB32, 1, false, GrColorSpace::Rec709 },
	{ GrTechProvider::AppleCoreVideo, kCVPixelFormatType_64ARGB, "kCVPixelFormatType_64ARGB", GrColorModel::RGBA, 0, 4, 16, true, GrPixelLayout::ARGB64, 1, false, GrColorSpace::Rec709 },
	{ GrTechProvider::AppleCoreVideo, kCVPixelFormatType_420YpCbCr8BiPlanarVideoRange, "kCVPixelFormatType_420YpCbCr8BiPlanarVideoRange", GrColorModel::YUV, 420, 1, 8, false, GrPixelLayout::YUV420Biplanar8, 2, false, GrColorSpace::Rec709 },
	{ GrTechProvider::AppleCoreVideo, kCVPixelFormatType_420YpCbCr8BiPlanarFullRange, "kCVPixelFormatType_420YpCbCr8BiPlanarFullRange", GrColorModel::YUV, 420, 1, 8, false, GrPixelLayout::YUV420Biplanar8, 2, true, GrColorSpace::Rec709 },
	{ GrTechProvider::AppleCoreVideo, kCVPixelFormatType_422YpCbCr8, "kCVPixelFormatType_422YpCbCr8", GrColorModel::YUV, 422, 3, 8, false, GrPixelLayout::YUV422S8, 1, false, GrColorSpace::Rec709 },
	{ GrTechProvider::AppleCoreVideo, kCVPixelFormatType_422YpCbCr10, "kCVPixelFormatType_422YpCbCr10", GrColorModel::YUV, 422, 3, 10, false, GrPixelLayout::YUV422S10, 1, false, GrColorSpace::Rec709 },
	{ GrTechProvider::AppleCoreVideo, kCVPixelFormatType_422YpCbCr16, "kCVPixelFormatType_422YpCbCr16", GrColorModel::YUV, 422, 3, 16, false, GrPixelLayout::YUV422S16, 1, false, GrColorSpace::Rec709 },
	{ GrTechProvider::AppleCoreVideo, kCVPixelFormatType_4444AYpCbCr16, "kCVPixelFormatType_4444AYpCbCr16", GrColorModel::YUV, 4444, 4, 16, true, GrPixelLayout::YUV4444S16, 1, false, GrColorSpace::Rec709 },
	
	
	// End of table
	
	{ GrTechProvider::Undefined, 0, "", GrColorModel::Undefined, 0, 0, 0, false, GrPixelLayout::Undefined, 0, false,  GrColorSpace::Undefined }
};




GrPixelFormat::GrPixelFormat() {
	
	mFormatID = -1;
	mFormatName = nullptr;
	mColorModel = GrColorModel::Undefined;
	mChromaSubsampleMode = 0;		// Undefined
	mPlaneCount = 0;
	mComponentBitDepth = 0;			// Undefined
	mHasAlpha = false;
	mPixelLayout = GrPixelLayout::Undefined;
}



GrPixelFormat::GrPixelFormat(GrTechProvider techProvider, i32_t formatID) {
	GrPixelFormat *pixelFormat = pixelFormatPtr(techProvider, formatID);
	if (pixelFormat) {
		*this = *pixelFormat;
	}
}



GrPixelFormat::GrPixelFormat(GrTechProvider techProvider, i32_t formatID, const char *formatName, GrColorModel colorModel, i32_t chromaSubsampleMode, i32_t planeCount, i32_t componentBitDepth, bool hasAlpha, GrPixelLayout pixelLayout, i32_t chromaYStep, bool fullRange, GrColorSpace colorSpace) {
	
	mTechProvider = techProvider;
	mFormatID = formatID;
	mFormatName = formatName ? strdup(formatName) : nullptr;
	mColorModel = colorModel;
	mChromaSubsampleMode = chromaSubsampleMode;
	mPlaneCount = planeCount;
	mComponentBitDepth = componentBitDepth;
	mHasAlpha = hasAlpha;
	mPixelLayout = pixelLayout;
	mChromaYStep = chromaYStep;
	mFullRange = fullRange;
	mColorSpace = colorSpace;
}



bool GrPixelFormat::sameAs(GrPixelFormat *pixelFormat) const noexcept {
	
	if (!pixelFormat)
		return false;

	if (mTechProvider != pixelFormat->mTechProvider ||
		mFormatID != pixelFormat->mFormatID ||
		mColorModel != pixelFormat->mColorModel ||
		mChromaSubsampleMode != pixelFormat->mChromaSubsampleMode ||
		mPlaneCount != pixelFormat->mPlaneCount ||
		mComponentBitDepth != pixelFormat->mComponentBitDepth ||
		mHasAlpha != pixelFormat->mHasAlpha ||
		mPixelLayout != pixelFormat->mPixelLayout)
		return false;
	
	return true;
}



GrPixelFormat *GrPixelFormat::pixelFormatPtr(Mode mode) {
    
    return (GrPixelFormat *)&_mFormatTable[(i32_t)mode];
}



GrPixelFormat *GrPixelFormat::pixelFormatPtr(GrTechProvider techProvider, i32_t formatID) {
	
	const GrPixelFormat *format = &_mFormatTable[0];
	while (format->mTechProvider != GrTechProvider::Undefined) {
		
		if (format->mTechProvider == techProvider && format->mFormatID == formatID)
			return (GrPixelFormat *)format;
		format++;
	}

	return (GrPixelFormat *)format;
}





