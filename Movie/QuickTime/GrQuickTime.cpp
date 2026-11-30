//
//  GrQuickTime.mm
//  GrLib
//
//  Created by Roald Christesen on 07.02.16.
//

#include "GrQuickTime.h"
#include "GrPixelFormat.h"



const GrQuickTimeCodecInfo *GrQuickTime::mediaCodecTablePtr(i32_t *outTableLength) {

	static const i32_t n = 14;
	static const GrQuickTimeCodecInfo table[n] = {

		// Video

		{ 'apch', "apch", @"apch", 0x1, VIDEO_CODEC_PRORES_422_HQ, "Apple ProRes 422 High Quality", "ProRes 422 HQ" },
		{ 'apcn', "apcn", @"apcn", 0x1, VIDEO_CODEC_PRORES_422, "Apple ProRes 422 Standard Definition", "ProRes 422" },
		{ 'apcs', "apcs", @"apcs", 0x1, VIDEO_CODEC_PRORES_422_LT, "Apple ProRes 422 LT", "ProRes 422 LT" },
		{ 'apco', "apco", @"apco", 0x1, VIDEO_CODEC_PRORES_422_PROXY, "Apple ProRes 422 Proxy", "ProRes 422 Proxy" },
		{ 'ap4h', "ap4h", @"ap4h", 0x1, VIDEO_CODEC_PRORES_4444, "Apple ProRes 4444", "ProRes 4444" },
		{ 'ap4x', "ap4x", @"ap4x", 0x1, VIDEO_CODEC_PRORES_4444_XQ, "Apple ProRes 4444 XQ", "ProRes 4444 XQ" },
		{ 'avc1', "avc1", @"avc1", 0x1, VIDEO_CODEC_AVC1, "Apple MPEG-4", "Apple MPEG-4" },
		{ 'mp4v', "mp4v", @"mp4v", 0x1, VIDEO_CODEC_MPEG4, "MPEG-4 Video", "MPEG-4 Video" },

		// Audio

		{ 'raw ', "raw ", @"raw ", 0x2, AUDIO_CODEC_RAW, "Raw Audio", "Raw Audio" },
		{ 'twos', "twos", @"twos", 0x2, AUDIO_CODEC_TWOS, "Linear PCM 16 bit big endian", "Linear PCM 16 bit" },
		{ 'sowt', "sowt", @"sowt", 0x2, AUDIO_CODEC_SOWT, "Linear PCM 16 bit little endian", "Linear PCM 16 bit little endian" },
		{ 'in24', "in24", @"in24", 0x2, AUDIO_CODEC_IN24, "Linear PCM 24 bit big endian", "Linear PCM 24 bit" },
		{ 'in32', "in32", @"in32", 0x2, AUDIO_CODEC_IN32, "Linear PCM 32 bit big endian", "Linear PCM 32 bit" },
		{ 'mp4a', "mp4a", @"mp4a", 0x2, AUDIO_CODEC_MP4A, "MPEG-4 Audio", "MPEG-4 Audio" },
	};
	
	if (outTableLength)
		*outTableLength = n;
	
	return table;
}



const GrQuickTimeCodecInfo *GrQuickTime::mediaCodecInfo(fourcc_t codecFourCC, i32_t usageMask) {

	static const GrQuickTimeCodecInfo undefinedCodecInfo = {
		'    ', "    ", @"    ", 0x3, VIDEO_CODEC_UNDEFINED, "Undefined", "Undefined"
	};


	i32_t tableSize = 0;
	const GrQuickTimeCodecInfo *table = mediaCodecTablePtr(&tableSize);

	for (i32_t i = 0; i < tableSize; i++) {
		if ((usageMask & table[i].mUsageMask) && (codecFourCC == table[i].mCodecFourCC))
			return &table[i];
	};
	
	return &undefinedCodecInfo;
}



