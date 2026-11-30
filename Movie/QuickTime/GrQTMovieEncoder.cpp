//
//  GrQTMovieEncoder.mm
//  GrLib
//
//  Created by Roald Christesen on 28.06.12.
//

//	Todo
//	Timecode
//	Metadata
//	Color profile

#include "GrQTMovieEncoder.h"
#include "GrUtils.h"
#include "GrColor.h"
#include "GrSignal.h"
#include "GrQuickTime.h"



GrQTMovieEncoder::GrQTMovieEncoder() noexcept : GrMovieEncoder() {
}



GrQTMovieEncoder::~GrQTMovieEncoder() noexcept {
	
	if (mAudioFormatDescription != nil)
		CFRelease(mAudioFormatDescription);
}



gr_err_t GrQTMovieEncoder::start() {

	gr_err_t errCode = GrMovieEncoder::start();
	if (errCode)
		return errCode;


	try {

		OSType pixelFormatType = kCVPixelFormatType_64ARGB;	// kCVPixelFormatType_4444AYpCbCr16

		remove(mFilePath);		// Removes file, if it allready exists


		// Set up mAVAssetWriter

		NSError *error = nil;
		mAVAssetWriter = [[AVAssetWriter alloc] initWithURL:[NSURL fileURLWithPath:[NSString stringWithUTF8String:mFilePath]] fileType:AVFileTypeQuickTimeMovie error:&error];
		if (mAVAssetWriter == nil)
			throw 1;    // TODO:!!!!!


		// Build frameTime

		mCoreMediaFrameTime = CMTimeMake(mFrameTime.mN, mFrameTime.mD);


		// Create a pixel buffer
		
		mCurrentPixelBuffer = nullptr;
		CVReturn result = CVPixelBufferCreate(NULL, 				// default allocator
											  (size_t)mFrameWidth,
											  (size_t)mFrameHeight,
											  pixelFormatType,
											  nil, 					// CFDictionaryRef pixelBufferAttributes,
											  &mCurrentPixelBuffer	// CVPixelBufferRef *pixelBufferOut
											  );
		if (result)
			throw 2;    // TODO:!!!!!


//		CVPixelBufferLockBaseAddress(mCurrentPixelBuffer, 0);	// TODO: ????
		
		// Set up mAVVideoWriterInput
		// See http://developer.apple.com/library/mac/#technotes/tn2227/_index.html
		// 'compressionSettings' does not work in AVFoundation of OSX 10.9

		NSMutableDictionary *compressionSettings = nil;
		compressionSettings = [NSMutableDictionary dictionary];
		[compressionSettings setObject:AVVideoColorPrimaries_ITU_R_709_2 forKey:AVVideoColorPrimariesKey];
		[compressionSettings setObject:AVVideoTransferFunction_ITU_R_709_2 forKey:AVVideoTransferFunctionKey];
		[compressionSettings setObject:AVVideoYCbCrMatrix_ITU_R_709_2 forKey:AVVideoYCbCrMatrixKey];


		const GrQuickTimeCodecInfo *codecInfo = GrQuickTime::mediaCodecInfo(mVideoCodecFourCC, 0x1);
		if (codecInfo->mCodecType == GrQuickTime::VIDEO_CODEC_UNDEFINED)
			return Gr::ERR_SPECIFIC;


		NSDictionary *videoSettings =
			[NSDictionary dictionaryWithObjectsAndKeys:
			 codecInfo->mCodecNSString, AVVideoCodecKey,            // AVVideoCodecTypeH264, AVVideoCodecKey,
//			 AVVideoScalingModeResize, AVVideoScalingModeKey,
			 [NSNumber numberWithInt:mFrameWidth], AVVideoWidthKey,
			 [NSNumber numberWithInt:mFrameHeight], AVVideoHeightKey,
//			 compressionSettings, AVVideoColorPropertiesKey,		// Not supported in current version of AVFoundation
			 nil];


		// Metadata Test ... Todo:!!!!!!!!!!!!

		NSMutableArray *metadata = [NSMutableArray array];
		AVMutableMetadataItem *metaItem = [AVMutableMetadataItem metadataItem];
		metaItem.key = AVMetadataCommonKeyPublisher;
		metaItem.keySpace = AVMetadataKeySpaceCommon;
		metaItem.value = @"your_value";
		[metadata addObject:metaItem];
		
		mAVAssetWriter.metadata = metadata;

		if (![mAVAssetWriter canApplyOutputSettings:videoSettings forMediaType:AVMediaTypeVideo])
			throw 3;    // TODO:!!!!!
		

		mAVVideoWriterInput = [[AVAssetWriterInput assetWriterInputWithMediaType:AVMediaTypeVideo outputSettings:videoSettings] retain];
		if (mAVVideoWriterInput == nil)
			throw 4;    // TODO:!!!!!


		// Todo: kCVPixelFormatType_4444AYpCbCr16, kCVPixelFormatType_64ARGB
		
		NSMutableDictionary *attributes = [[NSMutableDictionary alloc] init];
		[attributes setObject:[NSNumber numberWithUnsignedInt:pixelFormatType] forKey:(NSString *)kCVPixelBufferPixelFormatTypeKey];
		[attributes setObject:[NSNumber numberWithInt:mFrameWidth] forKey:(NSString *)kCVPixelBufferWidthKey];
		[attributes setObject:[NSNumber numberWithInt:mFrameHeight] forKey:(NSString *)kCVPixelBufferHeightKey];
		[attributes setObject:@YES forKey:(NSString *)kCVPixelBufferCGBitmapContextCompatibilityKey];
		

		mAVAdaptor = [AVAssetWriterInputPixelBufferAdaptor assetWriterInputPixelBufferAdaptorWithAssetWriterInput:mAVVideoWriterInput sourcePixelBufferAttributes:attributes];
		if (mAVAdaptor == nil)
			throw 5;    // TODO:!!!!!

		if ([mAVAssetWriter canAddInput:mAVVideoWriterInput])
			[mAVAssetWriter addInput:mAVVideoWriterInput];
		else
			throw 6;    // TODO:!!!!!


		mAVVideoWriterInput.expectsMediaDataInRealTime = YES;

		
		_setUpAudio();	// TODO:!!!!!

		
		[mAVAssetWriter startWriting];


		CMTime startTime = CMTimeMake(0, mCoreMediaFrameTime.timescale);
		[mAVAssetWriter startSessionAtSourceTime:startTime];
		

		mVideoWriterRunning = true;

		dispatch_queue_t queueVideo = dispatch_queue_create("assetVideoWriterQueue", NULL);
		[mAVVideoWriterInput requestMediaDataWhenReadyOnQueue:queueVideo usingBlock:^
		{
			CVPixelBufferLockBaseAddress(mCurrentPixelBuffer, 0);


			size_t w = CVPixelBufferGetWidth(mCurrentPixelBuffer);
			size_t h = CVPixelBufferGetHeight(mCurrentPixelBuffer);
			size_t bytesPerRow = CVPixelBufferGetBytesPerRow(mCurrentPixelBuffer);
			size_t bytesPerRowPlane0 = CVPixelBufferGetBytesPerRowOfPlane(mCurrentPixelBuffer, 0);
			size_t bytesPerRowPlane1 = CVPixelBufferGetBytesPerRowOfPlane(mCurrentPixelBuffer, 1);
			size_t bytesPerRowPlane2 = CVPixelBufferGetBytesPerRowOfPlane(mCurrentPixelBuffer, 2);
			size_t dataSize = CVPixelBufferGetDataSize(mCurrentPixelBuffer);
			// CVPixelBufferGetExtendedPixels
			OSType pixelFormatType = CVPixelBufferGetPixelFormatType(mCurrentPixelBuffer);

            /*
			printf(".............................. compression pixel buffer\n\n");
			printf("pixelBuffer = %ld\n", (long)mCurrentPixelBuffer);
			printf("width = %ld\n", (long)w);
			printf("height = %ld\n", (long)h);
			//	printf("baseAddr = %ld\n", (long)baseAddr);
			printf("bytesPerRow = %ld\n", (long)bytesPerRow);
			printf("bytesPerRowPlane 0 = %ld\n", (long)bytesPerRowPlane0);
			printf("bytesPerRowPlane 1 = %ld\n", (long)bytesPerRowPlane1);
			printf("bytesPerRowPlane 2 = %ld\n", (long)bytesPerRowPlane2);
			printf("dataSize = %ld\n", (long)dataSize);
			printf("formatType = %s\n", [pixelFormatTypeStr UTF8String]);
			printf("baseAddress = %ld\n", (long)CVPixelBufferGetBaseAddress(mCurrentPixelBuffer));
			printf(".............................. compression pixel buffer\n\n");
             */

            //

			if (_mProgressCallbackFunction)
				(*_mProgressCallbackFunction)((GrMovieEncoder *)this);

			if (mCurrentFrameIndex == 0)
				Gr::wait(0.2f);	// TODO: Describe why this is neccessary!

			CVPixelBufferUnlockBaseAddress(mCurrentPixelBuffer, 0);

			mCurrentFrameIndex++;
			if (mCurrentFrameIndex >= mLastFrameIndex) {
				[mAVVideoWriterInput markAsFinished];
				mVideoWriterRunning = false;
			}
		}];


		while (mVideoWriterRunning) {
			[NSThread sleepForTimeInterval:1.0];
            // TODO: Maybe this is a good point where progress can be communicated to the UI
		}

		finish();
	}
	catch (i32_t excValue) {
		return Gr::ERR_UNKNOWN;
	}
	catch (...) {
		return Gr::ERR_UNKNOWN;
	}


	return Gr::SUCCESS;
}




