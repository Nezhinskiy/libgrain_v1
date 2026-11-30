//
//  GrQTMovieEncoder.h
//  GrLib
//
//  Created by Roald Christesen on 28.06.12.
//

#ifndef __GrQTMovieEncoder_h__
#define __GrQTMovieEncoder_h__

#include "Gr.h"
#include "GrMovieEncoder.h"
#include "GrImage.h"

#include <string.h>
#include <stddef.h>

#import <AudioToolbox/AudioQueue.h>
#import <AudioToolbox/AudioFile.h>
#import <AudioToolbox/AudioConverter.h>
#import <AVFoundation/AVFoundation.h>
#import <CoreMedia/CoreMedia.h>



class GrQTMovieEncoder : public GrMovieEncoder {

protected:
	AVAssetWriter *mAVAssetWriter = nil;
	AVAssetWriterInput *mAVVideoWriterInput = nil;
	AVAssetWriterInput *mAVAudioWriterInput = nil;
	AVAssetWriterInputPixelBufferAdaptor *mAVAdaptor = nil;

	CVPixelBufferRef mCurrentPixelBuffer = nil;
	CMAudioFormatDescriptionRef mAudioFormatDescription = nil;

	bool mVideoWriterRunning = false;
	CMTime mCoreMediaFrameTime = { 24, 600 };		//  1/25 sec.


public:
	GrQTMovieEncoder() noexcept;
	virtual ~GrQTMovieEncoder() noexcept;

	virtual const char *className() const noexcept override { return "GrQTMovieEncoder"; }

	virtual gr_err_t start() override;
	virtual gr_err_t encodeFrame(GrImage *image) override;
	virtual gr_err_t finish() override;

	void _setUpAudio();
	void _writeAudioTrackFromAudioBuffer();
    
    virtual gr_err_t encodeFrames(const GrString &pathFormat) noexcept override;
};



#endif  /* __GrQTMovieEncoder_h__ */
