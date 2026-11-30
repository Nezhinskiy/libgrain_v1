//
//  GrFFmpegMovieDecoder.cpp
//  GrLib
//
//  Created by Roald Christesen on 17.02.16.
//  Copyright 2012
//

//	References:
//	https://blogs.gentoo.org/lu_zero/2016/03/29/new-avcodec-api/

#include "GrFFmpegMovieDecoder.h"
#include "GrQTMovieAtom.h"
#include "GrMovieFrame.h"
#include "GrPixelFormat.h"
#include "GrApp.h"



GrFFmpegMovieDecoder::GrFFmpegMovieDecoder(GrMovieFile *movieFile) : GrMovieDecoder(movieFile) {

	printf("a\n");
	if (movieFile) {
		if (movieFile->isMXF() || movieFile->isMPEG4())
			mMovieFileValidity = true;
	}
	printf("b mMovieFileValidity: %d\n", mMovieFileValidity);

	mAVFormatContext = avformat_alloc_context();
	mAVCodecContext = nullptr;
	mAVCodecParameters = nullptr;
	mAVCodec = nullptr;;
	mAVVideoStream = nullptr;
	mAVVideoFrame = nullptr;
	mAVVideoPixelFormat = AV_PIX_FMT_NONE;
	mVideoStreamIndex = -1;
	
	printf("c\n");
	
	GrApp::checkFFMPEG();
	printf("d\n");
}



GrFFmpegMovieDecoder::~GrFFmpegMovieDecoder() {
	
	// TODO: all resources released?
	
	if (mAVVideoFrame)
		av_frame_free((AVFrame **)&mAVVideoFrame);
	
	if (mAVCodecContext)
		avcodec_close((AVCodecContext *)mAVCodecContext);

	if (mAVFormatContext) {
		avformat_close_input((AVFormatContext **)&mAVFormatContext);
		avformat_free_context((AVFormatContext *)mAVFormatContext);
	}
}



/* TODO: ...
void GrFFmpegMovieDecoder::writeLog(const char *name, i16_t indent, FILE *stream) const noexcept {
	
	GrMovieDecoder::writeLog(name ? name : getClassName(), indent, stream);

	GrLog log(stream, indent + 1);

	log.int32("mVideoStreamIndex", mVideoStreamIndex);
	log.rational("mVideoTimeBase", mVideoTimeBase);

	log.int64("mVideoDuration", mVideoDuration);
	log.int64("mVideoStartTime", mVideoStartTime);

	log.rational("mVideoAverageFrameRate", mVideoAverageFrameRate);
	log.rational("mSampleAspectRatio", mSampleAspectRatio);
	
	if (mAVCodecContext) {

		log.str("mAVCodecContext");
		log.right();
		
		log.int32("color_primaries", mAVCodecContext->color_primaries);
		log.int32("color_trc", mAVCodecContext->color_trc);
		log.int32("colorspace", mAVCodecContext->colorspace);
		log.int32("color_range", mAVCodecContext->color_range);
		log.int32("chroma_sample_location", mAVCodecContext->chroma_sample_location);
	}
}
*/



