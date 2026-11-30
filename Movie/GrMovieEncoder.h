//
//  GrMovieEncoder.h
//  GrLib
//
//  Created by Roald Christesen on 28.06.12.
//

#ifndef __GrMovieEncoder_h__
#define __GrMovieEncoder_h__

#include "Gr.h"
#include "GrImage.h"
#include "GrString.h"
#include <string.h>
#include <stddef.h>



class GrSignal;
class GrMovieEncoder;



typedef void (*GrMovieEncoderCallbackFunction)(GrMovieEncoder *encoder);

// TODO:!!!!!
struct GrFramesToMovieSettings {

    i32_t mSrcWidth = 0;
    i32_t mSrcHeight = 0;
    i32_t mOffsX = 0;
    i32_t mOffsY = 0;
    i32_t mDesWidth = 0;
    i32_t mDesHeight = 0;

};



class GrMovieEncoder : public GrRefOb {

public:
	enum {
		FRAME_MIN_WIDTH = 160,
		FRAME_MIN_HEIGHT = 120,
	};
	
	enum class VideoCodecType : fourcc_t {	// TODO: Move to file gr.h
		APPLE_PRORES_4444 = 'ap4h',
		APPLE_PRORES_4444_XQ = 'ap4x',
		APPLE_PRORES_422_HQ = 'apch',
		APPLE_PRORES_422 = 'apcn',
		APPLE_PRORES_422_Proxy = 'apco',
		APPLE_PRORES_422_LT = 'apcs',
		APPLE_MPEG4 = 'mp4v'
	};
		
	enum {
		ERR_NO_FILENAME = Gr::ERR_SPECIFIC,
		ERR_WRONG_ARGUMENTS,
		ERR_UNSUPPORTED_DIMENSION,
		ERR_UNSUPPORTED_FRAME_RATE,
		ERR_ZERO_LENGTH,
		ERR_ALLREADY_RUNNING,
		ERR_NOT_RUNNING,
		ERR_NOT_STARTED,
		ERR_WRONG_IMAGE_SIZE,
		ERR_NO_IMAGE,
		ERR_UNUSABLE_IMAGE,
	};
	
protected:
	char *mFilePath = nullptr;

    GrImage *mFrame = nullptr;
    i32_t mFrameWidth = 0;				// Final frame width
	i32_t mFrameHeight = 0;				// Final frame height
	GrURational mFrameTime = { 0, 1 };
	fourcc_t mVideoCodecFourCC = 0;
	
	i32_t mReadStartFrameIndex = 0;
	i32_t mReadEndFrameIndex = 0;
	i32_t mCurrentFrameIndex = 0;
	i32_t mLastFrameIndex = 0;

	GrSignal *mAudioBuffer = nullptr;
	i32_t mAudioSampleRate = 44100;
	i32_t mAudioChannelCount = 2;

	bool _mRunning = false;
	GrMovieEncoderCallbackFunction _mProgressCallbackFunction = nullptr;
	void *_mProgressCallbackRef = nullptr;
    
    GrString mMovieFilePathFormatString;

	
public:
	GrMovieEncoder() noexcept;
	virtual ~GrMovieEncoder() noexcept;
	
	virtual const char *className() const noexcept { return "GrMovieEncoder"; }


	gr_err_t setUp(const GrString &filePath, i32_t frameWidth, i32_t frameHeight, u32_t frameTimeNumerator, u32_t frameTimeDenominator, VideoCodecType videoCodecType, i32_t readStartFrameIndex, i32_t readEndFrameIndex) noexcept;
    
    gr_err_t _initFrame() noexcept;

	gr_err_t setProgressCallback(GrMovieEncoderCallbackFunction function, void *ref) noexcept;
	gr_err_t checkForError() noexcept;

	void setAudioBuffer(GrSignal *audioBuffer) noexcept;
	
	
	virtual gr_err_t start();
    bool isRunning() { return _mRunning; }
	virtual gr_err_t encodeFrame(GrImage *image);
	virtual gr_err_t finish();

    GrImage *frame() const noexcept { return mFrame; }
	i32_t frameWidth() { return mFrameWidth; }
	i32_t frameHeight()  { return mFrameHeight; }

	r64_t frameTime() { return mFrameTime.real64(); }
	void setFrameTime(u32_t numerator, u32_t denominator) {
		mFrameTime.mN = numerator;
		mFrameTime.mD = denominator;
	}

	i32_t currentFrameIndex()  { return mCurrentFrameIndex; }
    i32_t lastFrameIndex()  { return mLastFrameIndex; }
    i32_t frameCount()  { return mLastFrameIndex + 1; }
    i32_t readFrameIndex()  { return mCurrentFrameIndex + mReadStartFrameIndex; }
	void *progressCallbackRef() { return _mProgressCallbackRef; }
    

    virtual gr_err_t encodeFrames(const GrString &pathFormat) noexcept { return Gr::ERR_DUMMY_VIRTUAL_METHOD_CALLED; }
    static void _encodeFramesCallback(GrMovieEncoder *encoder);
    gr_err_t _encodeFrameWorker() noexcept;
};



#endif  /* __GrMovieEncoder_h__ */
