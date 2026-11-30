//
//  GrFFT.cpp
//  GrLib
//
//  Created by Roald Christesen on 25.04.15.
//

#include "GrFFT.h"
#include "GrPartials.h"

#include <Accelerate/Accelerate.h>



FFTSetup GrFFT::gFFTSetups[LOG_N_RES_COUNT] = { 0 };



GrFFT::GrFFT(i32_t logN) noexcept {
	
	if (logN >= LOG_N_RES_FIRST && logN <= LOG_N_RES_LAST) {
		
		mLogN = logN;
		mN = 1 << logN;
		mNHalf = mN / 2;
		mFFTSetup = getSetup(logN);
		mData = (r32_t *)malloc(sizeof(r32_t) * mN * 4);
		
		
		// We need complex buffers in two different formats!
		
		mTempComplex = (DSPComplex *)malloc(sizeof(DSPComplex) * mNHalf);
		
		
		// Buffers for real (time-domain) input and output signals
		
		int offset = 0;
		mXBuffer = &mData[offset]; offset += mN;
		mYBuffer = &mData[offset]; offset += mN;
		mRealp = &mData[offset]; offset += mNHalf;
		mImagp = &mData[offset]; offset += mNHalf;
		mMag = &mData[offset]; offset += mNHalf;
		mPhase = &mData[offset]; offset += mNHalf;

		mValid = mFFTSetup != nullptr && mData != nullptr && mTempComplex != nullptr;
	}
}



GrFFT::~GrFFT() noexcept {
	
	free(mData);
	free(mTempComplex);
}



FFTSetup GrFFT::getSetup(i32_t logN) noexcept {

	FFTSetup fftSetup = nullptr;

	if (logN >= LOG_N_RES_FIRST && logN <= LOG_N_RES_LAST) {
		
		i32_t index = logN - LOG_N_RES_FIRST;

		if (!gFFTSetups[index]) {	// Must be initialized
			gFFTSetups[index] = vDSP_create_fftsetup(logN, kFFTRadix2);
		}

		fftSetup = gFFTSetups[index];
	}

	return fftSetup;
}



bool GrFFT::isValidResolution(i32_t resolution) noexcept {
	
	// Returns true, if resolution is FFT compatible

	static i32_t table[] = {
		1 << 6,
		1 << 7,
		1 << 8,
		1 << 9,
		1 << 10,
		1 << 11,
		1 << 12,
		1 << 13,
		1 << 14,
		1 << 15,
		1 << 16,
		1 << 17,
		1 << 18,
		1 << 19,
		1 << 20,
		1 << 21,
		1 << 22,
		1 << 23,
		1 << 24
	};

	for (i32_t i = 0; i < 19; i++) {
		if (resolution == table[i])
			return true;
	}

	return false;
}



i32_t GrFFT::logNFromResolution(i32_t resolution) noexcept {
	
	return isValidResolution(resolution) ? Gr::pow_inverse(resolution) : -1;
}



i32_t GrFFT::resolutionFromLogN(i32_t logN) noexcept {
	
	return 1 << logN;
}



