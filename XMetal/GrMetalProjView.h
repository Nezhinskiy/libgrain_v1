//
//  GrMetalProjView.h
//  GrLib
//
//  Created by Roald Christesen on 27.07.23.
//

#ifndef __GrMetalProjView_h__
#define __GrMetalProjView_h__

#include "Gr.h"
#include "GrMat4.h"
#include "GrString.h"
#include "GrMetalView.h"
#import <Metal/Metal.h>



struct GrMetalProjViewMatrices {
    GrMat4f mProjectionMatrix;
    GrMat4f mViewMatrix;
};



class GrMetalProjView {
    
public:
    enum {
        DATA_SIZE_COMBINED = sizeof(GrMat4f),
        DATA_SIZE_SEPARATE = sizeof(GrMat4f) * 2
    };
    enum class Mode {
        Combined = 1,
        Separate
    };
    
protected:
    GrString mName;
    Mode mMode = Mode::Combined;
    GrMetalView *mMetalView = nullptr;
    GrMetalProjViewMatrices mMatrices;
    GrMat4f mCombinedMatrix;
    id<MTLBuffer> mMetalBuffer = nil;
    
    GrVec3d mTarget;
    GrVec3d mEye;
    GrVec3d mUp;
    r32_t mViewAngle = 50;
    r32_t mAspectRatio = 1;
    r32_t mNear = 0.1;
    r32_t mFar = 2000;
    
    bool mMustUpdateBuffer = true;
    
public:
    GrMetalProjView(GrMetalView *metalView, const GrString &name) noexcept;
    ~GrMetalProjView() noexcept;
    
    virtual void print(FILE *stream = stdout) const;
    
    
    void setTarget(const GrVec3d &target) noexcept { mTarget = target; mustUpdate(); }
    void setEye(const GrVec3d &eye) noexcept { mEye = eye; mustUpdate(); }
    void setUp(const GrVec3d &up) noexcept { mUp = up; mustUpdate(); }
    void rotateX(r32_t angle) noexcept { GrVec3d temp = mEye - mTarget; temp.rotateX(angle); mEye = temp + mTarget; mustUpdate(); }
    void rotateY(r32_t angle) noexcept { GrVec3d temp = mEye - mTarget; temp.rotateY(angle); mEye = temp + mTarget; mustUpdate(); }
    void rotateZ(r32_t angle) noexcept { GrVec3d temp = mEye - mTarget; temp.rotateZ(angle); mEye = temp + mTarget; mustUpdate(); }
    
    void setView(r32_t angle, r32_t aspectRatio, r32_t near, r32_t far) noexcept {
        mViewAngle = angle;
        mAspectRatio = aspectRatio;
        mNear = near;
        mFar = far;
        mustUpdate();
    }
    void setViewAngle(r32_t angle) noexcept { mViewAngle = angle; mustUpdate(); }
    void setAspectRatio(r32_t aspectRatio) noexcept { mAspectRatio = aspectRatio; mustUpdate(); }
    void setNear(r32_t near) noexcept { mNear = near; mustUpdate(); }
    void setFar(r32_t far) noexcept { mFar = far; mustUpdate(); }

    void mustUpdate() noexcept { mMustUpdateBuffer = true; }
    void updateBuffer() noexcept;
    id<MTLBuffer> metalBuffer() noexcept;
};



#endif /* __GrMetalProjView_h__ */
