//
//  GrMetalMat4.cpp
//  GrLib
//
//  Created by Roald Christesen on 29.07.23.
//

#include "GrMetalMat4.h"
#include "GrMetalLibrary.h"



GrMetalMat4::GrMetalMat4(GrMetalView *metalView, const GrString &name) noexcept {
    
    mMetalView = metalView;
    mName = name;
}



GrMetalMat4::~GrMetalMat4() noexcept {
    
    if (mMetalBuffer)
        [mMetalBuffer release];
}



void GrMetalMat4::print(FILE *stream) const {
    
    fprintf(stream, "GrMetalMat4\n");
    mMatrix.print();
}



void GrMetalMat4::updateBuffer() noexcept {

    if (!mMustUpdateBuffer)
        return;
    
    if (!mMetalView)
        return;

    const void *data = (const void *)&mMatrix;
    i32_t dataSize = sizeof(GrMat4f);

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



id<MTLBuffer> GrMetalMat4::metalBuffer() noexcept {

    updateBuffer();
    return mMetalBuffer;
}