gr_err_t GrFFT::fft(r32_t *data, GrPartials *outPartials) noexcept {
	
	gr_err_t result = Gr::SUCCESS;
	
	try {

		if (!data || !outPartials)
            Gr::exc(Gr::ERR_NULL_DATA);
		
		if (GrFFT::logNFromResolution(outPartials->resolution() * 2) != mLogN)
            Gr::exc(Gr::ERR_BAD_ARGS);
		

		DSPSplitComplex tempSplitComplex;
		r32_t *mag = mMag;
		r32_t *phase = mPhase;
		
		
		r32_t *s = data;
		r32_t *d = mXBuffer;
		for (i32_t i = 0; i < mN; i++)
			*d++ = *s++;
		
		
		// Scramble-pack the real data into complex buffer in just the way that's
		// required by the real-to-complex FFT function that follows.
		
		tempSplitComplex.realp = mRealp;
		tempSplitComplex.imagp = mImagp;
		
		vDSP_ctoz((DSPComplex *)mXBuffer, 2, &tempSplitComplex, 1, mNHalf);
		
		
		// Do real->complex forward FFT
		
		vDSP_fft_zrip(mFFTSetup, &tempSplitComplex, 1, mLogN, kFFTDirection_Forward);
		
		// Convert from complex/rectangular (real, imaginary) coordinates
		// to polar (magnitude and phase) coordinates.
		
		// Compute magnitude and phase. Can also be done using vDSP_polar.
		
		vDSP_zvabs(&tempSplitComplex, 1, mag, 1, mNHalf);
		vDSP_zvphas(&tempSplitComplex, 1, phase, 1, mNHalf);

        
		// Write result to 'outPartials'

        r32_t fftNormFactor = 1.0f / std::pow(2.0f, mLogN);    // Scaling factor
		for (i32_t i = 0; i < mNHalf; i++)
			outPartials->setPartialAtIndex(i, mag[i] * fftNormFactor, phase[i]);
		
		
		return Gr::SUCCESS;
		
	}
	catch (gr_err_t excValue) {
		result = excValue;
	}
	
	
	return result;
}



gr_err_t GrFFT::ifft(GrPartials *partials, r32_t *outData) noexcept {

	gr_err_t result = Gr::SUCCESS;
	
	try {
		
		if (!partials || !outData)
            Gr::exc(Gr::ERR_NULL_DATA);
	
		if (GrFFT::logNFromResolution(partials->resolution() * 2) != mLogN)
            Gr::exc(Gr::ERR_BAD_ARGS);

		DSPSplitComplex tempSplitComplex;
		r32_t *mag = mMag;
		r32_t *phase = mPhase;
	
	
		r32_t f = std::pow(2, mLogN);	// Scaling factor
		for (i32_t i = 0; i < mNHalf; i++) {
			partials->partialAtIndex(i, mag[i], phase[i]);
			mag[i] *= f;
		}
		

		// Convert from polar coordinates back to rectangular coordinates.
		
		tempSplitComplex.realp = mag;
		tempSplitComplex.imagp = phase;
		
		vDSP_ztoc(&tempSplitComplex, 1, mTempComplex, 2, mNHalf);
		vDSP_rect((r32_t *)mTempComplex, 2, (r32_t *)mTempComplex, 2, mNHalf);
		vDSP_ctoz(mTempComplex, 2, &tempSplitComplex, 1, mNHalf);
		

		// Do complex->real inverse FFT.

		vDSP_fft_zrip(mFFTSetup, &tempSplitComplex, 1, mLogN, kFFTDirection_Inverse);


		// This leaves result in packed format. Here we unpack it into a real vector.

		vDSP_ztoc(&tempSplitComplex, 1, (DSPComplex *)mYBuffer, 2, mNHalf);


		// Neither the forward nor inverse FFT does any scaling. Here we compensate for that.

		r32_t scale = 0.5f / mN;
		vDSP_vsmul(mYBuffer, 1, &scale, mYBuffer, 1, mN);
		
		
		// Write result to 'outData'

		r32_t *s = mYBuffer;
		r32_t *d = outData;
		
		for (i32_t i = 0; i < mN; i++)
			*d++ = *s++;
	
	
	}
	catch (gr_err_t excValue) {
		result = excValue;
	}
	
	
	return result;
}

	
	