void GrFFmpegMovieDecoder::scan() {
		
	mScanErrCode = Gr::ERR_NONE;

	mVideoStreamIndex = -1;
	mAVVideoStream = nullptr;
	mVideoFrameCount = 0;
	mVideoTimeBase.mNumerator = 0;
	mVideoTimeBase.mDenominator = 1;
	mVideoDuration = 0;
	
	mAVCodec = nullptr;

	
	AVFormatContext *_avFormatContext = (AVFormatContext *)mAVFormatContext;
	AVStream *_avVideoStream = (AVStream *)mAVVideoStream;
	AVCodecContext *_avCodecContext = (AVCodecContext *)mAVCodecContext;
	AVCodecParameters *_avCodecParameters = (AVCodecParameters *)mAVCodecParameters;
	AVCodec *_avCodec = (AVCodec *)mAVCodec;
	
	try {
		if (!mMovieFile)
			GR_THROW(Gr::ERR_FILE_NO_HANDLE);
		
		if (!mMovieFile->canRead())
			GR_THROW(Gr::ERR_FILE_CANT_READ);

		if (!_avFormatContext)
			GR_THROW(ERR_NO_FORMAT_CONTEXT);


		// Open video file
		
		if (avformat_open_input(&_avFormatContext, mMovieFile->getFilePath(), 0, NULL) != 0)
			GR_THROW(ERR_AVFORMAT_OPEN_INPUT_FAILED);
		
		
		// Retrieve stream information
		
		if (avformat_find_stream_info(_avFormatContext, NULL) < 0)
			GR_THROW(ERR_AVFORMAT_FIND_STREAM_FAILED);
		

		// Find the first video stream
		
		int i = 0;
		mVideoStreamIndex = -1;
		for(i = 0; i < _avFormatContext->nb_streams; i++) {
			if (_avFormatContext->streams[i]->codecpar->codec_type == AVMEDIA_TYPE_VIDEO) {	// TODO: Check
//			if (_avFormatContext->streams[i]->codec->codec_type == AVMEDIA_TYPE_VIDEO) {	// TODO: Deprecated version
				mVideoStreamIndex = i;
				break;
			}
		}
		
		
		if (mVideoStreamIndex >= 0) {

			// Get info about the video stream

			mAVVideoStream = _avVideoStream = _avFormatContext->streams[mVideoStreamIndex];
			if (hasVideoStream()) {
				mVideoFrameCount = _avVideoStream->nb_frames;
				mVideoTimeBase.mNumerator = _avVideoStream->time_base.num;
				mVideoTimeBase.mDenominator = _avVideoStream->time_base.den;
				mVideoDuration = _avVideoStream->duration;
				mVideoStartTime = _avVideoStream->start_time;
				mVideoAverageFrameRate.mNumerator = _avVideoStream->avg_frame_rate.num;
				mVideoAverageFrameRate.mDenominator = _avVideoStream->avg_frame_rate.den;
			
				mMovieFile->setFPS(mVideoAverageFrameRate.mNumerator, mVideoAverageFrameRate.mDenominator);
			
				if (mVideoFrameCount <= 0) {

					// Compute, TODO: Is this correct?

					mVideoFrameCount = (i64_t)(round((r64_t)mVideoDuration /
						((r64_t)mVideoAverageFrameRate.mNumerator / mVideoAverageFrameRate.mDenominator) /
						((r64_t)mVideoTimeBase.mNumerator / mVideoTimeBase.mDenominator)));
				}

				mMovieFile->setFrameCount((i32_t)mVideoFrameCount);

			
				// Get a pointer to the codec context for the video stream

				mAVCodecContext = _avCodecContext = _avVideoStream->codec;	// TODO: deprecated
				mAVCodecParameters = _avCodecParameters = _avVideoStream->codecpar;
				if (!_avCodecContext)
					GR_THROW(Gr::ERR_FATAL);
				
				
				mVideoWidth = _avCodecContext->width;
				mVideoHeight = _avCodecContext->height;
			
				mMovieFile->setFrameWidth(mVideoWidth);
				mMovieFile->setFrameHeight(mVideoHeight);

			
				mSampleAspectRatio.mNumerator = _avVideoStream->sample_aspect_ratio.num;
				mSampleAspectRatio.mDenominator = _avVideoStream->sample_aspect_ratio.den;


				// Find the decoder for the video stream
				mAVCodec = _avCodec = avcodec_find_decoder(_avCodecContext->codec_id);
				if (!_avCodec)
					GR_THROW(ERR_UNSUPPORTED_CODEC);

				// Open codec
				if (avcodec_open2(_avCodecContext, _avCodec, NULL) < 0)
					GR_THROW(ERR_CODEC_OPEN_FAILED);
			}
		}
	}
	catch (gr_err_t excValue) {
		mScanErrCode = excValue;
	}
	catch (...) {
		mScanErrCode = Gr::ERR_UNKNOWN;
	}
	
	if (mScanErrCode) {
		addError(Gr::ERR_UNKNOWN, "GrFFmpegMovieDecoder::scan()");
		throw mScanErrCode;
	}
	
// TODO:!!!!!
//	GrURational mFrameTime;
//	r32_t mDurationSec;

	mScanDone = true;
}



void GrFFmpegMovieDecoder::buildTracks() {

}



i32_t GrFFmpegMovieDecoder::getVideoFrameCount() {
	return (i32_t)mVideoFrameCount;
}



