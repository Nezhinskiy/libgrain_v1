//
//  GrAudioDeviceController.mm
//  GrLib
//
//  Created by Roald Christesen on 28.06.15.
//

#include "GrAudioDeviceController.h"
#include <string.h>
#include <stdio.h>



/*
 *	GrAudioDeviceInfo
 *
 ********************************************************************************/


void GrAudioDeviceInfo::setUID(CFStringRef uid) noexcept {
	
    mUid.set(uid);
}



void GrAudioDeviceInfo::setUName(CFStringRef name) noexcept {

	mName.set(name);
}



void GrAudioDeviceInfo::setUManufacturer(CFStringRef manufacturer) noexcept {

	mManufacturer.set(manufacturer);
}



/*
 *	GrAudioDeviceController
 *
 ********************************************************************************/


GrAudioDeviceController::GrAudioDeviceController() noexcept {

	setScope(Scope::Global);
}



GrAudioDeviceController::GrAudioDeviceController(Scope scope) noexcept {
	
	setScope(scope);
}



GrAudioDeviceController::~GrAudioDeviceController() noexcept {
	
	if (mDeviceIDTable)
		free(mDeviceIDTable);
}



const char *GrAudioDeviceController::getScopeName(Scope scope) noexcept {
	static const char *names[] = { "global", "input", "output", "play through" };
	return ((i16_t)scope < 0 || (i16_t)scope > (i16_t)Scope::PlayThrough) ? "unknown" : names[(i32_t)scope];
}



void GrAudioDeviceController::setScope(Scope scope) noexcept {
	
	mScope = scope;

	switch (scope) {
		case Scope::Input: mMacScope = kAudioObjectPropertyScopeInput; break;
		case Scope::Output: mMacScope = kAudioObjectPropertyScopeOutput; break;
		case Scope::PlayThrough: mMacScope = kAudioObjectPropertyScopePlayThrough; break;

		default:
			mScope = Scope::Global;
		case Scope::Global:
			mMacScope = kAudioObjectPropertyScopeGlobal;
	}
	
	update();
}



i32_t GrAudioDeviceController::countDevices() noexcept {

	AudioObjectPropertyAddress propertyAddress = {
		kAudioHardwarePropertyDevices,
		mMacScope,
        kAudioObjectPropertyElementMain
	};

	UInt32 dataSize = 0;
	OSStatus status = AudioObjectGetPropertyDataSize(kAudioObjectSystemObject, &propertyAddress, 0, NULL, &dataSize);
	if (status)
		return -1;

	return (i32_t)(dataSize / sizeof(AudioDeviceID));
}



gr_err_t GrAudioDeviceController::update() noexcept {

	AudioObjectPropertyAddress propertyAddress = {
		kAudioHardwarePropertyDevices,
		mMacScope,
        kAudioObjectPropertyElementMain
	};

	mDeviceCount = countDevices();
	if (mDeviceCount < 1)
		return Gr::ERR_SPECIFIC;

	if (mDeviceIDTable)
		free(mDeviceIDTable);


	UInt32 dataSize = mDeviceCount * sizeof(AudioDeviceID);
	mDeviceIDTable = static_cast<u32_t *>(malloc(dataSize));
	if (!mDeviceIDTable)
		return Gr::ERR_SPECIFIC;
    

	OSStatus status = AudioObjectGetPropertyData(kAudioObjectSystemObject, &propertyAddress, 0, NULL, &dataSize, mDeviceIDTable);
	if (status) {
		free(mDeviceIDTable);
		mDeviceIDTable = nullptr;
		return Gr::ERR_SPECIFIC;
	}
	
	return Gr::SUCCESS;
}



u32_t GrAudioDeviceController::getDeviceID(i32_t index) const noexcept {

	if (index < 0 || index >= mDeviceCount || !mDeviceIDTable)
		return UNKNOWN_DEVICE_ID;

	return mDeviceIDTable[index];
}



