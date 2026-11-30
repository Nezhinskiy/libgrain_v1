//
//  GrFFmpegMovieDecoder.h
//  GrLib
//
//  Created by Roald Christesen on 17.02.16.
//  Copyright 2012
//

#ifndef __GrFFmpegMovieDecoder_h__
#define __GrFFmpegMovieDecoder_h__

#include "Gr.h"
#include "GrMovieDecoder.h"
#include "GrDimension.h"



class GrMovieFrame;



class GrFFmpegMovieDecoder : public GrMovieDecoder {

public:
	enum {

		ERR_SCAN_FAILED = Gr::ERR_SPECIFIC,

		ERR_NO_FORMAT_CONTEXT,

		ERR_AVFORMAT_OPEN_INPUT_FAILED,
		ERR_AVFORMAT_FIND_STREAM_FAILED,
		ERR_UNSUPPORTED_CODEC,
		ERR_CODEC_OPEN_FAILED,
		ERR_AVERR_EOF,
		ERR_RECEIVE_FRAME_FAILED,
		ERR_AVSEEK_FRAME_FAILED,
		ERR_AVSEND_PACKET_FAILED,
		ERR_UNKNOWN_PIXEL_FORMAT,
				
		ERR_AUDIO_TO_MANY_AUDIO_TRACKS,
		
	};
	
	enum {
		AUDIO_TRACKS_MAX_COUNT = 16
	};
	
protected:
	void *mAVFormatContext = nullptr;		// AVFormatContext
	void *mAVCodecContext = nullptr;		// AVCodecContext
	void *mAVCodecParameters = nullptr;		// AVCodecParameters
	void *mAVCodec = nullptr;				// AVCodec
	void *mAVVideoStream = nullptr;			// AVStream
	void *mAVVideoFrame = nullptr;			// AVFrame
	i32_t mAVVideoPixelFormat = -1;			// AV_PIX_FMT_NONE

	i32_t mVideoStreamIndex = -1;
	GrRational mVideoTimeBase;
	i64_t mVideoDuration = 0;
	i64_t mVideoStartTime = 0;
	GrRational mVideoAverageFrameRate;
	GrRational mSampleAspectRatio;

	i32_t mCurrentVideoFrameIndex = -1;
	i32_t mDebugLevel = 0;


public:
	GrFFmpegMovieDecoder(GrMovieFile *movieFile);
	virtual ~GrFFmpegMovieDecoder();

	virtual const char *getClassName() const noexcept { return "GrFFmpegMovieDecoder"; }

	
	bool hasVideoStream() { return mAVVideoStream != nullptr; }

	
	virtual void scan();
	virtual void buildTracks();

	virtual i32_t getVideoFrameCount();

	virtual gr_err_t readVideoFrame(u32_t frameIndex, GrMovieFrame *outFrame) noexcept;
	
	r64_t getFPS(void* stream) noexcept;
	i64_t frameIndexToPts(void* stream, i32_t frameIndex) noexcept;
};



#endif
