//
//  GrMesh3Vertex.h
//  GrLib
//
//  Created by Roald Christesen on 24.07.23.
//

/**
 *  @brief Class for storing a single 3d-vertex including information for normal, color and uv.
 *
 */

#ifndef __GrMesh3Vertex_h__
#define __GrMesh3Vertex_h__



#include "Gr.h"
#include "GrVec2.h"
#include "GrVec3.h"
#include "GrRGB.h"


class GrMesh3Vertex {

    friend class GrMesh3Object;

protected:
    GrVec3d mPos;
    GrVec3d mNrm;
    GrVec2d mUv;
    GrRGB mColor;
    i64_t mA = -1;
    i64_t mB = -1;
    i64_t _mInternal = -1;

public:
    GrMesh3Vertex() noexcept {}

    static void _memFunc(void *mem, GrMemAllocMode mode) {
        if (mode == GrMemAllocMode::Init) {
            new (mem)GrMesh3Vertex();
        }
        else if (mode == GrMemAllocMode::Clean) {
        }
    }
    
    void init() noexcept {
        mPos.set(0.0, 0.0, 0.0);
        mNrm.set(0.0, 0.0, 0.0);
        mUv.set(0.0, 0.0);
        mColor.set(0.0f, 0.0f, 0.0f);
        mA = -1;
        mB = -1;
        _mInternal = -1;
    }

    void setKey32(i32_t a, i32_t b) noexcept { _mInternal = Gr::key64two32(a, b); }
    void pos(r32_t *outPos) const noexcept;

    r64_t distance(GrMesh3Vertex &vertex) const noexcept { return mPos.distance(vertex.mPos); }
};



#endif  /* __GrMesh3Vertex_h__ */
