//
//  GrMatrix3.mm
//  GrLib
//
//  Created by Roald Christesen on 23.11.15.
//  Copyright (c) 2015 Roald Christesen. All rights reserved.
//

#include "GrMatrix3.h"
#include "Gr.h"
#include "GrVec2.h"
#include "GrRGB.h"
#include "GrCIEXYZ.h"
#include "GrCSVString.h"
#include "GrLog.h"



GrMatrix3::GrMatrix3(real64_t v00, real64_t v01, real64_t v02, real64_t v10, real64_t v11, real64_t v12, real64_t v20, real64_t v21, real64_t v22) noexcept {

	real64_t *m = getMutablePtr();

	m[0] = v00; m[1] = v01; m[2] = v02;
	m[3] = v10; m[4] = v11; m[5] = v12;
	m[6] = v20; m[7] = v21; m[8] = v22;
}



GrMatrix3::GrMatrix3(const real64_t *values) noexcept {
	
	set(values);
}



GrMatrix3::GrMatrix3(const char *csv) noexcept {
	
	set(csv);
}



void GrMatrix3::writeLog(const char *name, int16_t indent, FILE *stream) const noexcept {
	
	GrLog log(stream, indent);
	
	log.startLabelRight(name, "GrMatrix3");

	const real64_t *ptr = getPtr();
	log.real64(nullptr, ptr, 3);
	log.real64(nullptr, &ptr[3], 3);
	log.real64(nullptr, &ptr[6], 3);
}




void GrMatrix3::set(real64_t v00, real64_t v01, real64_t v02, real64_t v10, real64_t v11, real64_t v12, real64_t v20, real64_t v21, real64_t v22) noexcept {
	
	real64_t *m = getMutablePtr();

	m[0] = v00; m[1] = v01; m[2] = v02;
	m[3] = v10; m[4] = v11; m[5] = v12;
	m[6] = v20; m[7] = v21; m[8] = v22;
}



void GrMatrix3::set(const real64_t *values, bool rowOrder) noexcept {
	
	if (values) {
		real64_t *m = getMutablePtr();

		if (rowOrder) {
			m[0] = values[0]; m[1] = values[1]; m[2] = values[2];
			m[3] = values[3]; m[4] = values[4]; m[5] = values[5];
			m[6] = values[6]; m[7] = values[7]; m[8] = values[8];
		}
		else {
			m[0] = values[0]; m[3] = values[1]; m[6] = values[2];
			m[1] = values[3]; m[4] = values[4]; m[7] = values[5];
			m[2] = values[6]; m[5] = values[7]; m[8] = values[8];
		}
	}
}



void GrMatrix3::set(const char *csv) noexcept {
	
	if (csv) {
		GrCSVString csvString(csv);
		csvString.nextReal64(9, (real64_t *)getPtr());
	}
	else
		identity();
}



void GrMatrix3::clear() noexcept {

	real64_t *m = getMutablePtr();

	m[0] = 0.0; m[1] = 0.0; m[2] = 0.0;
	m[3] = 0.0; m[4] = 0.0; m[5] = 0.0;
	m[6] = 0.0; m[7] = 0.0; m[8] = 0.0;
}



void GrMatrix3::identity() noexcept {
	
	real64_t *m = getMutablePtr();

	m[0] = 1.0; m[1] = 0.0; m[2] = 0.0;
	m[3] = 0.0; m[4] = 1.0; m[5] = 0.0;
	m[6] = 0.0; m[7] = 0.0; m[8] = 1.0;
}



void GrMatrix3::transpose() noexcept {

	real64_t *m = getMutablePtr();
	real64_t temp;
	
	temp = m[1]; m[1] = m[3]; m[3] = temp;
	temp = m[2]; m[2] = m[6]; m[6] = temp;
	temp = m[5]; m[5] = m[7]; m[7] = temp;
}



real64_t GrMatrix3::determinant() const noexcept {

	const real64_t *m = getPtr();
	return
		m[0] * (m[4] * m[8] - m[5] * m[7]) -
		m[1] * (m[3] * m[8] - m[5] * m[6]) +
		m[2] * (m[3] * m[7] - m[4] * m[6]);
}



