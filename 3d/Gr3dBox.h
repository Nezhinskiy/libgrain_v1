//
//  Gr3dBox.h
//  GrLib
//
//  Created by Roald Christesen on 17.01.18.
//  Copyright (c) 2018 Roald Christesen. All rights reserved.
//

/**
 *  @brief 3D Box.
 */

#ifndef __Gr3dBox_h__
#define __Gr3dBox_h__


#include "Gr3dObject.h"



class Gr3dBox : public Gr3dObject {
	
protected:
    GrVec3d mBounds[2] = { { -1.0, -1.0, -1.0 }, { 1.0, 1.0, 1.0 } };

public:
    Gr3dBox() noexcept { Gr3dBox(GrVec3d(-1, -1, -1), GrVec3d(1, 1, 1)); }
    Gr3dBox(const GrVec3d &min, const GrVec3d &max) noexcept;
	virtual ~Gr3dBox() noexcept {}
	
	virtual bool intersect(Gr3dRay &ray) noexcept override;
	virtual GrVec3d normalAtPos(const Gr3dRay &ray) const noexcept override;
};


#endif
