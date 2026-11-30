//
//  GrWavefrontObjFile.hpp
//  GrLib
//
//  Created by Roald Christesen on 08.08.23.
//

/**
 *  @brief Wavefront OBJ files.
 *
 *  https://en.wikipedia.org/wiki/Wavefront_.obj_file
 */

#ifndef __GrWavefrontObjFile_h__
#define __GrWavefrontObjFile_h__

#include "Gr.h"
#include "GrFile.h"
#include "GrRangeRect.h"



class GrWavefrontObjFile;
class GrWavefrontObjFace;



struct GrWavefrontObjFaceData {
    enum {
        MAX_VERTICES = 4
    };

    i32_t mVertexN;
    i32_t mObjId;
    GrVec3d mVertex[MAX_VERTICES];
    GrVec2d mTexture[MAX_VERTICES];
    GrVec3d mNormal[MAX_VERTICES];
    i32_t mMaterialIndex;
    
    void print(FILE *stream = stdout) const {
        fprintf(stream, "GrWavefrontObjFaceData\n");
        fprintf(stream, "  mVertexN: %d\n", mVertexN);
        fprintf(stream, "  mObjId: %d\n", mObjId);
        fprintf(stream, "  mMaterialIndex: %d\n", mMaterialIndex);
        for (i32_t i = 0; i < mVertexN; i++) {
            fprintf(stream, "  %d: %f, %f, %f", i, mVertex[i].mX, mVertex[i].mY, mVertex[i].mZ);
            fprintf(stream, " / %f, %f", mTexture[i].mX, mTexture[i].mY);
            fprintf(stream, " / %f, %f, %f\n", mNormal[i].mX, mNormal[i].mY, mNormal[i].mZ);
        }
    };
};



class GrWavefrontObj : GrOb {

    friend class GrWavefrontObjFile;

protected:
    GrString mName;
    i16_t mId;
    i32_t mFaceOffset;      // Index of the first face in the object
    i32_t mFaceCount;       // Number of faces in the object
    GrWavefrontObjFile *mFile = nullptr;    // TODO: Necessary?

public:
    GrWavefrontObj() noexcept { init(); }

    void init() noexcept {
        mId = -1;           // Undefined
        mFaceOffset = -1;   // Undefined
        mFaceCount = -1;    // Undefined
    }
    
    virtual const char *className() const noexcept override { return "GrWavefrontObj"; }

    virtual void print(FILE *stream = stdout) const override {
        fprintf(stream, "%s\n",  className());
        fprintf(stream, "  mId: %d\n", mId);
        fprintf(stream, "  mFaceOffset: %d\n", mFaceOffset);
        fprintf(stream, "  mFaceCount: %d\n", mFaceCount);
    };
    
    static void _memFunc(void *mem, GrMemAllocMode mode) {
        if (mode == GrMemAllocMode::Init) {
            new (mem)GrWavefrontObj();
        }
    }

    i32_t faceCount() const noexcept { return mFaceCount; }
    GrWavefrontObjFace *faceAtIndex(i32_t index) noexcept;
};



class GrWavefrontObjFace : GrOb {

    friend class GrWavefrontObjFile;
    friend class GrWavefrontObj;

public:
    enum { VERTEX, TEXTURE, NORMAL };

protected:
    i16_t mVertexN;     // Number of vertices: 3 for a triangle, 4 for a quadrilateral
    i16_t mObjId;       // Id of the object to which the data belongs
    i32_t mData[4][3];  // Up to 4 vertices with up to 3 values each (position, texture, normal)
    
public:
    
    GrWavefrontObjFace() { init(); }

    void init() {
        mVertexN = -1;
        mObjId = -1;        
        memset(mData, 0, sizeof(mData));
    }

    virtual const char *className() const noexcept override { return "GrWavefrontObjFace"; }