gr_err_t GrAudioDeviceController::getDeviceInfo(i32_t index, GrAudioDeviceInfo &outInfo) const noexcept {

	AudioObjectPropertyAddress propertyAddress = {
		kAudioHardwarePropertyDevices,
		mMacScope,
        kAudioObjectPropertyElementMain
	};

	u32_t deviceID = getDeviceID(index);
	if (deviceID == UNKNOWN_DEVICE_ID)
		return ERR_INVALID_DEVICE;
	
	outInfo.mDeviceID = deviceID;

	
	// Set properties to undefined/unknown

	outInfo.mBufferCount = -1;
	outInfo.mChannelCount = -1;
	outInfo.mLatency = -1;


	// Set properties with information from the device

	gr_err_t errCode = Gr::SUCCESS;
	AudioBufferList *bufferList = nullptr;
	
	CFStringRef deviceUID = nullptr;
	CFStringRef deviceName = nullptr;
	CFStringRef deviceManufacturer = nullptr;
	
	AudioValueRange *nominalSampleRates = nullptr;

	try {
		// Buffers, Channels

		UInt32 dataSize = 0;
		propertyAddress.mSelector = kAudioDevicePropertyStreamConfiguration;

		OSStatus status = AudioObjectGetPropertyDataSize(deviceID, &propertyAddress, 0, NULL, &dataSize);
        Gr::exc(status, Gr::ERR_SPECIFIC + 1);

		if (dataSize > 0) {
			bufferList = static_cast<AudioBufferList *>(malloc(dataSize));
            Gr::exc(!bufferList, Gr::ERR_MEM_CANT_ALLOCATE);
			
			status = AudioObjectGetPropertyData(deviceID, &propertyAddress, 0, NULL, &dataSize, bufferList);
            Gr::exc(status, Gr::ERR_SPECIFIC + 2);
			
			outInfo.mBufferCount = bufferList->mNumberBuffers;
			outInfo.mChannelCount = 0;
			for (i32_t i = 0; i < bufferList->mNumberBuffers; i++) {
				AudioBuffer *buffer = &bufferList->mBuffers[i];
				outInfo.mChannelCount += buffer->mNumberChannels;
			}
		}


		// Device UID

		dataSize = sizeof(deviceUID);
		propertyAddress.mSelector = kAudioDevicePropertyDeviceUID;
		status = AudioObjectGetPropertyData(deviceID, &propertyAddress, 0, NULL, &dataSize, &deviceUID);
        Gr::exc(status, Gr::ERR_SPECIFIC + 3);
		
		outInfo.setUID(deviceUID);

		
		// Device name

		dataSize = sizeof(deviceName);
		propertyAddress.mSelector = kAudioObjectPropertyName;	// kAudioDevicePropertyDeviceNameCFString;
		status = AudioObjectGetPropertyData(deviceID, &propertyAddress, 0, NULL, &dataSize, &deviceName);
        Gr::exc(status, Gr::ERR_SPECIFIC + 4);
		
		outInfo.setUName(deviceName);

		
		// Device manufacturer
		
		dataSize = sizeof(deviceManufacturer);
		propertyAddress.mSelector = kAudioObjectPropertyManufacturer;	// kAudioDevicePropertyDeviceManufacturerCFString;
		status = AudioObjectGetPropertyData(deviceID, &propertyAddress, 0, NULL, &dataSize, &deviceManufacturer);
        Gr::exc(status, Gr::ERR_SPECIFIC + 5);
		
		outInfo.setUManufacturer(deviceManufacturer);


		// Latency

		propertyAddress.mSelector = kAudioDevicePropertyLatency;
		UInt32 latency;
		dataSize = sizeof(UInt32);
		status = AudioObjectGetPropertyData(deviceID, &propertyAddress, 0, NULL, &dataSize, &latency);
		if (!status)
			outInfo.mLatency = latency;
		

		// Nominal sample rate
		
		propertyAddress.mSelector = kAudioDevicePropertyNominalSampleRate;
		Float64 nominalSampleRate = 0.0;
		dataSize = sizeof(Float64);
		status = AudioObjectGetPropertyData(deviceID, &propertyAddress, 0, NULL, &dataSize, &nominalSampleRate);
		if (!status)
			outInfo.mNominalSampleRate = (i32_t)nominalSampleRate;


		// Determine the supported sample rates

		propertyAddress.mSelector = kAudioDevicePropertyAvailableNominalSampleRates;
		dataSize = 0;
		status = AudioObjectGetPropertyDataSize(deviceID, &propertyAddress, 0, NULL, &dataSize);
		if (!status && dataSize > 0) {
			nominalSampleRates = static_cast<AudioValueRange *>(malloc(dataSize * sizeof(AudioValueRange)));
            Gr::exc(!nominalSampleRates, Gr::ERR_MEM_CANT_ALLOCATE);

			status = AudioObjectGetPropertyData(deviceID, &propertyAddress, 0, NULL, &dataSize, nominalSampleRates);
			if (!status) {
				outInfo.mPreferredSampleRatesCount =
					Gr::clampInt32((dataSize / sizeof(AudioValueRange)),
									  0, GrAudioDeviceInfo::PREFERRED_SAMPLE_RATES_MAX_COUNT);
				for (i32_t i = 0; i < outInfo.mPreferredSampleRatesCount; i++)
					outInfo.mPreferredSampleRates[i] = (i32_t)nominalSampleRates[i].mMinimum;	// nomalSampleRates[i].mMaximum
			}
		}

/*	TODO:!!!!!
		kAudioDevicePropertyDeviceIsAlive
		kAudioDevicePropertyDeviceIsRunning
		kAudioDevicePropertyDeviceCanBeDefaultDevice
		kAudioDevicePropertyDeviceCanBeDefaultSystemDevice
		kAudioDevicePropertySafetyOffset
		kAudioDevicePropertyNominalSampleRate Float64
		kAudioDevicePropertyIsHidden
*/
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}
	catch (...) {
		errCode = Gr::ERR_UNKNOWN;
	}


	// Clean up
	
	free(bufferList);
	free(nominalSampleRates);

	if (deviceUID != nullptr)
		CFRelease(deviceUID);
	if (deviceName != nullptr)
		CFRelease(deviceName);
	if (deviceManufacturer != nullptr)
		CFRelease(deviceManufacturer);
	
	
	return errCode;
}



