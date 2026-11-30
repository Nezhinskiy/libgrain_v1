//
//  GrRefOb
//	GrLib
//
//  Created by Roald Christesen on 04.08.15.
//

/**
 *  @brief Referenced Object Class.
 *
 *  GrRefOb serves as a foundational class intended for inheritance by other classes.
 *  It inherits from the GrOb class and introduces object reference counting functionality.
 *  This feature allows for effective memory management and tracking of object usage.
 */

#ifndef __GrRefOb_h__
#define __GrRefOb_h__

#include "GrOb.h"



#define GR_RETAIN(ob) GrRefOb::__retain(ob)
#define GR_RELEASE(ob) if (ob != nullptr) { if (GrRefOb::__release(ob) == nullptr) { ob = nullptr; } }



class GrRefOb : public GrOb {

private:
	i32_t _mRetainCount = 1;    //!< Retain count is allway 1 at object creation.

public:
	GrRefOb() noexcept {}
    virtual ~GrRefOb() {}

	virtual const char *className() const noexcept override { return "GrRefOb"; }
	
	i32_t retainCount() const noexcept { return _mRetainCount; }
	void retain() noexcept { _mRetainCount++; }

    static void __retain(GrRefOb *ob) noexcept;
	static GrRefOb *__release(GrRefOb *ob) noexcept;
};



#endif  /* __GrRefOb_h__ */
