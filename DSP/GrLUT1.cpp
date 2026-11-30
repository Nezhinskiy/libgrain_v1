//
//  GrLUT1.cpp
//  GrLib
//
//  Created by Roald Christesen on 07.11.13.
//

#include "GrLUT1.h"

#include "GrBezier.h"
#include "Gr.h"



/*
 *	GrLUT1
 *
 ********************************************************************************/



GrLUT1::GrLUT1(i32_t resolution) noexcept {
	
	_init(resolution, resolution, nullptr);
}



GrLUT1::GrLUT1(i32_t resolution, i32_t maxResolution) noexcept {
	
	_init(resolution, maxResolution, nullptr);
}



GrLUT1::GrLUT1(i32_t resolution, r32_t *mem) noexcept {
	
	_init(resolution, resolution, mem);
}



GrLUT1::~GrLUT1() noexcept {

	if (!mUseExternMem)
		free(mSamples);
}



void GrLUT1::_init(i32_t resolution, i32_t maxResolution, r32_t *mem) noexcept {

	GR_CLAMP(resolution, MIN_RESOLUTION, MAX_RESOLUTION);
	GR_CLAMP(maxResolution, MIN_RESOLUTION, MAX_RESOLUTION);

	if (maxResolution < resolution)
		maxResolution = (resolution / DEFAULT_RESOLUTION + 1) * DEFAULT_RESOLUTION;
	
	mResolution = resolution;
	mMaxResolution = maxResolution;
	mLastIndex = resolution - 1;
	
	if (mem) {
		mSamples = mem;
		mUseExternMem = true;
	}
	else {
		mSamples = (r32_t *)malloc(maxResolution * sizeof(r32_t));
	}

	clear();
}



r32_t *GrLUT1::getSamplesPtrAt(i32_t index) const noexcept {
	
	return !mSamples || index < 0 || index >= mResolution ? nullptr : &mSamples[index];
}



void GrLUT1::clear() noexcept {

	clear(0);
}



void GrLUT1::clear(r32_t value) noexcept {
	
	Gr::setReal32(mSamples, mResolution, 1, value);
}



void GrLUT1::limit(r32_t min, r32_t max) noexcept {

    Gr::clampData(mSamples, mResolution, min, max);
}



void GrLUT1::scale(r32_t scale) noexcept {
	
	Gr::scaleReal32(mSamples, mResolution, scale);
}



void GrLUT1::gamma(r32_t e) noexcept {
	
	if (mSamples) {
		for (i32_t i = 0; i < mResolution; i++)
			mSamples[i] = powf(mSamples[i], e);
	}
}



void GrLUT1::add(const GrLUT1 *lut) noexcept {
	
	if (mSamples) {
		for (i32_t i = 0; i < mResolution; i++)
			mSamples[i] += lut->lookUp((r32_t)i / mLastIndex);
	}
}



void GrLUT1::mul(const GrLUT1 *lut) noexcept {
	
	if (mSamples) {
		for (i32_t i = 0; i < mResolution; i++)
			mSamples[i] *= lut->lookUp((r32_t)i / mLastIndex);
	}
}



void GrLUT1::hanningWindow() noexcept {
	
	Gr::hanningWindow(mResolution, mSamples);
}



void GrLUT1::window(Gr::SignalWindowType windowType, r32_t alpha, r32_t beta, bool unityGain) noexcept {
	
	Gr::window(mResolution, windowType, alpha, beta, unityGain, mSamples);
}



void GrLUT1::normalize() noexcept {

	if (mSamples) {
		r32_t max = Gr::maxOfReal32(mSamples, mResolution);
		if (max > 0)
			scale(1.0f / max);
	}
}


void GrLUT1::alignZero() noexcept {

	if (mSamples) {
		r32_t min = Gr::minOfReal32(mSamples, mResolution);
		for (i32_t i = 0; i < mResolution; i++)
			mSamples[i] -= min;
	}
}



void GrLUT1::flip() noexcept {
	
	Gr::flipHorizontal(mSamples, mResolution);
}



void GrLUT1::setValueAtIndex(r32_t value, i32_t index) noexcept {
	
	if (mSamples && index >= 0 && index < mResolution)
		mSamples[index] = value;
}



void GrLUT1::setValues(r32_t value, i32_t startIndex, i32_t endIndex) noexcept {

	GR_CLAMP(startIndex, 0, mLastIndex);
	GR_CLAMP(endIndex, startIndex, mLastIndex);

	for (i32_t i = startIndex; i <= endIndex; i++)
		mSamples[i] = value;
}



