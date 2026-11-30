//
//  GrAudioRecorder.cpp
//  GrLib
//
//  Created by Roald Christesen on 08.02.22.
//

#include "GrAudioRecorder.h"
#include "GrAudio.h"
#include "GrButton.h"
#include "GrValueComponent.h"
#include "GrTransportButton.h"
#include "GrAudioDeviceController.h"






GrAudioRecorder::GrAudioRecorder() noexcept : GrRefOb() {

	
}



GrAudioRecorder::~GrAudioRecorder() noexcept {

}



void GrAudioRecorder::_inputCallback(void *userData, AudioQueueRef audioQueue, AudioQueueBufferRef queueBuffer, const AudioTimeStamp *startTime, UInt32 numberPacketDescriptions, const AudioStreamPacketDescription *packetDescs) {
    
    GrAudioRecorder *recorder = (GrAudioRecorder *)userData;
    
    printf("recorder->mRecordPacket %lld\n", recorder->mRecordPacket);
/*
    printf("mAudioDataBytesCapacity = %d\n", inBuffer->mAudioDataBytesCapacity);
    printf("mAudioData = %ld\n", (long)inBuffer->mAudioData);
    printf("mAudioDataByteSize = %d\n", inBuffer->mAudioDataByteSize);
    printf("mUserData = %ld\n", (long)inBuffer->mUserData);
    printf("mPacketDescriptionCapacity = %d\n", inBuffer->mPacketDescriptionCapacity);
*/
    

    if (numberPacketDescriptions > 0) {

        OSStatus status = AudioFileWritePackets(recorder->mRecordFile, FALSE, queueBuffer->mAudioDataByteSize, packetDescs, recorder->mRecordPacket, &numberPacketDescriptions, queueBuffer->mAudioData);
        if (status) {
            printf("Error status = %d\n", status); // TODO: Error!!!
        }

        recorder->mRecordPacket += numberPacketDescriptions;
    }


    if (recorder->mRunning) {

        OSStatus status = AudioQueueEnqueueBuffer(audioQueue, queueBuffer, 0, NULL);
        if (status) {
            printf("Error status = %d\n", status); // TODO: Error!!!
        }
    }
}



void GrAudioRecorder::setFormat() noexcept {

    memset(&mAsbd, 0, sizeof(mAsbd));

    mAsbd.mFormatID = kAudioFormatLinearPCM;
    mAsbd.mChannelsPerFrame = 2;
    mAsbd.mSampleRate = 16000.0;

//    getDefaultInputDeviceSampleRate(mAsbd.mSampleRate);

    // Normally, first, we call the 'AudioFormatGetPropertyInfo' to get the
    // necessary data size to pass to the 'AudioFormatGetProperty'. However,
    // we already know that the 'kAudioFormatProperty_FormatInfo' property
    // will need size equal to sizeof(AudioStreamBasicDescription)' because
    // this is the structure it fills and returns back.

    UInt32 asbdSize = sizeof(mAsbd);
    OSStatus status = AudioFormatGetProperty(kAudioFormatProperty_FormatInfo, 0, NULL, &asbdSize, &mAsbd);
    if (status) {
        printf("Error status = %d\n", status); // TODO: Error!!!
    }

    mAsbd.mBitsPerChannel = 16;
    mAsbd.mChannelsPerFrame = 2;
    mAsbd.mFramesPerPacket = 1;
    mAsbd.mBytesPerFrame = 4;
    mAsbd.mBytesPerPacket = 4;
    mAsbd.mFormatFlags = kAudioFormatFlagIsBigEndian | kAudioFormatFlagIsSignedInteger;
}



void GrAudioRecorder::start(const char *filePath) noexcept {
    
    mRunning = false;
    mRecordFile = 0;
    mRecordPacket = 0;

    mAudioQueue = nil;

    OSStatus status = AudioQueueNewInput(&mAsbd, _inputCallback, this, NULL, NULL, 0, &mAudioQueue);
    if (status) {
        printf("Error status = %d\n", status); // TODO: Error!!!
    }


    // The fact that we now have an AudioQueue, it means that we can update our
    // 'AudioStreamBasicDescription' at hand. The property that we can query info
    // for is 'kAudioQueueProperty_StreamDescription'.

    UInt32 asbdSize = sizeof(mAsbd);
    status = AudioQueueGetProperty(mAudioQueue, kAudioQueueProperty_StreamDescription, &mAsbd, &asbdSize);
    if (status) {
        printf("Error status = %d\n", status); // TODO: Error!!!
    }
    

    // Set up file (e.g. "output.caf")
    
    NSString *audioFilePath = [[NSString stringWithUTF8String:filePath] stringByExpandingTildeInPath];
    NSURL *audioURL = [NSURL fileURLWithPath:audioFilePath];
    
    status = AudioFileCreateWithURL((__bridge CFURLRef)audioURL, kAudioFileAIFFType, &mAsbd, kAudioFileFlags_EraseFile, &mRecordFile);
    if (status) {
        printf("Error status = %d\n", status); // TODO: Error!!!
    }

    // CheckError(status, "Creating audio file with URL");


    copyEncoderCookieToFile(mAudioQueue, mRecordFile);
    
    // Other setup as needed
    int bufferByteSize = computeRecordBufferSize(&mAsbd, mAudioQueue, mBufferSeconds);
    
    int bufferIndex = 0;
    for (bufferIndex = 0; bufferIndex < RECORD_BUFFER_COUNT; bufferIndex++) {
        
        AudioQueueBufferRef buffer;

        status = AudioQueueAllocateBuffer(mAudioQueue, bufferByteSize, &buffer);
        if (status) {
            printf("Error status = %d\n", status); // TODO: Error!!!
        }

        status = AudioQueueEnqueueBuffer(mAudioQueue, buffer, 0, NULL);
        if (status) {
            printf("Error status = %d\n", status); // TODO: Error!!!
        }
    }


    // Start queue

    mRunning = true;
    status = AudioQueueStart(mAudioQueue, NULL);
    if (status) {
        printf("Error status = %d\n", status); // TODO: Error!!!
    }
}



