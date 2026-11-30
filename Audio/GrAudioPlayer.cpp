//
//  GrAudioPlayer.cpp
//  GrLib
//
//  Created by Roald Christesen on 19.04.15.
//

#include "GrAudioPlayer.h"
#include "GrAudio.h"
#include "GrButton.h"
#include "GrValueComponent.h"
#include "GrTransportButton.h"
#include "GrAudioDeviceController.h"

#include <CoreAudio/CoreAudio.h>
#include <CoreAudio/AudioHardware.h>



OSStatus _GrAudioPlayer_AURenderCallback(
                                         
	void *inRefCon,
	AudioUnitRenderActionFlags *ioActionFlags,
	const AudioTimeStamp *inTimeStamp,
	UInt32 inBusNumber,
	UInt32 inNumberFrames,
	AudioBufferList *ioData) {
	
	
    for (UInt32 bufferIndex = 0; bufferIndex < ioData->mNumberBuffers; ++bufferIndex) {
        
        AudioBuffer *audioBuffer = &ioData->mBuffers[bufferIndex];
        
        GrAudioPlayerCallbackInfo *info = static_cast<GrAudioPlayerCallbackInfo *>(inRefCon);
        GrAudioPlayer *player = (GrAudioPlayer *)info->mPlayer;
        GrSignal *signal = info->mSignal;
        
        bool loopMode = player->isLoopMode();
        bool wantToStop = info->mWantToStop;
        
        
        i32_t channelCount = info->mChannelCount;
        if (channelCount > GrAudioPlayer::MAX_CHANNEL_COUNT ||
            audioBuffer->mNumberChannels != channelCount) {
            player->setErrOccurred(GrAudioPlayer::ERR_INDEX_CHANNEL_COUNT_MISMATCH);
            return -1;		// TODO: Which OSStatus to return?
        }
        
        i32_t frameCount = (i32_t)inNumberFrames;
        i32_t lastSampleIndex = info->mLastSampleIndex;
        i32_t sampleIndex = info->mSampleIndex;
        i32_t n = frameCount;
        
        if (!loopMode) {
            if (sampleIndex + frameCount > lastSampleIndex)
                n = lastSampleIndex - sampleIndex;
        }
        
        r32_t ca[GrAudioPlayer::MAX_CHANNEL_COUNT];
        r32_t a[GrAudioPlayer::MAX_CHANNEL_COUNT];
        r32_t aStep[GrAudioPlayer::MAX_CHANNEL_COUNT];
        
        for (i32_t i = 0; i < channelCount; i++) {
            ca[i] = player->getCurrAmplitude(i);
            a[i] = player->getAmplitude(i);
            aStep[i] = (a[i] - ca[i]) / n;
        }
        
        
        r32_t fadeOutA = player->getFadeOutAmplitude();
        r32_t fadeOutStep = player->getFadeOutStep();
        i32_t fadeOutStartIndex = INT32_MAX;
        
        if (!loopMode || wantToStop)
            fadeOutStartIndex = player->getFadeOutStartIndex();
        
        if (wantToStop && fadeOutStartIndex > sampleIndex)
            fadeOutStartIndex = sampleIndex;
        
        
        bool stop = false;
        
        r32_t *s = (r32_t *)signal->dataPtr(0, sampleIndex);
        r32_t *d = (r32_t *)audioBuffer->mData;
        
        // TODO: Check!
        if (info->mSilentN > 0) {
            i32_t n = frameCount * channelCount;
            while (n--) {
                *d++ = 0;
            }
            info->mSilentN--;
            return noErr;
        }
        
        
        {
            i32_t i = 0;
            while (i < n) {
                
                for (i32_t ci = 0; ci < channelCount; ci++) {
                    *d++ = *s++ * ca[ci] * fadeOutA;
                    ca[ci] += aStep[ci];
                }
                
                if (sampleIndex >= fadeOutStartIndex) {
                    fadeOutA -= fadeOutStep;
                    if (fadeOutA < 0.0f) {
                        fadeOutA = 0.0f;
                        stop = true;
                    }
                }
                
                if (loopMode && sampleIndex == lastSampleIndex) {
                    sampleIndex = info->mStartSampleIndex;
                    s = (r32_t *)signal->dataPtr(0, sampleIndex);
                }
                else
                    sampleIndex++;
                
                i++;
            }
            
            if (!loopMode && i < frameCount) {
                i32_t n = (frameCount - i) * channelCount;
                while (n--) {
                    *d++ = 0;
                }
                stop = true;
            }
            
            player->setFadeOutAmplitude(fadeOutA);
            
            info->mSampleIndex = sampleIndex;
            player->_amplitudeIsCurrent();
            
            if (stop) {
                player->_execStop();
            }
        }
        
    }
	
	return noErr;
}



