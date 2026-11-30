//
//  GrQTMovieTrack.mm
//  grainlib
//
//  Created by Roald Christesen on 07.02.16.
//

#include "GrQTMovieTrack.h"
#include "GrQTMovieDecoder.h"
#include "GrQTMovieAtom.h"
#include "GrMovieFrame.h"

#import <AVFoundation/AVFoundation.h>



GrQTMovieTrack::GrQTMovieTrack(GrQTMovieDecoder *decoder) {
	
	mDecoder = decoder;
	
	mTrackType = TrackType::Undefined;
	
	mCreationTime = 0;
	mModificationTime = 0;
	mTrackID = 0;
	mDuration = 0;
	mLayer = 0;
	mAlternateGroup = 0;
	mVolume = 0.0f;
	mMatrix.identity();
	mTrackDimension.zero();
	
	mMediaVersion = 0;
	mMediaFlags[0] = 0;
	mMediaFlags[1] = 0;
	mMediaFlags[2] = 0;
	mMediaCreationTime = 0;
	mMediaModificationTime = 0;
	mMediaTimeScale = 0;
	mMediaDuration = 0;
	mMediaLanguage = 0;
	mMediaQuality = 0;
	mMediaFrameRate = 0;
	mMediaCodecType = GrQuickTime::MEDIA_CODEC_UNDEFINED;
	mMediaCodecFourCC = 0;
	mMediaDurationSec = 0.0;
	
	mComponentType = 0;
	mComponentSubType = 0;
	mComponentName = nullptr;
	
	mTotalSampleCount = 0;
	mSampleSize = 0;
	mSampleDuration = 0;
	
	mChunkCount = 0;
	mChunkInfoTable = nullptr;
	mSampleInfoTable = nullptr;
	mMaxSampleSize = 0;
	mChunksAreContiguous = false;
	
	mSampleDescriptionAtom = nullptr;
	mSampleToChunkAtom = nullptr;
	mTimeToSampleAtom = nullptr;
	mSampleSizeAtom = nullptr;
	mChunkOffsetAtom = nullptr;
	mChunkOffset64Atom = nullptr;
	
	mVideoDecompressionSession = nil;
	mVideoFormatDescription = nil;
	
	mBuildTrackErrCode = Gr::ERR_NONE;
}



GrQTMovieTrack::~GrQTMovieTrack() {

	// TODO: Free all data
	
	if (mVideoFormatDescription)
		CFRelease(mVideoFormatDescription);
	
	if (mVideoDecompressionSession) {
		VTDecompressionSessionInvalidate(mVideoDecompressionSession);
		if (mVideoDecompressionSession)
			CFRelease(mVideoDecompressionSession);
	}
	
	free(mComponentName);
	
	free(mChunkInfoTable);
	free(mSampleInfoTable);
}



/* TODO: 
void GrQTMovieTrack::writeLog(const char *name, i16_t indent, FILE *stream) const noexcept {
	
	GrLog log(stream, indent + 1);
	
	log.startLabelRight(name, "GrQTMovieTrack");

	log.str("track type", getTrackTypeString());
	
	log.quickTimeTime("mCreationTime", mCreationTime);
	log.quickTimeTime("mModificationTime", mModificationTime);

	log.uint32("mTrackID", mTrackID);
	log.uint32("mDuration", mDuration);
	log.uint32("mLayer", mLayer);
	log.uint32("mAlternateGroup", mAlternateGroup);

	log.uint32("mMediaVersion", mMediaVersion);

	char buffer[200];
	sprintf(buffer, "mMediaFlags: %02X, %02X, %02X", mMediaFlags[0], mMediaFlags[1], mMediaFlags[2]);
	log.str(buffer);

	log.quickTimeTime("mMediaCreationTime", mMediaCreationTime);
	log.quickTimeTime("mMediaModificationTime", mMediaModificationTime);

	log.uint32("mMediaTimeScale", mMediaTimeScale);
	log.uint32("mMediaDuration", mMediaDuration);
	log.uint32("mMediaLanguage", mMediaLanguage);
	log.uint32("mMediaQuality", mMediaQuality);
	log.real64("mMediaFrameRate", mMediaFrameRate);

	log.int32("mMediaCodecType", mMediaCodecType);
	log.fourCC("mMediaCodecFourCC", mMediaCodecFourCC);
	log.real64("mMediaDurationSec", mMediaDurationSec);

	log.fourCC("mComponentType", mComponentType);
	log.fourCC("mComponentSubType", mComponentSubType);
	log.str("mComponentName", mComponentName);

	log.uint32("mSampleDuration", mSampleDuration);
	log.uint32("mTotalSampleCount", mTotalSampleCount);
	log.size("mTotalSampleSize", mTotalSampleSize);

	
	if (isVideoTrack()) {
 mMatrix.writeLog("matrix", indent, stream);
 mTrackDimension.writeLog("trackDimension", indent, stream);

		log.fourCC("mColorParameterType", mColorParameterType);
		log.uint32("mPrimariesIndex", mPrimariesIndex);
		log.uint32("mTransferFunctionIndex", mTransferFunctionIndex);
		log.uint32("mMatrixIndex", mMatrixIndex);
	}
	else if (isAudioTrack()) {

		log.real32("mVolume", mVolume);
		log.uint32("mAudioChannelCount", mAudioChannelCount);
		log.uint32("mAudioSampleBitDepth", mAudioSampleBitDepth);
	}
}
*/