void GrAudioRecorder::stop() noexcept {

    mRunning = false;

    // Stop queue
    OSStatus status = AudioQueueStop(mAudioQueue, TRUE);
    if (status) {
        printf("Error status = %d\n", status); // TODO: Error!!!
    }


    // clean up

    // a codec may update its magic cookie at the end of an encoding session
    // so reapply it to the file now
    copyEncoderCookieToFile(mAudioQueue, mRecordFile);

    status = AudioQueueDispose(mAudioQueue, TRUE);
    if (status) {
        printf("Error status = %d\n", status); // TODO: Error!!!
    }

    status = AudioFileClose(mRecordFile);
    if (status) {
        printf("Error status = %d\n", status); // TODO: Error!!!
    }
}



void GrAudioRecorder::copyEncoderCookieToFile(AudioQueueRef queue, AudioFileID fileHandle) noexcept {

    UInt32 propertyValueSize = 0;
  
    return; // TODO:!!!!

    OSStatus status = AudioQueueGetPropertySize(queue, kAudioQueueProperty_MagicCookie, &propertyValueSize);
    if (status) {
        printf("Error status = %d\n", status); // TODO: Error!!!
        return; // TODO: Error!
    }

//    CheckError(err , "Getting the size of the value of the Audio Queue property kAudioConverterCompressionMagicCookie");
    if (propertyValueSize > 0) {
    
        UInt8 *magicCookie = (UInt8 *)malloc(propertyValueSize);
        AudioQueueGetProperty(mAudioQueue, kAudioQueueProperty_MagicCookie, (void *)magicCookie, &propertyValueSize);
        if (status) {
            printf("Error status = %d\n", status); // TODO: Error!!!
        }

            
        status = AudioFileSetProperty(fileHandle, kAudioFilePropertyMagicCookieData, propertyValueSize, magicCookie);
        if (status) {
            printf("Error status = %d\n", status); // TODO: Error!!!
        }

        free(magicCookie);
    }
}



i32_t GrAudioRecorder::computeRecordBufferSize(const AudioStreamBasicDescription *format, AudioQueueRef queue, float seconds) noexcept {

    assert(seconds > 0);
    assert(format->mSampleRate > 0);
  
    int totalNumberOfSamples = seconds * format->mSampleRate;
    int totalNumberOfFrames = (int)std::ceil(totalNumberOfSamples);
  
    if (format->mBytesPerFrame > 0) {
        return totalNumberOfFrames * format->mBytesPerFrame;
    }
  
    UInt32 maxPacketSize = 0;
  
    if (format->mBytesPerPacket > 0) {
        maxPacketSize = format->mBytesPerPacket;
    }
    else {
        UInt32 propertySize = sizeof(maxPacketSize);
        OSStatus status = AudioQueueGetProperty(queue,
                                     kAudioQueueProperty_MaximumOutputPacketSize,
                                     &maxPacketSize,
                                                &propertySize);
        if (status) {
            printf("Error status = %d\n", status); // TODO: Error!!!
        }
    }
  
    int totalNumberOfPackets = 0;
    int numberOfFramesPerPacket = 1;
  
    if (format->mFramesPerPacket > 0) {
        numberOfFramesPerPacket = format->mFramesPerPacket;
    }
  
    totalNumberOfPackets = totalNumberOfFrames / numberOfFramesPerPacket;
    
    // We have number of packets and packet size. Hence we can now get the number of bytes needed.
    return totalNumberOfPackets * maxPacketSize;
}




void GrAudioRecorder::getDefaultInputDeviceSampleRate(Float64 &outSampleRate) noexcept {

    AudioObjectPropertyAddress propertyAddress;
  
    propertyAddress.mSelector = kAudioHardwarePropertyDefaultInputDevice;
    propertyAddress.mScope = kAudioObjectPropertyScopeGlobal;
    propertyAddress.mElement = 0; // master element
      
    AudioDeviceID deviceID = 0;
    UInt32 propertySize = sizeof(AudioDeviceID);
      
    OSStatus status = AudioObjectGetPropertyData(kAudioObjectSystemObject, &propertyAddress, 0, NULL, &propertySize, &deviceID);
      
    propertyAddress.mSelector = kAudioDevicePropertyNominalSampleRate;
    propertyAddress.mScope = kAudioObjectPropertyScopeGlobal;
    propertyAddress.mElement = 0;
    propertySize = sizeof(Float64);
      
    status = AudioObjectGetPropertyData(deviceID, &propertyAddress, 0, NULL, &propertySize, &outSampleRate);
}