GrAudioPlayer::GrAudioPlayer() noexcept : GrRefOb() {

    clearErr();

	mSignalCallbackInfo.mPlayer = this;
	
	resetLevel(1);
	resetRegion();
	

	// Configure the search parameters to find the default playback output unit

	AudioComponentDescription componentDesciption;
	componentDesciption.componentType = kAudioUnitType_Output;
    componentDesciption.componentSubType = kAudioUnitSubType_SystemOutput;  // kAudioUnitSubType_HALOutput, kAudioUnitSubType_SystemOutput, kAudioUnitSubType_DefaultOutput
	componentDesciption.componentManufacturer = kAudioUnitManufacturer_Apple;
	componentDesciption.componentFlags = 0;
	componentDesciption.componentFlagsMask = 0;


	// Get the default playback output unit.
    AudioComponent audioComponent = AudioComponentFindNext(NULL, &componentDesciption);
    if (audioComponent == NULL) {
		setErrOccurred(ERR_INDEX_NO_AUDIO_COMPONENT_FOUND);
        return;
	}

    // Check if the component was found.
    {
        // Query the component's name.
        CFStringRef componentName;
        AudioComponentCopyName(audioComponent, &componentName);
        mAudioComponentName.set(componentName);
        std::cout << "mAudioComponentName: " << mAudioComponentName << std::endl;
        CFRelease(componentName);
    }


	// Create a new unit based on this that we'll use for output.

    OSErr err = AudioComponentInstanceNew(audioComponent, &mAudioUnit);
    if (err != noErr) {
        setErrOccurred(ERR_INDEX_NO_AUDIO_UNIT_CREATED);
		return;
	}
    

    // Todo: Outputs "AddInstanceForFactory: No factory registered for id" after call of AudioComponentInstanceNew()
    
    err = AudioUnitInitialize(mAudioUnit);
	if (err != noErr) {
		setErrOccurred(ERR_INDEX_UNABLE_TO_INITIALIZE_AUDIO_UNIT);
		return;
	}
    
    
    // Todo:!!!
    
    UInt32 bufferSize = 2048;
    OSStatus status = AudioUnitSetProperty(mAudioUnit,
                                        kAudioUnitProperty_MaximumFramesPerSlice,
                                        kAudioUnitScope_Global,
                                        0,
                                        &bufferSize,
                                        sizeof(bufferSize));
    if (status != noErr) {
        
        char errorString[20];
        // See if it appears to be a 4-char-code
        *(UInt32*)(errorString + 1) = CFSwapInt32HostToBig(status);
        if (isprint(errorString[1]) && isprint(errorString[2]) &&
            isprint(errorString[3]) && isprint(errorString[4])) {
            errorString[0] = errorString[5] = '\'';
            errorString[6] = '\0';
        } else {
            // No, format it as an integer
            sprintf(errorString, "%d", (int)status);
        }
        
        fprintf(stderr, "Error: %s (%s)\n", "Setting buffer size", errorString);
    }

    
    // Attach callback.

	AURenderCallbackStruct renderCallbackStruct;
	renderCallbackStruct.inputProc = _GrAudioPlayer_AURenderCallback;
	renderCallbackStruct.inputProcRefCon = &mSignalCallbackInfo;
	err = AudioUnitSetProperty(mAudioUnit,
							   kAudioUnitProperty_SetRenderCallback,
							   kAudioUnitScope_Input,
							   0,
							   &renderCallbackStruct,
							   sizeof(renderCallbackStruct));
	if (err) {
		setErrOccurred(ERR_INDEX_UNABLE_TO_SET_RENDER_CALLBACK);
		return;
	}


    mDeviceReady = true;
	mInitialized = true;
}