const char *GrQTMovieTrack::getTrackTypeString() const noexcept {

	static const char *strings[4] = { "Undefined", "Video", "Audio", "Timecode" };
	i32_t index = (i32_t)mTrackType;
	return index < 0 || index > 3 ? "Undefined" : strings[index];
}



void GrQTMovieTrack::setComponentName(const char *componentName) {
	free(mComponentName);
	mComponentName = nullptr;
	if (componentName)
		mComponentName = strdup(componentName);
}



gr_err_t GrQTMovieTrack::_buildTables() {

	u64_t *chunkOffsetTable = nullptr;

	if (mChunkOffsetAtom) {
		mChunkCount = mChunkOffsetAtom->mNumberOfEntries;
		chunkOffsetTable = mChunkOffsetAtom->mChunkOffsetTable;
	}
	else if (mChunkOffset64Atom) {
		mChunkCount = mChunkOffset64Atom->mNumberOfEntries;
		chunkOffsetTable = mChunkOffset64Atom->mChunkOffsetTable;
	}
	else
		GR_THROW(Gr::ERR_SPECIFIC);		// TODO:!!!!
	
	
	// Build chunkInfoTable
	
	mChunkInfoTable = nullptr;
	if (mChunkCount > 0) {
		mChunkInfoTable = (GrQuickTimeChunkInfo *)malloc(sizeof(GrQuickTimeChunkInfo) * mChunkCount);
		if (!mChunkInfoTable)
			GR_THROW(Gr::ERR_MEM_CANT_ALLOCATE);
		
		GrQTMovieSamplesToChunkItem *sampleToChunkItems = mSampleToChunkAtom->mItems;	// Shortcut
		u32_t sampleToChunkLength = mSampleToChunkAtom->mNumberOfEntries;
		u32_t sampleToChunkIndex = 0;
		u32_t sampleToChunkCountDown = sampleToChunkLength > 1 ? sampleToChunkItems[1].mFirstChunk - sampleToChunkItems[0].mFirstChunk : UINT32_MAX;
		u32_t sampleIndex = 0;
		u32_t sampleIndex2 = 0;
		
		mChunksAreContiguous = true;
		u64_t nextContiguousOffset = 0;
		for (u32_t i = 0; i < mChunkCount; i++) {
			mChunkInfoTable[i].mFirstSampleIndex = sampleIndex;
			sampleIndex += sampleToChunkItems[sampleToChunkIndex].mSamplesPerChunk;
			
			if (i > 0 && chunkOffsetTable[i] != nextContiguousOffset)
				mChunksAreContiguous = false;
			
			mChunkInfoTable[i].mOffset = chunkOffsetTable[i];
			if (mSampleSize > 0)
				mChunkInfoTable[i].mSize = sampleToChunkItems[sampleToChunkIndex].mSamplesPerChunk * mSampleSize;
			else {
				mChunkInfoTable[i].mSize = 0;
				for (u32_t j = 0; j < sampleToChunkItems[sampleToChunkIndex].mSamplesPerChunk; j++) {
					mChunkInfoTable[i].mSize += mSampleSizeAtom->mSampleSizeTable[sampleIndex2];
					sampleIndex2++;
					if (sampleIndex2 > mTotalSampleCount)
						break;
				}
			}
			
			sampleToChunkCountDown--;
			if (sampleToChunkCountDown == 0) {
				sampleToChunkIndex++;
				if (sampleToChunkIndex >= sampleToChunkLength - 1)
					sampleToChunkCountDown = UINT32_MAX;
				else
					sampleToChunkCountDown = sampleToChunkItems[sampleToChunkIndex + 1].mFirstChunk - sampleToChunkItems[sampleToChunkIndex].mFirstChunk;
			}
			
			nextContiguousOffset = mChunkInfoTable[i].mOffset + mChunkInfoTable[i].mSize;
		}
	}
	
	
	
	// Build sampleInfoTable
	
	if (mSampleSize > 0) {
		mMaxSampleSize = mSampleSize;
	}
	else {
		if (!mTimeToSampleAtom)
			GR_THROW(Gr::ERR_SPECIFIC + 1);
		
		if (!mSampleToChunkAtom)
			GR_THROW(Gr::ERR_SPECIFIC + 1);
		
		if (!mChunkOffsetAtom && !mChunkOffset64Atom)
			GR_THROW(Gr::ERR_SPECIFIC + 1);
		
		
		mSampleInfoTable = nullptr;
		mSampleInfoTable = (GrQuickTimeSampleInfo *)malloc(sizeof(GrQuickTimeSampleInfo) * mTotalSampleCount);
		if (!mSampleInfoTable)
			GR_THROW(Gr::ERR_SPECIFIC + 1);
		
		
		// Set sizes sampleInfoTable in from sampleSizeAtom
		
		if (!mSampleSizeAtom)
			GR_THROW(Gr::ERR_SPECIFIC + 1);
		
		if (mTotalSampleCount > mSampleSizeAtom->mNumberOfEntries)
			GR_THROW(Gr::ERR_SPECIFIC + 1);
		
		u32_t *sampleSizePtr = mSampleSizeAtom->mSampleSizeTable;
		for (u32_t i = 0; i < mTotalSampleCount; i++)
			mSampleInfoTable[i].mSize = *sampleSizePtr++;
		
		
		// Build chunkStepTable
		
		i32_t chunkStepTable[mSampleToChunkAtom->mNumberOfEntries];
		for (u32_t i = 1; i < mSampleToChunkAtom->mNumberOfEntries; i++)
			chunkStepTable[i - 1] = (i32_t)((mSampleToChunkAtom->mItems[i].mFirstChunk - mSampleToChunkAtom->mItems[i - 1].mFirstChunk) * mSampleToChunkAtom->mItems[i - 1].mSamplesPerChunk);
		chunkStepTable[mSampleToChunkAtom->mNumberOfEntries - 1] = INT32_MAX;
		
		
		
		i32_t chunkStepIndex = 0;
		i32_t samplesToChunkIndex = 0;
		i32_t n = chunkStepTable[chunkStepIndex];
		u32_t chunkIndex = 0;
		u64_t offset = chunkOffsetTable[0];
		u32_t m = mSampleToChunkAtom->mItems[samplesToChunkIndex].mSamplesPerChunk;
		
		mMaxSampleSize = 0;
		for (u32_t i = 0; i < mTotalSampleCount; i++) {
			u32_t sampleSize = mSampleSize == 0 ? mSampleInfoTable[i].mSize : mSampleSize;
			if (sampleSize > mMaxSampleSize)
				mMaxSampleSize = sampleSize;
			
			mSampleInfoTable[i].mOffset = offset;
			offset += sampleSize;
			
			if (i == mTotalSampleCount - 1)
				break;
			m--;
			if (m == 0) {
				chunkIndex++;
				
				if (chunkIndex >= mChunkCount) {
					return Gr::ERR_SPECIFIC + 8;
				}
				offset = chunkOffsetTable[chunkIndex];
				m = mSampleToChunkAtom->mItems[samplesToChunkIndex].mSamplesPerChunk;
			}
			
			n--;
			if (n == 0) {
				chunkStepIndex++;
				samplesToChunkIndex++;
				
				if (chunkStepIndex >= (i32_t)mSampleToChunkAtom->mNumberOfEntries) {
					return Gr::ERR_SPECIFIC + 9;
				}
				
				m = mSampleToChunkAtom->mItems[samplesToChunkIndex].mSamplesPerChunk;
				n = chunkStepTable[chunkStepIndex];
			}
		}
	}
	
	
	return Gr::ERR_NONE;
}



