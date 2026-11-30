//
//  Gr3dMicrophone.h
//  GrLib
//
//  Created by Roald Christesen on 17.01.18.
//  Copyright (c) 2018 Roald Christesen. All rights reserved.
//

/**
 *  @brief 3D Microphone.
 */

#ifndef __Gr3dMicrophone_h__
#define __Gr3dMicrophone_h__


#include "Gr3dSphere.h"



class Gr3dMicrophone : public Gr3dSphere {
	
protected:
	i16_t mChannel = 0;
    i32_t mHitCount = 0;
	bool mDetectFirstHit = true;

public:
    Gr3dMicrophone(r64_t x, r64_t y, r64_t z, r64_t radius) noexcept : Gr3dSphere(x, y, z, radius) {
        mObjectType = ObjectType::Microphone;
    }
    
	virtual ~Gr3dMicrophone() noexcept {}
	
    virtual bool isMicrophone() const noexcept override { return true; }

	i16_t channel() const noexcept { return mChannel; }
    i32_t hitCount() const noexcept { return mHitCount; }
	bool doesDetectFirstHit() const noexcept { return mDetectFirstHit; }

	void setChannel(i16_t channel) noexcept { mChannel = channel; }
	void setDetectFirstHit(bool flag) noexcept { mDetectFirstHit = flag; }
};


#endif