GrAudioPlayer::~GrAudioPlayer() noexcept {

	GR_RELEASE(mSignal);

    if (mAudioUnit != nil) {
        AudioUnitUninitialize(mAudioUnit);
        AudioComponentInstanceDispose(mAudioUnit);
    }
	
	// TODO: What happens with ...
	// mPlayButton
	// mLevelComponent
}



void GrAudioPlayer::print(FILE *stream) const {
    
    fprintf(stream, "GrAudioPlayer:\n");
    fprintf(stream, "  mDeviceID: %d\n", mDeviceID);
    fprintf(stream, "  mInitialized: %d\n", mInitialized);

    fprintf(stream, "  mDeviceReady: %d\n", mDeviceReady);
    fprintf(stream, "  mPlayable: %d\n", mPlayable);
    fprintf(stream, "  mLoopMode: %d\n", mLoopMode);
    fprintf(stream, "  mPlaying: %d\n", mPlaying);
    
    // TODO: bool mErrOccurred[ERR_ARRAY_SIZE];

    fprintf(stream, "  mMonoMode: %d\n", mMonoMode);
    fprintf(stream, "  mMonoChannel: %d\n", mMonoChannel);
    fprintf(stream, "  mTotalLevel: %f\n", mTotalLevel);
    for (i32_t i = 0; i < MAX_CHANNEL_COUNT; i++) {
        fprintf(stream, "  channel [%d]: mChannelLevel: %f, mCurrAmplitude: %f\n", i, mChannelLevel[i], mCurrAmplitude[i]);
    }
    fprintf(stream, "  mFadeOutSampleCount: %d\n", mFadeOutSampleCount);
    fprintf(stream, "  mFadeOutStartIndex: %d\n", mFadeOutStartIndex);
    fprintf(stream, "  mFadeOutAmplitude: %f\n", mFadeOutAmplitude);
    fprintf(stream, "  mFadeOutStep: %f\n", mFadeOutStep);

    fprintf(stream, "  mSignalChannelCount: %d\n", mSignalChannelCount);
    fprintf(stream, "  mSignalSampleRate: %d\n", mSignalSampleRate);
    fprintf(stream, "  mSignalDataType: %s\n", Gr::dataTypeName(mSignalDataType));

    fprintf(stream, "  mAudioComponentName: %s\n", mAudioComponentName.utf8());

    fprintf(stream, "  has mSignal: %d\n", mSignal != nullptr);

    fprintf(stream, "  mStartSampleIndex: %d\n", mStartSampleIndex);
    fprintf(stream, "  mStopSampleIndex: %d\n", mStopSampleIndex);
    
    fprintf(stream, "  has mPlayButton: %d\n", mPlayButton != nullptr);
    fprintf(stream, "  has mLevelComponent: %d\n", mLevelComponent != nullptr);
}



void GrAudioPlayer::setErrOccurred(i32_t index) noexcept {
	
	if (index >= 0 && index <= ERR_ARRAY_SIZE)
		mErrOccurred[index] = true;
}



void GrAudioPlayer::clearErr() noexcept {

	for (i32_t i = 0; i < ERR_ARRAY_SIZE; i++)
		mErrOccurred[i] = false;
}



bool GrAudioPlayer::hasErr() const noexcept {
	
	for (i32_t i = 0; i < ERR_ARRAY_SIZE; i++) {
		if (mErrOccurred[i])
			return true;
	}
	
	return false;
}



