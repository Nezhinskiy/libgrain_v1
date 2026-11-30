//
//  GrAudioRecorder.h
//  GrLib
//
//  Created by Roald Christesen on 08.02.22.
//

#ifndef __GrAudioRecorder_h__
#define __GrAudioRecorder_h__

#include "Gr.h"
#include "GrRefOb.h"
#include "GrSignal.h"
#include "GrString.h"

#import <AudioToolbox/AudioToolbox.h>



class GrTransportButton;



typedef struct {

	void *mRecorder;
	GrSignal *mSignal;

	i32_t mMonoChannel;
	i32_t mChannelCount;
	i32_t mSampleIndex;

	bool mWantToStop;

} GrAudioRecorderCallbackInfo;



class GrAudioRecorder : public GrRefOb {

public:
	enum {
		ERR_UNABLE_TO_SET_DEVICE = Gr::ERR_SPECIFIC,
		ERR_UNKNOWN_DEVICE,
	};
	
	enum {
		MAX_CHANNEL_COUNT = 16,

        // Three buffers: 1 filling, 2 draining, 3 sitting in the middle as spare to account for any lag
        RECORD_BUFFER_COUNT = 3
	};

	
protected:
	u32_t mDeviceID = 0;        // The input device
    bool mRunning = false;

    AudioStreamBasicDescription mAsbd;
    AudioFileID mRecordFile = 0;
    SInt64 mRecordPacket = 0;
    AudioQueueRef mAudioQueue = nil;
    r64_t mBufferSeconds = 0.5;
    
    

	
public:
    GrAudioRecorder() noexcept;
	~GrAudioRecorder() noexcept;
	
	virtual const char *className() const noexcept override { return "GrAudioRecorder"; }

    static void _inputCallback(void *userData, AudioQueueRef audioQueue, AudioQueueBufferRef queueBuffer, const AudioTimeStamp *startTime, UInt32 numberPacketDescriptions, const AudioStreamPacketDescription *packetDescs);


    void setFormat() noexcept;
    void start(const char *filePath) noexcept;
    void stop() noexcept;

    
    void copyEncoderCookieToFile(AudioQueueRef queue, AudioFileID fileHandle) noexcept;
    i32_t computeRecordBufferSize(const AudioStreamBasicDescription *format, AudioQueueRef queue, float seconds) noexcept;
    void getDefaultInputDeviceSampleRate(Float64 &outSampleRate) noexcept;
};



#endif  /* __GrAudioRecorder_h__ */
