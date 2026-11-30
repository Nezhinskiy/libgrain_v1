//
//  GrMetalMat4.h
//  GrLib
//
//  Created by Roald Christesen on 29.07.23.
//

#ifndef __GrMetalMat4_h__
#define __GrMetalMat4_h__

#include "Gr.h"
#include "GrString.h"
#include "GrMat4.h"
#include "GrMetalView.h"
#import <Metal/Metal.h>



class GrMetalMat4 {
    
protected:
    GrString mName;
    GrMetalView *mMetalView = nullptr;
    GrMat4f mMatrix;
    id<MTLBuffer> mMetalBuffer = nil;
    bool mMustUpdateBuffer = true;

public:
    GrMetalMat4(GrMetalView *metalView, const GrString &name) noexcept;
    ~GrMetalMat4() noexcept;

    virtual void print(FILE *stream = stdout) const;

    void setMatrix(const GrMat4f &matrix) noexcept {
        mMatrix = matrix;
        mustUpdate();
    }

    GrMat4f &matrix() noexcept { return mMatrix; }

    void mustUpdate() noexcept { mMustUpdateBuffer = true; }
    void updateBuffer() noexcept;
    id<MTLBuffer> metalBuffer() noexcept;
};



#endif /* __GrMetalMat4_h__ */
