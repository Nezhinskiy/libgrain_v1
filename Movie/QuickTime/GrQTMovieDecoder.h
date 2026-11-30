//
//  GrQTMovieDecoder.h
//  GrLib
//
//  Created by Roald Christesen on 08.02.16.
//

#ifndef __GrQTMovieDecoder_h__
#define __GrQTMovieDecoder_h__

#include "Gr.h"
#include "GrMovieDecoder.h"
#include "GrDimension.h"
#include "GrString.h"

#import <AudioToolbox/AudioQueue.h>
#import <AudioToolbox/AudioFile.h>
#import <AudioToolbox/AudioConverter.h>
#import <AVFoundation/AVFoundation.h>
#import <CoreMedia/CoreMedia.h>



class GrQTMovieAtom;
class GrQTMovieTrack;
class GrMovieFrame;



class GrQTMovieDecoder : public GrMovieDecoder {    
    
protected:

    AVAsset *mAVAsset = nil;
    AVAssetReader *mAVAssetReader = nil;

    NSArray *mVideoTracks = nil;
    i32_t mVideoTrackCount = 0;
    AVAssetTrack *mFirstVideoTrack = nil;
    AVAssetReaderTrackOutput *mVideoTrackOutput = nil;
    bool mVideoTrackSelfContained = false;

    NSArray *mAudioTracks = nil;
    i32_t mAudioTrackCount = 0;
    AVAssetTrack *mFirstAudioTrack = nil;
    AVAssetReaderTrackOutput *mAudioTrackOutput = nil;

    GrDimensioni mVideoDimension;
    r64_t mVideoFrameRate = 0;
    r64_t mVideoDuration = 0;
    r64_t mVideoFrameCount = 0;

    fourcc_t mAudioFormatType = GR_FOURCC_UNDEFINED;
    fourcc_t mAudioFormatSubType = GR_FOURCC_UNDEFINED;
    r64_t mAudioDuration = 0;
    r64_t mAudioSampleRate = 0;

    bool mReadStarted = false;
    

public:
	GrQTMovieDecoder(const GrString &filePath);
	virtual ~GrQTMovieDecoder();

	virtual const char *className() const noexcept override { return "GrQTMovieDecoder"; }

    virtual i32_t videoFrameCount() noexcept override { return (i32_t)std::round(mVideoFrameCount); }

    
    virtual gr_err_t startReading(ReadFlags readFlags = ReadFlags::VideoAndAudio) noexcept override;
    
    virtual gr_err_t readNextVideoFrame(GrMovieDecoderNextVideoFrameAction action, void *infoPtr) noexcept override;
    virtual gr_err_t readNextAudioFrame(GrMovieDecoderNextAudioFrameAction action, void *infoPtr) noexcept override;
    virtual gr_err_t readSingleFrame(i32_t frameIndex) noexcept override;
};



#endif  /* __GrQTMovieDecoder_h__ */
