//
//  GrMesh3Object.mm
//  GrLib
//
//  Created by Roald Christesen on 24.07.23.
//

#include "GrMesh3Object.h"



GrMesh3Object::GrMesh3Object() noexcept {

    mVertices = new GrArray<GrMesh3Vertex>(64, GrMesh3Vertex::_memFunc);
    mTriangles = new GrArray<GrMesh3Triangle>(64, GrMesh3Triangle::_memFunc);
}



GrMesh3Object::~GrMesh3Object() noexcept {

    delete mVertices;
    delete mTriangles;
}


/**
 *  @brief Create an icosphere
 *
 *  0 iterations:   12 vertices,   20 triangles
 *  1 iteration:    42 vertices,   80 triangles
 *  2 iterations:  162 vertices,  320 triangles
 *  3 iterations:  642 vertices, 1280 triangles
 *  4 iterations: 2562 vertices, 5120 triangles
 */
bool GrMesh3Object::createIcosphere(i32_t iterations) noexcept {
    
    static r64_t _t = (1.0 + std::sqrt(5.0)) / 2.0;
    static r64_t s = 1.0 / GrVec3d(-1, _t,  0).length();
    static r64_t t = (1.0 + std::sqrt(5.0)) / 2.0 * s;

    addVertex(GrVec3d(-s,  t,  0));
    addVertex(GrVec3d( s,  t,  0));
    addVertex(GrVec3d(-s, -t,  0));
    addVertex(GrVec3d( s, -t,  0));

    addVertex(GrVec3d( 0, -s,  t));
    addVertex(GrVec3d( 0,  s,  t));
    addVertex(GrVec3d( 0, -s, -t));
    addVertex(GrVec3d( 0,  s, -t));

    addVertex(GrVec3d( t,  0, -s));
    addVertex(GrVec3d( t,  0,  s));
    addVertex(GrVec3d(-t,  0, -s));
    addVertex(GrVec3d(-t,  0,  s));
    
    addTriangle(0, 11, 5);
    addTriangle(0, 5, 1);
    addTriangle(0, 1, 7);
    addTriangle(0, 7, 10);
    addTriangle(0, 10, 11);

    addTriangle(1, 5, 9);
    addTriangle(5, 11, 4);
    addTriangle(11, 10, 2);
    addTriangle(10, 7, 6);
    addTriangle(7, 1, 8);

    addTriangle(3, 9, 4);
    addTriangle(3, 4, 2);
    addTriangle(3, 2, 6);
    addTriangle(3, 6, 8);
    addTriangle(3, 8, 9);

    addTriangle(4, 9, 5);
    addTriangle(2, 4, 11);
    addTriangle(6, 2, 10);
    addTriangle(8, 6, 7);
    addTriangle(9, 8, 1);
    


    // Refine triangles

    for (i32_t i = 0; i < iterations; i++) {
 
        printf("iteration %d from %d\n", i, iterations);
        printf("   triangleCount %d, vertexCount %d\n", triangleCount(), vertexCount());
        i32_t n = triangleCount();
        for (i32_t j = 0; j < n; j++) {
            
            if (auto triangle = triangleAtIndex(j)) {


                if (triangle->isUsed()) {

                    i32_t t1 = triangle->mIndicis[0];
                    i32_t t2 = triangle->mIndicis[1];
                    i32_t t3 = triangle->mIndicis[2];

                    i32_t a = addVertexBetween(t1, t2);
                    i32_t b = addVertexBetween(t2, t3);
                    i32_t c = addVertexBetween(t3, t1);

                    // When adding new triangles to the array, they are appended to the end of the array.
                    // Since the loop's iteration is based on the original length of the array, which doesn't include
                    // the newly added triangles, the loop won't access or process those new triangles.
                    
                    addTriangle(t1, a, c);
                    addTriangle(t2, b, a);
                    addTriangle(t3, c, b);

                    // Reuse the triangle for the new middle triangle
                    triangle = triangleAtIndex(j);  // Get the address again, because it may be have changed by calls of addTriangle
                    triangle->init();
                    triangle->mIndicis[0] = a;
                    triangle->mIndicis[1] = b;
                    triangle->mIndicis[2] = c;
                }
            }
        }
    }
    
    return true;
}



bool GrMesh3Object::createFibonacciSphere(i32_t vertexCount) noexcept {

    GrVec3d pos;
    for (i32_t i = 0; i < vertexCount; ++i) {
        r64_t theta = GR_GOLDEN_RATIO * i;
        pos.mY = 1.0 - ((r64_t)i / (vertexCount - 1)) * 2;      // Goes from 1 to -1
        r64_t radius = std::sqrt(1 - pos.mY * pos.mY);               // Radius at y
        pos.mX = std::cos(theta) * radius;
        pos.mZ = std::sin(theta) * radius;
        addVertex(pos);
        printf("point %d: %f, %f, %f - length: %f\n", i, pos.mX, pos.mY, pos.mZ, pos.length());
    }

    return true;
}



