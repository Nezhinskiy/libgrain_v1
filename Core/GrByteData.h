//
//  GrByteData.h
//  GrLib
//
//  Created by Roald Christesen on 27.10.23.
//

/**
 *  @brief Class for handling dynamic memory of byte data.
 */

#ifndef __GrByteData_h__
#define __GrByteData_h__

#include "Gr.h"
#include "GrRefOb.h"



class GrByteData : public GrRefOb {
	
protected:
    i64_t mCapacity = 0;
    i64_t mGrowStep = 0;
	u8_t *mData = nullptr;

public:
    GrByteData(i64_t capacity = 1024) noexcept {

        mCapacity = GR_MAX(capacity, 1);
        mGrowStep = mCapacity;
        
        if (mCapacity > 0) {
            mData = (u8_t *)calloc(mCapacity, 1);
            if (!mData)
                mCapacity = 0;
        }
    }

    
    ~GrByteData() noexcept {
        
        free(mData);
    }

    
	virtual const char *className() const noexcept { return "GrByteData"; }
    
    i64_t length() const noexcept { return mCapacity; }
    i64_t growStep() const noexcept { return mGrowStep; }
    u8_t *data() const noexcept { return mData; }

    u8_t *checkCapacity(i64_t size) noexcept {
        
        if (size > mCapacity) {
            
            i64_t newCapacity = mCapacity + mGrowStep;
            u8_t *newData = (u8_t *)realloc(mData, newCapacity);
            if (!newData) {
                return nullptr;
            }

            mData = newData;
            mCapacity = newCapacity;
        }
        
        return mData;
    }
};



#endif  /* __GrByteData_h__ */
