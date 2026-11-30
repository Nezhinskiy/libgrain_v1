//
//  GrOpenSimplexNoise.h
//  GrLib
//
//  Created by Roald Christesen on 15.07.23.
//

#ifndef __GrOpenSimplexNoise_h__
#define __GrOpenSimplexNoise_h__

#include "Gr.h"
#include "GrNoise.h"



class GrOpenSimplexNoise : public GrNoise {

public:
    enum {
        PERM_SIZE = 256,
        GRAD_INDEX_3D_SIZE = 256,
        GRADIENTS_2D_SIZE = 16,
        GRADIENTS_3D_SIZE = 72,
        GRADIENTS_4D_SIZE = 256
    };
    
private:
    const r64_t m_stretch2d;
    const r64_t m_squish2d;
    const r64_t m_stretch3d;
    const r64_t m_squish3d;
    const r64_t m_stretch4d;
    const r64_t m_squish4d;

    const r64_t m_norm2d;
    const r64_t m_norm3d;
    const r64_t m_norm4d;

    const i64_t m_defaultSeed;

    i32_t m_perm[PERM_SIZE];
    i32_t m_permGradIndex3d[GRAD_INDEX_3D_SIZE];
    i32_t m_gradients2d[GRADIENTS_2D_SIZE];
    i32_t m_gradients3d[GRADIENTS_3D_SIZE];
    i32_t m_gradients4d[GRADIENTS_4D_SIZE];

public:
    GrOpenSimplexNoise(i64_t seed = 0);
    ~GrOpenSimplexNoise();

    void init() noexcept override;
    
    virtual r64_t noise(r64_t x, r64_t y) noexcept override;
    virtual r64_t noise(r64_t x, r64_t y, r64_t z) noexcept override;
    virtual r64_t noise(r64_t x, r64_t y, r64_t z, r64_t w) noexcept override;

private:
    r64_t _extrapolate(i32_t xsb, i32_t ysb, r64_t dx, r64_t dy) const;
    r64_t _extrapolate(i32_t xsb, i32_t ysb, i32_t zsb, r64_t dx, r64_t dy, r64_t dz) const;
    r64_t _extrapolate(i32_t xsb, i32_t ysb, i32_t zsb, i32_t wsb, r64_t dx, r64_t dy, r64_t dz, r64_t dw) const;
};



#endif  /* __GrOpenSimplexNoise_h__ */

