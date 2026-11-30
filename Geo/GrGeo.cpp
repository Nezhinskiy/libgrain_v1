//
//  GrGeo.cpp
//  GrLib
//
//  Created by Roald Christesen on 11.07.23.
//

#include "GrGeo.h"
#include "GrRefOb.h"
#include "GrFile.h"



GrGeoProj::GrGeoProj() noexcept {
    
    _mProjContext = proj_context_create();
}



GrGeoProj::~GrGeoProj() noexcept {
    
    if (proj_context_create())
        proj_context_destroy(_mProjContext);  // May be omitted in the single threaded case
    
    if (_mProj)
        proj_destroy(_mProj);
}



bool GrGeoProj::isValid() noexcept {

    return _mProjContext != nullptr && _mProj != nullptr && _update() == Gr::SUCCESS;
}



gr_err_t GrGeoProj::setSrcCrsByFile(const GrString &filePath) noexcept {
    
    return _mSrcCrs.loadText(filePath);
}



gr_err_t GrGeoProj::setDesCrsByFile(const GrString &filePath) noexcept {
    
    return _mDesCrs.loadText(filePath);
}



void GrGeoProj::transform(const GrVec2d &pos, GrVec2d &outPos) noexcept {
    
    if (_mMustUpdate)
        _update();

    PJ_COORD inCoords = proj_coord(pos.mX, pos.mY, 0, 0);
    PJ_COORD outCoords = proj_trans(_mProj, PJ_FWD, inCoords);
    outPos.mX = outCoords.xy.x;
    outPos.mY = outCoords.xy.y;
}



gr_err_t GrGeoProj::_update() noexcept {

    gr_err_t result = Gr::SUCCESS;

    try {
        
        if (_mMustUpdate) {
            
            Gr::exc(_mProjContext == nullptr, Gr::ERR_SPECIFIC + 1);
            
            if (_mProj) {
                proj_destroy(_mProj);
                _mProj = nullptr;
            }
            
            _mProj = proj_create_crs_to_crs(_mProjContext, (const char *)_mSrcCrs.utf8(), (const char *)_mDesCrs.utf8(), NULL);
            Gr::exc(_mProj == nullptr, Gr::ERR_SPECIFIC + 2);
            
            _mMustUpdate = false;
        }
    }
    catch (gr_err_t excValue) {
        result = excValue;
    }
        
    return result;
}



/**
 *  @brief Project a latitude and longitude position to WGS84 coordinates.
 *
 *  This method takes a latitude and longitude position and projects it to WGS84
 *  coordinates, which are commonly used in geospatial applications.
 *
 *  @param[in] lat The latitude value in degrees.
 *  @param[in] lon The longitude value in degrees.
 *  @return The WGS84 coordinates.
 */
GrVec2d GrGeoProj::wgs84ToXY(r64_t lat, r64_t lon) noexcept {

    GrVec2d result(lat, lon);
    wgs84ToXY(result);
    return result;
}



/**
 *  @brief Project a latitude and longitude position to WGS84 coordinates.
 *
 *  This method takes a latitude and longitude position and projects it to WGS84
 *  coordinates, which are commonly used in geospatial applications.
 *
 *  @param[in,out] pos The position to be projected. This parameter should contain
 *                     the latitude and longitude values in degrees, and it will
 *                     be updated with the resulting WGS84 coordinates.
 *
 *  @note The input `pos` parameter should be provided in degrees, and this method
 *        will modify it to store the WGS84 coordinates.
 */
void GrGeoProj::wgs84ToXY(GrVec2d &pos) noexcept {


    // Convert latitude and longitude to radians
    r64_t latRad = pos.mX * M_PI / 180.0;
    r64_t lonRad = pos.mY * M_PI / 180.0;

    // Project using Mercator projection formulas
    pos.mX = GR_EARTH_RADIUS * lonRad;
    pos.mY = GR_EARTH_RADIUS * std::log(std::tan(M_PI / 4.0 + 0.5 * latRad));
}



void GrGeoProj::wgs84ToXY(GrVec2d *pos) noexcept {
    if (pos) {
        wgs84ToXY(*pos);
    }
}



/**
 *  @brief Calculate the Haversine distance between two points.
 *
 *  @param[in] lat1 Lattitude of point 1 in degrees.
 *  @param[in] lon1 Longitude of point 1 in degrees.
 *  @param[in] lat2 Lattitude of point 2 in degrees.
 *  @param[in] lon2 Longitude of point 2 in degrees.

 *  @return Distance of point 1 and point 2 in meters.
 */
r64_t GrGeoProj::haversineDistance(r64_t lat1, r64_t lon1, r64_t lat2, r64_t lon2) noexcept {

    lat1 = Gr::degtorad(lat1);
    lon1 = Gr::degtorad(lon1);
    lat2 = Gr::degtorad(lat2);
    lon2 = Gr::degtorad(lon2);

    r64_t dlat = lat2 - lat1;
    r64_t dlon = lon2 - lon1;

    r64_t a = std::sin(dlat / 2) * std::sin(dlat / 2) + std::cos(lat1) * std::cos(lat2) * std::sin(dlon / 2) * std::sin(dlon / 2);
    r64_t c = 2.0 * atan2(std::sqrt(a), std::sqrt(1.0 - a));

    return GR_EARTH_RADIUS * c;
}



/**
 *  @brief Calculate the distance between two points using the Spherical Law of Cosines.
 *
 *  @param[in] lat1 Lattitude of point 1 in degrees.
 *  @param[in] lon1 Longitude of point 1 in degrees.
 *  @param[in] lat2 Lattitude of point 2 in degrees.
 *  @param[in] lon2 Longitude of point 2 in degrees.

 *  @return Distance of point 1 and point 2 in meters.
 */
r64_t GrGeoProj::sphericalLawOfCosinesDistance(r64_t lat1, r64_t lon1, r64_t lat2, r64_t lon2) noexcept {
    
    lat1 = Gr::degtorad(lat1);
    lon1 = Gr::degtorad(lon1);
    lat2 = Gr::degtorad(lat2);
    lon2 = Gr::degtorad(lon2);

    r64_t deltaLon = lon2 - lon1;
    r64_t distance = std::acos(std::sin(lat1) * std::sin(lat2) + std::cos(lat1) * std::cos(lat2) * std::cos(deltaLon)) * GR_EARTH_RADIUS;

    return distance;
}
