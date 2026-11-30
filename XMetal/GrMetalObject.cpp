//
//  GrMetalObject.cpp
//  GrLib
//
//  Created by Roald Christesen on 27.07.23.
//

#include "GrMetalObject.h"
#include "GrMetalLibrary.h"



GrMetalObject::GrMetalObject(GrMetalView *metalView, VertexType vertexType, IndexType indexType) noexcept {

    setMetalView(metalView);
    mVertexType = vertexType;
    mIndexType = indexType;
}



GrMetalObject::~GrMetalObject() noexcept {

    delete mVertexData;
    delete mIndexData;
}



void GrMetalObject::print(FILE *stream) const {
    
    fprintf(stream, "GrMetalObject\n");
    fprintf(stream, "  mVertexType: %d\n", (i32_t)mVertexType);
    fprintf(stream, "  mVertexData length: %d\n", GrDataArray::length(mVertexData));
    fprintf(stream, "  mIndexData length: %d\n", GrDataArray::length(mIndexData));
}



gr_err_t GrMetalObject::allocVertexData(i32_t length) noexcept {

    if (length < 1)
        return ERR_NOTHING_TO_ALLOCATE;

    if (mVertexData)
        return ERR_ALREADY_ALLOCATED;

    i32_t vertexSize = 0;

    switch (mVertexType) {

        case VertexType::P4C4:
            vertexSize = (i32_t)sizeof(GrMetalVertexP4C4);
            break;

            // TODO: Support other types

        default:
            return ERR_UNKNOWN_VERTEX_TYPE;
    }

    if (!(mVertexData = new GrDataArray(vertexSize, length)))
        return Gr::ERR_MEM_CANT_ALLOCATE;

    return Gr::SUCCESS;
}



gr_err_t GrMetalObject::allocIndexData(i32_t length) noexcept {
    
    if (length < 1)
        return ERR_NOTHING_TO_ALLOCATE;

    if (mIndexData)
        return ERR_ALREADY_ALLOCATED;

    switch (mIndexType) {
        case IndexType::UInt16:
            mIndexDataTypeSize = 2;
            break;
        case IndexType::UInt32:
            mIndexDataTypeSize = 4;
            break;
        default:
            mIndexDataTypeSize = 0;
            return ERR_UNKNOWN_INDEX_TYPE;
    }

    if (!(mIndexData = new GrDataArray(mIndexDataTypeSize, length)))
        return Gr::ERR_MEM_CANT_ALLOCATE;

    return Gr::SUCCESS;
}



gr_err_t GrMetalObject::buildVertexBuffer() noexcept {
    
    if (!_mMetalView)
        return ERR_METAL_VIEW_MISSING;

    void *data = mVertexData->data();
    if (!data != vertexCount() < 2)
        return ERR_NO_VERTEX_DATA;

    mVertexBuffer =
        [_mMetalView->_getMetalDevice() newBufferWithBytes:data
                                                    length:sizeof(GrMetalVertexP4C4) * vertexCount()
                                                   options:(MTLResourceOptions)MTLResourceCPUCacheModeDefaultCache];
    if (mVertexBuffer == nil)
        return ERR_ALLOC_METAL_BUFFER_FAILED;

    return Gr::SUCCESS;
}



gr_err_t GrMetalObject::buildIndexBuffer() noexcept {

    if (!_mMetalView)
        return ERR_METAL_VIEW_MISSING;
    
    void *data = mIndexData->data();
    if (!data != indexCount() < 2)
        return ERR_NO_INDEX_DATA;

    mIndexBuffer =
        [_mMetalView->_getMetalDevice() newBufferWithBytes:data
                                                    length:mIndexDataTypeSize * indexCount()
                                                   options:(MTLResourceOptions)MTLResourceCPUCacheModeDefaultCache];
    if (mIndexBuffer == nil)
        return ERR_ALLOC_METAL_BUFFER_FAILED;
        
    return Gr::SUCCESS;
}