const char *GrAudioPlayer::getErrStr(i32_t index) const noexcept {
    
	static const char *errNames[ERR_ARRAY_SIZE + 1] = {
		
		// Must correspond with "GrAudioPlayer::ERR_INDEX_..."
		
		"no audio component found",					// ERR_INDEX_NO_AUDIO_COMPONENT_FOUND
		"no audio unit created"						// ERR_INDEX_NO_AUDIO_UNIT_CREATED
		"unable to set render callback function",	// ERR_INDEX_UNABLE_TO_SET_RENDER_CALLBACK
		"unable to initialize audio unit",			// ERR_INDEX_UNABLE_TO_INITIALIZE_AUDIO_UNIT
		"unsupported number of channels",			// ERR_INDEX_UNSUPPORTED_CHANNEL_COUNT
		"channel count mismatch",					// ERR_INDEX_CHANNEL_COUNT_MISMATCH
		"unable to set device",						// ERR_INDEX_UNABLE_TO_SET_DEVICE
		"unable to set device while playing",		// ERR_INDEX_UNABLE_TO_SET_DEVICE_WHILE_PLAYING
		"unable to set unit properties",			// ERR_INDEX_UNABLE_TO_SET_UNIT_PROPERTIES
		"unable to start output unit",				// ERR_INDEX_UNABLE_TO_START_OUTPUT_UNIT
		"unable to stop",							// ERR_INDEX_UNABLE_TO_STOP
		"mono channel out of range",				// ERR_INDEX_MONO_CHANNEL_OUT_OF_RANGE
		"device is not ready", 						// ERR_INDEX_DEVICE_IS_NOT_READY
		"unknown error",
	};


	if (index >= 0 && index <= ERR_ARRAY_SIZE)
		return errNames[index];

	return errNames[ERR_ARRAY_SIZE];
}



OSStatus _GrAudioPlayer_deviceIsAliveCallback(AudioObjectID inObjectID, UInt32 inNumberAddresses, const AudioObjectPropertyAddress inAddresses[], void *inClientData) {

	GrAudioPlayer *player = (GrAudioPlayer *)inClientData;
	if (player) {
		player->stop();
		player->_removeAliveListener();
	}

	return 0;
}



gr_err_t GrAudioPlayer::setDevice(u32_t deviceID) noexcept {
	
	if (deviceID == GrAudioDeviceController::UNKNOWN_DEVICE_ID)
		return ERR_UNKNOWN_DEVICE;
		
	if (deviceID == mDeviceID)
		return Gr::SUCCESS;

	if (mPlaying) {
		setErrOccurred(ERR_INDEX_UNABLE_TO_SET_DEVICE_WHILE_PLAYING);
		return ERR_UNABLE_TO_SET_DEVICE_WHILE_PLAYING;
	}

	_removeAliveListener();

	UInt32 _deviceID = deviceID;
	OSStatus err = AudioUnitSetProperty(mAudioUnit,
										kAudioOutputUnitProperty_CurrentDevice,
										kAudioUnitScope_Global,
										0,
										&_deviceID,
										sizeof(_deviceID));
	if (err) {
		mDeviceReady = false;
		setErrOccurred(ERR_INDEX_UNABLE_TO_SET_DEVICE);
		return ERR_UNABLE_TO_SET_DEVICE;
	}

	_addAliveListener();

	mDeviceID = deviceID;
	mDeviceReady = true;

	return Gr::SUCCESS;
}



gr_err_t GrAudioPlayer::setDeviceByUID(const GrString &uid) noexcept {

	return setDevice(GrAudioDeviceController::getDeviceIDByUID(uid));
}



