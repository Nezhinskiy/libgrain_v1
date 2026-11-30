//
//  GrMovieFile.cpp
//  GrLib
//
//  Created by Roald Christesen on 08.02.16.
//

#include "GrMovieFile.h"
#include "GrApp.h"
#include "GrMovieDecoder.h"
#include "GrMovieEncoder.h"
#include "GrQTMovieDecoder.h"



GrMovieFile::GrMovieFile(const GrString &filePath) : GrFile(filePath) {
}



GrMovieFile::~GrMovieFile() {

	delete mEncoder;
	delete mDecoder;
}



void GrMovieFile::start(i32_t flags) {

    gr_err_t result = Gr::SUCCESS;

    try {
        
        GrFile::start(flags);
        
        mContainerType = ContainerType::Undefined;

        mFrameWidth = 0;        // Final frame dimension is unknown
        mFrameHeight = 0;
        setFrameTime(0, 1);
        mFrameCount = 0;
        setFps(0, 1);
        mDurationSec = 0.0;

        mEncoder = nullptr;
        mDecoder = nullptr;
        
        if (mReadFlag == true) {
            guessFormat();
        }
    }
    catch (gr_err_t excValue) {
        result = excValue;
    }
    catch (...) {
        result = Gr::ERR_UNKNOWN;
    }


    Gr::exc(result != Gr::SUCCESS, result);
}


/* TODO:
void GrMovieFile::writeLog(const char *name, i16_t indent, FILE *stream) const noexcept {
	
	GrFile::writeLog(name ? name : className(), indent, stream);

	GrLog log(stream, indent + 1);
	
	log.str("containerTypeName", getContainerTypeName());
	log.int32("mFrameWidth", mFrameWidth);
	log.int32("mFrameHeight", mFrameHeight);
	log.uRational("mFPS", mFPS);
	log.uRational("mFrameTime", mFrameTime);
	log.int32("mFrameCount", mFrameCount);
}
*/



bool GrMovieFile::guessFormat() noexcept {
	
	try {
	
		checkBeforeReading();

		u8_t buffer[16];
		setPos(0);
		read(16, buffer);

//		GrLogUInt8ArrayHex(stdout, 0, "HEADER", 16, buffer);	TODO:!!!!!


		// Find the container type
	
		mContainerType = ContainerType::Undefined;
	
		if (GrFile::hasMXFSignature())
			mContainerType = ContainerType::MXF;
		else if (GrFile::hasMPEG4Signature())
			mContainerType = ContainerType::MPEG4;
		else if (GrFile::hasQuickTimeSignature())
			mContainerType = ContainerType::QuickTime;
		else
            Gr::exc(Gr::ERR_SPECIFIC);
	}
	catch (gr_err_t excValue) {
		return false;
	}
	catch (...) {
		return false;
	}
	

    /*
     
     // TODO:!!!!
	GrApp::checkFFMPEG();
		
	try {

		AVFormatContext *avFormatContext = avformat_alloc_context();
		if (avformat_open_input(&avFormatContext, mFilePath, NULL, NULL) != 0)
            Gr::exc(Gr::ERR_SPECIFIC + 1);

		if (avformat_find_stream_info(avFormatContext, NULL) < 0)
            Gr::exc(Gr::ERR_SPECIFIC + 2);
		
		i32_t streamCount = avFormatContext->nb_streams;
		
		/// Find the first video stream

		int videoStreamIndex = -1;
		for (i32_t i = 0; i < streamCount; i++) {
			
			if (avFormatContext->streams[i]->codecpar->codec_type == AVMEDIA_TYPE_VIDEO) {
//			if (avFormatContext->streams[i]->codec->codec_type == AVMEDIA_TYPE_VIDEO) {
				videoStreamIndex = i;
				break;
			}
		}
		
		if (videoStreamIndex < 0)
            Gr::exc(Gr::ERR_SPECIFIC + 3);
			
		AVStream *videoStream = avFormatContext->streams[videoStreamIndex];
		if (!videoStream)
            Gr::exc(Gr::ERR_SPECIFIC + 4);
		
		mFrameWidth = videoStream->codecpar->width;
		mFrameHeight = videoStream->codecpar->height;

		// r64_t streamFrameDuration = (r64_t)videoStream->time_base.num / videoStream->time_base.den;

		mFPS.mNumerator = videoStream->avg_frame_rate.num;
		mFPS.mDenominator = videoStream->avg_frame_rate.den;

		i64_t frameCount = videoStream->nb_frames;

		if (frameCount > 0) {
			mFrameCount = (i32_t)frameCount;
			mDurationSec = (r64_t)mFrameCount / mFPS.getValue();
		}
		else {
			mDurationSec = (r64_t)videoStream->duration / mFPS.getValue();	// TODO: Check!!!
			mFrameCount = (i32_t)videoStream->duration / mFPS.mDenominator;
		}

		avformat_close_input(&avFormatContext);
		avformat_free_context(avFormatContext);
			
	}
	catch (gr_err_t excValue) {
		printf(".. ERROR: %d\n", excValue);	// TODO:!!!!
	}
	catch (...) {
		printf(".. ERROR\n");	// TODO:!!!!
	}
     */

	return true;
}



