//
//  GrQTMovieDecoder.mm
//  GrLib
//
//  Created by Roald Christesen on 08.02.16.
//

#include "GrQTMovieDecoder.h"
#include "GrQTMovieAtom.h"
#include "GrQTMovieTrack.h"
#include "GrMovieFrame.h"
#include "Gr.h"
#include "GrDynamicBuffer.h"



GrQTMovieDecoder::GrQTMovieDecoder(const GrString &filePath) : GrMovieDecoder(filePath) {

    try {
        mAVAsset = [AVAsset assetWithURL:[NSURL fileURLWithPath:[NSString stringWithUTF8String:mFilePath.utf8()]]];
        Gr::exc(!mAVAsset, 1);

        NSError *error = nil;
        mAVAssetReader = [[AVAssetReader alloc] initWithAsset:mAVAsset error:&error];
        Gr::exc(!mAVAssetReader, 2);

        mVideoTracks = [mAVAsset tracksWithMediaType:AVMediaTypeVideo];
        if (mVideoTracks) {
            mVideoTrackCount = (i32_t)[mVideoTracks count];

            mFirstVideoTrack = [mVideoTracks objectAtIndex:0];
            Gr::exc(!mFirstVideoTrack, 3);

            mVideoTrackSelfContained = [mFirstVideoTrack isSelfContained];
            Gr::exc(!mVideoTrackSelfContained, 5);

            mVideoDimension.setCGSizeInt32([mFirstVideoTrack naturalSize]);
            mVideoFrameRate = [mFirstVideoTrack nominalFrameRate];

            CMTimeRange timeRange = [mFirstVideoTrack timeRange];
            mVideoDuration = (r64_t)CMTimeGetSeconds(timeRange.duration);
            mVideoFrameCount = mVideoDuration * mVideoFrameRate;
        }


        
        mAudioTracks = [mAVAsset tracksWithMediaType:AVMediaTypeAudio];
        if (mAudioTracks) {
            mAudioTrackCount = (i32_t)[mAudioTracks count];
            mFirstAudioTrack = [mAudioTracks objectAtIndex:0];
            Gr::exc(!mFirstAudioTrack, 6);

            CMAudioFormatDescriptionRef formatDescription = (__bridge CMFormatDescriptionRef)mFirstAudioTrack.formatDescriptions[0];
            mAudioFormatType = CMFormatDescriptionGetMediaType(formatDescription);
            mAudioFormatSubType = CMFormatDescriptionGetMediaSubType(formatDescription);

            char formatTypeStr[GR_FOURCC_STRING_LENGTH];
            char formatSubTypeStr[GR_FOURCC_STRING_LENGTH];
            Gr::fourCCToStr(mAudioFormatType, formatTypeStr);
            Gr::fourCCToStr(mAudioFormatSubType, formatSubTypeStr);
            printf("* * * * type = %s, subtype = %s\n", formatTypeStr, formatSubTypeStr);
            
//          mAudioSampleRate = [mFirstAudioTrack nominalFrameRate];

            CMTimeRange timeRange = [mFirstAudioTrack timeRange];
            mAudioDuration = (r64_t)CMTimeGetSeconds(timeRange.duration);
            mVideoFrameCount = mVideoDuration * mVideoFrameRate;
        }
        

        printf("mNaturalSize = %d x %d\n", mVideoDimension.mWidth, mVideoDimension.mHeight);
        printf("mNominalFrameRate = %f\n", mVideoFrameRate);
        printf("mVideoDuration = %f\n", mVideoDuration);
        printf("mAudioDuration = %f\n", mAudioDuration);
        printf("mFrameCount = %f\n", mVideoFrameCount);


        // CMTime minFrameDuration = [mFirstVideoTrack minFrameDuration];
            
    }
    catch (gr_err_t errCode) {

        mContructErr = errCode;
    }
}



GrQTMovieDecoder::~GrQTMovieDecoder() {
	
	// TODO: release mAVAsset, mAVAssetReader, mVideoTracks, mFirstVideoTrack
}