gr_err_t GrLUT1::setValuesIndexMode(r32_t value, i32_t indexLeft, i32_t indexRight) noexcept {

	if (!mSamples)
		return Gr::ERR_NO_DATA;
	
	if (indexLeft < 0)
		indexLeft = 0;
	if (indexRight > mLastIndex)
		indexRight = mLastIndex;

	if (indexLeft >= indexRight)
		return Gr::SUCCESS;

	for (i32_t i = indexLeft; i <= indexRight; i++)
		mSamples[i] = value;

	return Gr::SUCCESS;
}



gr_err_t GrLUT1::setValuesRangeMode(r32_t value, r32_t tLeft, r32_t tRight) noexcept {
	return setValuesIndexMode(value, (i32_t)(tLeft * mLastIndex), (i32_t)(tRight * mLastIndex));
}



void GrLUT1::buildEaseValues(r32_t easeIn, r32_t easeOut) noexcept {

	GrBezier bezier;

	bezier.mPoints[0].mX = 0;
	bezier.mPoints[0].mY = 0;
	bezier.mPoints[1].mX = easeIn > 0 ? GR_MIN(easeIn, 1) : 0;
	bezier.mPoints[1].mY = 0;
	bezier.mPoints[2].mX = easeOut > 0 ? 1 - GR_MIN(easeOut, 1) : 1;
	bezier.mPoints[2].mY = 1;
	bezier.mPoints[3].mX = 1;
	bezier.mPoints[3].mY = 1;

	setValuesByBezier(&bezier, 256);
}



void GrLUT1::setBezierValues(GrBezier::SegmentMode mode, r32_t valueLeft, r32_t valueRight, r32_t tLeft, r32_t tRight, i32_t bezierResolution, r32_t smooth) noexcept {

	GrBezier bezier;
	bezier.setHorizontalSegment(mode, tLeft, valueLeft, tRight, valueRight, smooth);
	setValuesByBezier(&bezier, bezierResolution <= 0 ? DEFAULT_BEZIER_RESOLUTION : bezierResolution);
}



void GrLUT1::setValuesByBezier(const GrBezier *bezier, i32_t bezierResolution) noexcept {

	if (!mSamples)
		return;

	bezierResolution = GR_MIN(bezierResolution, MAX_BEZIER_RESOLUTION);
	
	// Compute bezier samples

	GrVec2d bezierSamples[MAX_BEZIER_RESOLUTION + 1];
	bezier->buildVec2LUT(bezierSamples, bezierResolution);
	
	for (i32_t i = 0; i < mResolution; i++) {
		r32_t x = (r32_t)i / mLastIndex;

		for (i32_t j = 0; j < bezierResolution; j++) {
			if (x >= bezierSamples[j].mX && x <= bezierSamples[j + 1].mX) {
				r32_t length = bezierSamples[j + 1].mX - bezierSamples[j].mX;
				if (length < 0.0001)
					mSamples[i] = bezierSamples[j].mY;
				else {
					r32_t f0 = (x - bezierSamples[j].mX) / length;
					r32_t f1 = 1.0f - f0;
					mSamples[i] = f0 * bezierSamples[j + 1].mY + f1 * bezierSamples[j].mY;
				}
				break;
			}
		}
	}
}



bool GrLUT1::setByWeightedSamples(const GrWeightedSamples *weightedSamples) noexcept {

	if (!mSamples || !weightedSamples)
		return false;

	if (mResolution != weightedSamples->getResolution())
		return false;

	Gr::copy(getSamplesPtr(), weightedSamples->getSamplesPtr(), mResolution);

	return true;
}



bool GrLUT1::setByGaussKernel(r64_t sigmaSqr) noexcept {

	if (!mSamples)
		return false;

	// Todo: radius, is 4.0 the correct value?
	
	r64_t radius = 4.0;
	r64_t x = -radius;
	r64_t xStep = radius * 2 / (mResolution - 1);
	r64_t sum = 0.0;
	
	for (i32_t i = 0; i < mResolution; i++) {
		r64_t v = Gr::gaussKernel(x, sigmaSqr);
		setValueAtIndex((r32_t)v, i);
		sum += v;
		x += xStep;
	}

	if (sum <= 0.0)
		return false;
	
	for (i32_t i = 0; i < mResolution; i++)
		mSamples[i] /= sum;
	
	return mResolution % 2;
}