const char *GrMovieFile::containerTypeName(ContainerType containerType) noexcept {

	switch (containerType) {
		case ContainerType::MXF: return "MXF";
		case ContainerType::QuickTime: return "QuickTime";
		case ContainerType::MPEG4: return "MPEG4";
		default: return "Undefined";
	}
}



GrMovieDecoder *GrMovieFile::decoder() {
	
	if (!mDecoder) {
		switch (mContainerType) {
			case ContainerType::MPEG4:
            case ContainerType::MXF:
//				mDecoder = new GrFFmpegMovieDecoder(mFilePath); // TODO: !!!!
				break;
			
			case ContainerType::QuickTime:
				mDecoder = new GrQTMovieDecoder(mFilePath);
				break;

			default:
				break;
		}
	}
	
    Gr::exc(!mDecoder, Gr::ERR_MOVIE_CANT_GET_DECODER);
	
	return mDecoder;
}



gr_err_t GrMovieFile::saveAudioToCAF(const char *inputMovieFilePath, const char *outputAudioFilePath) {

    NSString *inputPath = [[NSString alloc] initWithUTF8String:inputMovieFilePath];
    NSURL *inputURL = [NSURL fileURLWithPath:inputPath];

    AVAsset *videoAsset = [AVAsset assetWithURL:inputURL];
    AVMutableComposition *audioAsset = [AVMutableComposition composition];
        
    AVMutableCompositionTrack *outputCompositionTrack;
    outputCompositionTrack = [audioAsset addMutableTrackWithMediaType:AVMediaTypeAudio preferredTrackID:kCMPersistentTrackID_Invalid];
    [outputCompositionTrack insertTimeRange:CMTimeRangeMake(kCMTimeZero, videoAsset.duration)
                                    ofTrack:[[videoAsset tracksWithMediaType:AVMediaTypeAudio] objectAtIndex:0]
                                     atTime:kCMTimeZero
                                      error:nil];

    AVAssetExportSession *exportSession = [[AVAssetExportSession alloc] initWithAsset:audioAsset presetName:AVAssetExportPresetPassthrough];
    exportSession.outputFileType = AVFileTypeCoreAudioFormat;

    NSString *outputPath = [[NSString alloc] initWithUTF8String:outputAudioFilePath];
    exportSession.outputURL = [NSURL fileURLWithPath:outputPath];
                
    [exportSession exportAsynchronouslyWithCompletionHandler:^{
        AVAssetExportSessionStatus status = exportSession.status;
        NSLog(@"exportAsynchronouslyWithCompletionHandler: %li\n", (long)status);

        if (status == AVAssetExportSessionStatusFailed) {
            NSLog(@"FAILURE: %@\n", exportSession.error);
        } else if (status == AVAssetExportSessionStatusCompleted) {
            NSLog(@"SUCCESS!\n");
        }
    }];
    
    bool run = true;
    while (run) {
        switch (exportSession.status) {
            case AVAssetExportSessionStatusUnknown:
            case AVAssetExportSessionStatusWaiting:
            case AVAssetExportSessionStatusExporting:
            case AVAssetExportSessionStatusCompleted:
            case AVAssetExportSessionStatusCancelled:
                break;

            case AVAssetExportSessionStatusFailed:
                run = false;
                break;
        }

        if ([exportSession progress] >= 1.0)
            run = false;
    }
    
//    [outputPath release];
//    [exportSession release];
//    [audioAsset release];
//    [videoAsset release];
//    [inputURL release];
//    [inputPath release];

    return Gr::SUCCESS;
}