u64_t GrQTMovieTrack::getSampleOffset(u32_t sampleIndex) {

	if (sampleIndex >= mTotalSampleCount)
		return 0;
	
	
	if (mSampleSize == 0) {
		return mSampleInfoTable[sampleIndex].mOffset;
	}
	else {
		u32_t firstSampleIndex = mChunkInfoTable[0].mFirstSampleIndex;
		
		for (u32_t i = 0; i < mChunkCount; i++) {
			u32_t stopSampleIndex = i < (mChunkCount - 1) ? mChunkInfoTable[i + 1].mFirstSampleIndex : UINT32_MAX;
			
			if (sampleIndex >= firstSampleIndex && sampleIndex < stopSampleIndex) {
				return mChunkInfoTable[i].mOffset + mSampleSize * (sampleIndex - firstSampleIndex);
			}
			
			firstSampleIndex = stopSampleIndex;
		}
	}
	
	return 0;
}




void _videoDecompressionOutputCallBack(void *decompressionOutputRefCon, void *sourceFrameRefCon, OSStatus status, VTDecodeInfoFlags infoFlags, CVImageBufferRef imageBuffer, CMTime presentationTimeStamp, CMTime presentationDuration) {

	if (status == noErr) {

		// Lock the image buffer
		CVPixelBufferLockBaseAddress(imageBuffer, 0);
		
		// Get information about the image
		u16_t *baseAddress = (u16_t *)CVPixelBufferGetBaseAddress(imageBuffer);
		size_t bytesPerRow = CVPixelBufferGetBytesPerRow(imageBuffer);
		
//		size_t width = CVPixelBufferGetWidth(imageBuffer);
		size_t height = CVPixelBufferGetHeight(imageBuffer);
		
//		printf(".... bytesPerRow: %zu\n", bytesPerRow);
//		printf(".... height: %zu\n", height);
		//
		
		if (sourceFrameRefCon) {
			GrQTMovieTrack *track = (GrQTMovieTrack *)decompressionOutputRefCon;		// Read only!

			if (track) {

				GrQTMovieDecoder *decoder = track->getDecoder();
				if (decoder) {
			
					GrMovieFrame *outFrame = decoder->getOutFramePtr();
					GrDynamicBuffer *frameMem = (GrDynamicBuffer *)sourceFrameRefCon;
					
					if (outFrame && frameMem) {
						size_t frameMemSize = bytesPerRow * height;
//						frameMem->useMemory(frameMemSize);
						memcpy(outFrame->getDataPtr(), baseAddress, frameMemSize);
					}
				}
			}
		}
		
		//
		
		CVPixelBufferUnlockBaseAddress(imageBuffer, 0);
	}
	else
	{
		// TODO: ...
		NSLog(@"Error decompresssing frame at time: %.3f error: %d infoFlags: %u", (float)presentationTimeStamp.value/presentationTimeStamp.timescale, (int)status, (unsigned int)infoFlags);
	}
}