GrFFT_FIR::GrFFT_FIR(i32_t logN) noexcept {

	GR_CLAMP(logN, GrFFT::LOG_N_RES_FIRST, GrFFT::LOG_N_RES_LAST);
	
	mLogN = logN;
	mStepLength = 1 << logN;

	mFilterLength = mStepLength;
	mOverlapLength = mStepLength;
	mSignalLength = mStepLength + mOverlapLength;
	
	mFFTLength = (i32_t)Gr::next_pow2(mSignalLength);	// TODO: next_pow2 or pad_two?
	mFFTHalfLength = mFFTLength / 2;

	mFFTSetup = GrFFT::getSetup(std::log2f((r32_t)mFFTLength));
	
	mFilterReal = (r32_t *)malloc(sizeof(r32_t) * mFFTLength);
	mFilterImag = &mFilterReal[mFFTHalfLength];
	mFilterSplitComplex.realp = mFilterReal;
	mFilterSplitComplex.imagp = mFilterImag;
	
	mFilterSamples = (r32_t *)malloc(sizeof(r32_t) * mFilterLength);
	mSignalSamples = (r32_t *)malloc(sizeof(r32_t) * mSignalLength);
	mConvolvedSamples = (r32_t *)malloc(sizeof(r32_t) * mSignalLength);
}



GrFFT_FIR::~GrFFT_FIR() noexcept {

	free(mFilterReal);
	free(mFilterSamples);
	free(mSignalSamples);
	free(mConvolvedSamples);
}



void GrFFT_FIR::setFilter() noexcept {

	r32_t filterPadded[mFFTLength] __attribute__ ((aligned));

	r32_t zero = 0;
	vDSP_vfill(&zero, filterPadded, 1, mFFTLength);
	cblas_scopy(mFilterLength, mFilterSamples, 1, filterPadded, 1);
	
	vDSP_ctoz((DSPComplex*)filterPadded, 2, &mFilterSplitComplex, 1, mFFTHalfLength);
	vDSP_fft_zrip(mFFTSetup, &mFilterSplitComplex, 1, std::log2f(mFFTLength), FFT_FORWARD);
}



void GrFFT_FIR::filter() noexcept {
	
	// Temporary buffers

	r32_t signalPadded[mFFTLength] __attribute__ ((aligned));
	r32_t result[mFFTLength] __attribute__ ((aligned));

	r32_t zero = 0;
	vDSP_vfill(&zero, signalPadded, 1, mFFTLength);
	cblas_scopy(mSignalLength, mSignalSamples, 1, signalPadded, 1);
	
	DSPSplitComplex signalSplitComplex;
	r32_t signalReal[mFFTHalfLength] __attribute__ ((aligned));
	r32_t signalImag[mFFTHalfLength] __attribute__ ((aligned));
	signalSplitComplex.realp = signalReal;
	signalSplitComplex.imagp = signalImag;

	vDSP_ctoz((DSPComplex*)signalPadded, 2, &signalSplitComplex, 1, mFFTHalfLength);
	vDSP_fft_zrip(mFFTSetup, &signalSplitComplex, 1, std::log2f(mFFTLength), FFT_FORWARD);

	
	// This gets a bit strange. The vDSP FFT stores the real value at nyquist in the
	// first element in the imaginary array. The first imaginary element is always
	// zero, so no information is lost by doing this. The only issue is that we are
	// going to use a complex vector multiply function from vDSP and it doesn't
	// handle this format very well. We calculate this multiplication ourselves and
	// add it into our result later.

	// We'll need this later
	r32_t nyquist_multiplied = mFilterSplitComplex.imagp[0] * signalSplitComplex.imagp[0];
 
	// Set the values in the arrays to 0 so they don't affect the multiplication
	mFilterSplitComplex.imagp[0] = 0.0;
	signalSplitComplex.imagp[0] = 0.0;
 
	// Complex multiply x_DFT by h_DFT and store the result in x_DFT
	vDSP_zvmul(&signalSplitComplex, 1, &mFilterSplitComplex, 1, &signalSplitComplex,1, mFFTHalfLength, 1);
 
	// Now we put our hand-calculated nyquist value back
	signalSplitComplex.imagp[0] = nyquist_multiplied;
 
 
	// Do the inverse FFT of our result
	vDSP_fft_zrip(mFFTSetup, &signalSplitComplex, 1, std::log2f(mFFTLength), FFT_INVERSE);

	
	// Now we have to scale our result by 1 / (4 * fft_length)
	// (This is Apple's convention) to get our correct result
	r32_t scale = 1.0f / (128.0f * mFFTLength);
	vDSP_vsmul(signalSplitComplex.realp, 1, &scale, signalSplitComplex.realp, 1, mFFTHalfLength);
	vDSP_vsmul(signalSplitComplex.imagp, 1, &scale, signalSplitComplex.imagp, 1, mFFTHalfLength);

 
	// And convert split-complex format to real-valued
	vDSP_ztoc(&signalSplitComplex, 1, (DSPComplex *)result, 2, mFFTHalfLength);
/*
	// Now we have to scale our result by 1 / (4 * fft_length)
	// (This is Apple's convention) to get our correct result.
 r32_t scale = (1.0 / (4.0 * mFFTLength));
	vDSP_vsmul(tempResult, 1, &scale, tempResult, 1, mFFTLength);	// mFFTHalfLength
*/

	// write the final result to the output. use BLAS copy instead of loop
	cblas_scopy(mSignalLength, result, 1, mConvolvedSamples, 1);
}




