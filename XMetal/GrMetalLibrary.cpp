//
//  GrMetalLibrary.cpp
//  GrLib
//
//  Created by Roald Christesen on 28.07.23.
//

#include "GrMetalLibrary.h"



GrMetalLibrary::GrMetalLibrary(GrMetalView *metalView) noexcept {

    mVertexFunctionRefArray = new GrRefArray(16);
    mFragmentFunctionRefArray = new GrRefArray(16);

    mMetalView = metalView;

    if (mMetalView) {
        _mMetalLibrary = [mMetalView->_getMetalDevice() newDefaultLibrary];
    }
}



GrMetalLibrary::~GrMetalLibrary() noexcept {
    
    if (_mMetalLibrary != nil)
        [_mMetalLibrary release];
    
    // TODO:!!!! Realease all Functions!
}



void GrMetalLibrary::print(FILE *stream) const {
    
    fprintf(stream, "GrMetalLibrary\n");
    fprintf(stream, "  vertexFunctionCount: %d\n", vertexFunctionCount());
    fprintf(stream, "  fragmentFunctionCount: %d\n", fragmentFunctionCount());
}



gr_err_t GrMetalLibrary::loadVertexAndFragment(GrString &vertexShaderName, GrString &fragmentShaderName) noexcept {

    if (_mMetalLibrary == nil)
        return Gr::ERR_SPECIFIC;

//    _mMetalFragmentFunction = [_mMetalLibrary newFunctionWithName:fragmentShaderName.getNSString()];
    
    return Gr::SUCCESS;
}



gr_err_t GrMetalLibrary::addVertexFunction(const GrString &vertexShaderName) noexcept {

    if (_mMetalLibrary == nil)
        return ERR_METAL_LIBRARY_MISSING;

    if (!mVertexFunctionRefArray)
        return ERR_VERTEX_FUNCTION_ARRAY_MISSING;

    printf("addVertexFunction: %s\n", vertexShaderName.utf8());
    id<MTLFunction> function = [_mMetalLibrary newFunctionWithName:vertexShaderName.nsString()];
    if (function == nil)
        return ERR_UNABLE_TO_CREATE_VERTEX_FUNCTION;

    if (mVertexFunctionRefArray->addRef((__bridge void *)function))
        return ERR_UNABLE_TO_STORE_VERTEX_FUNCTION;

    return Gr::SUCCESS;
}



gr_err_t GrMetalLibrary::addFragmentFunction(const GrString &fragmentShaderName) noexcept {

    if (_mMetalLibrary == nil)
        return ERR_METAL_LIBRARY_MISSING;

    if (!mFragmentFunctionRefArray)
        return ERR_FRAGMENT_FUNCTION_ARRAY_MISSING;

    printf("addFragmentFunction: %s\n", fragmentShaderName.utf8());
    id<MTLFunction> function = [_mMetalLibrary newFunctionWithName:fragmentShaderName.nsString()];
    if (function == nil)
        return ERR_UNABLE_TO_CREATE_FRAGMENT_FUNCTION;

    if (mFragmentFunctionRefArray->addRef((__bridge void *)function))
        return ERR_UNABLE_TO_STORE_FRAGMENT_FUNCTION;

    return Gr::SUCCESS;
}



id<MTLFunction> GrMetalLibrary::nsVertexFunctionAtIndex(i32_t index) const noexcept {

    return (__bridge id)mVertexFunctionRefArray->refAtIndex(index);
}



id<MTLFunction> GrMetalLibrary::nsFragmentFunctionAtIndex(i32_t index) const noexcept {

    return (__bridge id)mFragmentFunctionRefArray->refAtIndex(index);
}
