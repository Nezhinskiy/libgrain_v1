//
//  GrAudioDeviceController.h
//  GrLib
//
//  Created by Roald Christesen on 28.06.15.
//

#ifndef __GrAudioDeviceController_h__
#define __GrAudioDeviceController_h__

#include "GrOb.h"
#include "GrAudio.h"
#include "GrString.h"

#import "AVFoundation/AVFoundation.h"



class GrAudioDeviceInfo {

public:
	enum {
		PREFERRED_SAMPLE_RATES_MAX_COUNT = 16
	};

public:
	u32_t mDeviceID = UINT32_MAX;	// GrAudioDeviceController::UNKNOWN_DEVICE_ID
	GrString mUid;
	GrString mName;
	GrString mManufacturer;

	i32_t mBufferCount = -1;
	i32_t mChannelCount = -1;
	i32_t mNominalSampleRate = 0;
	i32_t mPreferredSampleRates[PREFERRED_SAMPLE_RATES_MAX_COUNT];
	i16_t mPreferredSampleRatesCount = 0;
	i32_t mLatency = -1;

	
public:
	GrAudioDeviceInfo() noexcept {}
	~GrAudioDeviceInfo() noexcept {}

	void setUID(CFStringRef uid) noexcept;
	void setUName(CFStringRef name) noexcept;
	void setUManufacturer(CFStringRef manufacturer) noexcept;
};




class GrAudioDeviceController {

public:
	enum {
		ERR_INVALID_DEVICE = Gr::ERR_SPECIFIC,
	};

	enum class Scope {
		Global = 0,
		Input,
		Output,
		PlayThrough,
	};

	enum {
		UNKNOWN_DEVICE_ID = UINT32_MAX
	};

	
private:
	Scope mScope;
	AudioObjectPropertyScope mMacScope;
	
	i32_t mDeviceCount = 0;
	u32_t *mDeviceIDTable = nullptr;	// macOS uses UInt32 type, which is the same as u32_t


public:
	GrAudioDeviceController() noexcept;
	GrAudioDeviceController(Scope scope) noexcept;
	~GrAudioDeviceController() noexcept;

	Scope getScope() const noexcept { return mScope; };
	static const char *getScopeName(Scope scope) noexcept;
	const char *getScopeName() const noexcept { return getScopeName(mScope); }
	i32_t getDeviceCount() const noexcept { return mDeviceCount; }

	void setScope(Scope scope) noexcept;

	i32_t countDevices() noexcept;
	gr_err_t update() noexcept;

	u32_t getDeviceID(i32_t index) const noexcept;
	gr_err_t getDeviceInfo(i32_t index, GrAudioDeviceInfo &outInfo) const noexcept;

	static u32_t getDeviceIDByUID(const GrString &uid) noexcept;
};



#endif  /* __GrAudioDeviceController_h__ */
