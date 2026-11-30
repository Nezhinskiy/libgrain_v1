//
//  GrQTMovieTrack.h
//  grainlib
//
//  Created by Roald Christesen on 07.02.16.
//

#ifndef __GrQTMovieTrack_h__
#define __GrQTMovieTrack_h__

#include "Gr.h"
#include "GrQuickTime.h"
#include "GrMat3.h"
#include "GrDimension.h"

#import <VideoToolbox/VideoToolbox.h>



class GrQTMovieDecoder;

class GrQTMovieAtom_stsd;
class GrQTMovieAtom_stsc;
class GrQTMovieAtom_stts;
class GrQTMovieAtom_stsz;
class GrQTMovieAtom_stco;
class GrQTMovieAtom_co64;

class GrMovieFrame;



class GrQTMovieTrack {
	
	friend class GrQTMovieDecoder;
	
public:
	enum class TrackType : i16_t {
		Undefined = 0,
		Video = 1,
		Audio = 2,
		Timecode = 3
	};
	
private:
	GrQTMovieDecoder *mDecoder;
	
	TrackType mTrackType;
	
	u32_t mCreationTime;
	u32_t mModificationTime;
	u32_t mTrackID;
	u32_t mDuration;
	u16_t mLayer;
	u16_t mAlternateGroup;
	r32_t mVolume;
	GrMat3f mMatrix;
	GrDimensiond mTrackDimension;
	
	u8_t mMediaVersion;
	u8_t mMediaFlags[3];
	u32_t mMediaCreationTime;
	u32_t mMediaModificationTime;
	u32_t mMediaTimeScale;
	u32_t mMediaDuration;
	u16_t mMediaLanguage;
	u16_t mMediaQuality;
	r64_t mMediaFrameRate;
	i32_t mMediaCodecType;			// One of GrQuickTime::VIDEO_CODEC_... or GrQuickTime::AUDIO_CODEC_
	fourcc_t mMediaCodecFourCC;
	r64_t mMediaDurationSec;		// Computed value

	fourcc_t mComponentType;
	fourcc_t mComponentSubType;
	char *mComponentName;

	fourcc_t mColorParameterType;		// 'nclc'
	u16_t mPrimariesIndex;
	u16_t mTransferFunctionIndex;
	u16_t mMatrixIndex;
	
	i16_t mAudioChannelCount;
	i16_t mAudioSampleBitDepth;
	
	u32_t mTotalSampleCount;
	u64_t mTotalSampleSize;
	u32_t mSampleSize;				// If this is not 0, then all samples have the same size
	u32_t mSampleDuration;			// If this is not 0, then all samples have the same duration
	
	u32_t mChunkCount;
	GrQuickTimeChunkInfo *mChunkInfoTable;
	GrQuickTimeSampleInfo *mSampleInfoTable;
	u32_t mMaxSampleSize;			// Size of the largest sample
	bool mChunksAreContiguous;
	
	
	GrQTMovieAtom_stsd *mSampleDescriptionAtom;
	GrQTMovieAtom_stsc *mSampleToChunkAtom;
	GrQTMovieAtom_stts *mTimeToSampleAtom;
	GrQTMovieAtom_stsz *mSampleSizeAtom;
	GrQTMovieAtom_stco *mChunkOffsetAtom;
	GrQTMovieAtom_co64 *mChunkOffset64Atom;
	
	
	// For video tracks
	
	VTDecompressionSessionRef mVideoDecompressionSession;
	CMVideoFormatDescriptionRef mVideoFormatDescription;


	// For timecode tracks
	
	bool mTimecodeDropFrame;
	bool mTimecode24HourMax;
	bool mTimecodeNegaticeTimesOK;
	bool mTimecodeCounter;
	u32_t mTimecodeNumberOfFrames;
	
	gr_err_t mBuildTrackErrCode;
	
	
public:
	GrQTMovieTrack(GrQTMovieDecoder *decoder);
	~GrQTMovieTrack();

	
	const char *getTrackTypeString() const noexcept;
	void setComponentName(const char *componentName);
	
	gr_err_t _buildTables();
	
	bool isVideoTrack() const noexcept { return mTrackType == TrackType::Video; }
	bool isAudioTrack() const noexcept { return mTrackType == TrackType::Audio; }
	bool isTimecodeTrack() const noexcept { return mTrackType == TrackType::Timecode; }


	bool isTimecodeDropFrame() { return mTimecodeDropFrame; }
	bool isTimecode24HourMax()  { return mTimecode24HourMax; }
	bool isTimecodeNegaticeTimesOK()  { return mTimecodeNegaticeTimesOK; }
	bool isTimecodeCounter()  { return mTimecodeCounter; }
	u32_t getTimecodeNumberOfFrames()  { return mTimecodeNumberOfFrames; };
	
	
	GrQTMovieDecoder *getDecoder() { return mDecoder; }
	
	u32_t getMediaTimeScale() { return mMediaTimeScale; }
	u32_t getMediaDuration() { return mMediaDuration; }
	
	r32_t getVideoFrameWidth() { return mTrackDimension.mWidth; }
	r32_t getVideoFrameHeight() { return mTrackDimension.mHeight; }
	GrDimensiond getVideoFrameDimension() { return mTrackDimension; }

	u32_t getTotalSampleCount() { return mTotalSampleCount; }
	u32_t getSampleDuration() { return mSampleDuration; }
	
	u32_t getMaxSampleSize() { return mMaxSampleSize; }
	
	u64_t getSampleOffset(u32_t sampleIndex);

	gr_err_t setUpVideoDecompressionSession();

	gr_err_t readTimecodeForEdit(u32_t editIndex, i32_t *outTimecode);
	gr_err_t readVideoSampleAtFrameIndex(u32_t frameIndex, u8_t *outData, u32_t *outSize);
	gr_err_t decodeVideoFrame(CFAllocatorRef allocator, u32_t frameIndex, u8_t *data, u32_t size, GrMovieFrame *outFrame);
};



#endif  /* __GrQTMovieTrack_h__ */
