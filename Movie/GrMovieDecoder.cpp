//
//  GrMovieDecoder.cpp
//  GrLib
//
//  Created by Roald Christesen on 08.02.16.
//

#include "GrMovieDecoder.h"
#include "GrPixelFormat.h"
#include "GrDynamicBuffer.h"



GrMovieDecoder::GrMovieDecoder(const GrString &filePath) : GrRefOb() {

    mFilePath = filePath;
}



GrMovieDecoder::~GrMovieDecoder() {
}