GrSlidingDFT::GrSlidingDFT(i32_t dftLength) noexcept {
	
	mDFTLength = Gr::clampInt32(dftLength, 128, 100000);
	
	_mX = (r64_t *)malloc(sizeof(r64_t) * mDFTLength);
	_mTwiddle = (std::complex<r64_t> *)malloc(sizeof(std::complex<r64_t>) * mDFTLength);
	_mS = (std::complex<r64_t> *)malloc(sizeof(std::complex<r64_t>) * mDFTLength);
	_mDFT = (std::complex<r64_t> *)malloc(sizeof(std::complex<r64_t>) * mDFTLength);
	
	_mDampingFactor = std::nexttoward((r64_t)1, (r64_t)0);
	
	
	const std::complex<r64_t> j(0.0L, 1.0L);
	const r64_t N = mDFTLength;
	

	// Compute the twiddle factors, and zero the x and S arrays

	for (size_t k = 0; k < mDFTLength; k++) {
        r64_t factor = (r64_t)M_TAU * k / N;
		_mTwiddle[k] = std::exp(j * factor);
		_mS[k] = 0;
		_mX[k] = 0;
	}
}



GrSlidingDFT::~GrSlidingDFT() noexcept {
	
	free(_mX);
	free(_mTwiddle);
	free(_mS);
	free(_mDFT);
}



bool GrSlidingDFT::push(r32_t value) noexcept {

	//	Update the calculation with a new sample.
	//	Returns true if the data are valid (because enough samples have been presented),
	//	or false if the data are invalid

	
	// Update the storage of the time domain values

	const r64_t newX = value;
	const r64_t oldX = _mX[_mXIndex];
	_mX[_mXIndex] = value;
	
	
	// Update the DFT

	const r64_t r = _mDampingFactor;
	const r64_t rToN = std::pow(r, (r64_t)mDFTLength);

	for (size_t k = 0; k < mDFTLength; k++) {
		_mS[k] = _mTwiddle[k] * (r * _mS[k] - rToN * oldX + newX);
	}
	

	// Apply the Hanning window

	_mDFT[0] = (r64_t)0.5 * _mS[0] - (r64_t)0.25 * (_mS[mDFTLength - 1] + _mS[1]);
	for (size_t k = 1; k < (mDFTLength - 1); k++) {
		_mDFT[k] = (r64_t)0.5 * _mS[k] - (r64_t)0.25 * (_mS[k - 1] + _mS[k + 1]);
	}
	
	_mDFT[mDFTLength - 1] = (r64_t)0.5 * _mS[mDFTLength - 1] - (r64_t)0.25 * (_mS[mDFTLength - 2] + _mS[0]);
	

	// Increment the counter

	_mXIndex++;
	if (_mXIndex >= mDFTLength) {
		_mDataValid = true;
		_mXIndex = 0;
	}
	
	return _mDataValid;
}
