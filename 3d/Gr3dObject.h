//
//  Gr3dObject.h
//  GrLib
//
//  Created by Roald Christesen on 17.01.18.
//  Copyright (c) 2018 Roald Christesen. All rights reserved.
//

/**
 *  @brief 3D Object Base Class.
 */

#ifndef __Gr3dObject_h__
#define __Gr3dObject_h__


#include "GrRefOb.h"
#include "GrVec2.h"
#include "GrVec3.h"


class Gr3dRay;



class Gr3dObject : public GrRefOb {
	
public:
	enum class ObjectType {
		Undefined = 0,
		Sphere,
		Triangle,
		TriangleMesh,
		Box,
		Microphone,
	};
	
protected:
	i32_t mTag = 0;
    i32_t mMaterialIndex = 0;
    ObjectType mObjectType = ObjectType::Undefined;
	
public:
    Gr3dObject() noexcept {}
	virtual ~Gr3dObject() noexcept {}

    virtual GrVec3d center() const noexcept { return GrVec3d(0, 0, 0); }
    ObjectType objectType() const noexcept { return mObjectType; }
    virtual bool isMicrophone() const noexcept { return false; }

    virtual void resetRayTracer() noexcept {}
	virtual bool intersect(Gr3dRay &ray) noexcept;
	virtual i32_t materialIndex(i32_t facetIndex) const noexcept { return mMaterialIndex; }

	
    i32_t tag() const noexcept { return mTag; }
	virtual GrVec3d normalAtPos(const Gr3dRay &ray) const noexcept;

	void setTag(i32_t tag) noexcept { mTag = tag; }
	void setMaterialIndex(i32_t index) noexcept { mMaterialIndex = index; }
};


#endif
