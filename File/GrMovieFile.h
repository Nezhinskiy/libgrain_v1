//
//  GrMovieFile.h
//  GrLib
//
//  Created by Roald Christesen on 08.02.16.
//

/**
 *  @brief Movie File Utility Class.
 *
 *  TODO:
 *  This class is in experimantal state.
 *  What should happen with it?
 */

#ifndef __GrMovieFile_h__
#define __GrMovieFile_h__

#include "Gr.h"
#include "GrFile.h"
#include "GrDimension.h"
#include "GrImage.h"



class GrMovieEncoder;
class GrMovieDecoder;



class GrMovieFile : public GrFile {

public:
	enum class ContainerType : i16_t {
		Undefined = 0,
		QuickTime,
		MXF,
		MPEG4
	};

protected:

	ContainerType mContainerType;

	// Info about video

	i32_t mFrameWidth;				//!< Frame width
	i32_t mFrameHeight;				//!< Frame height
	GrURational mFrameTime;
	i32_t mFrameCount;
	GrURational mFps;               //!< Frames per second
	r64_t mDurationSec;

	GrMovieEncoder *mEncoder;
	GrMovieDecoder *mDecoder;


public:
	GrMovieFile(const GrString &filePath);
	~GrMovieFile();

	virtual const char *className() const noexcept override { return "GrMovieFile"; }

    virtual void start(i32_t flags) override;
    
	ContainerType containerType() const noexcept { return mContainerType; }
	const char *containerTypeName() const noexcept { return GrMovieFile::containerTypeName(mContainerType); }
	void setContainerType(ContainerType containerType) { mContainerType = containerType; }
	
	i32_t frameWidth() const noexcept { return mFrameWidth; }
	void setFrameWidth(i32_t frameWidth) noexcept { mFrameWidth = frameWidth; }

	i32_t frameHeight() const noexcept { return mFrameHeight; }
	void setFrameHeight(i32_t frameHeight) noexcept { mFrameHeight = frameHeight; }

	void setFrameDimension(GrDimensiond dimension) noexcept {
		mFrameWidth = dimension.roundedWidth();
		mFrameHeight = dimension.roundedHeight();
	}

	r64_t frameTime() const noexcept { return mFrameTime.real64(); }
	void setFrameTime(u32_t numerator, u32_t denominator) noexcept {
		mFrameTime.mN = numerator;
		mFrameTime.mD = denominator;
	}

	i32_t frameCount() const noexcept { return mFrameCount; }
	void setFrameCount(i32_t frameCount) noexcept { mFrameCount = frameCount; }
	
	r64_t fps() const noexcept { return (r64_t)mFps.mN / mFps.mD; }
	void setFps(u32_t numerator, u32_t denominator) noexcept {
		mFps.mN = numerator;
		mFps.mD = denominator;
	}

	r64_t duration() const noexcept { return mDurationSec; }
	
	void openForReading();  // TODO:!!!!
	
	bool guessFormat() noexcept;
	bool isQuickTime() const noexcept { return mContainerType == ContainerType::QuickTime; }
	bool isMXF() const noexcept { return mContainerType == ContainerType::MXF; }
	bool isMPEG4() const noexcept { return mContainerType == ContainerType::MPEG4; }
	
	static const char *containerTypeName(ContainerType containerType) noexcept;

    GrMovieDecoder *decoder();


    // Utilities
    
    static gr_err_t saveAudioToCAF(const char *inputMovieFilePath, const char *outputAudioFilePath);
};



#endif  /* __GrMovieFile_h__ */
