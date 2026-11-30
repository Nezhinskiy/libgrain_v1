//
//  Gr3dRayEmitter.mm
//  GrLib
//
//  Created by Roald Christesen on 03.02.18.
//  Copyright (c) 2015 Roald Christesen. All rights reserved.
//

#include "Gr3dRayEmitter.h"
#include "Gr3dRay.h"
#include "GrVec2.h"
#include "GrVec3.h"
#include "GrMat4.h"
#include "GrMath.h"



Gr3dRayEmitter::Gr3dRayEmitter() noexcept {
}



bool Gr3dRayEmitter::generateRay(Gr3dRay &outRay, i32_t index) noexcept {
	
    GrVec3d origin = mPosition;

    i32_t n = mResolution / GrMath::partialSphereArea(mAngle, 1.0) * GrMath::sphereArea(1.0);
    if (n < 1)
        n = 1;

    r64_t phi = M_PI * (3.0 - std::sqrt(5.0));        // Golden angle in radians
    r64_t offset = 2.0 / n;

    r64_t y = 1.0 - (index * offset);
    r64_t latitude = std::acos(y) * 180.0 / M_PI;    // Convert to degrees
    r64_t longitude = index * phi * 180.0 / M_PI; // Convert to degrees

    if (mJitterLat > FLT_EPSILON)
        latitude += (mUR.next() - 0.5) * 2.0 * mJitterLat;
    if (mJitterLon > FLT_EPSILON)
        longitude += (mUR.next() - 0.5) * 2.0 * mJitterLon;

    
    // Limit the latitude to the given angle range (0 to angleRange)
    if (latitude > mAngle)
        return false;


    GrVec3d direction;
    direction.setFromSphericalLatLon(latitude, longitude);
    direction.rotateY(mPanAngle);
    direction.rotateX(mTiltAngle);
    outRay.set(origin, direction);

    return true;
}
