//
//  GrMesh3Triangle.mm
//  GrLib
//
//  Created by Roald Christesen on 24.07.23.
//

#include "GrMesh3Triangle.h"



void GrMesh3Triangle::indicesU16(u16_t *outIndices) const noexcept {
    
    if (outIndices) {
        outIndices[0] = mIndicis[0];
        outIndices[1] = mIndicis[1];
        outIndices[2] = mIndicis[2];
    }
}



void GrMesh3Triangle::indicesU32(u32_t *outIndices) const noexcept {
    
    if (outIndices) {
        outIndices[0] = mIndicis[0];
        outIndices[1] = mIndicis[1];
        outIndices[2] = mIndicis[2];
    }
}