gr_err_t GrAudioPlayer::setSignal(GrSignal *signal) noexcept {

	if (signal == mSignal)
		return Gr::SUCCESS;		// Nothing changed


	// Stop playing before setting new buffer

	if (mPlaying) {
		stopAndWait();
	}


	GR_RELEASE(mSignal);		// Release the current buffer, if present

	
	mSignalChannelCount = 0;
	mSignalSampleRate = 0;
	mSignal = nullptr;
	mPlayable = false;

	mSignal = signal;

	if (!signal)
		return Gr::SUCCESS;

	GR_RETAIN(signal);		// Retain the new signal


	if (!signal->dataTypeIsReal32())
		return ERR_UNSUPPORTED_AUDIO_BUFFER_FORMAT;

	i32_t channelCount = signal->channelCount();
	if (channelCount < 1 || channelCount > 16) {
		setErrOccurred(ERR_INDEX_UNSUPPORTED_CHANNEL_COUNT);
		return ERR_UNSUPPORTED_CHANNEL_COUNT;
	}

	AudioStreamBasicDescription asbd = { 0 };

    asbd.mSampleRate = signal->sampleRate();
    asbd.mFormatID = kAudioFormatLinearPCM;
    asbd.mFormatFlags = kAudioFormatFlagsNativeFloatPacked;
// 	kAudioFormatFlagIsPacked | kAudioFormatFlagIsSignedInteger,
//	if (!signal->isInterleaved())
//		asbd.mFormatFlags |= kAudioFormatFlagIsNonInterleaved;
    asbd.mBytesPerPacket = signal->bytesPerSample() * channelCount;
    asbd.mFramesPerPacket = 1;
    asbd.mBytesPerFrame = signal->bytesPerSample() * channelCount;
    asbd.mChannelsPerFrame = channelCount;
    asbd.mBitsPerChannel = signal->bitsPerSample();
    asbd.mReserved = 0;

    OSErr err = AudioUnitSetProperty(mAudioUnit, kAudioUnitProperty_StreamFormat, kAudioUnitScope_Input, 0, &asbd, sizeof(AudioStreamBasicDescription));
	if (err) {
		setErrOccurred(ERR_INDEX_UNABLE_TO_SET_STREAM_FORMAT);
		return ERR_UNABLE_TO_SET_STREAM_FORMAT;
	}


	mSignalCallbackInfo.mSignal = mSignal;
	mSignalCallbackInfo.mChannelCount = mSignal->channelCount();
	mSignalCallbackInfo.mWantToStop = false;

	
	mSignalChannelCount = signal->channelCount();
	mSignalSampleRate = signal->sampleRate();
	mSignalDataType = signal->dataType();

	mPlayable = true;

	return Gr::SUCCESS;
}



void GrAudioPlayer::resetRegion() noexcept {
	
	mStartSampleIndex = 0;
	mStopSampleIndex = INT32_MAX - 1;
}



void GrAudioPlayer::setRegion(i32_t startSampleIndex, i32_t stopSampleIndex) noexcept {

	mStartSampleIndex = startSampleIndex;
	mStopSampleIndex = stopSampleIndex;
}



void GrAudioPlayer::setRegion(GrSignalRegion *region) noexcept {

	if (region)
		setRegion(region->left(), region->right());
	else
		resetRegion();
}



void GrAudioPlayer::resetLevel(r32_t amount) noexcept {

	mTotalLevel = GR_IN_RANGE(amount, 0, 1);

	for (i32_t channel = 0; channel < MAX_CHANNEL_COUNT; channel++)
		mChannelLevel[channel] = 1.0f;

	_updateAmplitudes();
}



void GrAudioPlayer::setTotalLevel(r32_t amount) noexcept {
	
	mTotalLevel = GR_IN_RANGE(amount, 0, 1);
	_updateAmplitudes();
}



void GrAudioPlayer::setChannelLevel(i32_t channel, r32_t amount) noexcept {
	
	if (isChannel(channel)) {
		mChannelLevel[channel] = GR_IN_RANGE(amount, 0, 1);
		_updateAmplitude(channel);
	}
}



r32_t GrAudioPlayer::getEffectiveChannelLevel(i32_t channel) const noexcept{

	return isChannel(channel) ? mChannelLevel[channel] * mTotalLevel : 0;
}



