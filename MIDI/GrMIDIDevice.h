//
//  GrMIDIDevice.h
//  GrLib
//
//  Created by Roald Christesen on 16.10.23.
//

#ifndef __GrMIDIDevice_h__
#define __GrMIDIDevice_h__

#include "Gr.h"
#include "GrOb.h"
#include "GrArray.h"
#include "GrRefList.h"
#include "GrString.h"

#import <CoreMIDI/CoreMIDI.h>



class GrMIDISource : public GrRefOb {

    friend class GrMIDIDevice;
    friend class GrMIDIEntity;

protected:
    GrString mName;
    i32_t mUniqueId = 0;

public:
    virtual void print(FILE *stream = stdout) const override {
        fprintf(stream, "GrMIDISource\n");
        fprintf(stream, "  name: %s, uniqueId: %d\n", mName.utf8(), mUniqueId);
    }
};



class GrMIDIDestination : public GrRefOb {

    friend class GrMIDIDevice;
    friend class GrMIDIEntity;

protected:
    GrString mName;
    i32_t mUniqueId = 0;

public:
    virtual void print(FILE *stream = stdout) const override {
        fprintf(stream, "GrMIDIDestination\n");
        fprintf(stream, "  name: %s, uniqueId: %d\n", mName.utf8(), mUniqueId);
    }
};



class GrMIDIEntity : public GrRefOb {
    
    friend class GrMIDIDevice;

public:
    
protected:
    GrString mName;
    i32_t mCable = 0;
    i32_t mUniqueId = 0;

    std::vector<GrMIDISource> mSources;
    std::vector<GrMIDIDestination> mDestinations;

public:
    
    GrMIDIEntity() noexcept {
    }

    ~GrMIDIEntity() noexcept {
    }

    virtual const char *className() const noexcept override { return "GrMIDIEntity"; }
    
    virtual void print(FILE *stream = stdout) const override {
        fprintf(stream, "GrMIDIEntity\n");
        fprintf(stream, "  name: %s, uniqueId: %d, cable: %d\n", mName.utf8(), mUniqueId, mCable);
        fprintf(stream, "  sources: %lu, destinations: %lu\n", mSources.size(), mDestinations.size());

        for (auto &source : mSources) {
            source.print();
        }

        for (auto &destination : mDestinations) {
            destination.print();
        }
    }
    
    GrMIDISource *addSource() {
        mSources.push_back(GrMIDISource());
        return &mSources.back();
    }

    GrMIDIDestination *addDestination() {
        mDestinations.push_back(GrMIDIDestination());
        return &mDestinations.back();
    }
};



class GrMIDIDevice : public GrRefOb {
    
    friend class GrMIDI;

protected:
    GrString mName;
    GrString mManufacturer;
    GrString mModel;
    GrString mDriver;
    i32_t mUniqueId = 0;
    bool mOnlineFlag = true;

    std::vector<GrMIDIEntity> mEntities;

    MIDIDeviceRef _mCoreMIDIDevice;


public:
    GrMIDIDevice() noexcept;
    ~GrMIDIDevice() noexcept;
    
    virtual const char *className() const noexcept override { return "GrMIDIDevice"; }

    void print(FILE *stream = stdout) const override;
    
    void _setCoreMIDIDevice(MIDIDeviceRef device) noexcept;
};


#endif  /* __GrMIDIClient_h__ */