gr_err_t GrMetalObject::buildPipelineDescriptorAndState(const GrMetalLibrary *library, i32_t vertexShaderIndex, i32_t fragmentShaderIndex) noexcept {

    if (!_mMetalView)
        return ERR_METAL_VIEW_MISSING;
    
    if (!library)
        return ERR_LIBRARY_IS_NULL;

    id<MTLFunction> vertexFunction = library->nsVertexFunctionAtIndex(vertexShaderIndex);
    if (!vertexFunction)
        return ERR_VERTEX_FUNCTION_IS_NULL;

    id<MTLFunction> fragmentFunction = library->nsFragmentFunctionAtIndex(fragmentShaderIndex);
    if (!fragmentFunction)
        return ERR_VERTEX_FUNCTION_IS_NULL;

    
    MTLVertexDescriptor *vertexDescriptor = [MTLVertexDescriptor vertexDescriptor];
    vertexDescriptor.attributes[0].format = MTLVertexFormatFloat4;
    vertexDescriptor.attributes[0].offset = 0;
    vertexDescriptor.attributes[0].bufferIndex = 0;
    vertexDescriptor.attributes[1].format = MTLVertexFormatFloat4;
    vertexDescriptor.attributes[1].offset = sizeof(vector_float4);
    vertexDescriptor.attributes[1].bufferIndex = 0;
    vertexDescriptor.layouts[0].stepFunction = MTLVertexStepFunctionPerVertex;
    vertexDescriptor.layouts[0].stride = sizeof(GrMetalVertexP4C4);

    mPipelineDescriptor = [[MTLRenderPipelineDescriptor alloc] init];
    mPipelineDescriptor.vertexDescriptor = vertexDescriptor;
    mPipelineDescriptor.vertexFunction = vertexFunction;
    mPipelineDescriptor.fragmentFunction = fragmentFunction;
    mPipelineDescriptor.colorAttachments[0].pixelFormat = MTLPixelFormatBGRA8Unorm;
    mPipelineDescriptor.colorAttachments[0].blendingEnabled = true;
    mPipelineDescriptor.colorAttachments[0].rgbBlendOperation = MTLBlendOperationAdd;
    mPipelineDescriptor.colorAttachments[0].alphaBlendOperation = MTLBlendOperationAdd;
    mPipelineDescriptor.sampleCount = 4;
    mPipelineDescriptor.depthAttachmentPixelFormat = _mMetalView->_getDepthAttachmentPixelFormat();

    mPipelineState = [_mMetalView->_getMetalDevice() newRenderPipelineStateWithDescriptor:mPipelineDescriptor error:nil];
    
    return Gr::SUCCESS;
}



void GrMetalObject::addVertex(const GrVec3d &pos, const GrRGB &color) noexcept {

    if (mVertexData) {
        auto vertex = (GrMetalVertexP4C4 *)mVertexData->addElement();   // TODO: Check!!!!
        if (vertex) {
            new (vertex)GrMetalVertexP4C4();
            vertex->setPosition(pos);
            vertex->setColor(color);
        }
    }
}



void GrMetalObject::addBoxVertices(r32_t width, r32_t height, r32_t depth, const GrRGB &color) noexcept {
    
    if (mVertexData) {
        r32_t x1 = -width / 2;
        r32_t x2 = width / 2;
        r32_t y1 = -height / 2;
        r32_t y2 = height / 2;
        r32_t z1 = -depth / 2;
        r32_t z2 = depth / 2;
        
        addVertex(GrVec3d(x1, y1, z1), color);
        addVertex(GrVec3d(x1, y1, z2), color);
        addVertex(GrVec3d(x2, y1, z2), color);
        addVertex(GrVec3d(x2, y1, z1), color);
        addVertex(GrVec3d(x1, y2, z1), color);
        addVertex(GrVec3d(x1, y2, z2), color);
        addVertex(GrVec3d(x2, y2, z2), color);
        addVertex(GrVec3d(x2, y2, z1), color);
    }
}



void GrMetalObject::addIndex(u32_t index) noexcept {
    
    if (mIndexData) {
        if (mIndexDataTypeSize == 2) {
            auto v = (u16_t *)mIndexData->addElement();
            if (v) {
                *v = (u16_t)index;
            }
        }
        else {
            auto v = (u32_t *)mIndexData->addElement();
            if (v) {
                *v = (u32_t)index;
            }
        }
    }
}



void GrMetalObject::addIndices(u32_t index1, u32_t index2, u32_t index3) noexcept {

    addIndex(index1);
    addIndex(index2);
    addIndex(index3);
}



void GrMetalObject::addIndices(u16_t *indices, i32_t length) noexcept {

    for (i32_t i = 0; i < length; i++) {
        addIndex(indices[i]);
    }
}



void GrMetalObject::addIndices(u32_t *indices, i32_t length) noexcept {

    for (i32_t i = 0; i < length; i++) {
        addIndex(indices[i]);
    }
}



void GrMetalObject::draw(id<MTLRenderCommandEncoder> commandEncoder, id<MTLBuffer> projViewMatrixBuffer, id<MTLBuffer> modelMatrixBuffer) noexcept {

    i32_t indexCount = this->indexCount();
    if (indexCount < 2) // TODO: Check!
        return;

    [commandEncoder setRenderPipelineState:mPipelineState];
    [commandEncoder setVertexBuffer:mVertexBuffer offset:0 atIndex:0];
    [commandEncoder setVertexBuffer:projViewMatrixBuffer offset:0 atIndex:1];
    [commandEncoder setVertexBuffer:modelMatrixBuffer offset:0 atIndex:2];
    [commandEncoder setFrontFacingWinding:MTLWindingClockwise];
    [commandEncoder setCullMode:MTLCullModeBack];
    [commandEncoder drawIndexedPrimitives:MTLPrimitiveTypeTriangle indexCount:indexCount indexType:metalIndexType() indexBuffer:mIndexBuffer indexBufferOffset:0];
}