u32_t GrAudioDeviceController::getDeviceIDByUID(const GrString &uid) noexcept {

	AudioObjectPropertyAddress propertyAddress = {
		kAudioHardwarePropertyDevices,
		kAudioObjectPropertyScopeGlobal,
        kAudioObjectPropertyElementMain
	};
	
	
	UInt32 dataSize = 0;
	OSStatus status = AudioObjectGetPropertyDataSize(kAudioObjectSystemObject, &propertyAddress, 0, NULL, &dataSize);
	if (status)
		return UNKNOWN_DEVICE_ID;

	
	i32_t deviceCount = (i32_t)(dataSize / sizeof(AudioDeviceID));
	if (deviceCount > 0) {

		AudioDeviceID deviceIDTable[deviceCount];

		OSStatus status = AudioObjectGetPropertyData(kAudioObjectSystemObject, &propertyAddress, 0, NULL, &dataSize, deviceIDTable);
		if (!status) {

			for (i32_t i = 0; i < deviceCount; i++) {
			
				CFStringRef deviceUID = nullptr;
				UInt32 dataSize = sizeof(deviceUID);

				propertyAddress.mSelector = kAudioDevicePropertyDeviceUID;

				status = AudioObjectGetPropertyData(deviceIDTable[i], &propertyAddress, 0, NULL, &dataSize, &deviceUID);
				if (!status && deviceUID) {
					
					if (strcmp([(__bridge NSString *)deviceUID UTF8String], uid.utf8()) == 0) {
						CFRelease(deviceUID);
						return deviceIDTable[i];
					}
				}
				
				if (deviceUID) {
					CFRelease(deviceUID);
				}
			}
		}
	}
	
	return UNKNOWN_DEVICE_ID;
}