gr_err_t GrQTMovieTrack::setUpVideoDecompressionSession() {

	// TODO: Error handling!


	AVURLAsset *asset = nullptr;
	NSArray *videoTracks;
	AVAssetTrack *videoTrack0;


	GrMovieFile *movieFile = mDecoder->getMovieFile();

	NSString *filePathString = [[NSString alloc] initWithUTF8String:movieFile->getFilePath()];
	NSURL *url = [[NSURL alloc] initFileURLWithPath:filePathString];
	asset = [[AVURLAsset alloc] initWithURL:url options:nil];
	[filePathString release];
	[url release];
	

	// Get video track(s) from movie asset
	
	videoTracks = [asset tracksWithMediaType:AVMediaTypeVideo];
	[asset release];

	
	// Get first video track, if there is any
	
	videoTrack0 = [videoTracks objectAtIndex:0];
	
	
	// Create decompression session
	
	NSArray *formatDescriptions = [videoTrack0 formatDescriptions];
	mVideoFormatDescription = (__bridge CMVideoFormatDescriptionRef)[[formatDescriptions firstObject] retain];

	// TODO: !!!!!
//	fourcc_t a = CMFormatDescriptionGetMediaSubType(mVideoFormatDescription);
//	GrLogFourCC(stdout, 0, "CMFormatDescriptionGetMediaSubType", a);	// TODO:!!!!!
	
	
	// TODO: !!!!
/*	NSMutableDictionary *reducedResolutionDict =
		[NSMutableDictionary dictionaryWithObjectsAndKeys:
		 [NSNumber numberWithInt:1920 / 2], (NSString*)kVTDecompressionResolutionKey_Width,
		 [NSNumber numberWithInt:1080 / 2], (NSString*)kVTDecompressionResolutionKey_Height,
		 nil];
*/
	NSMutableDictionary *videoDecoderSpecification =
		[NSMutableDictionary dictionaryWithObjectsAndKeys:
//		 reducedResolutionDict, (NSString*)kVTDecompressionPropertyKey_ReducedResolutionDecode,	// TODO: !!!!
		 @YES, (NSString*)kVTVideoDecoderSpecification_EnableHardwareAcceleratedVideoDecoder,
	 	 nil];

	
	GrPixelFormat *pixelFormatPtr = mDecoder->getVideoPixelFormatPtr();
	
	printf("getFormatID %d\n", pixelFormatPtr->getFormatID());
	printf("getFormatName %s\n", pixelFormatPtr->getFormatName());
	printf("getColorModel %d\n", pixelFormatPtr->getColorModel());
	printf("getChromaSubsampleMode %d\n", pixelFormatPtr->getChromaSubsampleMode());
	printf("getPlaneCount %d\n", pixelFormatPtr->getPlaneCount());
	printf("getComponentBitDepth %d\n", pixelFormatPtr->getComponentBitDepth());
	printf("hasAlpha %d\n", pixelFormatPtr->hasAlpha());
	printf("isFullRange %d\n", pixelFormatPtr->isFullRange());
	printf("getPixelLayout %d\n", pixelFormatPtr->getPixelLayout());

	
	u32_t coreVideoPixelFormatType = GrQuickTime::coreVideoPixelFormatFromPixelLayout(pixelFormatPtr->getPixelLayout(), false);

	char buffer[5];
	Gr::fourCCToStr((fourcc_t)coreVideoPixelFormatType, buffer);
	printf("coreVideoPixelFormatType: %s\n", buffer);
	
	NSNumber *openGLCompatibilityFlag = [NSNumber numberWithBool:mDecoder->getOpenGLCompatibility()];

	NSMutableDictionary *destinationPixelBufferAttributes =
		[NSMutableDictionary dictionaryWithObjectsAndKeys:
		 [NSNumber numberWithInt:coreVideoPixelFormatType], kCVPixelBufferPixelFormatTypeKey,
	 	 openGLCompatibilityFlag, (NSString*)kCVPixelBufferOpenGLCompatibilityKey,
		 nil];


//	CGAffineTransform videoPreferredTransform = videoTrack0.preferredTransform;
	mVideoDecompressionSession = nil;

	VTDecompressionOutputCallbackRecord callBackRecord;
	callBackRecord.decompressionOutputCallback = _videoDecompressionOutputCallBack;
	callBackRecord.decompressionOutputRefCon = (__bridge void *)this;

	VTDecompressionSessionCreate(kCFAllocatorDefault,
								 mVideoFormatDescription,
								 (CFDictionaryRef)videoDecoderSpecification,
								 (CFDictionaryRef)destinationPixelBufferAttributes,
								 &callBackRecord,
								 &mVideoDecompressionSession);

	
//	VTSessionSetProperty(mVideoDecompressionSession, kVTDecompressionPropertyKey_ReducedResolutionDecode, reducedResolutionDict);
//	NSLog(@"%@", reducedResolutionDict);
	
	return Gr::ERR_NONE;
}



