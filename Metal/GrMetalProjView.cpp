//
//  GrMetalProjView.cpp
//  GrLib
//
//  Created by Roald Christesen on 27.07.23.
//

#include "GrMetalProjView.h"
#include "GrMetalLibrary.h"



GrMetalProjView::GrMetalProjView(GrMetalView *metalView, const GrString &name) noexcept {
    
    mMetalView = metalView;
    mName = name;
    
    mTarget.set(0, 0, 0);
    mEye.set(0, 0, -1000);
    mUp.set(0, 1, 0);
}



GrMetalProjView::~GrMetalProjView() noexcept {
    
    if (mMetalBuffer)
        [mMetalBuffer release];
}



void GrMetalProjView::print(FILE *stream) {
    
    fprintf(stream, "GrMetalProjView\n");
}



void GrMetalProjView::updateBuffer() noexcept {

    if (!mMustUpdateBuffer)
        return;

    if (!mMetalView)
        return;

    mMatrices.mViewMatrix.lookAtLeftHand(mEye, mTarget, mUp);
    mMatrices.mProjectionMatrix.perspectiveLeftHand(mViewAngle, mAspectRatio, mNear, mFar);

    const void *data = nullptr;
    i32_t dataSize = 0;
    if (mMode == Mode::Combined) {
        mCombinedMatrix = mMatrices.mProjectionMatrix * mMatrices.mViewMatrix;
        data = (const void *)&mCombinedMatrix;
        dataSize = DATA_SIZE_COMBINED;
    }
    else {
        data = (const void *)&mMatrices;
        dataSize = DATA_SIZE_SEPARATE;
    }

    if (mMetalBuffer == nil) {

        mMetalBuffer =
            [mMetalView->_getMetalDevice() newBufferWithBytes:data
                                                       length:dataSize
                                                      options:(MTLResourceOptions)MTLResourceOptionCPUCacheModeDefault];
            [mMetalBuffer setLabel:mName.nsString()];
    }
    else {
        // Reuse the buffer
        
        void *bufferContents = [mMetalBuffer contents];
        memcpy(bufferContents, data, dataSize);
    }
    
    mMustUpdateBuffer = false;
}



id<MTLBuffer> GrMetalProjView::metalBuffer() noexcept {

    updateBuffer();
    return mMetalBuffer;
}

