//
//  GrGeo.h
//  GrLib
//
//  Created by Roald Christesen on 11.07.23.
//

#ifndef __GrGeo_h__
#define __GrGeo_h__

#include "Gr.h"
#include "GrOb.h"
#include "GrRefOb.h"
#include "GrVec2.h"
#include "GrRangeRect.h"
#include "GrString.h"
#include <proj.h>


// https://proj.org/en/9.2/
// https://epsg.io/4647


class GrGeoProj : public GrRefOb {
        
protected:
    PJ_CONTEXT *_mProjContext = nullptr;
    PJ *_mProj = nullptr;
    GrString _mSrcCrs;
    GrString _mDesCrs;
    bool _mMustUpdate = true;
    
public:
    GrGeoProj() noexcept;
    ~GrGeoProj() noexcept;
        
    bool isValid() noexcept;
    
    void setSrcCrs(const char *srcStr) noexcept { _mSrcCrs = srcStr; _mMustUpdate = true; }
    void setSrcCrs(const GrString &srcString) noexcept { setSrcCrs(srcString.utf8()); }
    gr_err_t setSrcCrsByFile(const GrString &filePath) noexcept;
    void setSrcCrsEPSG(i32_t epsg) noexcept {
        _mSrcCrs = "EPSG:";
        _mSrcCrs.appendInt64(epsg);
        _mMustUpdate = true;
    }

    void setDesCrs(const char *desStr) noexcept { _mDesCrs = desStr; _mMustUpdate = true; }
    void setDesCrs(const GrString &desString) noexcept { setDesCrs(desString.utf8()); }
    gr_err_t setDesCrsByFile(const GrString &filePath) noexcept;
    void setDesCrsEPSG(i32_t epsg) noexcept {
        _mDesCrs = "EPSG:";
        _mDesCrs.appendInt64(epsg);
        _mMustUpdate = true;
    }

    void transform(const GrVec2d &pos, GrVec2d &outPos) noexcept;
    void transform(GrVec2d &pos) noexcept { transform(pos, pos); }
    void transform(GrVec2d *pos) noexcept { if (pos) { transform(*pos, *pos); } }    
    
    gr_err_t _update() noexcept;
    
    static GrVec2d wgs84ToXY(r64_t lat, r64_t lon) noexcept;
    static void wgs84ToXY(GrVec2d &pos) noexcept;
    static void wgs84ToXY(GrVec2d *pos) noexcept;
    
    static r64_t meterToLonDegAtEquator(r64_t distance) {
        return (distance / (2.0 * M_PI * GR_EARTH_RADIUS * 1000.0)) * 360.0;
    }

    static r64_t earthCircumferencAtEquator() noexcept { return M_PI * 2.0 * GR_EARTH_RADIUS; }
    static r64_t haversineDistance(r64_t lat1, r64_t lon1, r64_t lat2, r64_t lon2) noexcept;
    static r64_t sphericalLawOfCosinesDistance(r64_t lat1, r64_t lon1, r64_t lat2, r64_t lon2) noexcept;
};


#endif  /* __GrGeo_h__ */

