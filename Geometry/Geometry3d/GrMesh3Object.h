//
//  GrMesh3Object.h
//  GrLib
//
//  Created by Roald Christesen on 24.07.23.
//

#ifndef __GrMesh3Object_h__
#define __GrMesh3Object_h__



#include "Gr.h"
#include "GrArray.h"
#include "GrMesh3Vertex.h"
#include "GrMesh3Triangle.h"



class GrMesh3Object {
    
protected:
    GrArray<GrMesh3Vertex> *mVertices = nullptr;
    GrArray<GrMesh3Triangle> *mTriangles = nullptr;
    i32_t mUsedTriangleCount = 0;
    
public:
    GrMesh3Object() noexcept;
    ~GrMesh3Object() noexcept;
    
    bool createIcosphere(i32_t iterations) noexcept;
    static i32_t icosphereTriangleCount(i32_t iterations) noexcept { return 20.0 * std::round(std::pow(4, iterations)); }

    bool createFibonacciSphere(i32_t vertexCount) noexcept;
    
    bool createRegularSphere(i32_t numSlices) noexcept;
    
    
    i32_t addVertex(const GrVec3d &pos) noexcept;
    i32_t addVertexBetween(i32_t index1, i32_t index2) noexcept;
    GrMesh3Vertex *vertexAtIndex(i32_t index) noexcept {
        return mVertices != nullptr ? mVertices->elementPtrAtIndex(index) : nullptr;
    }
    
    i32_t addTriangle(i32_t index1, i32_t index2, i32_t index3) noexcept;
    GrMesh3Triangle *triangleAtIndex(i32_t index) noexcept {
        return mTriangles != nullptr ? mTriangles->elementPtrAtIndex(index) : nullptr;
    }
    
    void markTriangleUnused(i32_t index) {
        printf("GrMesh3Object::markTriangleUnused index: %d\n", index);
        if (auto triangle = triangleAtIndex(index)) {
            if (triangle->isUsed()) {
                triangle->setUnused();
                mUsedTriangleCount--;
            }
        }
    }
    
    i32_t vertexCount() const noexcept { return !mVertices ? 0 : mVertices->length(); }
    i32_t triangleCount() const noexcept { return !mTriangles ? 0 : mTriangles->length(); }
    i32_t usedTriangleCount() const noexcept { return mUsedTriangleCount; }

    bool removeUnusedTriangles() noexcept;
};



#endif  /* __GrMesh3Object_h__ */
