//
//  GrLUT2.cpp
//	GrLib
//
//  Created by Roald Christesen on 18.08.17.
//

#include "GrLUT2.h"
#include "Gr.h"
#include "GrSHA256.h"
#include "GrFile.h"



GrLUT2::GrLUT2() noexcept {

	_init(GrLUT2::DEFAULT_RESOLUTION, 1);
}



GrLUT2::GrLUT2(i32_t resolution, i32_t mComponentCount) noexcept {
	
	_init(resolution, mComponentCount);
}



GrLUT2::GrLUT2(GrLUT2 *lut) noexcept {
	
	set(lut);
}



GrLUT2::~GrLUT2() noexcept {
	
	free(mData);
}



void GrLUT2::_init(i32_t resolution, i32_t componentCount) noexcept {
	
	mResolution = resolution;
	mComponentCount = GR_MAX(componentCount, 1);
	mData = nullptr;

	_allocateData();
	reset();
}



void GrLUT2::_allocateData() noexcept {

	free(mData);
	mData = nullptr;

	mCellCount = mResolution * mResolution;
	mLastCellIndex = mCellCount - 1;
	
	if (mCellCount > 0)
		mData = (r32_t *)malloc(getDataSize());
}



void GrLUT2::reset() noexcept {

	if (isUsable()) {
	
		r32_t *d = mData;

		if (mComponentCount == 2) {
			for (i32_t yi = 0; yi < mResolution; yi++) {
				for (i32_t xi = 0; xi < mResolution; xi++) {
					*d++ = (r32_t)xi / (mResolution - 1);
					*d++ = (r32_t)yi / (mResolution - 1);
				}
			}
		}
		else {
			i32_t n = mCellCount * mComponentCount;
			for (i32_t i = 0; i < n; i++) {
				*d++ = 0.0f;
			}
		}
	}
}



void GrLUT2::set(GrLUT2 *lut) noexcept {

	if (lut) {
	
		mResolution = lut->mResolution;
		mComponentCount = lut->mComponentCount;
		_allocateData();
		
		if (mData) {
			if (lut->mData)
				memcpy(mData, lut->mData, getDataSize());
			else
				reset();
		}
	}
}



void GrLUT2::getComponentIndices(i32_t index, i32_t *outX, i32_t *outY) const noexcept {

	i32_t v = Gr::clampInt32(index, 0, mLastCellIndex);
	i32_t yi = (i32_t)(v / mCellCount);
	v -= (yi * mResolution);
	i32_t xi = (i32_t)(v / mResolution);

	if (outX)
		*outX = xi;
	if (outY)
		*outY = yi;
}



void GrLUT2::set(i32_t x, i32_t y, r32_t *data) noexcept {
	
	if (data &&
		mData && mComponentCount > 0 &&
		x >= 0 && x < mResolution &&
		y >= 0 && y < mResolution) {
		
		r32_t *d = &mData[(y * mResolution + x) * mComponentCount];
		for (i32_t i = 0; i < mComponentCount; i++) {
			*d++ = data[i];
		}
	}
}



void GrLUT2::lookUp(const GrVec2f &pos, r32_t *outData) const noexcept {


	if (outData) {

		// Clamping input signal
	
		r32_t x = pos.mX;
		r32_t y = pos.mY;
		GR_CLAMP(x, 0.0f, 1.0f);
		GR_CLAMP(y, 0.0f, 1.0f);
	

		// Compute weights
	
		i32_t maxIndex = mResolution - 1;
	
		r32_t xp = x * maxIndex;
		i32_t xIndex = (i32_t)xp;
		i32_t xIndexNext = xIndex < maxIndex ? xIndex + 1 : xIndex;
		r32_t xw2 = xp - xIndex;
		r32_t xw1 = 1.0f - xw2;
	
		r32_t yp = y * maxIndex;
		i32_t yIndex = (i32_t)yp;
		i32_t yIndexNext = yIndex < maxIndex ? yIndex + 1 : yIndex;
		r32_t yw2 = yp - yIndex;
		r32_t yw1 = 1.0f - yw2;
	
	
		// Pointers to cells
	
		i32_t yi1 = yIndex * mResolution;
		i32_t yi2 = yIndexNext * mResolution;

		r32_t *v11 = &mData[(xIndex + yi1) * mComponentCount];
		r32_t *v12 = &mData[(xIndexNext + yi1) * mComponentCount];
		r32_t *v21 = &mData[(xIndex + yi2) * mComponentCount];
		r32_t *v22 = &mData[(xIndexNext + yi2) * mComponentCount];
	

		// Linear interpolation

		for (i32_t i = 0; i < mComponentCount; i++)
			outData[i] = (v11[i] * xw1 + v12[i] * xw2) * yw1 + (v21[i] * xw1 + v22[i] * xw2) * yw2;
	}
}

