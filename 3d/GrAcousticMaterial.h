//
//  GrAcousticMaterial.h
//  GrLib
//
//  Created by Roald Christesen on 30.01.18.
//  Copyright (c) 2018 Roald Christesen. All rights reserved.
//

/**
 *  @brief Acoustic Material.
 */

#ifndef __GrAcousticMaterial_h__
#define __GrAcousticMaterial_h__


#include "GrString.h"
#include "GrRGB.h"
#include "GrPartials.h"



class GrAcousticMaterial {
    
    friend class Gr3dScene;
    
public:
    enum {
        PARTIALS_RESOLUTION = 256,
        IMPULSE_LENGTH = 512,
    };
    
protected:
    GrString mName;
    i32_t mIndex = 0;
    GrRGB mColor = 0.5f;
    r64_t mReflectionIntensity = 1.0;
    r64_t mRefractionIntensity = 0.0;
    r64_t mRefractionIndex = 1.0;
    r64_t mReflectionDiffusion = 0.0;
    r64_t mRefractionDiffusion = 0.0;
    GrPartials *mReflectionPartials = nullptr;
    GrPartials *mRefractionPartials = nullptr;
    
    
public:
    GrAcousticMaterial(i32_t index = 0) noexcept;
    virtual ~GrAcousticMaterial() noexcept;
    
    static void _memFunc(void *mem, GrMemAllocMode mode) {
        if (mode == GrMemAllocMode::Init) {
            new (mem)GrAcousticMaterial();
        }
        else if (mode == GrMemAllocMode::Clean) {
        }
    }
    
    void _init(i32_t index) noexcept {
        mName = "Default";
        mIndex = index;
        mColor = 0.5f;
        mReflectionIntensity = 1.0;
        mRefractionIntensity = 0.0;
        mRefractionIndex = 1.0;
        mReflectionDiffusion = 0.0;
        mRefractionDiffusion = 0.0;
        mReflectionPartials = nullptr;
        mRefractionPartials = nullptr;
    }
    
    GrString name() noexcept { return mName; }
    i32_t index() const noexcept { return mIndex; }
    
    bool usesReflectionPartials() const noexcept { return mReflectionPartials != nullptr; }
    bool usesRefractionPartials() const noexcept { return mRefractionPartials != nullptr; }
    
    GrPartials *reflectionPartials() noexcept {
        if (!mReflectionPartials)
            mReflectionPartials = new GrPartials(PARTIALS_RESOLUTION);
        return mReflectionPartials;
    }
    
    GrPartials *refractionPartials() noexcept {
        if (!mRefractionPartials)
            mRefractionPartials = new GrPartials(PARTIALS_RESOLUTION);
        return mRefractionPartials;
    }
    
    
    void setName(const GrString &name) noexcept { mName.set(name); }
    
    void setReflectionIntensity(r64_t intensity) noexcept { mReflectionIntensity = intensity; }
    void setReflectionDiffusion(r64_t diffusion) noexcept { mReflectionDiffusion = diffusion; }
};


#endif