r32_t GrAudioPlayer::getAmplitude(i32_t channel) const noexcept {
	
	return isChannel(channel) ? mAmplitude[channel] : 0.0f;
}



r32_t GrAudioPlayer::getCurrAmplitude(i32_t channel) const noexcept {
	
	return isChannel(channel) ? mCurrAmplitude[channel] : 0.0f;
}



void GrAudioPlayer::_updateAmplitude(i32_t channel) noexcept {

	if (isChannel(channel))
		mAmplitude[channel] = GrAudio::amplitudeFromLevel(getEffectiveChannelLevel(channel));
}



void GrAudioPlayer::_updateAmplitudes() noexcept {

	for (i32_t channel = 0; channel < MAX_CHANNEL_COUNT; channel++)
		_updateAmplitude(channel);
}



void GrAudioPlayer::_amplitudeIsCurrent() noexcept {

	mCurrAmplitude[0] = mAmplitude[0];
	mCurrAmplitude[1] = mAmplitude[1];
	mCurrAmplitude[2] = mAmplitude[2];
	mCurrAmplitude[3] = mAmplitude[3];
}



void GrAudioPlayer::_updateFadeOut() noexcept {

	if (mSignal) {
	
		i32_t regionSampleCount = mStopSampleIndex - mStartSampleIndex + 1;

		mFadeOutSampleCount = GR_MIN(regionSampleCount, 1000);	// TODO: Why 1000?
		mFadeOutStartIndex = mStopSampleIndex - mFadeOutSampleCount;
		mFadeOutAmplitude = 1.0f;
		mFadeOutStep = 1.0f / mFadeOutSampleCount;
	}
}



void GrAudioPlayer::setPlayButton(GrTransportButton *button) noexcept {
	
	mPlayButton = button;
	if (mPlayButton)
		mPlayButton->setAudioPlayer(this);
}



void _grAudioPlayerSetVolumeAction(GrComponent *component, i32_t tag, void *infoPtr) {

	GrAudioPlayer *audioPlayer = (GrAudioPlayer *)infoPtr;
	if (audioPlayer) {
		GrValueComponent *valueComponent = (GrValueComponent *)component;
		audioPlayer->setTotalLevel(valueComponent->valueAsReal64() / 100);
	}
}



void GrAudioPlayer::setLevelComponent(GrValueComponent *component) noexcept {

	mLevelComponent = component;
	if (mLevelComponent) {
		mLevelComponent->setAction(_grAudioPlayerSetVolumeAction, this);
	}
}



gr_err_t GrAudioPlayer::start() noexcept {

	if (mPlaying || !mPlayable)
		return Gr::SUCCESS;
	
	if (!mDeviceReady) {
		setErrOccurred(ERR_INDEX_DEVICE_IS_NOT_READY);
		return ERR_DEVICE_IS_NOT_READY;
	}
	

    std::cout << "mLastSampleIndex: "  << mSignal->lastSampleIndex() << std::endl;
	mSignalCallbackInfo.mStartSampleIndex =
		Gr::clampInt32(mStartSampleIndex, 0, mSignal->lastSampleIndex());
	mSignalCallbackInfo.mLastSampleIndex =
		Gr::clampInt32(mStopSampleIndex,
							mSignalCallbackInfo.mStartSampleIndex,
							mSignal->lastSampleIndex());
	mSignalCallbackInfo.mSampleIndex = mSignalCallbackInfo.mStartSampleIndex;
	mSignalCallbackInfo.mSilentN = 12;	// Avoid klicks, TODO: 12 OK?

	if (mSignalCallbackInfo.mLastSampleIndex <= mSignalCallbackInfo.mSampleIndex)
		return Gr::SUCCESS;		// No samples to play

	
	// Compute absolute playback amplitude for all channels

	if (mMonoChannel < 0 || mMonoChannel > mSignalChannelCount) {
		setErrOccurred(ERR_INDEX_MONO_CHANNEL_OUT_OF_RANGE);
		return ERR_MONO_CHANNEL_OUT_OF_RANGE;
	}
	

	mSignalCallbackInfo.mMonoChannel = mMonoMode ? mMonoChannel : -1;
	mSignalCallbackInfo.mWantToStop = false;

	
	_amplitudeIsCurrent();
	_updateFadeOut();

	mPlaying = true;
	
	if (mPlayButton) {
		if (mPlayButton->componentType() == GrComponentType::TransportButton)
			((GrTransportButton *)mPlayButton)->start();
	}

    
    // Use Grand Central Dispatch (GCD) for Threading.

    dispatch_async(dispatch_get_global_queue(DISPATCH_QUEUE_PRIORITY_HIGH, 0), ^{
        OSStatus status = AudioOutputUnitStart(mAudioUnit);
        if (status != noErr) {
            setErrOccurred(ERR_INDEX_UNABLE_TO_START_OUTPUT_UNIT);
            // Handle error
        }
    });


	return Gr::SUCCESS;
}



