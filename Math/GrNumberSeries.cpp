//
//  GrNumberSeries.cpp
//  GrLib
//
//  Created by Roald Christesen on 14.11.23.
//

#include "GrNumberSeries.h"
#include <cmath>



i32_t GrNumberSeries::countBits(i32_t n) {

    int i = 0;
    while (n > 0) {
        n >>= 1;
        i++;
    }

    return i;
}



/**
 *  @brief Get a number of the Per Nørgård Infinite Series
 *
 *  @param index The index, for which a number should be returned.
 *  @return The value between -6 and 6.
 */
i32_t GrNumberSeries::perNoergaardInfinitNumber(i32_t index) {

    i32_t result = 0;
    i32_t length = countBits(index);
    i32_t mask = 1 << (length - 1);

    for (i32_t i = length - 1; i >= 0; i--) {
        if ((index & mask) != 0) {
            result += 1;
        }
        else {
            if (result >= 0) {
                result = -result;
            }
            else {
                result = std::abs(result);
            }
        }
        mask >>= 1;
    }

    return result;
}