gr_err_t GrLUT1::interpolateGaps(r32_t *min, r32_t *max) noexcept {

	// TODO: Other interpolation curves, not just linear


	r32_t minValue = FLT_MAX, maxValue = -FLT_MAX;
	

	i32_t gapStartIndex = -1;
	i32_t gapEndIndex = 0;
	for (i32_t i = 0; i <= mLastIndex; i++) {

		r32_t value = getValueAtIndex(i);
		
		if (value == FLT_MAX) {
			if (gapStartIndex < 0)
				gapStartIndex = i;
		}
		else if (gapStartIndex >= 0) {
			gapEndIndex = i - 1;
			
			r64_t startValue = getValueAtIndex(gapStartIndex - 1);
			r64_t endValue = getValueAtIndex(gapEndIndex + 1);
			r64_t valueStep = (endValue - startValue) / (gapEndIndex - gapStartIndex + 2);
			r64_t currValue = startValue + valueStep;

			for (i32_t gi = gapStartIndex; gi <= gapEndIndex; gi++) {
				setValueAtIndex((r32_t)currValue, gi);
				currValue += valueStep;
			}
		
			gapStartIndex = -1;
		}
		else {
			if (value < minValue)
				minValue = value;
			if (value > maxValue)
				maxValue = value;
		}
	}
	

	if (gapStartIndex >= 0) {
		r32_t value = getValueAtIndex(gapStartIndex - 1);
		for (i32_t gi = gapStartIndex; gi <= mLastIndex; gi++)
			setValueAtIndex(value, gi);
	}
	
	
	return Gr::SUCCESS;
}



void GrLUT1::vibrato(i32_t sampleRate, i32_t n, i32_t offset, r32_t amount, r32_t freq, r32_t delay, r32_t attack, r32_t duration, r32_t release) noexcept {

	
	if (amount < FLT_MIN || n < 1 || sampleRate < 1)
		return;

    freq = Gr::clampReal32(freq, 0.0001f, (r32_t)sampleRate / 2);
    delay = Gr::clampReal32(delay, 0, FLT_MAX);
    attack = Gr::clampReal32(attack, 0, FLT_MAX);
    duration = Gr::clampReal32(duration, 0, FLT_MAX);
    release = Gr::clampReal32(release, 0, FLT_MAX);

	GR_CLAMP(n, 0, mResolution);


	i32_t index0 = Gr::clampInt32(delay * sampleRate, 0, INT32_MAX);
	if (index0 >= n)
		return;

	i32_t index1 = Gr::clampInt32((delay + attack) * sampleRate, index0, INT32_MAX);
	i32_t index2 = Gr::clampInt32((delay + attack + duration) * sampleRate, index1, INT32_MAX);
	i32_t index3 = Gr::clampInt32((delay + attack + duration + release) * sampleRate, index2, INT32_MAX);


	r64_t tStep = M_TAU / sampleRate * freq;
	r64_t t = Gr::wrappedReal64((r64_t)(offset + index0) * tStep, 0.0, M_TAU);


	// Attack

	r32_t *d = &mSamples[index0];
	r64_t fStep = 1.0 / (index1 - index0);
	i32_t m = Gr::clampInt32(index1, 0, n);
	for (i32_t i = index0; i < m; i++) {

		r64_t f = fStep * (i - index0);
		r64_t s = std::sin(t) * amount * f;
		*d += s;
		if (*d <= 0.001f)
			*d = 0.001f;

		d++;
		t += tStep;
		if (t >= M_TAU)
			t -= M_TAU;
	}


	// Duration

	if (index1 >= n)
		return;
	
	m = Gr::clampInt32(index2, 0, n);
	for (i32_t i = index1; i < m; i++) {

		r64_t s = std::sin(t) * amount;
		*d += s;
		if (*d <= 0.001f)
			*d = 0.001f;
		
		d++;
		t += tStep;
		if (t >= M_TAU)
			t -= M_TAU;
	}

	
	// Release

	if (index2 >= n)
		return;

	fStep = 1.0 / (index3 - index2);
	m = Gr::clampInt32(index3, 0, n);
	for (i32_t i = index2; i < m; i++) {

		r64_t f = 1.0 - fStep * (i - index2);
		r64_t s = std::sin(t) * amount * f;
		*d += s;
		if (*d <= 0.001f)
			*d = 0.001f;
		
		d++;
		t += tStep;
		if (t >= M_TAU)
			t -= M_TAU;
	}
}



gr_err_t GrLUT1::setResolution(i32_t resolution) noexcept {

	GR_CLAMP(resolution, MIN_RESOLUTION, MAX_RESOLUTION);
	
	if (resolution <= mMaxResolution) {
		mResolution = resolution;
		mLastIndex = resolution - 1;
	}
	else {
		if (mUseExternMem)
			return ERR_EXTERNAL_MEMORY_CAN_NOT_GROW;

		r32_t *newSamples = (r32_t *)realloc(mSamples, resolution * sizeof(r32_t));
		if (!newSamples)
			return Gr::ERR_MEM_CANT_ALLOCATE;

		mSamples = newSamples;
		mResolution = resolution;
		mMaxResolution = resolution;
		mLastIndex = resolution - 1;
	}
	
	return Gr::SUCCESS;
}



i32_t GrLUT1::countAbove(r32_t value) const noexcept {

	if (!mSamples)
		return -1;

	i32_t n = 0;
	for (i32_t i = 0; i < mResolution; i++) {
		if (mSamples[i] > value)
			n++;
	}
	
	return n;
}