bool GrMatrix3::invert(GrMatrix3 &outMatrix) const noexcept {
	
	const real64_t *m = getPtr();
	real64_t *d = outMatrix.getMutablePtr();
	real64_t temp[9];
	
	temp[0] = m[4] * m[8] - m[5] * m[7];
	temp[1] = m[2] * m[7] - m[1] * m[8];
	temp[2] = m[1] * m[5] - m[2] * m[4];
	temp[3] = m[5] * m[6] - m[3] * m[8];
	temp[4] = m[0] * m[8] - m[2] * m[6];
	temp[5] = m[2] * m[3] - m[0] * m[5];
	temp[6] = m[3] * m[7] - m[4] * m[6];
	temp[7] = m[1] * m[6] - m[0] * m[7];
	temp[8] = m[0] * m[4] - m[1] * m[3];
	
	
	// Check determinant if it is 0
	
	real64_t det = m[0] * temp[0] + m[1] * temp[3] + m[2] * temp[6];
	if (fabs(det) < FLT_EPSILON) {
		outMatrix.identity();
		return false;
	}
	
	
	// Divide by the determinant
	
	real64_t invDet = 1.0 / det;
	d[0] = invDet * temp[0];
	d[1] = invDet * temp[1];
	d[2] = invDet * temp[2];
	d[3] = invDet * temp[3];
	d[4] = invDet * temp[4];
	d[5] = invDet * temp[5];
	d[6] = invDet * temp[6];
	d[7] = invDet * temp[7];
	d[8] = invDet * temp[8];
	
	return true;
}



void GrMatrix3::mul(const GrMatrix3 &matrix, GrMatrix3 &outMatrix) const noexcept {
	
	const real64_t *a = getPtr();
	const real64_t *b = matrix.getPtr();
	real64_t temp[9];

	temp[0] = a[0] * b[0] + a[1] * b[3] + a[2] * b[6];
	temp[1] = a[0] * b[1] + a[1] * b[4] + a[2] * b[7];
	temp[2] = a[0] * b[2] + a[1] * b[5] + a[2] * b[8];
	temp[3] = a[3] * b[0] + a[4] * b[3] + a[5] * b[6];
	temp[4] = a[3] * b[1] + a[4] * b[4] + a[5] * b[7];
	temp[5] = a[3] * b[2] + a[4] * b[5] + a[5] * b[8];
	temp[6] = a[6] * b[0] + a[7] * b[3] + a[8] * b[6];
	temp[7] = a[6] * b[1] + a[7] * b[4] + a[8] * b[7];
	temp[8] = a[6] * b[2] + a[7] * b[5] + a[8] * b[8];
	
	memcpy(outMatrix.getMutablePtr(), temp, 9 * sizeof(real64_t));
}



void GrMatrix3::transformTriple(const real32_t *values, real32_t *outValues) const noexcept {
	
	if (values && outValues) {
		
		const real64_t *m = getPtr();
		
		real64_t v1 = m[0] * values[0] + m[1] * values[1] + m[2] * values[2];
		real64_t v2 = m[3] * values[0] + m[4] * values[1] + m[5] * values[2];
		real64_t v3 = m[6] * values[0] + m[7] * values[1] + m[8] * values[2];
		
		outValues[0] = v1;
		outValues[1] = v2;
		outValues[2] = v3;
	}
}



void GrMatrix3::transformTriple(const real64_t *values, real64_t *outValues) const noexcept {
	
	if (values && outValues) {

		const real64_t *m = getPtr();

		real64_t v1 = m[0] * values[0] + m[1] * values[1] + m[2] * values[2];
		real64_t v2 = m[3] * values[0] + m[4] * values[1] + m[5] * values[2];
		real64_t v3 = m[6] * values[0] + m[7] * values[1] + m[8] * values[2];

		outValues[0] = v1;
		outValues[1] = v2;
		outValues[2] = v3;
	}
}



void GrMatrix3::colorSaturation(real64_t saturation) noexcept {
	
	ivValues[0][0] = 0.299 + 0.701 * saturation;
	ivValues[0][1] = 0.587 * (1.0 - saturation);
	ivValues[0][2] = 0.114 * (1.0 - saturation);
	ivValues[1][0] = 0.299 * (1.0 - saturation);
	ivValues[1][1] = 0.587 + 0.413 * saturation;
	ivValues[1][2] = 0.114 * (1.0 - saturation);
	ivValues[2][0] = 0.299 * (1.0 - saturation);
	ivValues[2][1] = 0.587 * (1.0 - saturation);
	ivValues[2][2] = 0.114 + 0.886 * saturation;
}



