//
//  GrPerlinNoise.h
//  GrLib
//
//  Created by Roald Christesen on 24.01.17.
//

#ifndef __GrPerlinNoise_h__
#define __GrPerlinNoise_h__

#include "Gr.h"
#include "GrNoise.h"



class GrPerlinNoise : public GrNoise {
    
private:
    i32_t mPermutation[512];
    
public:
    GrPerlinNoise() noexcept { init(); }
    ~GrPerlinNoise() noexcept {}
    
    void init() noexcept override {
        i32_t p[256] = {
            151, 160, 137,  91,  90,  15, 131,  13, 201,  95,  96,  53, 194, 233,   7, 225,
            140,  36, 103,  30,  69, 142,   8,  99,  37, 240,  21,  10,  23, 190,   6, 148,
            247, 120, 234,  75,   0,  26, 197,  62,  94, 252, 219, 203, 117,  35,  11,  32,
            57, 177,  33,  88, 237, 149,  56,  87, 174,  20, 125, 136, 171, 168,  68, 175,
            74, 165,  71, 134, 139,  48,  27, 166,  77, 146, 158, 231,  83, 111, 229, 122,
            60, 211, 133, 230, 220, 105,  92,  41,  55,  46, 245,  40, 244, 102, 143,  54,
            65,  25,  63, 161,   1, 216,  80,  73, 209,  76, 132, 187, 208,  89,  18, 169,
            200, 196, 135, 130, 116, 188, 159,  86, 164, 100, 109, 198, 173, 186,   3,  64,
            52, 217, 226, 250, 124, 123,   5, 202,  38, 147, 118, 126, 255,  82,  85, 212,
            207, 206,  59, 227,  47,  16,  58,  17, 182, 189,  28,  42, 223, 183, 170, 213,
            119, 248, 152,   2,  44, 154, 163,  70, 221, 153, 101, 155, 167,  43, 172,   9,
            129,  22,  39, 253,  19,  98, 108, 110,  79, 113, 224, 232, 178, 185, 112, 104,
            218, 246,  97, 228, 251,  34, 242, 193, 238, 210, 144,  12, 191, 179, 162, 241,
            81,  51, 145, 235, 249,  14, 239, 107,  49, 192, 214,  31, 181, 199, 106, 157,
            184,  84, 204, 176, 115, 121,  50,  45, 127,   4, 150, 254, 138, 236, 205,  93,
            222, 114,  67,  29,  24,  72, 243, 141, 128, 195,  78,  66, 215,  61, 156, 180
        };
        
        for (i32_t i = 0; i < 256 ; i++)
            mPermutation[256 + i] = mPermutation[i] = p[i];
    }
    
    
    
    r64_t noise(r64_t x, r64_t y, r64_t z) noexcept override {
        
        // Find unit cube that contains point
        i32_t xi = (i32_t)std::floor(x) & 255;
        i32_t yi = (i32_t)std::floor(y) & 255;
        i32_t zi = (i32_t)std::floor(z) & 255;
        
        // Find relative x, y and z of point in cube
        x -= std::floor(x);
        y -= std::floor(y);
        z -= std::floor(z);
        
        // Compute fade curves for each of x, y and z
        r64_t u = fade(x);
        r64_t v = fade(y);
        r64_t w = fade(z);
        
        // Hash coordinates of the eight cube corners
        i32_t a = mPermutation[xi] + yi;
        i32_t aa = mPermutation[a] + zi;
        i32_t ab = mPermutation[a + 1] + zi;
        i32_t b = mPermutation[xi + 1] + yi;
        i32_t ba = mPermutation[b] + zi;
        i32_t bb = mPermutation[b + 1] + zi;
        
        // Add blended results from eight corners of cube
        r64_t result =
        lerp(w,
             lerp(v,
                  lerp(u, grad(mPermutation[aa], x, y, z), grad(mPermutation[ba], x - 1, y, z)),
                  lerp(u, grad(mPermutation[ab], x, y - 1, z), grad(mPermutation[bb], x - 1, y - 1, z))),
             lerp(v,
                  lerp(u, grad(mPermutation[aa + 1], x, y, z - 1), grad(mPermutation[ba + 1], x - 1, y, z - 1)),
                  lerp(u, grad(mPermutation[ab + 1], x , y - 1, z - 1), grad(mPermutation[bb + 1], x - 1, y - 1, z - 1))));
        return (result + 1.0) * 0.5;
    }
    
    static inline r64_t grad(i32_t hash, r64_t x, r64_t y, r64_t z) noexcept {
        // Convert low four bits of hash code into 12 gradient directions
        i32_t h = hash & 15;
        r64_t u = h < 8 ? x : y;
        r64_t v = h < 4 ? y : h == 12 || h == 14 ? x : z;
        return ((h & 1) == 0 ? u : -u) + ((h & 2) == 0 ? v : -v);
    }
};



#endif  /* __GrPerlinNoise_h__ */