void GrQTMovieEncoder::_setUpAudio() {

	AudioStreamBasicDescription asbd;
	bzero(&asbd, sizeof(asbd));

	asbd.mFormatID = kAudioFormatLinearPCM;
	asbd.mFormatFlags = kAudioFormatFlagIsSignedInteger | kAudioFormatFlagIsPacked;
	asbd.mSampleRate = mAudioSampleRate;
	asbd.mFramesPerPacket = 1;
	asbd.mBytesPerFrame = mAudioChannelCount * sizeof(i16_t);
	asbd.mBytesPerPacket = asbd.mFramesPerPacket * asbd.mBytesPerFrame;
	asbd.mChannelsPerFrame = mAudioChannelCount;
	asbd.mBitsPerChannel = 16;
	asbd.mReserved = 0;

	
	mAudioFormatDescription = nil;
	CMAudioFormatDescriptionCreate(kCFAllocatorDefault, &asbd, 0, NULL, 0, NULL, NULL, &mAudioFormatDescription);


	// Set up mAVAudioWriterInput

	AudioChannelLayout channelLayout;
	memset(&channelLayout, 0, sizeof(AudioChannelLayout));
	switch (mAudioChannelCount) {
			
		case 1:
			channelLayout.mChannelLayoutTag = kAudioChannelLayoutTag_Mono;
			break;

		case 2:
			channelLayout.mChannelLayoutTag = kAudioChannelLayoutTag_Stereo;
			break;

		case 4:
			channelLayout.mChannelLayoutTag = kAudioChannelLayoutTag_Quadraphonic;
			break;
	}

	NSDictionary *audioSettings = [NSDictionary dictionaryWithObjectsAndKeys:
                                   [NSNumber numberWithInt: kAudioFormatLinearPCM], AVFormatIDKey,
                                   [NSNumber numberWithFloat:mAudioSampleRate], AVSampleRateKey,
                                   [NSNumber numberWithInt:mAudioChannelCount], AVNumberOfChannelsKey,
                                   [NSData dataWithBytes:&channelLayout length:sizeof(AudioChannelLayout)], AVChannelLayoutKey,
                                   [NSNumber numberWithInt:16], AVLinearPCMBitDepthKey,
                                   [NSNumber numberWithBool:NO], AVLinearPCMIsBigEndianKey,
                                   [NSNumber numberWithBool:NO], AVLinearPCMIsFloatKey,
                                   [NSNumber numberWithBool:NO], AVLinearPCMIsNonInterleaved,
                                   nil];
	
	if ([mAVAssetWriter canApplyOutputSettings:audioSettings forMediaType:AVMediaTypeAudio]) {

		mAVAudioWriterInput = [[AVAssetWriterInput assetWriterInputWithMediaType:AVMediaTypeAudio
																 outputSettings:audioSettings] retain];
		
		mAVAudioWriterInput.expectsMediaDataInRealTime = YES;

		if ([mAVAssetWriter canAddInput:mAVAudioWriterInput])
			[mAVAssetWriter addInput:mAVAudioWriterInput];
        else {
            // TODO
            printf("[mAVAssetWriter addInput:mAVAudioWriterInput] not possible!\n");
        }
	}
	else {
        // TODO
		printf("Unable to apply audio settings\n");
	}
}



