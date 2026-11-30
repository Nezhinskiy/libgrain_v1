//
//  GrWave.cpp
//  GrLib
//
//  Created by Roald Christesen on 30.04.15.
//

#include "GrWave.h"

#include "GrAudio.h"
#include "GrLUT1.h"
#include "GrBezier.h"
#include "GrPartials.h"
#include "GrFFT.h"
#include "GrGraphicContext.h"



/*
 *
 *	GrWaveLookUpInfo
 *
 ********************************************************************************/

 
GrWaveLookUpInfo::GrWaveLookUpInfo() noexcept {
	
	setUp(44100);
}



GrWaveLookUpInfo::GrWaveLookUpInfo(i32_t sampleRate) noexcept {
	
	setUp(sampleRate);
}



void GrWaveLookUpInfo::setUp(i32_t sampleRate) noexcept {
	
	mSampleRate = Gr::clampInt32(sampleRate, 1, GrAudio::MAX_SAMPLE_RATE);
	mFreqStepFactor = 1.0f / mSampleRate;
	mHighestFreq = (r32_t)sampleRate / 2;
	mHighestPitch = GrAudio::pitchFromFreq(mHighestFreq);
	mPos = 0.0f;
	setPitch(48.0f);
}



void GrWaveLookUpInfo::setPitch(r32_t pitch) noexcept {
	
	if (pitch < 1.0f)
		pitch = 1.0f;

	mFreq = GrAudio::freqFromPitch(pitch);
	mPitch = pitch;
	mStep = mFreqStepFactor * mFreq;
}



void GrWaveLookUpInfo::setFreq(r32_t freq) noexcept {
	
	if (freq < 1.0f)
		freq = 1.0;

	mFreq = freq;
	mPitch = GrAudio::pitchFromFreq(freq);
	mStep = mFreqStepFactor * freq;
}



void GrWaveLookUpInfo::stepForward() noexcept {
	
	mPos += mStep;
	if (mPos >= 1.0f)
		mPos -= i32_t(mPos);
}



void GrWaveLookUpInfo::setPos(r32_t pos) noexcept {
	
	mPos = pos;
	if (mPos >= 1.0f)
		mPos -= (i32_t)mPos;
	else if (mPos < 0.0f)
		mPos -= ((i32_t)mPos - 1);
}



void GrWaveLookUpInfo::addPos(r32_t value) noexcept {
	
	mPos += value;
	if (mPos >= 1.0f)
		mPos -= (i32_t)mPos;
	else if (mPos < 0.0f)
		mPos -= ((i32_t)mPos - 1);
}



/*
 *
 *	GrWave
 *
 ********************************************************************************/


GrWave::GrWave(i32_t resolution, i32_t sampleRate) noexcept : GrRefOb() {
	
	mRequestedResolution = resolution;
	mResolution = Gr::clampInt32(resolution, MIN_RESOLUTION, MAX_RESOLUTION);
	mSampleRate = Gr::clampInt32(sampleRate, GrAudio::MIN_SAMPLE_RATE, GrAudio::MAX_SAMPLE_RATE);


	// No waveform data at creation
	
	Gr::clearPtr((void **)mWaveData, PITCH_COUNT);

	mWaveDataSize = sizeof(r32_t) * mResolution;
}



GrWave::~GrWave() noexcept {
	
	for (i32_t i = 0; i < PITCH_COUNT; i++)
		free(mWaveData[i]);
}



bool GrWave::checkWave(i32_t pitch) noexcept {

	if (!isPitch(pitch))
		return false;

	if (!mWaveData[pitch]) {
		if (allocWave(pitch) != Gr::SUCCESS)
			return false;
	}
	
	return true;
}



gr_err_t GrWave::allocWave(i32_t pitch) noexcept {
	
	if (!isPitch(pitch))
		return Gr::ERR_BAD_ARGS;
	
	if (!mWaveData[pitch]) {
		mWaveData[pitch] = (r32_t *)malloc(mWaveDataSize);
		if (!mWaveData[pitch]) {
			_mErrAllocFailedCount++;
			return Gr::ERR_MEM_CANT_ALLOCATE;
		}
	}
	
	clear(pitch);

	return Gr::SUCCESS;
}



r32_t *GrWave::getWaveSamplePtr(i32_t pitch) const noexcept {

	if (isPitch(pitch))
		return mWaveData[pitch];
	return nullptr;
}



i32_t GrWave::getLowestPitch() const noexcept {
	
	for (i32_t pitch = 0; pitch < PITCH_COUNT; pitch++) {
		if (mWaveData[pitch])
			return pitch;
	}
	
	return -1;
}



void GrWave::clear(i32_t pitch) noexcept {
	
	if (checkWave(pitch)) {
		Gr::clear(mWaveData[pitch], mResolution);
		_mMustFinalize = true;
	}
}