    virtual void print(FILE *stream = stdout) const override {
        fprintf(stream, "%s\n",  className());
        fprintf(stream, "  mVertexN: %d\n", mVertexN);
        fprintf(stream, "  mObjIndex: %d\n", mObjId);
        i32_t n = MIN(mVertexN, 4);
        for (i32_t i = 0; i < n; i++) {
            fprintf(stream, "    vertex %d: pos: %d, tex: %d, nrm: %d\n", i, mData[i][VERTEX], mData[i][TEXTURE], mData[i][NORMAL]);
        }
    }

    static void _memFunc(void *mem, GrMemAllocMode mode) {
        if (mode == GrMemAllocMode::Init) {
            new (mem)GrWavefrontObjFace();
        }
    }
    
    i32_t vertexIndex(i32_t index) const noexcept { return index >= 0 && index < 4 ? mData[VERTEX][index] : 0; }
    i32_t textureIndex(i32_t index) const noexcept { return index >= 0 && index < 4 ? mData[TEXTURE][index] : 0; }
    i32_t normalIndex(i32_t index) const noexcept { return index >= 0 && index < 4 ? mData[NORMAL][index] : 0; }
};



class GrWavefrontObjFile : public GrFile {
    
    friend class GrWavefrontObj;
    friend class GrWavefrontObjFace;

public:
    
    enum {
        ERR_TO_MANY_VALUES_IN_LINE = Gr::ERR_SPECIFIC,
        ERR_MISSING_VALUE_IN_LINE,
        ERR_UNKNOWN_VERTEX_COUNT_IN_FACE,

    };

    enum {
        MAX_PARTS_PER_LINE = 32,
        MAX_VALUES_PER_LINE = MAX_PARTS_PER_LINE - 1,
        MAX_LINE_LENGTH = 1000,
    };
    
protected:
    GrString mLine;                           // Holds one line of file
    std::vector<GrWavefrontObj> mObjs;        // Storage for objects
    std::vector<GrVec3d> mVertices;           // Storage for vertices
    std::vector<GrVec3d> mNormals;            // Storage for normals
    std::vector<GrVec2d> mTextureUVs;         // Storage for texture UV data
    std::vector<GrWavefrontObjFace> mFaces;   // Storage for indices
    
public:
    GrWavefrontObjFile(const GrString &filePath);
    ~GrWavefrontObjFile() noexcept;
    
    virtual const char *className() const noexcept override { return "GrWavefrontObjFile"; }
    
    virtual void print(FILE *stream = stdout) const override;
    
    void readAll() noexcept;
    
    i32_t objCount() const noexcept { return (i32_t)mObjs.size(); }
    i32_t vertexCount() const noexcept { return (i32_t)mVertices.size(); }
    i32_t normalCount() const noexcept { return (i32_t)mNormals.size(); }
    i32_t textureCount() const noexcept { return (i32_t)mTextureUVs.size(); }
    i32_t faceCount() const noexcept { return (i32_t)mFaces.size(); }
    
    bool vertexAtIndex(i32_t index, GrVec3d &outVertex) const noexcept {
        if (index >= 0 && index < (i32_t)mVertices.size()) {
            outVertex = mVertices[index];
            return true;
        }
        else {
            return false;
        }
    }

    bool textureAtIndex(i32_t index, GrVec2d &outTexture) const noexcept {
        if (index >= 0 && index < (i32_t)mTextureUVs.size()) {
            outTexture = mTextureUVs[index];
            return true;
        }
        else {
            return false;
        }
    }

    bool normalAtIndex(i32_t index, GrVec3d &outNormal) const noexcept {
        if (index >= 0 && index < (i32_t)mVertices.size()) {
            outNormal = mNormals[index];
            return true;
        }
        else {
            return false;
        }
    }

    
    GrWavefrontObj *objPtrAtIndex(i32_t index) noexcept;
    GrWavefrontObjFace *facePtrAtIndex(i32_t objIndex, i32_t faceIndex) noexcept;
    
    gr_err_t collectFaceData(i32_t objIndex, i32_t faceIndex, GrWavefrontObjFaceData &outFace) noexcept;
};


#endif  /* __GrWavefrontObjFile_h__ */
