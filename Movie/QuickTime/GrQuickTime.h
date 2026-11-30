//
//  GrQuickTime.h
//  GrLib
//
//  Created by Roald Christesen on 07.02.16.
//

#ifndef __GrQuickTime_h__
#define __GrQuickTime_h__

#include "Gr.h"



typedef struct {
	fourcc_t mCodecFourCC;
	const char *mCodecString;
	NSString *mCodecNSString;
	i32_t mUsageMask;	// 0x1 Video, 0x2 Audio
	i32_t mCodecType;
	const char *mFullName;
	const char *mAltName;
} GrQuickTimeCodecInfo;



typedef struct {
	u32_t mFirstSampleIndex;
	u64_t mOffset;
	u64_t mSize;
} GrQuickTimeChunkInfo;



typedef struct
{
	u64_t mOffset;
	u32_t mSize;
} GrQuickTimeSampleInfo;



class GrPixelFormat;



class GrQuickTime {
	
public:
	enum {
		MEDIA_CODEC_UNDEFINED = -1,
		
		VIDEO_CODEC_UNDEFINED = -1,
		VIDEO_CODEC_PRORES_422_PROXY = 0,
		VIDEO_CODEC_PRORES_422_LT = 1,
		VIDEO_CODEC_PRORES_422 = 2,
		VIDEO_CODEC_PRORES_422_HQ = 3,
		VIDEO_CODEC_PRORES_4444 = 4,
		VIDEO_CODEC_PRORES_4444_XQ = 5,
		VIDEO_CODEC_AVC1 = 100,
		VIDEO_CODEC_DAVC = 101,
		VIDEO_CODEC_H264 = 102,
		VIDEO_CODEC_MPEG4 = 103,

		AUDIO_CODEC_RAW = 1000,
		AUDIO_CODEC_TWOS = 1001,
		AUDIO_CODEC_SOWT = 1002,
		AUDIO_CODEC_IN24 = 1003,
		AUDIO_CODEC_IN32 = 1004,
		AUDIO_CODEC_MP4A = 1005,
	};

	
public:
	static const GrQuickTimeCodecInfo *mediaCodecTablePtr(i32_t *outTableLength);
	static const GrQuickTimeCodecInfo *mediaCodecInfo(fourcc_t codecFourCC, i32_t usageMask);
	static const char *mediaCodecFullName(i32_t codecType, bool alt);
	static i32_t mediaCodecTypeFromCodecFourCC(fourcc_t codecFourCC, i32_t usageMask);
	static i32_t videoCodecTypeFromCodecFourCC(fourcc_t codecFourCC) { return mediaCodecTypeFromCodecFourCC(codecFourCC, 0x1); }
	static i32_t audioCodecTypeFromCodecFourCC(fourcc_t codecFourCC) { return mediaCodecTypeFromCodecFourCC(codecFourCC, 0x2); }
	static bool isMediaCodecType(i32_t codecType);
	
	static GrPixelLayout pixelLayout(i32_t mediaCodecType, bool wantsRGB, i32_t requestedBitDepth);
	static bool setPixelFormat(i32_t mediaCodecType, bool wantsRGB, i32_t requestedBitDepth, bool fullRange, GrPixelFormat *outPixelFormat);
	static u32_t coreVideoPixelFormatFromPixelLayout(GrPixelLayout pixelLayout, bool fullRange);
};



#endif  /* __GrQuickTime_h__ */