void GrAudioPlayer::stop() noexcept {

	if (mPlaying) {
		mSignalCallbackInfo.mWantToStop = true;
	}
}



void GrAudioPlayer::stopAndWait() noexcept {

	if (mPlaying) {
		mSignalCallbackInfo.mWantToStop = true;

        gr_time_t tEnd = Gr::timeStamp() + (gr_time_t)(10000);    // Timeout 10 seconds
        
        i32_t i = 0;
		while (mPlaying) {		// TODO: Wait until really stopped!
			i++;
            if (Gr::timeStamp() > tEnd)  // TODO: Check!
                break;
		}
	}
}



void GrAudioPlayer::changePlaying() noexcept {

	if (mPlaying)
		stop();
 	else
		start();
}



void GrAudioPlayer::_execStop() noexcept {
	
	if (!mPlaying)
		return;
	
	mPlaying = false;


    // Stop the audio unit.

    dispatch_async(dispatch_get_global_queue(DISPATCH_QUEUE_PRIORITY_HIGH, 0), ^{
        OSStatus status = AudioOutputUnitStop(mAudioUnit);
        if (status != noErr) {
            setErrOccurred(ERR_INDEX_UNABLE_TO_STOP_OUTPUT_UNIT);
        }
    });
    
		
	if (mPlayButton) {
		if (mPlayButton->componentType() == GrComponentType::TransportButton) {

			// _execStop() can be called from an AU callback function
			// which may run on a thread different from the main thread.
			// Therefore dispatch it to the main queue!

			dispatch_async(dispatch_get_main_queue(), ^{
				((GrTransportButton *)mPlayButton)->stop();
			});
		}
	}
    
    /*

    if (mPlaybackThread.joinable()) {
        CFRunLoopStop(CFRunLoopGetCurrent());
        mPlaybackThread.join();
    }
     */
}



void GrAudioPlayer::_addAliveListener() noexcept {
	
	// Adds a listener for detecting, when the device 'mDeviceID' is disconnected
	
	static const AudioObjectPropertyAddress aliveAddress = {
		kAudioDevicePropertyDeviceIsAlive,
		kAudioObjectPropertyScopeGlobal,
        kAudioObjectPropertyElementMain
	};
	
	if (mDeviceID != 0)
		AudioObjectAddPropertyListener(mDeviceID, &aliveAddress, _GrAudioPlayer_deviceIsAliveCallback, this);
}



void GrAudioPlayer::_removeAliveListener() noexcept {

	static const AudioObjectPropertyAddress aliveAddress = {
		kAudioDevicePropertyDeviceIsAlive,
		kAudioObjectPropertyScopeGlobal,
        kAudioObjectPropertyElementMain
	};

	if (mDeviceID != 0)
		AudioObjectRemovePropertyListener(mDeviceID, &aliveAddress, _GrAudioPlayer_deviceIsAliveCallback, this);
}


