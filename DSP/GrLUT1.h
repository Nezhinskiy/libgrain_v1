//
//  GrLUT1.h
//  GrLib
//
//  Created by Roald Christesen on 07.11.13.
//

#ifndef __GrLUT1_h__
#define __GrLUT1_h__

#include "Gr.h"
#include "GrWeightedSamples.h"
#include "GrBezier.h"



class GrLUT1 {

public:

	enum {
		MIN_RESOLUTION = 64,
		MAX_RESOLUTION = INT32_MAX,
		DEFAULT_RESOLUTION = 512,

		MAX_BEZIER_RESOLUTION = 512,
		DEFAULT_BEZIER_RESOLUTION = 64
	};

	
	enum {
		ERR_EXTERNAL_MEMORY_CAN_NOT_GROW = Gr::ERR_SPECIFIC
	};

	
private:
	i32_t mResolution = 0;
	i32_t mLastIndex = 0;
	i32_t mMaxResolution = 0;
	r32_t *mSamples = nullptr;
	bool mUseExternMem = false;
	
	
public:
	GrLUT1(i32_t resolution) noexcept;
	GrLUT1(i32_t resolution, i32_t maxResolution) noexcept;
	GrLUT1(i32_t resolution, r32_t *mem) noexcept;
	~GrLUT1() noexcept;
	
	static i32_t getMemLength(i32_t resolution) noexcept { return resolution; }

	void _init(i32_t resolution, i32_t maxResolution, r32_t *mem) noexcept;
	
	i32_t getResolution() const noexcept { return mResolution; }
	r32_t *getSamplesPtr() const noexcept { return mSamples; }
	r32_t *getSamplesPtrAt(i32_t index) const noexcept;


	
	void clear() noexcept;
	void clear(r32_t value) noexcept;
	void scale(r32_t scale) noexcept;
	void gamma(r32_t e) noexcept;

	void add(const GrLUT1 *lut) noexcept;
	void mul(const GrLUT1 *lut) noexcept;
	
	void hanningWindow() noexcept;
	void window(Gr::SignalWindowType windowType, r32_t alpha, r32_t beta, bool unityGain) noexcept;

	void normalize() noexcept;
	void alignZero() noexcept;
	void limit(r32_t min, r32_t max) noexcept;
	void flip() noexcept;
	
	void setValueAtIndex(r32_t value, i32_t index) noexcept;
	void setValues(r32_t value, i32_t startIndex, i32_t endIndex) noexcept;
	gr_err_t setValuesIndexMode(r32_t value, i32_t indexLeft, i32_t indexRight) noexcept;
	gr_err_t setValuesRangeMode(r32_t value, r32_t tLeft, r32_t tRight) noexcept;

	void buildEaseValues(r32_t easeIn, r32_t easeOut) noexcept;
	
	void setBezierValues(GrBezier::SegmentMode mode, r32_t valueLeft, r32_t valueRight, r32_t tLeft, r32_t tRight, i32_t bezierResolution, r32_t smooth) noexcept;
	void setValuesByBezier(const GrBezier *bezier, i32_t bezierResolution) noexcept;
	bool setByWeightedSamples(const GrWeightedSamples *weightedSamples) noexcept;
	
	bool setByGaussKernel(r64_t sigmaSqr) noexcept;
	
	gr_err_t interpolateGaps(r32_t *min = nullptr, r32_t *max = nullptr) noexcept;
	
	void vibrato(i32_t sampleRate, i32_t n, i32_t offset, r32_t amount, r32_t freq, r32_t delay, r32_t attack, r32_t duration, r32_t release) noexcept;

	
	gr_err_t setResolution(i32_t resolution) noexcept;

	i32_t countAbove(r32_t value) const noexcept;

	
	r32_t lookUp(r32_t t) const noexcept;
	r32_t getFirstValue() const noexcept;
	r32_t getLastValue() const noexcept;
	r32_t getValueAtIndex(i32_t index) const noexcept;
	r32_t getValueAtRealIndex(r32_t realIndex) const noexcept;
	
//	bool glTexture(GLuint textureName) const noexcept;	TODO::Metal
};



class GrLUT1Stepper {
	
private:
	GrLUT1 *mLUT = nullptr;
	r32_t mPos = 0.0f;
	r32_t mStep = 1.0f;
	r32_t mDuration = 10.0f;
	r32_t mMin = 0.0f;
	r32_t mMax = 1.0f;
	bool mRunning = true;
	
public:
	GrLUT1Stepper(GrLUT1 *lut, r32_t duration, r32_t step = 1) noexcept;
	
	void start() noexcept;
	bool next(r32_t *outValue) noexcept;
	bool next(r32_t step, r32_t *outValue) noexcept;

	void setLUT(GrLUT1 *lut);
	void setDuration(r32_t duration) noexcept;
	void setDurationAndStep(r32_t duration, r32_t step) noexcept;
	void setRange(r32_t min, r32_t max) noexcept;
};



#endif  /* __GrLUT1_h__ */
