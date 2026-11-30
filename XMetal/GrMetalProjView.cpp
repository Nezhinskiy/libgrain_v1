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



void GrMetalProjView::print(FILE *stream) const {
    
    fprintf(stream, "GrMetalProjView\n");
    fprintf(stream, "  mName: %s\n", mName.utf8());
    fprintf(stream, "  mMode: %d\n", mMode);
    fprintf(stream, "  mTarget: %f, %f, %f%s\n", mTarget.mX, mTarget.mY, mTarget.mZ);
    fprintf(stream, "  mEye: %f, %f, %f%s\n", mEye.mX, mEye.mY, mEye.mZ);
    fprintf(stream, "  mUp: %f, %f, %f%s\n", mUp.mX, mUp.mY, mUp.mZ);
    fprintf(stream, "  mViewAngle: %f\n", mViewAngle);
    fprintf(stream, "  mNear: %f\n", mNear);
    fprintf(stream, "  mFar: %f\n", mFar);
    fprintf(stream, "  mMustUpdateBuffer: %d\n", mMustUpdateBuffer);
}



void GrMetalProjView::updateBuffer() noexcept {

    if (!mMustUpdateBuffer)
        return;

    if (!mMetalView) {
        printf("GrMetalProjView::updateBuffer() Error: mMetalView = nullptr\n");
        return;
    }

    mMatrices.mViewMatrix.lookAtLeftHand(mEye, mTarget, mUp);
    mMatrices.mProjectionMatrix.perspectiveLeftHand(mViewAngle, mAspectRatio, mNear, mFar);

    mMatrices.mViewMatrix.identity();
    mMatrices.mProjectionMatrix.identity();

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

