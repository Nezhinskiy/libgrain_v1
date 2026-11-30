//
//  GrRefOb.cpp
//  GrLib
//
//  Created by Roald Christesen on 04.08.15.
//

#include "GrRefOb.h"



void GrRefOb::__retain(GrRefOb *ob) noexcept {
	
    if (ob != nullptr) {
        ob->_mRetainCount++;
    }
}



GrRefOb *GrRefOb::__release(GrRefOb *ob) noexcept {
	
	if (ob != nullptr) {
		ob->_mRetainCount--;
		if (ob->_mRetainCount < 1) {
            delete ob;
			return nullptr;
		}
	}

    return ob;
}