bool GrMatrix3::whiteBalance(const GrRGB &color) noexcept {
	
	clear();
	
	real64_t average = (color.ivComp[0] + color.ivComp[1] + color.ivComp[2]) / 3.0;
	if (average < 0.001f)
		return false;
	
	ivValues[0][0] = 1.0 / (color.ivComp[0] / average);
	ivValues[1][1] = 1.0 / (color.ivComp[1] / average);
	ivValues[2][2] = 1.0 / (color.ivComp[2] / average);
	
	return true;
}



bool GrMatrix3::buildCIEXYZColorMatrix(GrColorSpace colorSpace, GrColorCalibrationReference calibrationReference, const GrRGB &r, const GrRGB &g, const GrRGB &b, const GrRGB &w) noexcept {

	GrVec2 rv = r.getCIExy(colorSpace, calibrationReference);
	GrVec2 gv = g.getCIExy(colorSpace, calibrationReference);
	GrVec2 bv = b.getCIExy(colorSpace, calibrationReference);
	GrVec2 wv = w.getCIExy(colorSpace, calibrationReference);
	
	return buildCIEXYZColorMatrix(rv, gv, bv, wv);
}



bool GrMatrix3::buildCIEXYZColorMatrix(const GrVec2 &rv, const GrVec2 &gv, const GrVec2 &bv, const GrVec2 &wv) noexcept {
	
	GrCIEXYZ xyz;

	real64_t xr = rv.ivX / rv.ivY;
	real64_t yr = 1.0;
	real64_t zr = (1.0 - rv.ivX - rv.ivY) / rv.ivY;

	real64_t xg = gv.ivX / gv.ivY;
	real64_t yg = 1.0;
	real64_t zg = (1.0 - gv.ivX - gv.ivY) / gv.ivY;

	real64_t xb = bv.ivX / bv.ivY;
	real64_t yb = 1.0;
	real64_t zb = (1.0 - bv.ivX - bv.ivY) / bv.ivY;

	real64_t xw = wv.ivX / wv.ivY;
	real64_t yw = 1.0;
	real64_t zw = (1.0 - wv.ivX - wv.ivY) / wv.ivY;

	GrMatrix3 rgb(xr, xg, xb, yr, yg, yb, zr, zg, zb);
	GrMatrix3 rgbInv;
	rgb.invert(rgbInv);

	real64_t ar = rgbInv.ivValues[0][0] * xw + rgbInv.ivValues[0][1] * yw + rgbInv.ivValues[0][2] * zw;
	real64_t ag = rgbInv.ivValues[1][0] * xw + rgbInv.ivValues[1][1] * yw + rgbInv.ivValues[1][2] * zw;
	real64_t ab = rgbInv.ivValues[2][0] * xw + rgbInv.ivValues[2][1] * yw + rgbInv.ivValues[2][2] * zw;
	
	ivValues[0][0] = xr * ar;
	ivValues[0][1] = xg * ag;
	ivValues[0][2] = xb * ab;
	ivValues[1][0] = yr * ar;
	ivValues[1][1] = yg * ag;
	ivValues[1][2] = yb * ab;
	ivValues[2][0] = zr * ar;
	ivValues[2][1] = zg * ag;
	ivValues[2][2] = zb * ab;
	
	return true;
}



void GrMatrix3::multiplyWithColor(const GrRGB &color) noexcept{

	ivValues[0][0] *= color.ivComp[0];
	ivValues[0][1] *= color.ivComp[0];
	ivValues[0][2] *= color.ivComp[0];
	
	ivValues[1][0] *= color.ivComp[1];
	ivValues[1][1] *= color.ivComp[1];
	ivValues[1][2] *= color.ivComp[1];
	
	ivValues[2][0] *= color.ivComp[2];
	ivValues[2][1] *= color.ivComp[2];
	ivValues[2][2] *= color.ivComp[2];
}



bool GrMatrix3::divideByColor(const GrRGB &color) noexcept {
	
	if (fabs(color.ivComp[0]) < 0.0001 || fabs(color.ivComp[1]) < 0.0001 || fabs(color.ivComp[2]) < 0.0001)
		return false;
	
	ivValues[0][0] /= color.ivComp[0];
	ivValues[0][1] /= color.ivComp[0];
	ivValues[0][2] /= color.ivComp[0];
	
	ivValues[1][0] /= color.ivComp[1];
	ivValues[1][1] /= color.ivComp[1];
	ivValues[1][2] /= color.ivComp[1];
	
	ivValues[2][0] /= color.ivComp[2];
	ivValues[2][1] /= color.ivComp[2];
	ivValues[2][2] /= color.ivComp[2];
	
	return true;
}


