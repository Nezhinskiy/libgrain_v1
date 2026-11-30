//
//  GrMesh3Triangle.h
//  GrLib
//
//  Created by Roald Christesen on 24.07.23.
//

#ifndef __GrMesh3Triangle_h__
#define __GrMesh3Triangle_h__



#include "Gr.h"



class GrMesh3Triangle {

    friend class GrMesh3Object;

public:
    enum Flags {
        Default = 0x0,
        Unused = 0x1
    };
    
protected:
    i32_t mIndicis[3];
    i32_t mFlags = Flags::Default;
	
public:
    GrMesh3Triangle() noexcept {}
    
    static void _memFunc(void *mem, GrMemAllocMode mode) {
        if (mode == GrMemAllocMode::Init) {
            new (mem)GrMesh3Triangle();
        }
        else if (mode == GrMemAllocMode::Clean) {
        }
    }

    void init() noexcept {
        mIndicis[0] = mIndicis[1] = mIndicis[2] = 0;
        mFlags = Flags::Default;
    }
    
    bool isUsed() noexcept { return !isUnused(); }
    bool isUnused() noexcept { return mFlags & Flags::Unused; }
    void setUsed() noexcept { mFlags = mFlags & (~Flags::Unused); }
    void setUnused() noexcept { mFlags |= Flags::Unused; }

    void indicesU16(u16_t *outIndices) const noexcept;
    void indicesU32(u32_t *outIndices) const noexcept;
};



#endif  /* __GrMesh3dTriangle_h__ */
