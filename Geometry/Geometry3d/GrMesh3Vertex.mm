//
//  GrMesh3Vertex.mm
//  GrLib
//
//  Created by Roald Christesen on 24.07.23.
//

#include "GrMesh3Vertex.h"



void GrMesh3Vertex::pos(r32_t *outPos) const noexcept {
    
    if (outPos) {
        outPos[0] = mPos.mX;
        outPos[1] = mPos.mY;
        outPos[2] = mPos.mZ;
    }
}
