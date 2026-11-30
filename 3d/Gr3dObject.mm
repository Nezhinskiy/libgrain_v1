//
//  Gr3dObject.mm
//  GrLib
//
//  Created by Roald Christesen on 17.01.18.
//  Copyright (c) 2015 Roald Christesen. All rights reserved.
//

#include "Gr3dObject.h"
#include "Gr3dRay.h"



GrVec3d Gr3dObject::normalAtPos(const Gr3dRay &ray) const noexcept {
	
	return GrVec3d(0.0, 1.0, 0.0);
}



bool Gr3dObject::intersect(Gr3dRay &ray) noexcept {
 
	return false;
}