gr_err_t GrQTMovieEncoder::encodeFrame(GrImage *image) {


	gr_err_t errCode = GrMovieEncoder::encodeFrame(image);	// Check image and requirements
	if (errCode)
		return errCode;


    // Build the image buffer (YCbCr)

	size_t pixelBufferBytesPerRow = CVPixelBufferGetBytesPerRow(mCurrentPixelBuffer);
	u16_t *pixelBufferBaseAddr = (u16_t *)CVPixelBufferGetBaseAddress(mCurrentPixelBuffer);
	if (!pixelBufferBaseAddr) {
        // TODO: Error handling!
		printf("pixelBufferBaseAddr is NULL\n");
		return Gr::ERR_UNKNOWN;
	}


	r32_t *s = (r32_t *)image->pixelDataPtr();
	size_t sStep = image->componentsPerPixel();
	for (i32_t yi = 0; yi < mFrameHeight; yi++) {

		u16_t *d = (u16_t *)((size_t)pixelBufferBaseAddr + (size_t)yi * pixelBufferBytesPerRow);
		for (i32_t xi = 0; xi < mFrameWidth; xi++) {

			*d++ = UINT16_MAX;	// Alpha
			*d++ = Gr::real32ToLitteEndianUInt16(s[0]);
			*d++ = Gr::real32ToLitteEndianUInt16(s[1]);
			*d++ = Gr::real32ToLitteEndianUInt16(s[2]);

			s += sStep;
		}
	}

    CMTime presentationTime = CMTimeMake(mCoreMediaFrameTime.value * mCurrentFrameIndex, mCoreMediaFrameTime.timescale);

	BOOL pixelBufferAppended = NO;
	if (mAVAdaptor.assetWriterInput.readyForMoreMediaData)
	    pixelBufferAppended = [mAVAdaptor appendPixelBuffer:mCurrentPixelBuffer withPresentationTime:presentationTime];
	else {
        // TODO: Error handling!
        printf("appendPixelBuffer not ready for more media data\n");
		return Gr::ERR_SPECIFIC;
	}

	if (!pixelBufferAppended)
		return Gr::ERR_SPECIFIC;	// TODO:


	return Gr::SUCCESS;
}