void GrWave::setSample(i32_t pitch, i32_t index, r32_t value) noexcept {
	
	if (checkWave(pitch) && index >= 0 && index < mResolution) {
		mWaveData[pitch][index] = value;
		_mMustFinalize = true;
	}
}



void GrWave::addSamples(i32_t pitch, r32_t *inputData, r32_t level) noexcept {

	if (!inputData)
		return;

	if (checkWave(pitch)) {
		
		r32_t *s = inputData;
		r32_t *d = mWaveData[pitch];

		for (i32_t i = 0; i < mResolution; i++)
			*d++ += *s++ * level;

		_mMustFinalize = true;
	}
}



void GrWave::addSine(i32_t pitch, i32_t freq, r32_t offset, r32_t level) noexcept {
	
	if (checkWave(pitch)) {
		
		r32_t *d = mWaveData[pitch];
		r64_t f = 1.0 / mResolution * freq;
		
		for (i32_t i = 0; i < mResolution; i++)
			*d++ += std::sin(M_TAU * (f * i + offset)) * level;
			
		_mMustFinalize = true;
	}
}



void GrWave::addTriangle(i32_t pitch, r32_t offset, r32_t level) noexcept {
	
	if (checkWave(pitch)) {
		
		r32_t *d = mWaveData[pitch];
		
		r32_t t = Gr::clampReal32(offset);
		r32_t step = 1.0f / mResolution;
		
		for (i32_t i = 0; i < mResolution; i++) {
			if (t >= 1.0f)
				t -= 1.0f;
			
			if (t < 0.25f) {
				*d++ += t * 4.0f;
			}
			else if (t < 0.75f) {
				*d++ += 1.0f - (t - 0.25f) * 4.0f;
			}
			else {
				*d++ += -1.0f + (t - 0.75f) * 4.0f;
			}

			t += step;
		}
		
		_mMustFinalize = true;
	}
}



void GrWave::addSaw(i32_t pitch, r32_t offset, r32_t level) noexcept {
	
	if (checkWave(pitch)) {
		
		r32_t *d = mWaveData[pitch];
		
		r32_t t = Gr::clampReal32(offset);
		r32_t step = 1.0f / mResolution;
		
		for (i32_t i = 0; i < mResolution; i++) {
			if (t >= 1.0f)
				t -= 1.0f;
				
				*d++ += (1.0f - t * 2.0f) * level;
				t += step;
		}
		
		_mMustFinalize = true;
	}
}



void GrWave::addSquare(i32_t pitch, r32_t center, r32_t offset, r32_t level) noexcept {
	
	if (checkWave(pitch)) {
		
		r32_t *d = mWaveData[pitch];
		
		r32_t t = Gr::clampReal32(offset);
		r32_t step = 1.0f / mResolution;
		Gr::clampReal32(center, 0.01f, 0.99f);
		
		r32_t level1 = 1.0f;
		r32_t level2 = -1.0f;
		if (center < 0.5f) {
			level2 = -center;
		}
		else {
			level1 = center;
		}

		for (i32_t i = 0; i < mResolution; i++) {
			if (t >= 1.0f)
				t -= 1.0f;
			*d++ += (t < center ? level1 : level2) * level;
			t += step;
		}
		
		_mMustFinalize = true;
	}
}




void GrWave::addWhiteNoise(i32_t pitch, r32_t level) noexcept {
	
	if (checkWave(pitch)) {
		r32_t *d = mWaveData[pitch];
		
		for (i32_t i = 0; i < mResolution; i++)
			*d++ += Gr::whiteNoise() * level;
		
		_mMustFinalize = true;
	}
}



void GrWave::addSineSeries(i32_t pitch, i32_t freqStart, i32_t freqEnd, i32_t freqStep, r32_t level, r32_t damp) noexcept {
	
	GR_CLAMP(freqStart, 1, 1023);
	GR_CLAMP(freqEnd, freqStart, 1023);
	
	for (i32_t i = freqStart; i <= freqEnd; i += freqStep) {
		
		r32_t db = std::log2(i) * damp;
		r32_t l = GrAudio::levelFromAmplitude(GrAudio::amplitudeFromDezibel(-db));
		addSine(pitch, i, 0.0f, l * level);
	}
}



bool GrWave::addFromFile(i32_t pitch, const GrString &filePath, r32_t level) noexcept {

	bool result = false;
	
	if (checkWave(pitch)) {

		GrSignal *signal = GrSignal::createFromFile(filePath);
		if (signal) {

			GrPos samplePos;
			samplePos.setStep((r64_t)signal->length() / mResolution);
		
			r32_t *d = mWaveData[pitch];
			for (i32_t i = 0; i < mResolution; i++) {
				*d++ += signal->sampleInterpolated(0, samplePos) * level;
				samplePos.stepForward();
			}
		
			delete signal;
			result = true;
		}
	}
	
	return result;
}