r32_t GrLUT1::lookUp(r32_t t) const noexcept {

	if (!mSamples)
		return 0;

	if (t <= 0)
		return mSamples[0];
	if (t >= 1)
		return mSamples[mLastIndex];

	r32_t realIndex = t * mLastIndex;
	i32_t index0 = (i32_t)realIndex;
	i32_t index1 = index0 + 1;
	if (index0 >= mLastIndex)
		return mSamples[mLastIndex];

	r32_t f1 = realIndex - index0;
	r32_t f0 = 1.0f - f1;
	return f0 * mSamples[index0] + f1 * mSamples[index1];
}



r32_t GrLUT1::getValueAtRealIndex(r32_t realIndex) const noexcept {

	if (!mSamples)
		return 0;
	
	if (realIndex < 0)
		return mSamples[0];

	i32_t index0 = (i32_t)realIndex;
	i32_t index1 = index0 + 1;
	if (index0 >= mLastIndex)
		return mSamples[mLastIndex];

	r32_t f1 = realIndex - index0;
	r32_t f0 = 1.0f - f1;
	
	return f0 * mSamples[index0] + f1 * mSamples[index1];
}



r32_t GrLUT1::getFirstValue() const noexcept {
	return getValueAtIndex(0);
}



r32_t GrLUT1::getLastValue() const noexcept {
	return getValueAtIndex(mLastIndex);
}



r32_t GrLUT1::getValueAtIndex(i32_t index) const noexcept {

	if (mSamples) {
		if (index < 0)
			return mSamples[0];
		if (index > mLastIndex)
			return mSamples[mLastIndex];
		return mSamples[index];
	}

	return 0;
}


/* Todo:Metal
bool GrLUT1::glTexture(GLuint textureName) const noexcept {
	
	if (!mSamples)
		return false;

	glGetError();
	glBindTexture(GL_TEXTURE_1D, textureName);
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
	glTexParameteri(GL_TEXTURE_1D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);	// GL_REPEAT
	glTexParameteri(GL_TEXTURE_1D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);		// GL_LINEAR, GL_NEAREST
	glTexParameteri(GL_TEXTURE_1D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

	
	// Resample if necessary, max texture is 8192 on most systems

 i32_t textureWidth = GR_MIN(mResolution, 2048);
 r32_t *textureSamples = mSamples;

	if (textureWidth < mResolution) {

		textureSamples = (r32_t *)malloc((size_t)textureWidth * sizeof(r32_t));
 r32_t t = 0.0f;
 r32_t tStep = 1.0f / (textureWidth - 1);
 r32_t *s = textureSamples;
		for (i32_t i = 0; i < textureWidth; i++) {
			*s++ = lookUp(t);
			t += tStep;
		}
	}


	glTexImage1D(GL_TEXTURE_1D, 0, GL_RED, textureWidth, 0, GL_RED, GL_FLOAT, (const GLvoid *)textureSamples);

	GLenum err = glGetError();
	if (err != 0) {
		printf("glError: %d\n", err);	// TODO: Error handling
	}

	if (textureSamples != mSamples)
		free(textureSamples);
	

	return true;
}
*/


/*
 *	GrLUT1Stepper
 *
 ********************************************************************************/



GrLUT1Stepper::GrLUT1Stepper(GrLUT1 *lut, r32_t duration, r32_t step) noexcept {
	
	mLUT = lut;
	setDurationAndStep(duration, step);
}



void GrLUT1Stepper::start() noexcept {
	
	mPos = 0.0;
	mRunning = true;
}



bool GrLUT1Stepper::next(r32_t *outValue) noexcept {
	
	return next(mStep, outValue);
}



bool GrLUT1Stepper::next(r32_t step, r32_t *outValue) noexcept {
	
	bool result = mPos < mDuration;
	
	if (!mRunning)
		return false;
	
	if (mPos >= mDuration) {
		mPos = mDuration;
		mRunning = false;
	}
	
	if (outValue) {
		if (mLUT)
			*outValue = mMin + mLUT->lookUp(mPos / mDuration) * (mMax - mMin);
		else
			*outValue = mMin;
	}
	
	mPos += step;
	
	return result;
}



void GrLUT1Stepper::setDuration(r32_t duration) noexcept {
	
	mDuration = duration < 0.000001f ? 0.000001f : duration;
	mPos = 0.0f;
}



void GrLUT1Stepper::setDurationAndStep(r32_t duration, r32_t step) noexcept {
	
	mDuration = duration < 0 ? 0 : duration;
	mStep = step < 0.000001f ? 0.000001f : step;
	mPos = 0.0f;
}



void GrLUT1Stepper::setRange(r32_t min, r32_t max) noexcept {
	
	mMin = min;
	mMax = max;
}

