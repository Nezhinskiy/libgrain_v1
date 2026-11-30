//
//  GrAcousticMaterial.mm
//  GrLib
//
//  Created by Roald Christesen on 30.01.18.
//  Copyright (c) 2015 Roald Christesen. All rights reserved.
//

#include "GrAcousticMaterial.h"



GrAcousticMaterial::GrAcousticMaterial(i32_t index) noexcept {

    mIndex = index;
}



GrAcousticMaterial::~GrAcousticMaterial() noexcept {
    
    free(mReflectionPartials);
    free(mRefractionPartials);
}