void GrWave::flipHorizontal(i32_t pitch) noexcept {
	
	if (hasWave(pitch)) {
		Gr::flipHorizontal(mWaveData[pitch], (size_t)mResolution);
	}
}



void GrWave::flipVertical(i32_t pitch) noexcept {
	
	if (hasWave(pitch)) {
		for (i32_t i = 0; i < mResolution; i++) {
			mWaveData[pitch][i] = 1.0f - mWaveData[pitch][i];
		}
	}
}



void GrWave::absolute(i32_t pitch) noexcept {
	
	if (hasWave(pitch)) {
		for (i32_t i = 0; i < mResolution; i++) {
			mWaveData[pitch][i] = std::fabs(mWaveData[pitch][i]);
		}
	}
}



void GrWave::normalize(i32_t pitch, r32_t level) noexcept {

	if (hasWave(pitch))
		Gr::normalizeReal32(mWaveData[pitch], mResolution);
}



void GrWave::normalizeAll(r32_t level) noexcept {

	for (i32_t i = 0; i < PITCH_COUNT; i++) {
		if (hasWave(i))
			Gr::normalizeReal32(mWaveData[i], mResolution);
	}
}



void GrWave::highVersions(i32_t srcPitch, i32_t lastPitch, i32_t pitchStep) noexcept {

	GR_CLAMP_MAX(lastPitch, MAX_PITCH);
    GR_CLAMP_MIN(pitchStep, 1); // Must be at least 1

	for (i32_t pitch = srcPitch + pitchStep; pitch < lastPitch; pitch += pitchStep)
		highVersion(pitch, srcPitch);
	
	highVersion(lastPitch, srcPitch);
}



void GrWave::highVersion(i32_t pitch, i32_t srcPitch) noexcept {

	if (hasWave(srcPitch) && pitch > srcPitch) {

		r32_t freq = GrAudio::freqFromPitch(pitch);
	
		if (checkWave(pitch)) {
			
			i32_t partialResolution = mResolution / 2;

			r32_t partialsMem[GrPartials::dataSize(partialResolution)];
			GrPartials partials(partialResolution, partialsMem);

			GrFFT *fft = new GrFFT(GrFFT::logNFromResolution(mResolution));
			if (fft) {

				gr_err_t errCode = fft->fft(mWaveData[srcPitch], &partials);
			
				r32_t baseFreq = freq;
				r32_t maxFreq = (r32_t)mSampleRate / 2;	// Max frequency is half the sample rate (Nyquist)
                r32_t rollOffFreq = maxFreq / 3.0f * 2.0f;
                
				for (i32_t i = 2; i < partialResolution; i++)	{
			
                    r32_t partialFreq = baseFreq * i;

                    // partials 0 and 1 are not modified!
		
                    // Reduce Gibbs effect

                    if (partialFreq >= rollOffFreq) {
                        r32_t t = 1.0f - (partialFreq - rollOffFreq) / (maxFreq / rollOffFreq);
                        partials.scaleAmplitudeAtIndex(i, Gr::clampReal32(std::cos(M_PI_2 * t)));
                    }

                    if (partialFreq >= maxFreq)
						partials.setAmplitudeAtIndex(i, 0.0f);
				}

				errCode = fft->ifft(&partials, mWaveData[pitch]);
				
				delete fft;
			}
		}
	}
}



/**
 *  @brief Finalizes the waveform generation process.
 *
 *  This function is responsible for performing any necessary operations to conclude the waveform generation. It may involve post-processing steps, clean-up tasks, or final adjustments before the waveform is considered complete.
 *
 *  @return Returns true if the waveform finalization is successful, otherwise returns false.
 */
