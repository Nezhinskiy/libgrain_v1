//
//  Gr3dRayEmitter.h
//  GrLib
//
//  Created by Roald Christesen on 03.02.18.
//  Copyright (c) 2018 Roald Christesen. All rights reserved.
//

/**
 *  @brief 3D Emitter.
 */

#ifndef __Gr3dRayEmitter_h__
#define __Gr3dRayEmitter_h__


#include "Gr3dObject.h"
#include "Gr.h"
#include "GrVec3.h"
#include "GrUniformRand.h"



class Gr3dRayEmitter {
    
protected:
    GrVec3d mPosition = { 0.0, 0.0, 0.0 };
    i32_t mResolution = 100;
    r64_t mAngle = 90.0;       // Angle of the sphere cap [0 - 180]
    r64_t mPanAngle = 0.0;
    r64_t mTiltAngle = 0.0;
    GrVec3d mDirVector = { 0.0, 0.0, 1.0 };
    r64_t mJitterLat = 0.0;
    r64_t mJitterLon = 0.0;
    GrUniformRand mUR;
    
public:
    Gr3dRayEmitter() noexcept;
    virtual ~Gr3dRayEmitter() noexcept {}
    
    
    GrVec3d position() const noexcept { return mPosition; }
    i32_t resolution() const noexcept { return mResolution; }
    r64_t angle() const noexcept { return mAngle; }
    r64_t panAngle() const noexcept { return mAngle; }
    r64_t tiltAngle() const noexcept { return mAngle; }

    void setPosition(const GrVec3d &pos) noexcept { mPosition = pos; }
    void setPosition(r64_t x, r64_t y, r64_t z) noexcept { mPosition.set(x, y, z); }
    void setResolution(i32_t resolution) noexcept { mResolution = GR_MAX(resolution, 1); }
    void setAngle(r64_t angle) noexcept { mAngle = GR_IN_RANGE(angle, 0.01, 180.0); }
    void setPanAngle(r64_t angle) noexcept { mPanAngle = angle; }
    void setTiltAngle(r64_t angle) noexcept { mTiltAngle = angle; }
    void setJitter(r64_t lon, r64_t lat) noexcept { mJitterLon = lon; mJitterLat = lat; }
    
    bool generateRay(Gr3dRay &outRay, i32_t index) noexcept;
};


#endif