const char *GrQuickTime::mediaCodecFullName(i32_t codecType, bool alt) {

	i32_t tableSize = 0;
	const GrQuickTimeCodecInfo *table = mediaCodecTablePtr(&tableSize);

	for (i32_t i = 0; i < tableSize; i++) {
		if (codecType == table[i].mCodecType)
			return alt ? table[i].mAltName : table[i].mFullName;
	}

	return "Unknown";
}



i32_t GrQuickTime::mediaCodecTypeFromCodecFourCC(fourcc_t codecFourCC, i32_t usageMask) {

	const GrQuickTimeCodecInfo *codecInfo = GrQuickTime::mediaCodecInfo(codecFourCC, usageMask);
	return codecInfo->mCodecType;
}



bool GrQuickTime::isMediaCodecType(i32_t codecType) {
	
	i32_t tableSize = 0;
	const GrQuickTimeCodecInfo *table = mediaCodecTablePtr(&tableSize);
	
	for (i32_t i = 0; i < tableSize; i++) {
		if (codecType == table[i].mCodecType)
			return true;
	}
	
	return false;
}



GrPixelLayout GrQuickTime::pixelLayout(i32_t mediaCodecType, bool wantsRGB, i32_t requestedBitDepth) {
	
	/* TODO:
	 
	 For H.264 use kCVPixelFormatType_420YpCbCr8BiPlanarVideoRange,
	 or kCVPixelFormatType_420YpCbCr8BiPlanarFullRange if the video is known to be full range
	 
	 For other codecs on OS X, kCVPixelFormatType_422YpCbCr8 is the preferred pixel format
	 for video and generally provides the best performance when decoding.
	 If you need to work in the RGB domain is is recommended that on iOS the kCVPixelFormatType_32BGRA
	 value is used, and on OS X kCVPixelFormatType_32ARGB is recommended.
	 
	 ProRes encoded media can contain up to 12bits/ch. If your source is ProRes encoded and you wish
	 to preserve more than 8bits/ch during decompression then use one of the following pixel formats:
	 kCVPixelFormatType_4444AYpCbCr16, kCVPixelFormatType_422YpCbCr16, kCVPixelFormatType_422YpCbCr10,
	 or kCVPixelFormatType_64ARGB.
	 AVAssetReader does not support scaling with any of these high bit depth pixel formats.
	 If you use them then do not specify kCVPixelBufferWidthKey or kCVPixelBufferHeightKey in the
	 outputSettings dictionary. If you plan to append these sample buffers to an AVAssetWriterInput
	 then note that only the ProRes encoders support these pixel formats.
	 
	 ProRes 4444 encoded media can contain a mathematically lossless alpha channel. To preserve the
	 alpha channel during decompression use a pixel format with an alpha component such as
	 kCVPixelFormatType_4444AYpCbCr16 or kCVPixelFormatType_64ARGB. To test whether your source
	 contains an alpha channel check that the track's format description has a
	 kCMFormatDescriptionExtension_Depth key and that its value is 32.
	 
	 */
	
	GrPixelLayout pixelLayout = GrPixelLayout::Undefined;
	
	switch (mediaCodecType) {
		case GrQuickTime::VIDEO_CODEC_PRORES_422_PROXY:
		case GrQuickTime::VIDEO_CODEC_PRORES_422_LT:
		case GrQuickTime::VIDEO_CODEC_PRORES_422:
		case GrQuickTime::VIDEO_CODEC_PRORES_422_HQ:
			if (wantsRGB) {
				if (requestedBitDepth > 8)
					pixelLayout = GrPixelLayout::ARGB64;
				else
					pixelLayout = GrPixelLayout::ARGB32;
			}
			else {
				if (requestedBitDepth > 10)
					pixelLayout = GrPixelLayout::YUV422S16;
				else if (requestedBitDepth > 8)
					pixelLayout = GrPixelLayout::YUV422S10;
				else
					pixelLayout = GrPixelLayout::YUV422S8;
			}
			break;
			
		case GrQuickTime::VIDEO_CODEC_PRORES_4444:
		case GrQuickTime::VIDEO_CODEC_PRORES_4444_XQ:
			if (wantsRGB) {
				if (requestedBitDepth > 8)
					pixelLayout = GrPixelLayout::ARGB64;
				else
					pixelLayout = GrPixelLayout::ARGB32;
			}
			else
				pixelLayout = GrPixelLayout::YUV4444S16;
			break;
			
		case GrQuickTime::VIDEO_CODEC_AVC1:
		case GrQuickTime::VIDEO_CODEC_DAVC:
		case GrQuickTime::VIDEO_CODEC_H264:
		case GrQuickTime::VIDEO_CODEC_MPEG4:
			if (wantsRGB)
				pixelLayout = GrPixelLayout::ARGB32;
			else
				pixelLayout = GrPixelLayout::YUV420Biplanar8;
			break;
	}
	
	return pixelLayout;
}