gr_err_t GrQTMovieEncoder::finish() {

	if (!_mRunning)
		return ERR_NOT_RUNNING;			// Do not finish when not running

	if (mAudioBuffer != nullptr)
		_writeAudioTrackFromAudioBuffer();

	CMTime endTime = CMTimeMake(mCoreMediaFrameTime.value * (mReadEndFrameIndex - mReadStartFrameIndex), mCoreMediaFrameTime.timescale);
	[mAVAssetWriter endSessionAtSourceTime:endTime];

	

	// printf("mAVAssetWriter, status: %ld\n", (long)[mAVAssetWriter status]);

	[mAVAssetWriter finishWritingWithCompletionHandler:^(){
        // TODO:
		printf("mAVAssetWriter finished, status: %ld\n", (long)[mAVAssetWriter status]);
	}];
	
	
	while ([mAVAssetWriter status] == AVAssetWriterStatusWriting) {
	}

	// TODO: Call finishWriting in background thread, so it doesn´t block the programm
    // [mAVAssetWriter performSelectorInBackground:@selector(finishWriting) withObject:nil];
	

	
	
	// Release memory and resources

//	CVPixelBufferPoolRelease(mAVAdaptor.pixelBufferPool);	// doesn´t work
//	[mAVAdaptor release];	// doesn´t work

	if (mAVVideoWriterInput != nil)
		[mAVVideoWriterInput release];
	
	if (mAVAudioWriterInput != nil)
		[mAVAudioWriterInput release];

	if (mAVAssetWriter != nil)
		[mAVAssetWriter release];

//	[movieFilePath release];

	return GrMovieEncoder::finish();
}