gr_err_t GrQTMovieTrack::readTimecodeForEdit(u32_t editIndex, i32_t *outTimecode) {

	if (editIndex >= mTotalSampleCount || !outTimecode)
		return Gr::ERR_BAD_ARGS;
	
	
	gr_err_t errCode = Gr::ERR_NONE;
	
	try {
		GrMovieFile *moviefile = mDecoder->getMovieFile();

		u64_t sampleOffset = getSampleOffset(editIndex);
		
		moviefile->setPos(sampleOffset);
		*outTimecode = moviefile->readInt32();
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}
	catch (...) {
		errCode = Gr::ERR_UNKNOWN;
	}
	
	return errCode;
}



gr_err_t GrQTMovieTrack::readVideoSampleAtFrameIndex(u32_t frameIndex, u8_t *outData, u32_t *outSize) {

	if (!mDecoder)
		return Gr::ERR_SPECIFIC;

	if (frameIndex >= mTotalSampleCount || !outData)
		return Gr::ERR_BAD_ARGS;
	
	GrMovieFile *moviefile = mDecoder->getMovieFile();

	if (!moviefile)
		return Gr::ERR_SPECIFIC;
	
	
	gr_err_t errCode = Gr::ERR_NONE;
	
	try {
		u64_t sampleOffset = 0;	// TODO: !!!!
		u32_t sampleSize = mSampleSize;
		
		if (sampleSize == 0) {

			// Get size anf offset from sampleInfoTable
			
			sampleOffset = mSampleInfoTable[frameIndex].mOffset;
			sampleSize = mSampleInfoTable[frameIndex].mSize;
		}
		else {
			sampleOffset = getSampleOffset(frameIndex);
		}
		
		if (outSize)
			*outSize = sampleSize;
		
		moviefile->setPos(sampleOffset);
		moviefile->read(sampleSize, outData);
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}
	catch (...) {
		errCode = Gr::ERR_UNKNOWN;
	}
	
	return errCode;
}




