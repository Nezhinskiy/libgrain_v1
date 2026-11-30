//
//  GrRGBA.cpp
//  GrLib
//
//  Created by Roald Christesen on 17.04.16.
//

#include "GrRGBA.h"
#include "GrCSVString.h"



void GrRGBA::set(const r32_t *comp) noexcept {

    if (comp != nullptr) {
        mData[0] = comp[0];
        mData[1] = comp[1];
        mData[2] = comp[2];
        mAlpha = comp[3];
    }
}



void GrRGBA::set(const r32_t *comp, r32_t scale) noexcept {
    
    if (comp != nullptr) {
        mData[0] = comp[0] * scale;
        mData[1] = comp[1] * scale;
        mData[2] = comp[2] * scale;
        mAlpha = comp[3] * scale;
    }
}



void GrRGBA::setByCSV(const char *csv) noexcept {
    
    setByCSV(csv, 1.0f);
}



void GrRGBA::setByCSV(const char *csv, r32_t max) noexcept {
    
    if (csv != nullptr) {

        GrCSVString csvString(csv);

        r32_t values[4];
        i32_t result = csvString.nextReal32(4, values);
        
        switch (result) {
            case 1:
                set(values[0], values[0], values[0], max);
                break;
            case 2:
                set(values[0], values[0], values[0], values[1]);
                break;
            case 3:
                set(values[0], values[1], values[2], max);
                break;
            case 4:
                set(values[0], values[1], values[2], values[3]);
                break;
        }
        
        if (max > FLT_EPSILON) {
            scale(1.0f / max);
        }
    }
    else {
        set(0, 0, 0, 1.0f);
    }
    
}



bool GrRGBA::isSame(const GrRGBA &rgba, r32_t tolerance) const noexcept {
	
	return (std::fabsf(mData[0] - rgba.mData[0]) <= tolerance &&
            std::fabsf(mData[1] - rgba.mData[1]) <= tolerance &&
            std::fabsf(mData[2] - rgba.mData[2]) <= tolerance &&
            std::fabsf(mAlpha - rgba.mAlpha) <= tolerance);
}



void GrRGBA::setBlend(const GrRGBA &a, const GrRGBA &b, r32_t t) noexcept {

    r32_t f2 = Gr::clampReal32(t);
    r32_t f1 = 1.0f - f2;

    mData[0] = a.mData[0] * f1 + b.mData[0] * f2;
    mData[1] = a.mData[1] * f1 + b.mData[1] * f2;
    mData[2] = a.mData[2] * f1 + b.mData[2] * f2;
    mAlpha = a.mAlpha * f1 + b.mAlpha * f2;
}



void GrRGBA::scale(r32_t scale) noexcept {
    
    mData[0] *= scale;
    mData[1] *= scale;
    mData[2] *= scale;
    mAlpha *= scale;
}