// TODO: raus!!!
#if XXXX
void GrFFmpegMovieDecoder::readVideoFrame2(u32_t frameIndex, GrMovieFrame *outFrame) {

	AVPacket packet;
	bool frameFinished = false;

	AVFormatContext *_avFormatContext = (AVFormatContext *)mAVFormatContext;
	AVCodecContext *_avCodecContext = (AVCodecContext *)mAVCodecContext;
	AVStream *_avVideoStream = (AVStream *)mAVVideoStream;
	AVFrame *_avVideoFrame = (AVFrame *)mAVVideoFrame;
	

	// Allocate video frame, if necessary

	if (!mAVVideoFrame)
		mAVVideoFrame = _avVideoFrame = av_frame_alloc();

//	TODO: How to seek the exact frame / keyframe ...

	i64_t timeBase = (i64_t)(_avVideoStream->time_base.num * AV_TIME_BASE) / (i64_t)_avVideoStream->time_base.den;
	i64_t seekTarget = (i64_t)(frameIndex) * timeBase * (_avVideoStream->time_base.den / _avVideoStream->avg_frame_rate.num);
	int errCode = av_seek_frame(_avFormatContext, -1, seekTarget, AVSEEK_FLAG_FRAME);
//	i64_t seekTarget = ((i64_t)frameIndex * _avVideoStream->r_frame_rate.den * _avVideoStream->time_base.den) / (i64_t)(_avVideoStream->r_frame_rate.num) * _avVideoStream->time_base.num;
//	int errCode = av_seek_frame(_avFormatContext, -1, seekTarget, AVSEEK_FLAG_FRAME);

//	iSuccess = av_seek_frame(m_pAVFmtCtx, m_iVideo_Stream_idx,
//	iSeekTarget, iSeekFlag);

	
//	int seek_ts = frameIndex * _avVideoStream->time_base.den / _avVideoStream->time_base.num;
//	int errCode = av_seek_frame(_avFormatContext, mVideoStreamIndex, seek_ts, AVSEEK_FLAG_FRAME | AVSEEK_FLAG_ANY);
	printf("errCode = %d for frame = %d\n", errCode, frameIndex);
//	}

	
	i32_t packetIndex = 0;
	while (!frameFinished && av_read_frame(_avFormatContext, &packet) >= 0) {
		
		printf("decode packetIndex = %d for frame = %d\n", packetIndex, frameIndex);

		
		// Is this a packet from the video stream?
		if (packet.stream_index == mVideoStreamIndex) {

			int ret = avcodec_send_packet(_avCodecContext, (const AVPacket *)&packet);
			printf("... ret 1 = %d\n", ret);

			// Decode video frame
			
			// In particular, we don't expect AVERROR(EAGAIN), because we read all
			// decoded frames with avcodec_receme_frame() until done.
			if (ret == AVERROR_EOF)
				break;

			if (ret < 0)
				GR_THROW(ERR_AVERR_EOF);

			ret = avcodec_receive_frame(_avCodecContext, _avVideoFrame);
			printf("... ret 2 = %d\n", ret);
			if (ret < 0 && ret != AVERROR(EAGAIN) && ret != AVERROR_EOF)
				GR_THROW(ERR_RECEIVE_FRAME_FAILED);

			if (ret >= 0)
				frameFinished = true;

/* TODO: Deprecated version
			// Decode video frame
 i32_t nres = avcodec_decode_video2(_avCodecContext, _avVideoFrame, &frameFinished, &packet);
			if (nres < 0)
				GR_THROW(Gr::ERR_MOVIE_FRAME_READ_FAILED);
*/

			// Did we get a video frame?
//			if (frameFinished || true) {
				
			AVPacket emptyPacket;
			av_init_packet(&emptyPacket);
			emptyPacket.data = NULL;
			emptyPacket.size = 0;
			emptyPacket.stream_index = packet.stream_index;

			printf("... _avVideoFrame->format = %d ... %d\n", _avVideoFrame->format, mAVVideoPixelFormat);
			printf("... _avVideoFrame->width = %d ... %d\n", _avVideoFrame->width, mVideoWidth);
			printf("... _avVideoFrame->height = %d ... %d\n", _avVideoFrame->height, mVideoHeight);


//			if (_avVideoFrame->format != mAVVideoPixelFormat &&
			if ( _avVideoFrame->width == mVideoWidth &&
				_avVideoFrame->height == mVideoHeight) {

				printf("... yes 1\n");
				
				if (mAVVideoPixelFormat == AV_PIX_FMT_NONE) {

					// First time change, initialize 'mVideoFrame'

					GrPixelFormat *pixelFormat = GrPixelFormat::getFormatPtr(GrTechProvider::FFMPEG, _avVideoFrame->format);
					if (!pixelFormat) {
						printf("... mist 1\n");
						GR_THROW(Gr::ERR_MOVIE_FRAME_UNKNOWN_PIXEL_FORMAT);
					}

					mVideoPixelFormat = *pixelFormat;
					mAVVideoPixelFormat = _avVideoFrame->format;
				}
				else {
					printf("... mist 2\n");
//					GR_THROW(Gr::ERR_MOVIE_FRAME_PIXEL_FORMAT_CHANGED);
				}
					
				
				i32_t chromaSubsampleMode = mVideoPixelFormat.getChromaSubsampleMode();
				i32_t planeCount = mVideoPixelFormat.getPlaneCount();

				printf("planeCount = %d, chromaSubsampleMode = %d\n", planeCount, chromaSubsampleMode);
			
				if (planeCount > 1) {

					i32_t lineSize[4];
					for (i32_t planeIndex = 0; planeIndex < planeCount; planeIndex++)
						lineSize[planeIndex] = _avVideoFrame->linesize[planeIndex];

					outFrame->setUp(_avVideoFrame->width, _avVideoFrame->height, &mVideoPixelFormat, lineSize);

					if (chromaSubsampleMode == 420) {
							
						for (i32_t planeIndex = 0; planeIndex < planeCount; planeIndex++) {
							u8_t *d = outFrame->getPlanePtr(planeIndex);
							if (d) {
								u8_t *s = (u8_t *)_avVideoFrame->data[planeIndex];
								size_t lineSize = _avVideoFrame->linesize[planeIndex];
								if (planeIndex < 1)
									memcpy(d, s, lineSize * _avVideoFrame->height);
								else
									memcpy(d, s, lineSize * _avVideoFrame->height / 2);
							}
						}
					}
					else if (chromaSubsampleMode == 422 || chromaSubsampleMode == 4444) {
							
						for (i32_t planeIndex = 0; planeIndex < planeCount; planeIndex++) {
							u8_t *d = outFrame->getPlanePtr(planeIndex);
							if (d) {
								u8_t *s = (u8_t *)_avVideoFrame->data[planeIndex];
								size_t lineSize = _avVideoFrame->linesize[planeIndex];
								memcpy(d, s, lineSize * _avVideoFrame->height);
							}
						}
					}
				}
			}
		}

		packetIndex++;
	}

	// Free the packet that was allocated by av_read_frame
	av_packet_unref(&packet);
}
#endif



