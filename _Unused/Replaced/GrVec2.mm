//
//  GrVec2.mm
//  Gr
//
//  Created by Roald Christesen on 21.03.14.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//


#include "Gr.h"
#include "GrVec2.h"
#include "GrHSV.h"
#include "GrLine.h"
#include "GrRect.h"
#include "GrQuadrilateral.h"
#include "GrLog.h"
#include "GrCSVString.h"




/*
 *	GrVec2
 *
 ********************************************************************************/



void GrVec2::writeLog(const char *name, int16_t indent, FILE *stream) const noexcept {
	
	GrLog log(stream, indent);
	log.real64(name ? name : "GrVec2", ivX, ivY);
}



NSPoint GrVec2::getNSPoint(const GrQuadrilateral &quadrilateral) const noexcept {

	GrVec2 p;
	quadrilateral.project(*this, p);
	return p.getNSPoint();
}



GrVec2 GrVec2::getNormalized() const noexcept {
	
	GrVec2 result = *this;
	result.normalize();
	return result;
}



real64_t GrVec2::getDistance(const GrVec2 &v) const noexcept {
	
	real64_t dx = v.ivX - ivX;
	real64_t dy = v.ivY - ivY;
	return sqrt(dx * dx + dy * dy);
}



real64_t GrVec2::getDot(const GrVec2 &v) const noexcept {
	
	return ivX * v.ivX + ivY * v.ivY;
}



real64_t GrVec2::getAngle(const GrVec2 &v)  const noexcept {
	
	GrVec2 va = getNormalized();
	GrVec2 vb = v.getNormalized();

	return acos(va.getDot(vb)) * 180.0 / M_PI;
}



real64_t GrVec2::getAngle(const GrVec2 &a, const GrVec2 &b) const noexcept {
	
	GrVec2 va = a - *this;
	GrVec2 vb = b - *this;
	
	va.normalize();
	vb.normalize();

	return acos(va.getDot(vb)) * 180.0 / M_PI;
}



real64_t GrVec2::getSign(const GrVec2 &a, const GrVec2 &b) const noexcept {
	
	return (ivX - b.ivX) * (a.ivY - b.ivY) - (a.ivX - b.ivX) * (ivY - b.ivY);
}



void GrVec2::set(const char *csv) noexcept {
	
	if (csv) {
		GrCSVString csvString(csv);
		csvString.nextVec2(*this);
	}
	else
		zero();
}



void GrVec2::set(const GrVec2 &a, const GrVec2 &b, real64_t t) noexcept {
	
	ivX = a.ivX + t * (b.ivX - a.ivX);
	ivY = a.ivY + t * (b.ivY - a.ivY);
}



void GrVec2::set(const GrLine &line, real64_t t) noexcept {
	
	GrVec2 v(line.ivP2.ivX - line.ivP1.ivX, line.ivP2.ivY - line.ivP1.ivY);
	ivX = line.ivP1.ivX + t * v.ivX;
	ivY = line.ivP1.ivY + t * v.ivY;
}



real64_t GrVec2::normalize() noexcept {
	
	real64_t l = getLength();

    if (l != 0.0) {
		ivX /= l;
		ivY /= l;
	}
	
	return l;
}



void GrVec2::scaleCentered(const GrVec2 &center, real64_t s) noexcept {
	
	*this = center + (*this - center) * s;
}



void GrVec2::setLength(real64_t length) noexcept {
	
	real64_t l = getLength();
	
	if (l != 0.0) {
		ivX = ivX / l * length;
		ivY = ivY / l * length;
	}
}



void GrVec2::rotateRad(real64_t rad) noexcept {
	
	real64_t c = cos(rad);
	real64_t s = sin(rad);
	real64_t x = ivX * c - ivY * s;
	real64_t y = ivX * s + ivY * c;
	ivX = x;
	ivY = y;
}



void GrVec2::rotate(real64_t angle) noexcept {

	rotateRad(angle * GR_DEG2RAD);
}



void GrVec2::rotate(real64_t angle, const GrVec2 &pivot) noexcept {

	ivX -= pivot.ivX;
	ivY -= pivot.ivY;
	rotate(angle);
	ivX += pivot.ivX;
	ivY += pivot.ivY;
}



void GrVec2::clampLength(real64_t min, real64_t max) noexcept {
	
	real64_t length = getLength();
	if (length < min)
		setLength(min);
	if (length > max)
		setLength(max);
}



void GrVec2::clampToRect(const GrRect &rect) noexcept {

	Gr::clampReal64(ivX, rect.ivX, rect.getX2());
	Gr::clampReal64(ivY, rect.ivY, rect.getY2());
}



void GrVec2::clampToRect(real64_t width, real64_t height) noexcept {
	
	Gr::clampReal64(ivX, 0.0, width);
	Gr::clampReal64(ivY, 0.0, height);
}



void GrVec2::lerp(GrVec2 &v, real64_t f) noexcept {

	if (f >= 1.0) {
		*this = v;
	}
	else if (f > 0.0) {
		real64_t fInv = 1.0 - f;
		ivX = ivX * fInv + v.ivX * f;
		ivY = ivY * fInv + v.ivY * f;
	}
}



bool GrVec2::hitTriangle(const GrVec2 &p1, const GrVec2 &p2, const GrVec2 &p3) const noexcept {
	
	bool s1 = getSign(p1, p2) < 0.0;
	bool s2 = getSign(p2, p3) < 0.0;
	if (s1 != s2)
		return false;
	bool s3 = getSign(p3, p1) < 0.0;
	return (s2 == s3);
}



bool GrVec2::hit(const GrRect &rect) const noexcept {
	
	return (ivX >= rect.ivX && ivX < rect.ivX + rect.ivWidth &&
			ivY >= rect.ivY && ivY < rect.ivY + rect.ivHeight);
}



bool GrVec2::hit(NSRect nsRect) const noexcept {
	
	return (ivX >= nsRect.origin.x && ivX < nsRect.origin.x + nsRect.size.width &&
			ivY >= nsRect.origin.y && ivY < nsRect.origin.y + nsRect.size.height);
}



void GrVec2::setBySpatialPos(const GrVec2 &spatialPos) noexcept {
	
	set(0.0, Gr::clampedReal64(spatialPos.ivY));
	rotate(-spatialPos.ivX);
}



GrVec2 GrVec2::getSpatialPos() const noexcept {

	real64_t distance = getLength();
	if (distance > 1.0)
		distance = 1.0;
	real64_t angle = distance > DBL_MIN ? (atan2(-ivX, -ivY) / M_PI) * 180.0 + 180.0 : 0.0;
	return GrVec2(angle, distance);
}



GrRGB GrVec2::getAudioPositionColor(real32_t value) const noexcept {
	
	real64_t h = Gr::limitAngle360(ivX + 45.0) / 360.0;
	real64_t s = Gr::clampedReal64(ivY);
	GrHSV hsv(h, pow(s, 1.6f), value);

	return GrRGB(hsv);
}



void GrVec2::getAudioPositionColor(real32_t *outRGB, real32_t value) const noexcept {
	
	if (outRGB) {
		real32_t hsv[3];
		hsv[0] = Gr::limitAngle360(ivX + 45.0) / 360.0;
		hsv[1] = pow(Gr::clampedReal64(ivY), 1.6);
		hsv[2] = value;
		GrColor::hsv_to_rgb(hsv, outRGB);
	}
}

