//
//  Gr3dTriMesh.h
//  GrLib
//
//  Created by Roald Christesen on 17.01.18.
//  Copyright (c) 2018 Roald Christesen. All rights reserved.
//

/**
 *  @brief 3D Triangle Mesh.
 */

#ifndef __Gr3dTriMesh_h__
#define __Gr3dTriMesh_h__


#include "Gr3dObject.h"
#include "GrArray.h"
#include "GrVec2.h"
#include "GrVec3.h"
#include "GrRGBA.h"



struct Gr3dTriangle {

    GrVec3d mPosition[3];
    GrVec3d mNormal[3];
    GrVec2d mTexture[3];
    GrRGBA mColor[3];
    i32_t mMaterialIndex = 0;
    
    static void _memFunc(void *mem, GrMemAllocMode mode) {
        if (mode == GrMemAllocMode::Init) {
            new (mem)Gr3dTriangle();
        }
        else if (mode == GrMemAllocMode::Clean) {
        }
    }
};



struct Gr3dObjFileFace {
    
    enum { POSITION, TEXTURE, NORMAL };

    i32_t mPointN;
    i32_t mData[4][3];  // Up to 4 points with up to 3 values (position, texture, normal)
    
    void init() {
        memset(this, 0, sizeof(Gr3dObjFileFace));
    }
};



class Gr3dTriMesh : public Gr3dObject {
	
protected:
    GrArray<Gr3dTriangle> *mTriangles = nullptr;
	
	
public:
    Gr3dTriMesh(i32_t capacity = 64) noexcept;
	virtual ~Gr3dTriMesh() noexcept;

    virtual const char *className() const noexcept override { return "Gr3dTriMesh"; }

    virtual void print(FILE *stream = stdout) const override {
        if (mTriangles) {
            fprintf(stream, "Gr3dTriMesh\n");
            fprintf(stream, "  triangle count: %d\n", mTriangles->length());
            for (i32_t i = 0; i < mTriangles->length(); i++) {
                auto triangle = mTriangles->elementPtrAtIndex(i);
                fprintf(stream, "  %d\n", i);
                fprintf(stream, "    p1: %f, %f, %f\n", triangle->mPosition[0].mX, triangle->mPosition[0].mY, triangle->mPosition[0].mZ);
                fprintf(stream, "    p2: %f, %f, %f\n", triangle->mPosition[1].mX, triangle->mPosition[1].mY, triangle->mPosition[1].mZ);
                fprintf(stream, "    p3: %f, %f, %f\n", triangle->mPosition[2].mX, triangle->mPosition[2].mY, triangle->mPosition[2].mZ);
            }
        }
    }

	virtual bool intersect(Gr3dRay &ray) noexcept override;
	virtual GrVec3d normalAtPos(const Gr3dRay &ray) const noexcept override;
	virtual i32_t materialIndex(i32_t facetIndex) const noexcept override;


    i32_t triangleCount() const noexcept { return mTriangles ? mTriangles->length() : 0; }
    Gr3dTriangle *triangleAtIndex(i32_t index) const noexcept { return mTriangles ? mTriangles->elementPtrAtIndex(index) : nullptr; }

	bool addTriangle(const GrVec3d &pos1, const GrVec3d &pos2, const GrVec3d &pos3, i32_t materialIndex) noexcept;
    bool addTriangle(const GrVec3d *pos1, const GrVec3d *pos2, const GrVec3d *pos3, i32_t materialIndex) noexcept;
	bool addTriangle(const GrVec3d *pos, i32_t index1, i32_t index2, i32_t index3, i32_t materialIndex) noexcept;
    
    bool addPolygonal(const GrVec3d *pos, i32_t pointCount) const noexcept;
};


#endif
