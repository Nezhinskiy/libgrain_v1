//
//  GrNumberSeries.h
//	GrLib
//
//  Created by Roald Christesen on 14.11.23.
//

#ifndef __GrNumberSeries_h__
#define __GrNumberSeries_h__



#include "Gr.h"
#include <random>
#include <cmath>
#include <chrono>



class GrNumberSeries {

protected:
	
public:
    GrNumberSeries() noexcept {}
    
    static i32_t countBits(i32_t n);
    static i32_t perNoergaardInfinitNumber(i32_t index);

};



#endif  /* __GrNumberSeries_h__ */
