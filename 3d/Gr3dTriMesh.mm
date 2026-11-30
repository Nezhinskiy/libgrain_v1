//
//  Gr3dTriMesh.mm
//  GrLib
//
//  Created by Roald Christesen on 17.01.18.
//  Copyright (c) 2015 Roald Christesen. All rights reserved.
//

#include "Gr3dTriMesh.h"
#include "Gr3dRay.h"
#include "Gr.h"
#include "GrFile.h"


Gr3dTriMesh::Gr3dTriMesh(i32_t capacity) noexcept{

    mObjectType = ObjectType::TriangleMesh;
    mTriangles = new GrArray<Gr3dTriangle>(capacity, Gr3dTriangle::_memFunc);
}



Gr3dTriMesh::~Gr3dTriMesh() noexcept {

	delete mTriangles;
}



bool Gr3dTriMesh::intersect(Gr3dRay &ray) noexcept {
    
    if (!mTriangles)
        return false;
    

    // TODO: .. bounding box test
    
    // Test all triangles in mesh
    
    i32_t facetIndex = 0;
    
    GrRay3d r(ray.mOrigin, ray.mDirection);
    
    r64_t minT = FLT_MAX;
    i32_t hitFacetIndex = -1;
    i32_t materialIndex = -1;
    
    /* Todo:!!!
    GrArrayIterator triangleIterator(mTriangles);
    while (auto triangle = (Gr3dTriangle *)triangleIterator.next()) {
        
        if (ray.mStartFacetIndex != facetIndex) {
            
            r64_t t;
            if (r.triangleIntersect(&triangle->mPosition[0], &triangle->mPosition[1], &triangle->mPosition[2], &t)) {
                if (t < minT && t > 0.0) {
                    minT = t;
                    hitFacetIndex = facetIndex;
                    materialIndex = triangle->mMaterialIndex;
                }
            }
        }
        
        facetIndex++;
    }
    */

    if (hitFacetIndex >= 0) {
        return ray.setHitObject(this, hitFacetIndex, materialIndex, minT);
    }
    
    return false;
}



GrVec3d Gr3dTriMesh::normalAtPos(const Gr3dRay &ray) const noexcept {
	
    auto triangle = mTriangles->elementPtrAtIndex(ray.mHitFacetIndex);
    
    GrVec3d v1 = triangle->mPosition[0];
    GrVec3d v2 = triangle->mPosition[1];
    GrVec3d v3 = triangle->mPosition[2];

    GrVec3d normal = (v1 - v2) % (v2 - v3);	// Perform cross product of two lines on plane
    normal.normalize();
	return normal;
}



i32_t Gr3dTriMesh::materialIndex(i32_t facetIndex) const noexcept {

	if (Gr3dTriangle *triangle = triangleAtIndex(facetIndex)) {
		return triangle->mMaterialIndex;
	}

	return mMaterialIndex;
}



bool Gr3dTriMesh::addTriangle(const GrVec3d &pos1, const GrVec3d &pos2, const GrVec3d &pos3, i32_t materialIndex) noexcept {

    auto triangle = mTriangles->addElement();
	if (triangle) {
        triangle->mPosition[0] = pos1;
        triangle->mPosition[1] = pos2;
        triangle->mPosition[2] = pos3;
		triangle->mMaterialIndex = materialIndex;
	}

	return triangle != nullptr;
}



bool Gr3dTriMesh::addTriangle(const GrVec3d *pos1, const GrVec3d *pos2, const GrVec3d *pos3, i32_t materialIndex) noexcept {

    Gr3dTriangle *triangle = nullptr;

    if (pos1 && pos2 && pos3) {

        triangle = mTriangles->addElement();
        if (triangle) {
            triangle->mPosition[0] = *pos1;
            triangle->mPosition[1] = *pos2;
            triangle->mPosition[2] = *pos3;
            triangle->mMaterialIndex = materialIndex;
        }
    }

    return triangle != nullptr;
}



bool Gr3dTriMesh::addTriangle(const GrVec3d *pos, i32_t index1, i32_t index2, i32_t index3, i32_t materialIndex) noexcept {
	
	if (pos) {
		return addTriangle(pos[index1], pos[index2], pos[index3], materialIndex);
	}

	return false;
}



bool Gr3dTriMesh::addPolygonal(const GrVec3d *pos, i32_t pointCount) const noexcept {
    
    if (pos) {
        while (pointCount--) {
        }
    }

    return false;
}