bool GrQuickTime::setPixelFormat(i32_t mediaCodecType, bool wantsRGB, i32_t requestedBitDepth, bool fullRange, GrPixelFormat *outPixelFormat) {
	
	if (!outPixelFormat)
		return false;

	
	GrPixelLayout pixelLayout = GrQuickTime::pixelLayout(mediaCodecType, wantsRGB, requestedBitDepth);
	i32_t formatID = -1;

	switch (pixelLayout) {
		case GrPixelLayout::ARGB32:
			formatID = kCVPixelFormatType_32ARGB;
			break;

		case GrPixelLayout::ARGB64:
			formatID = kCVPixelFormatType_64ARGB;
			break;

		case GrPixelLayout::YUV420Biplanar8:
			if (fullRange)
				formatID = kCVPixelFormatType_420YpCbCr8BiPlanarFullRange;
			else
				formatID = kCVPixelFormatType_420YpCbCr8BiPlanarVideoRange;
			break;
			
		case GrPixelLayout::YUV422S8:
			formatID = kCVPixelFormatType_422YpCbCr8;
			break;

		case GrPixelLayout::YUV422S10:
			formatID = kCVPixelFormatType_422YpCbCr10;
			break;

		case GrPixelLayout::YUV422S16:
			formatID = kCVPixelFormatType_422YpCbCr16;
			break;
			
		case GrPixelLayout::YUV4444S16:
			formatID = kCVPixelFormatType_4444AYpCbCr16;
			break;
			
		default:
			formatID = -1;
			break;
	}
	
	
	GrPixelFormat *pixelFormatPtr = GrPixelFormat::pixelFormatPtr(GrTechProvider::AppleCoreVideo, formatID);
    if (pixelFormatPtr) {
		*outPixelFormat = *pixelFormatPtr;
        return true;
    }
    
    return false;
}



u32_t GrQuickTime::coreVideoPixelFormatFromPixelLayout(GrPixelLayout pixelLayout, bool fullRange) {
	
	switch (pixelLayout) {
		case GrPixelLayout::ARGB32:
			return kCVPixelFormatType_32ARGB;
		case GrPixelLayout::ARGB64:
			return kCVPixelFormatType_64ARGB;
		case GrPixelLayout::YUV420Biplanar8:
			if (fullRange)
				return kCVPixelFormatType_420YpCbCr8BiPlanarFullRange;
			else
				return kCVPixelFormatType_420YpCbCr8BiPlanarVideoRange;
		case GrPixelLayout::YUV422S8:
			return kCVPixelFormatType_422YpCbCr8;
		case GrPixelLayout::YUV422S10:
			return kCVPixelFormatType_422YpCbCr10;
		case GrPixelLayout::YUV422S16:
			return kCVPixelFormatType_422YpCbCr16;
		case GrPixelLayout::YUV4444S16:
			return kCVPixelFormatType_4444AYpCbCr16;
		default:
			return kCVPixelFormatType_422YpCbCr8;
	}
}