gr_err_t GrFFmpegMovieDecoder::readVideoFrame(u32_t frameIndex, GrMovieFrame* outFrame) noexcept {

	/*
		References:
		https://stackoverflow.com/questions/20734814/ffmpeg-av-seek-frame-with-avseek-flag-any-causes-grey-screen
	*/

	if (!outFrame)
		return Gr::ERR_BAD_ARGS;

	// Allocate video frame, if necessary

	if (!mAVVideoFrame) {
		mAVVideoFrame = av_frame_alloc();
		if (!mAVVideoFrame)
			return Gr::ERR_MEM_CANT_ALLOCATE;
	}

	
	AVFormatContext *_avFormatContext = (AVFormatContext *)mAVFormatContext;
	AVStream *_avVideoStream = (AVStream *)mAVVideoStream;
	AVCodecContext *_avCodecContext = (AVCodecContext *)mAVCodecContext;
	AVCodecParameters *_avCodecParameters = (AVCodecParameters *)mAVCodecParameters;
	AVCodec *_avCodec = (AVCodec *)mAVCodec;
	AVFrame *_avVideoFrame = (AVFrame *)mAVVideoFrame;


	r64_t fps = getFPS(mAVVideoStream);


	if (mDebugLevel > 0) {
		printf("_avVideoStream->time_base = %d/%d\n",
			   _avVideoStream->time_base.num, _avVideoStream->time_base.den);
		printf("_avVideoStream->avg_frame_rate = %d/%d\n",
			   _avVideoStream->avg_frame_rate.num, _avVideoStream->avg_frame_rate.den);

		printf("_avVideoStream->start_time = %lld\n", _avVideoStream->start_time);
		printf("_avVideoStream->duration = %lld\n", _avVideoStream->duration);
		printf("_avVideoStream->nb_frames = %lld\n", _avVideoStream->nb_frames);
		printf("fps = %f\n", fps);
	}


	// HACK:
	// It could happen, that avg_frame_rate does not contain valid data, i.e. when avg_frame_rate.num is 0
	// The following code tries to fix it

	if (_avVideoStream->avg_frame_rate.num == 0) {
		if ((fps - round(fps)) < 0.0001) {
			_avVideoStream->avg_frame_rate.den = 1;
			_avVideoStream->avg_frame_rate.num = round(fps);
		}
		else {
			_avVideoStream->avg_frame_rate.den = 1000;
			_avVideoStream->avg_frame_rate.num = round(fps * 1000.0);
		}

		if (mDebugLevel > 0) {
			printf("corrected _avVideoStream->avg_frame_rate = %d/%d\n",
				   _avVideoStream->avg_frame_rate.num, _avVideoStream->avg_frame_rate.den);
		}
	}

	i64_t timeBase = (i64_t)_avVideoStream->time_base.num * AV_TIME_BASE / (i64_t)_avVideoStream->time_base.den;


	i64_t dtsForFrame = 0;
	if (_avVideoStream->nb_frames == 0)
		dtsForFrame = frameIndex;
	else
		dtsForFrame = frameIndex * _avVideoStream->duration / _avVideoStream->nb_frames;

	if (frameIndex != mCurrentVideoFrameIndex + 1) {

		// Must seek the frame

		i32_t err = av_seek_frame(_avFormatContext, mVideoStreamIndex, dtsForFrame, AVSEEK_FLAG_BACKWARD);	// TODO: How to guarantee that all Frames are founr correctly? I-/and P-frames
		if (err) {
			if (mDebugLevel > 0)
				printf("av_seek_frame error = %d\n", err);
			return ERR_AVSEEK_FRAME_FAILED;
		}

		avcodec_flush_buffers(_avVideoStream->codec);
	}


	AVPacket packet;
	i32_t packetIndex = 0;
	bool frameFinished = false;
	i32_t backwardSeekFrameCount = -1;
	i64_t dtsCurrent = -1;

	while (!frameFinished && av_read_frame(_avFormatContext, &packet) >= 0) {
		
		// Is this a packet from the video stream?

		if (packet.stream_index == mVideoStreamIndex) {

			if (dtsCurrent != packet.dts) {
				dtsCurrent = packet.dts;
				backwardSeekFrameCount++;
			}

			if (mDebugLevel > 0)
				printf("av_read_frame frameIndex = %d, packetIndex = %d, packet.dts = %lld, dtsForFrame = %lld\n",
					frameIndex, packetIndex, packet.dts, dtsForFrame);


			i32_t err = avcodec_send_packet(_avCodecContext, (const AVPacket*)&packet);
			if (err) {
				if (mDebugLevel > 0)
					printf("avcodec_send_packet error = %d\n", err);
				return ERR_AVSEND_PACKET_FAILED;
			}


			// Decode video frame
			
			// In particular, we don't expect AVERROR(EAGAIN), because we read all
			// decoded frames with avcodec_receive_frame() until done.

			err = avcodec_receive_frame(_avCodecContext, _avVideoFrame);
			if (err < 0 && err != AVERROR(EAGAIN) && err != AVERROR_EOF) {
				if (mDebugLevel > 0)
					printf("avcodec_receive_frame error = %d\n", err);
				return ERR_RECEIVE_FRAME_FAILED;
			}

			if (err == 0 && packet.dts >= dtsForFrame)
				frameFinished = true;

			if (mDebugLevel > 0) {
				// TODO: Important informations about the frame

				printf("mAVVideoFrame->format = %d\n", _avVideoFrame->format);
				printf("mAVVideoPixelFormat = %d\n", mAVVideoPixelFormat);
				printf("mAVVideoFrame->width = %d\n", _avVideoFrame->width);
				printf("mAVVideoFrame->height = %d\n", _avVideoFrame->height);
				printf("mAVVideoFrame->color_range = %d\n", _avVideoFrame->color_range);
				printf("mAVVideoFrame->color_primaries = %d\n", _avVideoFrame->color_primaries);
				printf("mAVVideoFrame->color_trc = %d\n", _avVideoFrame->color_trc);
				printf("mAVVideoFrame->colorspace = %d\n", _avVideoFrame->colorspace);
				printf("mAVVideoFrame->chroma_location = %d\n", _avVideoFrame->chroma_location);
			}

			if (_avVideoFrame->width == mVideoWidth && _avVideoFrame->height == mVideoHeight && frameFinished) {

				if (mDebugLevel > 0)
					printf("frameFinished\n");
				
				if (mAVVideoPixelFormat == AV_PIX_FMT_NONE) {

					// First time change, initialize 'mVideoFrame'

					GrPixelFormat* pixelFormat = GrPixelFormat::getFormatPtr(GrTechProvider::FFMPEG, _avVideoFrame->format);
					if (!pixelFormat) {
						return ERR_UNKNOWN_PIXEL_FORMAT;
					}

					mVideoPixelFormat = *pixelFormat;
					mAVVideoPixelFormat = _avVideoFrame->format;
				}
					
				
				i32_t chromaSubsampleMode = mVideoPixelFormat.getChromaSubsampleMode();
				i32_t planeCount = mVideoPixelFormat.getPlaneCount();

				if (mDebugLevel > 0)
					printf("planeCount = %d, chromaSubsampleMode = %d\n",
						planeCount, chromaSubsampleMode);
			
				if (planeCount > 1) {

					i32_t lineSize[4];
					for (i32_t planeIndex = 0; planeIndex < planeCount; planeIndex++)
						lineSize[planeIndex] = _avVideoFrame->linesize[planeIndex];

					outFrame->setUp(_avVideoFrame->width, _avVideoFrame->height, &mVideoPixelFormat, lineSize);

					if (chromaSubsampleMode == 420) {
							
						for (i32_t planeIndex = 0; planeIndex < planeCount; planeIndex++) {
							u8_t* d = outFrame->getPlanePtr(planeIndex);
							if (d) {
								u8_t* s = _avVideoFrame->data[planeIndex];
								size_t lineSize = _avVideoFrame->linesize[planeIndex];
								if (planeIndex < 1)
									memcpy(d, s, lineSize * _avVideoFrame->height);
								else
									memcpy(d, s, lineSize * _avVideoFrame->height / 2);
							}
						}
					}
					else if (chromaSubsampleMode == 422 || chromaSubsampleMode == 444 || chromaSubsampleMode == 4444) {
							
						for (i32_t planeIndex = 0; planeIndex < planeCount; planeIndex++) {
							u8_t* d = outFrame->getPlanePtr(planeIndex);
							if (d) {
								u8_t* s = _avVideoFrame->data[planeIndex];
								size_t lineSize = _avVideoFrame->linesize[planeIndex];
								memcpy(d, s, lineSize * _avVideoFrame->height);
							}
						}
					}
				}
			}
		}

		packetIndex++;
	}

	if (backwardSeekFrameCount > mMaxBackwardSeekFrameCount)
		mMaxBackwardSeekFrameCount = backwardSeekFrameCount;

	// Free the packet that was allocated by av_read_frame
	av_packet_unref(&packet);

	mCurrentVideoFrameIndex = frameIndex;

	return Gr::SUCCESS;
}



r64_t GrFFmpegMovieDecoder::getFPS(void* stream) noexcept {

	r64_t fps = 0.0;

	AVStream *avStream = (AVStream *)stream;
	if (avStream) {

		if (avStream->avg_frame_rate.num > 0) {
			fps = (r64_t)avStream->avg_frame_rate.num / avStream->avg_frame_rate.den;
		}
		else if (avStream->time_base.num > 0) {
			fps = (r64_t)avStream->time_base.den / avStream->time_base.num;
			if (avStream->nb_frames > 0 && avStream->duration > 0) {
				fps = fps / avStream->duration * avStream->nb_frames;
			}
		}
	}

	return fps;
}


i64_t GrFFmpegMovieDecoder::frameIndexToPts(void* stream, i32_t frameIndex) noexcept  {

	r64_t fps = getFPS(stream);
	AVStream *avStream = (AVStream *)stream;
	return (int64_t(frameIndex) * fps * avStream->time_base.den) / avStream->time_base.num;
}
