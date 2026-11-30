//
//  GrMetalLibrary.h
//  GrLib
//
//  Created by Roald Christesen on 28.07.23.
//

#ifndef __GrMetalLibrary_h__
#define __GrMetalLibrary_h__

#include "Gr.h"
#include "GrMetalView.h"
#import <Metal/Metal.h>



class GrMetalLibrary {

public:
    
    enum {
        ERR_METAL_LIBRARY_MISSING = Gr::ERR_SPECIFIC,
        ERR_VERTEX_FUNCTION_ARRAY_MISSING,
        ERR_FRAGMENT_FUNCTION_ARRAY_MISSING,
        ERR_UNABLE_TO_CREATE_VERTEX_FUNCTION,
        ERR_UNABLE_TO_CREATE_FRAGMENT_FUNCTION,
        ERR_UNABLE_TO_STORE_VERTEX_FUNCTION,
        ERR_UNABLE_TO_STORE_FRAGMENT_FUNCTION
    };
    
    
protected:

    GrMetalView *mMetalView = nullptr;
    
    id<MTLLibrary> _mMetalLibrary = nil;
    GrRefArray *mVertexFunctionRefArray = nullptr;
    GrRefArray *mFragmentFunctionRefArray = nullptr;
    GrRefArray *mUniformRefArray = nullptr;


public:
    GrMetalLibrary(GrMetalView *view) noexcept;
    ~GrMetalLibrary() noexcept;
    
    void print(FILE *stream = stdout) const;


    i32_t vertexFunctionCount() const noexcept { return GrRefArray::length(mVertexFunctionRefArray); }
    i32_t fragmentFunctionCount() const noexcept { return GrRefArray::length(mFragmentFunctionRefArray); }

    gr_err_t loadVertexAndFragment(GrString &vertexShaderName, GrString &fragmentShaderName) noexcept;
    gr_err_t addVertexFunction(const GrString &vertexShaderName) noexcept;
    gr_err_t addFragmentFunction(const GrString &fragmentShaderName) noexcept;
    
    id<MTLFunction> nsVertexFunctionAtIndex(i32_t index) const noexcept;
    id<MTLFunction> nsFragmentFunctionAtIndex(i32_t index) const noexcept;

};



#endif /* __GrMetalLibrary_h__ */
