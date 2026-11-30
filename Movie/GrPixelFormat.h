//
//  GrPixelFormat.h
//  GrLib
//
//  Created by Roald Christesen on 18.02.16.
//

#ifndef __GrPixelFormat_h__
#define __GrPixelFormat_h__

#include "Gr.h"



class GrPixelFormat {

	friend class GrQuickTime;
    
    
public:
    enum class Mode {
        Apple_32ARGB = 0,
        Apple_64ARGB,
        Apple_420YpCbCr8BiPlanar,
        Apple_420YpCbCr8BiPlanarFullRange,
        Apple_422YpCbCr8,
        Apple_422YpCbCr10,
        Apple_422YpCbCr16,
        Apple_4444AYpCbCr16
    };

protected:
	static const GrPixelFormat _mFormatTable[];

    GrTechProvider mTechProvider = GrTechProvider::Undefined;
    i32_t mFormatID = -1;               // Undefined
	char *mFormatName = nullptr;        // Undefined
    GrColorModel mColorModel = GrColorModel::Undefined;
    i32_t mChromaSubsampleMode = 0;     // Undefined
    i32_t mPlaneCount = 0;              // Undefined
	i32_t mComponentBitDepth = 0;       // Undefined
    bool mHasAlpha = false;
	bool mFullRange = false;
    GrPixelLayout mPixelLayout = GrPixelLayout::Undefined;
	i32_t mChromaYStep;                 // TODO: What is this used for?
    GrColorSpace mColorSpace = GrColorSpace::Undefined;


public:
	GrPixelFormat();
	GrPixelFormat(GrTechProvider techProvider, i32_t formatID);
	GrPixelFormat(GrTechProvider techProvider, i32_t formatID, const char *formatName, GrColorModel colorModel, i32_t chromaSubsampleMode, i32_t planeCount, i32_t componentBitDepth, bool hasAlpha, GrPixelLayout pixelLayout, i32_t chromaYStep, bool fullRange, GrColorSpace colorSpace);
	
	const i32_t formatID() const noexcept { return mFormatID; }
	char *formatName() const noexcept { return mFormatName; }
	GrColorModel colorModel() const noexcept { return mColorModel; }
	i32_t chromaSubsampleMode() const noexcept { return mChromaSubsampleMode; }
	i32_t planeCount() const noexcept { return mPlaneCount; }
	i32_t componentBitDepth() const noexcept { return mComponentBitDepth; }
	bool hasAlpha() const noexcept { return mHasAlpha; }
	bool isFullRange() const noexcept { return mFullRange; }
	GrPixelLayout pixelLayout() const noexcept { return mPixelLayout; }
	
	bool sameAs(GrPixelFormat *pixelFormat) const noexcept;
	
	
    static GrPixelFormat *pixelFormatPtr(Mode mode);
	static GrPixelFormat *pixelFormatPtr(GrTechProvider techProvider, i32_t formatID);
};



#endif  /* __GrPixelFormat_h__ */