bool GrMesh3Object::createRegularSphere(i32_t numSlices) noexcept {

    r64_t radius = 1;   // Radius of sphere
    r64_t lonLength = M_PI * radius;
    r64_t lonStep = lonLength / numSlices;


    i32_t rowStart1 = addVertex(GrVec3d(0, 1, 0));
    i32_t rowLength1 = 1;

    for (i32_t i = 1; i < numSlices; i++) {
        i32_t rowStart2 = vertexCount();
        r64_t r = std::sin((float)i / numSlices * M_PI);
        r64_t d = r * 2.0 * M_PI;
        i32_t rowLength2 = std::round(d / lonStep);
        i32_t numTrianglesInSlice = i == 1 ? rowLength2 : rowLength1 + rowLength2;

        r64_t y = std::cos((r64_t)i / numSlices * M_PI);
        r64_t offset = (i % 2 == 0) ? 0.0 : 0.5;
        for (i32_t j = 0; j < rowLength2; j++) {
            r64_t xx = ((r64_t)j + offset) / rowLength2 * 2 * M_PI;
            r64_t x = std::sin(xx) * r;
            r64_t z = std::cos(xx) * r;
            addVertex(GrVec3d(x, y, z));
        }

        if (i == 1) {
            for (i32_t j = 0; j < numTrianglesInSlice - 1; j++)
                addTriangle(0, j + 1, j + 2);
            addTriangle(0, rowLength2, 1);
        }
        else {

            i32_t numGeneratedTriangles = 0;
            i32_t index1 = 0;
            i32_t index2 = 0;
            while (numGeneratedTriangles < numTrianglesInSlice) {
                i32_t index1Next = index1 + 1;
                if (index1Next >= rowLength1)
                    index1Next = 0;
                i32_t index2Next = index2 + 1;
                if (index2Next >= rowLength2)
                    index2Next = 0;
                r64_t d1 = FLT_MAX;
                r64_t d2 = FLT_MAX;
                {
                    auto v1 = vertexAtIndex(rowStart1 + index1);
                    auto v2 = vertexAtIndex(rowStart2 + index2Next);
                    d1 = v1->distance(*v2);
                }
                {
                    auto v1 = vertexAtIndex(rowStart1 + index1Next);
                    auto v2 = vertexAtIndex(rowStart2 + index2);
                    d2 = v1->distance(*v2);
                }
                
                if (d1 < d2) {
                    addTriangle(rowStart1 + index1, rowStart2 + index2, rowStart2 + index2Next);
                    numGeneratedTriangles++;
                    index2++;
                    if (index2 >= rowLength2)
                        index2 = 0;
                }
                else {
                    addTriangle(rowStart1 + index1Next, rowStart1 + index1, rowStart2 + index2);
                    numGeneratedTriangles++;
                    index1++;
                    if (index1 >= rowLength1)
                        index1 = 0;
                }
            }
        }

        rowStart1 = rowStart2;
        rowLength1 = rowLength2;
    }

    addVertex(GrVec3d(0, -1, 0));
    i32_t lastVertexIndex = vertexCount() - 1;

    for (i32_t j = 0; j < rowLength1 - 1; j++) {
        printf("%d - %d, %d, %d\n", j, lastVertexIndex, rowStart1 + j + 1, rowStart1 + j);
        addTriangle(lastVertexIndex, rowStart1 + j + 1, rowStart1 + j);
    }
    addTriangle(lastVertexIndex, rowStart1, lastVertexIndex - 1);
    printf("last - %d, %d, %d\n", lastVertexIndex, rowStart1, lastVertexIndex - 1);

    return true;
}



i32_t GrMesh3Object::addVertex(const GrVec3d &pos) noexcept {

    i32_t index = -1;

    if (auto vertex = mVertices->addElement()) {
        new (vertex)GrMesh3Vertex();
        vertex->init();
        vertex->mPos = pos;
        index = mVertices->lastIndex();
    }

    return index;
}



i32_t GrMesh3Object::addVertexBetween(i32_t index1, i32_t index2) noexcept {

    i32_t index = -1;


    // First check if we have it already
    
    if (mVertices) {
        
        // Is the vertex allready there?

        i64_t key = Gr::key64two32(index1, index2);
        for (i32_t i = 0; i < vertexCount(); i++) {
            auto vertex = vertexAtIndex(i);
            if (vertex->_mInternal == key) {
                return i;   // Yes, return its index
            }
        }

        // Create a new vertex
        
        auto vertex1 = vertexAtIndex(index1);
        auto vertex2 = vertexAtIndex(index2);
        if (vertex1 && vertex2) {
            GrVec3d pos = (vertex1->mPos + vertex2->mPos) * 0.5;
            pos.normalize();
            index = addVertex(pos);
            vertexAtIndex(index)->setKey32(index1, index2);
        }
    }

    return index;
}



i64_t my_checksum(void *data, size_t len) {

    i64_t result = 0;
    i8_t *p = (i8_t *)data;
    for (size_t i = 0; i < len; i++) {
        result += *p++;
    }
    return result;
}




i32_t GrMesh3Object::addTriangle(i32_t index1, i32_t index2, i32_t index3) noexcept {
    
    i32_t index = -1;

    if (auto triangle = mTriangles->addElement()) {
        new (triangle)GrMesh3Triangle();
        triangle->init();
        triangle->mIndicis[0] = index1;
        triangle->mIndicis[1] = index2;
        triangle->mIndicis[2] = index3;
        index = mTriangles->lastIndex();
        mUsedTriangleCount++;
    }

    return index;
}



bool GrMesh3Object::removeUnusedTriangles() noexcept {

    for (i32_t i = mTriangles->lastIndex(); i >= 0; i--) {
        if (auto triangle = triangleAtIndex(i)) {
            if (triangle->isUnused()) {
                mTriangles->removeElementAtIndex(i);
            }
        }
        else
            return false;
    }
    
    return true;
}
