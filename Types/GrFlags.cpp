//
//  GrFlags.cpp
//  GrLib
//
//  Created by Roald Christesen on 11.10.19.
//

#include "GrFlags.h"



void GrFlags::getString(GrString &outString) const noexcept {
    char buffer[STR_LEN];
    i32_t j = 0;
    i32_t k = 0;
    for (i32_t i = 31; i >= 0; i--) {
        buffer[j++] = (mValue & (0x1 << i) ? '1' : '0');
        if (k < 3 && (i % 8) == 0) {
            buffer[j++] = ' ';
            k++;
        }
    }
    buffer[j] = 0;
    outString = buffer;
}
