//
//  GrRGBA.h
//  GrLib
//
//  Created by Roald Christesen on 17.04.16.
//

/**
 *  @brief GrRGBA Color Description.
 *
 *  An RGBA color is defined by its red, green, blue and alpha components. Each of these components
 *  is defined within the range of 0 to 1, representing the intensity or transparency of that color channel.
 *  The RGBA color model is an extension of the RGB model, with the addition of the alpha channel.
 *
 *  The alpha component defines the opacity of the color. It has a value between 0 and 1, where
 *  0 represents complete transparency (fully transparent), and 1 represents complete opacity (fully opaque).
 *  The alpha channel allows you to control how an object with this color is blended with other objects when composing an image.
 *
 *  RGBA colors are widely used in computer graphics, image processing, and user interfaces. The alpha component is particularly
 *  valuable for creating soft edges, fading effects, and overlaying objects with variable transparency.
 */

#ifndef __GrRGBA_h__
#define __GrRGBA_h__

#include "GrRGB.h"



class GrHSV;



class GrRGBA : public GrRGB {
    
public:
    r32_t mAlpha = 1.0f;
    
public:
    GrRGBA() noexcept : GrRGB(), mAlpha(1.0f) {}
    GrRGBA(r32_t value) noexcept : GrRGB(value), mAlpha(1.0f) {}
    GrRGBA(const GrRGB &rgb, r32_t alpha) noexcept : GrRGB(rgb), mAlpha(alpha) {}
    GrRGBA(const GrRGBA &a, const GrRGBA &b, r32_t blend) noexcept { setBlend(a, b, blend); }
    GrRGBA(const GrRGB &a, const GrRGBA &b, r32_t blend) noexcept { setBlend(GrRGBA(a, 1.0f), b, blend); }
    GrRGBA(const GrRGBA &a, const GrRGB &b, r32_t blend) noexcept { setBlend(a, GrRGBA(b, 1.0f), blend); }
    GrRGBA(const GrHSV &hsv, r32_t alpha) noexcept : GrRGB(hsv), mAlpha(alpha) {}
    GrRGBA(r32_t r, r32_t g, r32_t b) noexcept : GrRGB(r, g, b), mAlpha(1.0f) {}
    GrRGBA(r32_t r, r32_t g, r32_t b, r32_t alpha) noexcept : GrRGB(r, g, b), mAlpha(alpha) {}
    
    GrRGBA(i32_t r, i32_t g, i32_t b, i32_t a, i32_t max) noexcept {
        r32_t f = 1.0f / max; mData[0] = f * r; mData[1] = f * g; mData[2] = f * b; mAlpha = f * a;
    }
    
    ~GrRGBA() noexcept {}
    
    
    void print(FILE *stream = stdout) const override {
        fprintf(stream, "GrRGBA %f, %f, %f, %f\n", mData[0], mData[1], mData[2], mAlpha);
    }
    
    
    
    // Operator overloading
    
    bool operator == (const GrRGBA &v) const {
        return mData[0] == v.mData[0] && mData[1] == v.mData[1] && mData[2] == v.mData[2]  && mAlpha == v.mAlpha;
    }
    
    bool operator != (const GrRGBA &v) const {
        return mData[0] != v.mData[0] || mData[1] != v.mData[1] || mData[2] != v.mData[2] || mAlpha != v.mAlpha;
    }
    
    
    virtual void black() noexcept override { mData[0] = mData[1] = mData[2] = 0; mAlpha = 1.0f; }
    virtual void white() noexcept override { mData[0] = mData[1] = mData[2] = 0; mAlpha = 1.0f;  }
    
    r32_t alpha() const noexcept { return mAlpha; }
    
    bool isSame(const GrRGBA &rgba, r32_t tolerance = 0.0001f) const noexcept;
    
    void set(const GrRGB &color) {
        mData[0] = color.mData[0]; mData[1] = color.mData[1]; mData[2] = color.mData[2]; mAlpha = 1.0f;
    }
    void set(const GrRGB &color, r32_t alpha) {
        mData[0] = color.mData[0]; mData[1] = color.mData[1]; mData[2] = color.mData[2]; mAlpha = alpha;
    }
    void set(r32_t r, r32_t g, r32_t b, r32_t alpha) { mData[0] = r; mData[1] = g; mData[2] = b; mAlpha = alpha; }
    
    virtual void setByCSV(const char *csv) noexcept override;
    virtual void setByCSV(const char *csv, r32_t max) noexcept override;
    virtual void set(const r32_t *comp) noexcept override;
    virtual void set(const r32_t *comp, r32_t scale) noexcept override;
    
    
    void setAlpha(r32_t alpha) noexcept { mAlpha = alpha; }
    void setBlend(const GrRGBA &a, const GrRGBA &b, r32_t t) noexcept;
    
    virtual void scale(r32_t scale) noexcept override;
};



#endif  /* __GrRGBA_h__ */