gr_err_t GrQTMovieTrack::decodeVideoFrame(CFAllocatorRef allocator, u32_t frameIndex, u8_t *data, u32_t size, GrMovieFrame *outFrame) {

	if (mVideoDecompressionSession == nil)
		setUpVideoDecompressionSession();	// TODO: Error handling!

	CMBlockBufferRef blockBufferRef;

	OSStatus status;
	status = CMBlockBufferCreateWithMemoryBlock(allocator,	// kCFAllocatorDefault
												data,
												(size_t)size,
												kCFAllocatorNull,
												NULL,
												0,
												(size_t)size,
												false,
												&blockBufferRef);
	if (status != 0)
		return Gr::ERR_SPECIFIC;
	
	CMSampleBufferRef sampleBufferRef;
	status = CMSampleBufferCreate(allocator,
								  blockBufferRef,
								  true,
								  NULL,
								  NULL,
								  mVideoFormatDescription,
								  1,
								  0,
								  NULL,
								  0,
								  NULL,
								  &sampleBufferRef);
	if (status != 0)
		return Gr::ERR_SPECIFIC;
	

	// kkVTDecodeFrame_1xRealTimePlayback
	// kVTDecodeFrame_EnableAsynchronousDecompression
	// kVTDecodeFrame_EnableTemporalProcessing

	VTDecodeInfoFlags flagOut;
	VTDecodeFrameFlags decodeFlags = kVTDecodeFrame_EnableTemporalProcessing;	// kVTDecodeFrame_EnableAsynchronousDecompression
	status = VTDecompressionSessionDecodeFrame(mVideoDecompressionSession,
											   sampleBufferRef,
											   decodeFlags,
											   outFrame->getDataPtr(),
											   &flagOut);
	if (status != 0)
		return Gr::ERR_SPECIFIC;

//	status = VTDecompressionSessionWaitForAsynchronousFrames(videoDecompressionSession);
	
	CFRelease(sampleBufferRef);

	
	return Gr::ERR_NONE;
}


