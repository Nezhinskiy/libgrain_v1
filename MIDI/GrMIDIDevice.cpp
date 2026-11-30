//
//  GrMIDIDevice.cpp
//  GrLib
//
//  Created by Roald Christesen on 16.10.23.
//

#include "GrMIDIDevice.h"




GrMIDIDevice::GrMIDIDevice() noexcept {
    
    mEntities.reserve(16);
}



GrMIDIDevice::~GrMIDIDevice() noexcept {
}



void GrMIDIDevice::print(FILE *stream) const {

    fprintf(stream, "GrMIDIDevice\n");
    fprintf(stream, "  name: %s, manufacturer: %s, model: %s, online: %d\n", mName.utf8(), mManufacturer.utf8(), mModel.utf8(), mOnlineFlag);
    
    for (auto &entity : mEntities) {
        entity.print();
    }
}



void GrMIDIDevice::_setCoreMIDIDevice(MIDIDeviceRef device) noexcept {

    _mCoreMIDIDevice = device;
    
    NSDictionary *nsProperties = NULL;
    CFDictionaryRef cfProperties = (__bridge CFDictionaryRef )nsProperties;
    MIDIObjectGetProperties(device, (CFPropertyListRef *)&cfProperties, YES);


    CFStringRef cfs;

    MIDIObjectGetStringProperty(device, kMIDIPropertyName, &cfs);
    mName = cfs;
    CFRelease(cfs);

    MIDIObjectGetStringProperty(device, kMIDIPropertyManufacturer, &cfs);
    mManufacturer = cfs;
    CFRelease(cfs);

    MIDIObjectGetStringProperty(device, kMIDIPropertyModel, &cfs);
    mModel = cfs;
    CFRelease(cfs);

    
    
    SInt32 isOffline;
    if (MIDIObjectGetIntegerProperty(device, kMIDIPropertyOffline, &isOffline) == noErr) {
        mOnlineFlag = !isOffline;
    }
    

    auto entityCount = (i32_t)MIDIDeviceGetNumberOfEntities(device);


    for (i32_t entityIndex = 0; entityIndex < entityCount; entityIndex++) {

        MIDIEntityRef coreEntity = MIDIDeviceGetEntity(device, entityIndex);

        mEntities.push_back(GrMIDIEntity());
        auto entity = &mEntities.back();

        if (MIDIObjectGetStringProperty(coreEntity, kMIDIPropertyDisplayName, &cfs) == noErr && cfs != NULL) {
            entity->mName = cfs;
            CFRelease(cfs);
        }

        auto sourceCount = (i32_t)MIDIEntityGetNumberOfSources(coreEntity);
        for (i32_t sourceIndex = 0; sourceIndex < sourceCount; sourceIndex++) {

            MIDIEndpointRef coreSource = MIDIEntityGetSource(coreEntity, sourceIndex);
            
            auto source = entity->addSource();
            
            MIDIUniqueID uniqueID;
            if (MIDIObjectGetIntegerProperty(coreSource, kMIDIPropertyUniqueID, &uniqueID) == noErr) {
                source->mUniqueId = (i32_t)uniqueID;
                if (MIDIObjectGetStringProperty(coreSource, kMIDIPropertyDisplayName, &cfs) == noErr && cfs != NULL) {
                    source->mName = cfs;
                    CFRelease(cfs);
                }
            }
        }

        auto destinationCount = (i32_t)MIDIEntityGetNumberOfDestinations(coreEntity);
        for (i32_t destinationIndex = 0; destinationIndex < destinationCount; destinationIndex++) {

            MIDIEndpointRef coreDestination = MIDIEntityGetDestination(coreEntity, destinationIndex);
            
            auto destination = entity->addDestination();
            
            MIDIUniqueID uniqueID;
            if (MIDIObjectGetIntegerProperty(coreDestination, kMIDIPropertyUniqueID, &uniqueID) == noErr) {
                destination->mUniqueId = (i32_t)uniqueID;
                if (MIDIObjectGetStringProperty(coreDestination, kMIDIPropertyDisplayName, &cfs) == noErr && cfs != NULL) {
                    destination->mName = cfs;
                    CFRelease(cfs);
                }
            }
        }
    }
}