void GrQTMovieEncoder::_writeAudioTrackFromAudioBuffer() {

	if (!mAudioBuffer)
		return;

	i32_t channelCount = mAudioBuffer->channelCount();
	i32_t sampleRate = mAudioBuffer->sampleRate();

	
	int blockIndex = 0;
	r64_t audioFramesPerVideoFrame = (r64_t)sampleRate * mFrameTime.mN / mFrameTime.mD;
	// printf("audioFramesPerVideoFrame: n = %d, d = %d, %f\n", mFrameTime.mN, mFrameTime.mD, audioFramesPerVideoFrame);
	
	i16_t *frameBuffer = (i16_t *)malloc(((size_t)audioFramesPerVideoFrame + 10) * channelCount * sizeof(i16_t));
	
	i32_t readIndex = 0;
	for (i32_t frameIndex = 0; frameIndex <= mReadEndFrameIndex; frameIndex++) {

		r64_t audioFrameIndex = audioFramesPerVideoFrame * frameIndex;

		// printf("frameIndex: %d, readIndex: %d\n", frameIndex, readIndex);
		// printf("audioFrameIndex: %d\n", (i32_t)audioFrameIndex);
		
		r64_t nextAudioFrameIndex = audioFrameIndex + audioFramesPerVideoFrame;
		// printf("nextAudioFrameIndex: %d\n", (i32_t)nextAudioFrameIndex);

		i32_t frameAudioSampleCount = (i32_t)nextAudioFrameIndex - (i32_t)audioFrameIndex;
		// printf("frameAudioSampleCount: %d\n", frameAudioSampleCount);

		i16_t *d = frameBuffer;
		for (i32_t i = 0; i < frameAudioSampleCount; i++) {
			for (i32_t c = 0; c < channelCount; c++) {
				*d++ = mAudioBuffer->sampleInt16(c, readIndex);
			}
			readIndex++;
		}

		
		// Append samples
		
		OSStatus status;
		CMBlockBufferRef audioBlockBuffer = NULL;
		CMBlockBufferRef audioBlockBuffer2 = NULL;
		CMSampleBufferRef audioSampleBuffer = NULL;
		CMTime timestamp = CMTimeMake((i64_t)std::round(audioFrameIndex), sampleRate);

		
		// Create sample buffer for adding to the audio input

		status = CMBlockBufferCreateWithMemoryBlock(kCFAllocatorDefault,
													frameBuffer,
													frameAudioSampleCount * channelCount * sizeof(i16_t),
													kCFAllocatorNull,
													NULL,
													0,
													frameAudioSampleCount * channelCount * sizeof(i16_t),
													0,
													&audioBlockBuffer);
		if (status != noErr) {
			// Todo, error handling
			printf("CMBlockBufferCreateWithMemoryBlock error: %d\n", (int)status);
			return;
		}
		//printf("status: %d\n", status);

		
		status = CMBlockBufferCreateContiguous(kCFAllocatorDefault, audioBlockBuffer, kCFAllocatorDefault, NULL, 0, frameAudioSampleCount * channelCount * sizeof(i16_t), kCMBlockBufferAlwaysCopyDataFlag, &audioBlockBuffer2);
		//CFRelease(tmp_bbuf); // causes abort?!
		if (status != noErr) {
			NSLog(@"CMBlockBufferCreateContiguous error");
			//CFRelease(bbuf);
			return;
		}
		
		


/*	TODO:!!!!!!
		size_t offset = 0;
		size_t lengthAtOffset;
		size_t totalLength;
		char *dataPointer;
		OSStatus s = CMBlockBufferGetDataPointer(audioBlockBuffer2, offset, &lengthAtOffset, &totalLength, &dataPointer);

		printf("....................\n");
		printf("offset: %lu\n", offset);
		printf("lengthAtOffset: %lu\n", lengthAtOffset);
		printf("totalLength: %lu\n", totalLength);
		printf("dataPointer: %ld\n", (long)dataPointer);
*/
		// printf("timestamp: %lld / %d, blockIndex: %d\n", timestamp.value, timestamp.timescale, blockIndex);

		/*
		CMSampleTimingInfo timingInfo;
		timingInfo.decodeTimeStamp = CMTimeMake(1, 44100);
		timingInfo.presentationTimeStamp = CMTimeMake(1, 44100);
		timingInfo.duration = CMTimeMake(1, 44100);
		
		size_t sampleSize = 1;
		
		status = CMSampleBufferCreateReady(kCFAllocatorDefault,
										   audioBlockBuffer,
		 mAudioFormatDescription,
										   frameAudioSampleCount,
										   1,
										   &timingInfo,
										   frameAudioSampleCount,
										   &sampleSize,
										   &audioSampleBuffer);
		 */

		status = CMAudioSampleBufferCreateWithPacketDescriptions(kCFAllocatorDefault,
																 audioBlockBuffer2,
																 YES,
																 NULL,
																 NULL,
																 mAudioFormatDescription,
																 frameAudioSampleCount,
																 timestamp,
																 NULL,
																 &audioSampleBuffer);
		if (status != noErr) {
			NSLog(@"CMSampleBufferCreate error");
		}

		// Test
		// printf("dataIsReady: %d\n", CMSampleBufferDataIsReady(audioSampleBuffer));
		CMTime dur = CMSampleBufferGetDuration(audioSampleBuffer);
		CMTime pres = CMSampleBufferGetOutputPresentationTimeStamp(audioSampleBuffer);
		// printf("duration: %lld / %d\n", dur.value, dur.timescale);
		// printf("presentationTime: %lld / %d\n", pres.value, pres.timescale);
		// printf("numSamples: %ld\n", CMSampleBufferGetNumSamples(audioSampleBuffer));
		//printf("totalSampleSize: %lu\n", CMSampleBufferGetTotalSampleSize(audioSampleBuffer));
		//
		

		// printf("AVAssetWriter status before appending audio data: %ld - blockIndex: %d\n",(long) (long)[mAVAssetWriter status], blockIndex);

		if ([mAVAssetWriter status] != AVAssetWriterStatusWriting) {
			// TODO:!!!!! Failure
		}
		
		if ([mAVAudioWriterInput isReadyForMoreMediaData]) {
			bool r = [mAVAudioWriterInput appendSampleBuffer:audioSampleBuffer];
			if (!r) {
				NSLog(@"appendSampleBuffer error: %d", r);
			}
		}
		else {
			NSLog(@"mAVAudioWriterInput not ready: %d", blockIndex);
		}
		
		// printf("AVAssetWriter status after appending audio data: %ld - blockIndex: %d\n", (long)[mAVAssetWriter status], blockIndex);
		
		
		CFRelease(audioBlockBuffer);
		CFRelease(audioBlockBuffer2);
		CFRelease(audioSampleBuffer);
		
		blockIndex++;
	}
	

	[mAVAudioWriterInput markAsFinished];

	free(frameBuffer);
}



gr_err_t GrQTMovieEncoder::encodeFrames(const GrString &pathFormat) noexcept {

    gr_err_t result = Gr::SUCCESS;
    
    GrImage *image = nullptr;
    
    try {
        
        Gr::exc(_initFrame() != Gr::SUCCESS, Gr::ERR_SPECIFIC);

        if (setProgressCallback(_encodeFramesCallback, this) != Gr::SUCCESS)
            Gr::exc(Gr::ERR_SPECIFIC + 1);

        mMovieFilePathFormatString = pathFormat;
        gr_err_t errCode = start();
    }
    catch (gr_err_t excValue) {
        result = excValue;
    }
    
    delete image;
    
    return result;
 }
