//
//  GrMetalLibrary.cpp
//  GrLib
//
//  Created by Roald Christesen on 28.07.23.
//

#include "GrMetalLibrary.h"



GrMetalLibrary::GrMetalLibrary(GrMetalView *metalView) noexcept {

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



void GrMetalLibrary::print(FILE *stream) {
    
    fprintf(stream, "GrMetalLibrary\n");
    fprintf(stream, "   numVertexFunction: %d\n", vertexFunctionCount());
    fprintf(stream, "   numFragmentFunction: %d\n", fragmentFunctionCount());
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

    printf("addVertexFunction: %s\n", vertexShaderName.utf8());
    id<MTLFunction> function = [_mMetalLibrary newFunctionWithName:vertexShaderName.nsString()];
    if (function == nil)
        return ERR_UNABLE_TO_CREATE_VERTEX_FUNCTION;

    if (mVertexFunctionRefList.addRef((__bridge void *)function))
        return ERR_UNABLE_TO_STORE_VERTEX_FUNCTION;

    return Gr::SUCCESS;
}



gr_err_t GrMetalLibrary::addFragmentFunction(const GrString &fragmentShaderName) noexcept {

    if (_mMetalLibrary == nil)
        return ERR_METAL_LIBRARY_MISSING;

    printf("addFragmentFunction: %s\n", fragmentShaderName.utf8());
    id<MTLFunction> function = [_mMetalLibrary newFunctionWithName:fragmentShaderName.nsString()];
    if (function == nil)
        return ERR_UNABLE_TO_CREATE_FRAGMENT_FUNCTION;

    if (mFragmentFunctionRefList.addRef((__bridge void *)function))
        return ERR_UNABLE_TO_STORE_FRAGMENT_FUNCTION;

    return Gr::SUCCESS;
}



id<MTLFunction> GrMetalLibrary::nsVertexFunctionAtIndex(i32_t index) const noexcept {

    return (__bridge id)mVertexFunctionRefList.refAtIndex(index);
}



id<MTLFunction> GrMetalLibrary::nsFragmentFunctionAtIndex(i32_t index) const noexcept {

    return (__bridge id)mFragmentFunctionRefList.refAtIndex(index);
}
