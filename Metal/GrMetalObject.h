//
//  GrMetalObject.h
//  GrLib
//
//  Created by Roald Christesen on 27.07.23.
//

#ifndef __GrMetalObject_h__
#define __GrMetalObject_h__

#include "Gr.h"
#include "GrMetalLibrary.h"
#include "GrString.h"
#include "GrDataArray.h"

#import <Metal/Metal.h>



class GrMetalVertexP4C4 {
    
protected:
    vector_float4 mPosition;
    vector_float4 mColor;
    
public:
    static void _memFunc(void *mem, GrMemAllocMode mode) {
        if (mode == GrMemAllocMode::Init) {
            new (mem)GrMetalVertexP4C4();
        }
        else if (mode == GrMemAllocMode::Clean) {
        }
    }

    void setPosition(const GrVec3d &pos) {
        r32_t *d = (r32_t *)&mPosition;
        d[0] = pos.mX;
        d[1] = pos.mY;
        d[2] = pos.mZ;
        d[3] = 1.0f;
    }
    
    void setColor(const GrRGB &color) {
        r32_t *d = (r32_t *)&mColor;
        color.writeToMem(d);
        d[3] = 1.0f;
    }
};



class GrMetalObject {
    
public:

    enum class VertexType {
        Undefined = 0,
        P4C4
    };

    enum class IndexType {
        Undefined = 0,
        UInt16,
        UInt32
    };

    enum {
        ERR_NOTHING_TO_ALLOCATE = Gr::ERR_SPECIFIC,
        ERR_ALREADY_ALLOCATED,
        ERR_ALLOC_METAL_BUFFER_FAILED,
        ERR_METAL_VIEW_MISSING,
        ERR_UNKNOWN_VERTEX_TYPE,
        ERR_UNKNOWN_INDEX_TYPE,
        ERR_LIBRARY_IS_NULL,
        ERR_VERTEX_FUNCTION_IS_NULL,
        ERR_FRAGMENT_FUNCTION_IS_NULL,
        ERR_NO_VERTEX_DATA,
        ERR_NO_INDEX_DATA
    };
    
    
protected:
    VertexType mVertexType = VertexType::Undefined;
    IndexType mIndexType = IndexType::Undefined;
    
    GrDataArray *mVertexData = nullptr;
    GrDataArray *mIndexData = nullptr;
    i32_t mIndexDataTypeSize = 0;

    id<MTLBuffer> mVertexBuffer;
    id<MTLBuffer> mIndexBuffer;
    MTLRenderPipelineDescriptor *mPipelineDescriptor;
    id<MTLRenderPipelineState> mPipelineState;
    
    GrMetalView *_mMetalView = nullptr;
    
    
public:
    GrMetalObject(GrMetalView *metalView, VertexType vertexType = VertexType::P4C4, IndexType indexType = IndexType::UInt16) noexcept;
    ~GrMetalObject() noexcept;
    
    void print(FILE *stream = stdout);
    
    void setMetalView(GrMetalView *metalView) noexcept {
        _mMetalView = metalView;
    }
    
    gr_err_t allocVertexData(i32_t length) noexcept;
    gr_err_t allocIndexData(i32_t length) noexcept;
    gr_err_t buildVertexBuffer() noexcept;
    gr_err_t buildIndexBuffer() noexcept;
    gr_err_t buildPipelineDescriptorAndState(const GrMetalLibrary *library, i32_t vertexShaderIndex, i32_t fragmentShaderIndex) noexcept;

    i32_t vertexCount() const noexcept { return GrDataArray::length(mVertexData); }
    i32_t indexCount() const noexcept { return GrDataArray::length(mIndexData); }

    void addVertex(const GrVec3d &pos, const GrRGB &color) noexcept;
    void addBoxVertices(r32_t width, r32_t height, r32_t depth, const GrRGB &color) noexcept;
    void addIndex(u32_t index) noexcept;
    void addIndices(u32_t index1, u32_t index2, u32_t index3) noexcept;
    void addIndices(u16_t *indices, i32_t length) noexcept;
    void addIndices(u32_t *indices, i32_t length) noexcept;
    
    void draw(id<MTLRenderCommandEncoder> commandEncoder, id<MTLBuffer> projViewMatrixBuffer, id<MTLBuffer> modelMatrixBuffer) noexcept;
    
    MTLIndexType metalIndexType() const noexcept {
        switch (mIndexType) {
            case IndexType::UInt16:
                return MTLIndexTypeUInt16;
            case IndexType::UInt32:
                return MTLIndexTypeUInt32;
            default:
                return MTLIndexTypeUInt16;
        }
    }
};



#endif /* __GrMetalObject_h__ */
