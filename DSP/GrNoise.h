//
//  GrNoise.h
//  GrLib
//
//  Created by Roald Christesen on 18.07.23.
//

#ifndef __GrNoise_h__
#define __GrNoise_h__

#include "Gr.h"



class GrNoise {
    
public:
    GrNoise() noexcept { init(); }
    ~GrNoise() noexcept {}
    
    virtual void init() noexcept {}
    
    virtual r64_t noise(r64_t x) noexcept { return 0.0; }
    virtual r64_t noise(r64_t x, r64_t y) noexcept { return 0.0; }
    virtual r64_t noise(r64_t x, r64_t y, r64_t z) noexcept { return 0.0; }
    virtual r64_t noise(r64_t x, r64_t y, r64_t z, r64_t w) noexcept { return 0.0; }

    static inline r64_t fade(r64_t t) noexcept { return t * t * t * (t * (t * 6 - 15) + 10); }
    static inline r64_t lerp(r64_t t, r64_t a, r64_t b) noexcept { return a + t * (b - a); }
};



#endif  /* __GrNoise_h__ */