gr_err_t GrQTMovieDecoder::startReading(ReadFlags readFlags) noexcept {
    
    if (mReadStarted)
        return Gr::SUCCESS;

    

    if ((u32_t)readFlags & (u32_t)ReadFlags::Video) {

        // Decompression settings
        NSDictionary *videoSettings;
        videoSettings = [NSDictionary dictionaryWithObject:[NSNumber numberWithUnsignedInt:kCVPixelFormatType_4444AYpCbCr16]
                                                    forKey:(id)kCVPixelBufferPixelFormatTypeKey];

        mVideoTrackOutput = [[AVAssetReaderTrackOutput alloc] initWithTrack:mFirstVideoTrack outputSettings:videoSettings];

        if ([mAVAssetReader canAddOutput:mVideoTrackOutput]) {
            [mAVAssetReader addOutput:mVideoTrackOutput];
            mVideoTrackOutput.alwaysCopiesSampleData = FALSE;
        }
    }
    
    if ((u32_t)readFlags & (u32_t)ReadFlags::Audio) {

        // Decompression settings for Linear PCM
        NSDictionary *audioSettings;
        audioSettings = @{ AVFormatIDKey : [NSNumber numberWithUnsignedInt:kAudioFormatLinearPCM] };

        mAudioTrackOutput = [AVAssetReaderTrackOutput assetReaderTrackOutputWithTrack:mFirstAudioTrack outputSettings:audioSettings];

        // Add the output to the reader if possible

        if ([mAVAssetReader canAddOutput:mAudioTrackOutput]) {
            [mAVAssetReader addOutput:mAudioTrackOutput];
            mAudioTrackOutput.alwaysCopiesSampleData = FALSE;
        }
    }
    

    mReadStarted = [mAVAssetReader startReading];
    if (mReadStarted) {
        mCanRead = true;
        return Gr::SUCCESS;
    }
    else {
        return ERR_READING_NOT_STARTET;
    }
}



gr_err_t GrQTMovieDecoder::readNextVideoFrame(GrMovieDecoderNextVideoFrameAction action, void *infoPtr) noexcept {

    if (!mReadStarted)
        return ERR_READING_NOT_STARTET;
    
    
    if ([mAVAssetReader status] == AVAssetReaderStatusReading) {
    
        CMSampleBufferRef sampleBuffer = [mVideoTrackOutput copyNextSampleBuffer];
        if (sampleBuffer) {

            CVImageBufferRef imageBuffer = CMSampleBufferGetImageBuffer(sampleBuffer);

            CVPixelBufferLockBaseAddress(imageBuffer, kCVPixelBufferLock_ReadOnly);

            CMTime frameTime = CMSampleBufferGetOutputPresentationTimeStamp(sampleBuffer);
            mFrame.setFrameTime(CMTimeGetSeconds(frameTime));
            mFrame.setUpByCVImageBuffer(imageBuffer);

            if (action)
                action(this, infoPtr);
            
            CVPixelBufferUnlockBaseAddress(imageBuffer, kCVPixelBufferLock_ReadOnly);

            CFRelease(sampleBuffer);
            sampleBuffer = NULL;
        }
        
        
    }
    else if (mAVAssetReader.status == AVAssetReaderStatusFailed) {

        NSError *failureError = mAVAssetReader.error;
        return Gr::ERR_UNKNOWN;

    }
    else {
        
        // The asset reader output has read all of its samples.
            
    }


    return Gr::SUCCESS;
}



gr_err_t GrQTMovieDecoder::readNextAudioFrame(GrMovieDecoderNextAudioFrameAction action, void *infoPtr) noexcept {

    static i32_t _index = 0;
    if (!mReadStarted)
        return ERR_READING_NOT_STARTET;
    
    
    if ([mAVAssetReader status] == AVAssetReaderStatusReading) {
    
        CMSampleBufferRef sampleBuffer = [mAudioTrackOutput copyNextSampleBuffer];
        if (sampleBuffer) {

/*
            CVImageBufferRef imageBuffer = CMSampleBufferGetImageBuffer(sampleBuffer);

            CVPixelBufferLockBaseAddress(imageBuffer, kCVPixelBufferLock_ReadOnly);
*/
            CMTime frameTime = CMSampleBufferGetOutputPresentationTimeStamp(sampleBuffer);
            r64_t t = (r64_t)frameTime.value / frameTime.timescale;
            printf("readNextAudioFrame ___ time = %d / %f\n", _index++, t);
            
//            mFrame.setFrameTime(CMTimeGetSeconds(frameTime));
//            mFrame.setUpByCVImageBuffer(imageBuffer);

            if (action)
                action(this, infoPtr);
/*
            CVPixelBufferUnlockBaseAddress(imageBuffer, kCVPixelBufferLock_ReadOnly);
*/
            CFRelease(sampleBuffer);
            sampleBuffer = NULL;
        }
        
        
    }
    else if (mAVAssetReader.status == AVAssetReaderStatusFailed) {

        NSError *failureError = mAVAssetReader.error;
        return Gr::ERR_UNKNOWN;

    }
    else {
        
        // The asset reader output has read all of its samples.
            
    }


    return Gr::SUCCESS;
}



gr_err_t GrQTMovieDecoder::readSingleFrame(i32_t frameIndex) noexcept {
    
    return Gr::SUCCESS;
}