bool GrWave::finalize() noexcept {

	if (_mMustFinalize) {

		for (i32_t pitch = 0; pitch < PITCH_COUNT; pitch++) {
			mPitchIndexTable[pitch][0] = -1;
			mPitchIndexTable[pitch][1] = -1;
		}
	
		i32_t lastPitch = PITCH_COUNT;

		for (i32_t pitch = MAX_PITCH; pitch >= 0; pitch--) {
			if (mWaveData[pitch]) {
				for (i32_t i = pitch; i < lastPitch; i++)
					mPitchIndexTable[i][0] = pitch;
				lastPitch = pitch;
			}
		}

		if (lastPitch < PITCH_COUNT) {
			for (i32_t pitch = 0; pitch < lastPitch; pitch++)
				mPitchIndexTable[pitch][0] = lastPitch;
		}


		lastPitch = -1;
	
		for (i32_t pitch = 0; pitch < PITCH_COUNT; pitch++) {
			if (mWaveData[pitch]) {
				for (i32_t i = pitch; i > lastPitch; i--)
					mPitchIndexTable[i][1] = pitch;
				lastPitch = pitch - 1;
			}
		}

		if (lastPitch >= 0) {
			for (i32_t pitch = lastPitch; pitch < PITCH_COUNT; pitch++)
				mPitchIndexTable[pitch][1] = lastPitch + 1;
		}


		for (i32_t i = 0; i < PITCH_COUNT; i++) {
			if (mPitchIndexTable[i][0] < 0 || mPitchIndexTable[i][1] < 0)
				return false;
		}
	
	
		for (i32_t i = 0; i < PITCH_COUNT; i++) {
			if (mPitchIndexTable[i][0] < 0 || mPitchIndexTable[i][1] < 0)
				return false;
		}

	
		_mMustFinalize = false;
	}

	return true;
}



r32_t GrWave::lookUp(GrWaveLookUpInfo &info) noexcept {

	if (_mMustFinalize)
		finalize();

	r32_t step = info.mStep;
	if (step > 0.5f)
		return 0.0f;

	r32_t result = 0.0f;

	r32_t realPitch = info.mPitch;
	if (realPitch < 0.0001f)
		realPitch = 0.0001f;
	else if (realPitch > MAX_PITCH)
		realPitch = MAX_PITCH;

	i32_t intPitch = (i32_t)realPitch;

	i32_t lowPitchIndex = mPitchIndexTable[intPitch][0];
	i32_t highPitchIndex = mPitchIndexTable[intPitch][1];


	// Pitch related interpolation factors

	r32_t pf1 = (r32_t)(realPitch - lowPitchIndex) / (highPitchIndex - lowPitchIndex);
	r32_t pf0 = 1.0f - pf1;
	

	// Interpolation
	
	r32_t sampleRealIndex = info.mPos * mResolution;
	i32_t sampleIndex0 = (i32_t)sampleRealIndex;
	if (sampleIndex0 >= mResolution)
		sampleIndex0 -= mResolution;

	i32_t sampleIndex1 = sampleIndex0 + 1;
	if (sampleIndex1 >= mResolution)
		sampleIndex1 -= mResolution;

	
	if (sampleIndex0 < 0 || sampleIndex0 >= mResolution ||
		sampleIndex1 < 0 || sampleIndex1 >= mResolution) {
		_mErrLooUpIndexCount++;
		return 0.0f;
	}
	
	
	r32_t sf1 = sampleRealIndex - sampleIndex0;
	r32_t sf0 = 1.0f - sf1;

	if (info.mInvertWave) {
		sampleIndex0 = (mResolution - 1) - sampleIndex0;
		sampleIndex1 = (mResolution - 1) - sampleIndex1;
	}
	
	if (lowPitchIndex == highPitchIndex) {
		r32_t *w = mWaveData[lowPitchIndex];
		result = w[sampleIndex0] * sf0 + w[sampleIndex1] * sf1;
	}
	else {
		r32_t *w0 = mWaveData[lowPitchIndex];
		r32_t *w1 = mWaveData[highPitchIndex];

		result =
			(w0[sampleIndex0] * sf0 + w0[sampleIndex1] * sf1) * pf0 +
			(w1[sampleIndex0] * sf0 + w1[sampleIndex1] * sf1) * pf1;
	}

	if (step > 0.25f) {
		result *= 1.0f - (step - 0.25f) / 0.25f;
	}
	
	if (info.mInvertPolarity) {
		result = -result;
	}

	
	return result;
}



void GrWave::draw(GrView *view, GrGraphicContext &gc, const GrRectd &rect, i32_t sampleCount) noexcept {
	
	if (view) {
		
		i32_t w = (i32_t)rect.mWidth;
		if (w > 2) {

			r32_t xStep = 1.0f;
			i32_t n = 0;
			
			GrWaveLookUpInfo info(44100);
			
			if (sampleCount > 1) {
				n = sampleCount;
				xStep = rect.mWidth / sampleCount;
			}
			else {
				n = w;
			}

			info.setFreq((r32_t)mResolution / n * (44100 / mResolution) / 2);
			r32_t step = 1.0f / (n - 1);

			r32_t yCenter = rect.centerY();
			r32_t yScale = rect.mHeight / 2;
			
			GrVec2d pos(rect.mX, yCenter - lookUp(info) * yScale);
			gc.moveToPoint(pos);
			n--;
			
			while (n--) {
				info.addPos(step);
				pos.mX += xStep;
				pos.mY = yCenter - lookUp(info) * yScale;
				gc.lineToPoint(pos);
			}
			
			gc.strokePath();
		}
	}
}


