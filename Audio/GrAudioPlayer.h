//
//  GrAudioPlayer.h
//  GrLib
//
//  Created by Roald Christesen on 19.04.15.
//

#ifndef __GrAudioPlayer_h__
#define __GrAudioPlayer_h__

#include "Gr.h"
#include "GrRefOb.h"
#include "GrSignal.h"
#include "GrString.h"

#import <AudioToolbox/AudioToolbox.h>



class GrTransportButton;
class GrValueComponent;



typedef struct {

	void *mPlayer;
	GrSignal *mSignal;

	i32_t mMonoChannel;
	i32_t mChannelCount;
	i32_t mStartSampleIndex;
	i32_t mLastSampleIndex;
	i32_t mSampleIndex;
	i32_t mSilentN;

	bool mWantToStop;

} GrAudioPlayerCallbackInfo;



class GrAudioPlayer : public GrRefOb {

public:
	enum {
		ERR_INDEX_NO_AUDIO_COMPONENT_FOUND = 0,
		ERR_INDEX_NO_AUDIO_UNIT_CREATED,
		ERR_INDEX_UNABLE_TO_SET_RENDER_CALLBACK,
		ERR_INDEX_UNABLE_TO_INITIALIZE_AUDIO_UNIT,
		ERR_INDEX_UNSUPPORTED_CHANNEL_COUNT,
		ERR_INDEX_CHANNEL_COUNT_MISMATCH,
		ERR_INDEX_UNABLE_TO_SET_DEVICE,
		ERR_INDEX_UNABLE_TO_SET_DEVICE_WHILE_PLAYING,
		ERR_INDEX_UNABLE_TO_SET_STREAM_FORMAT,
		ERR_INDEX_UNABLE_TO_START_OUTPUT_UNIT,
		ERR_INDEX_UNABLE_TO_STOP_OUTPUT_UNIT,
		ERR_INDEX_MONO_CHANNEL_OUT_OF_RANGE,
		ERR_INDEX_DEVICE_IS_NOT_READY,
		
		ERR_ARRAY_SIZE
	};

	enum {
		ERR_UNABLE_TO_SET_DEVICE = Gr::ERR_SPECIFIC,
		ERR_UNKNOWN_DEVICE,
		ERR_UNABLE_TO_SET_DEVICE_WHILE_PLAYING,
		ERR_UNSUPPORTED_AUDIO_BUFFER_FORMAT,
		ERR_UNSUPPORTED_CHANNEL_COUNT,
		ERR_UNABLE_TO_SET_STREAM_FORMAT,
		ERR_MONO_CHANNEL_OUT_OF_RANGE,
		ERR_UNABLE_TO_START_OUTPUT_UNIT,
		ERR_DEVICE_IS_NOT_READY
	};
	
	enum {
		MAX_CHANNEL_COUNT = 16
	};
	
	enum {
		ACTION_STOPPED = 0,
		ACTION_STARTED = 1
	};
	

	
protected:
	u32_t mDeviceID = 0;
	
	bool mInitialized = false;
	bool mDeviceReady = false;
	bool mPlayable = false;
	bool mLoopMode = false;
	volatile bool mPlaying = false;

	bool mErrOccurred[ERR_ARRAY_SIZE];

	bool mMonoMode = false;
	i32_t mMonoChannel = 0;
	r32_t mTotalLevel;
	r32_t mChannelLevel[MAX_CHANNEL_COUNT];
	r32_t mAmplitude[MAX_CHANNEL_COUNT];
	r32_t mCurrAmplitude[MAX_CHANNEL_COUNT];

	i32_t mFadeOutSampleCount = 2000;
	i32_t mFadeOutStartIndex;
	r32_t mFadeOutAmplitude;
	r32_t mFadeOutStep;
	
	i32_t mSignalChannelCount = 0;
	i32_t mSignalSampleRate = 0;
	GrDataType mSignalDataType = GrDataType::Real32;

	AudioComponentInstance mAudioUnit = nil;
    GrString mAudioComponentName;

	GrSignal *mSignal = nullptr;
	GrAudioPlayerCallbackInfo mSignalCallbackInfo;

	i32_t mStartSampleIndex = 0;
	i32_t mStopSampleIndex;

	GrTransportButton *mPlayButton = nullptr;
	GrValueComponent *mLevelComponent = nullptr;

    
public:
	GrAudioPlayer() noexcept;
	~GrAudioPlayer() noexcept;
	
	virtual const char *className() const noexcept override { return "GrAudioPlayer"; }
    
    virtual void print(FILE *stream = stdout) const override;


	void setErrOccurred(i32_t index) noexcept;
	void clearErr() noexcept;
	bool hasErr() const noexcept;
	const char *getErrStr(i32_t index) const noexcept;

	bool isChannel(i32_t channel) const noexcept { return channel >= 0 && channel < MAX_CHANNEL_COUNT; }
	
	gr_err_t setDevice(u32_t deviceID) noexcept;
	gr_err_t setDeviceByUID(const GrString &uid) noexcept;

	gr_err_t setSignal(GrSignal *signal) noexcept;
	void resetRegion() noexcept;
	void setRegion(i32_t startSampleIndex, i32_t stopSampleIndex) noexcept;
	void setRegion(GrSignalRegion *region) noexcept;

	void setMonoChannel(i32_t channel) noexcept { mMonoChannel = channel; }
	i32_t getMonoChannel() const noexcept { return mMonoChannel; }
	void setMonoMode(bool mode) noexcept { mMonoMode = mode; }
	void enableMonoMode() noexcept { mMonoMode = true; }
	void disableMonoMode() noexcept { mMonoMode = false; }
	bool isMonoMode() const noexcept { return mMonoMode; }
	void resetLevel(r32_t amount) noexcept;
	void setTotalLevel(r32_t amount) noexcept;
	void setChannelLevel(i32_t channel, r32_t amount) noexcept;
	r32_t getEffectiveChannelLevel(i32_t channel) const noexcept;
	r32_t getAmplitude(i32_t channel) const noexcept;
	r32_t getCurrAmplitude(i32_t channel) const noexcept;
	void _updateAmplitude(i32_t channel) noexcept;
	void _updateAmplitudes() noexcept;
	void _amplitudeIsCurrent() noexcept;

	void setFadeOutSampleCount(i32_t sampleCount) noexcept { mFadeOutSampleCount = sampleCount; }
	void _updateFadeOut() noexcept;
	i32_t getFadeOutSampleCount() const noexcept { return mFadeOutSampleCount; }
	i32_t getFadeOutStartIndex() const noexcept { return mFadeOutStartIndex; }
	r32_t getFadeOutAmplitude() const noexcept { return mFadeOutAmplitude; }
	void setFadeOutAmplitude(r32_t amplitude) noexcept { mFadeOutAmplitude = amplitude; }
	r32_t getFadeOutStep() const noexcept { return mFadeOutStep; }

	void setPlayButton(GrTransportButton *button) noexcept;
	void setLevelComponent(GrValueComponent *component) noexcept;

	gr_err_t start() noexcept;
	void stop() noexcept;
	void stopAndWait() noexcept;
	void changePlaying() noexcept;
	void _execStop() noexcept;
	bool isPlaying() noexcept { return mPlaying; }


	void _addAliveListener() noexcept;
	void _removeAliveListener() noexcept;

	
	bool isLoopMode() const noexcept { return mLoopMode; }
	void setLoopMode(bool flag) noexcept { mLoopMode = flag; }
};



#endif  /* __GrAudioPlayer_h__ */
