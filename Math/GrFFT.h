//
//  GrFFT.h
//	GrLib
//
//  Created by Roald Christesen on 25.04.15.
//

// TODO: implement double precision!

#ifndef __GrFFT_h__
#define __GrFFT_h__

#include "Gr.h"
#include <Accelerate/Accelerate.h>



class GrPartials;



typedef struct {
	i32_t log_n;
	i32_t n;
	FFTSetup fftSetup;
	r32_t *data;
	DSPComplex *tempComplex;
	r32_t *xBuffer, *yBuffer;
	r32_t *realp, *imagp;
	r32_t *mag, *phase;
} GrFFT_Conf;



class GrFFT {

public:
	enum {
		LOG_N_RES_64 = 6,
		LOG_N_RES_128,
		LOG_N_RES_256,
		LOG_N_RES_512,
		LOG_N_RES_1024,
		LOG_N_RES_2048,
		LOG_N_RES_4096,
		LOG_N_RES_8192,
		LOG_N_RES_16384,
		LOG_N_RES_32768,
		LOG_N_RES_65536,
		LOG_N_RES_131072,
		LOG_N_RES_262144,
		LOG_N_RES_524288,

		LOG_N_RES_FIRST = LOG_N_RES_64,
		LOG_N_RES_LAST = LOG_N_RES_524288,
		
		LOG_N_RES_COUNT = LOG_N_RES_LAST - LOG_N_RES_FIRST + 1
	};
	
private:
	static FFTSetup gFFTSetups[LOG_N_RES_COUNT];
	
	
	bool mValid = false;
	
	i32_t mLogN;
	i32_t mN;
	i32_t mNHalf;
	FFTSetup mFFTSetup;
	r32_t *mData;
	DSPComplex *mTempComplex;
	r32_t *mXBuffer, *mYBuffer;
	r32_t *mRealp, *mImagp;
	r32_t *mMag, *mPhase;

	
public:
	
	GrFFT(i32_t logN) noexcept;
	~GrFFT() noexcept;
	
	static FFTSetup getSetup(i32_t logN) noexcept;
	
	static bool isValidResolution(i32_t resolution) noexcept;
	static i32_t logNFromResolution(i32_t resolution) noexcept;
	static i32_t resolutionFromLogN(i32_t logN) noexcept;

	i32_t getLogN() const noexcept { return mLogN; }
    i32_t getLength() const noexcept { return mN; }
	
	gr_err_t fft(r32_t *data, GrPartials *outPartials) noexcept;
	gr_err_t ifft(GrPartials *partials, r32_t *outData) noexcept;
};



class GrFFT_FIR {

public:
	i32_t mLogN;
	i32_t mStepLength;
	i32_t mSignalLength;
	i32_t mFilterLength;
	i32_t mFFTLength;
	i32_t mFFTHalfLength;
	i32_t mOverlapLength;
	
	FFTSetup mFFTSetup;

	DSPSplitComplex mFilterSplitComplex;
	r32_t *mFilterReal;
	r32_t *mFilterImag;
	
	r32_t *mFilterSamples = nullptr;
	r32_t *mSignalSamples = nullptr;
	r32_t *mConvolvedSamples = nullptr;
	
	
public:
	GrFFT_FIR(i32_t log_n) noexcept;
	~GrFFT_FIR() noexcept;
	
	
	bool isValid() const noexcept { return mFilterReal != nullptr && mFFTSetup != nullptr; }

	void setFilter() noexcept;
	void filter() noexcept;
	
	i32_t getFFTLength() const noexcept { return mFFTLength; }
	i32_t getSignalLength() const noexcept { return mSignalLength; }
	i32_t getFilterLength() const noexcept { return mFilterLength; }
	i32_t getOverlapLength() const noexcept { return mOverlapLength; }

	r32_t *getFilterSamplesPtr() const noexcept { return mFilterSamples; }
	r32_t *getSignalSamplesPtr() const noexcept { return mSignalSamples; }
	r32_t *getConvolvedSamplesPtr() const noexcept { return mConvolvedSamples; }
};



class GrSlidingDFT {

	// TODO: This class is not tested!

private:

	i32_t mDFTLength = 0;

	// Are the frequency domain values valid? i.e. have at elast DFT_Length data points been seen?
	bool _mDataValid = false;

	// Index of the next item in the buffer to be used. Equivalently, the number
	// of samples that have been seen so far modulo DFT_Length.
	size_t _mXIndex = 0;

	r64_t *_mX;								// Time domain samples are stored in this circular buffer
	
	std::complex<r64_t> *_mTwiddle;			// Twiddle factors for the update algorithm
	std::complex<r64_t> *_mS;				// Frequency domain values (unwindowed!)
	std::complex<r64_t> *_mDFT;				// Frequency domain values (windowed)
	
    r64_t _mDampingFactor;

	
public:
	GrSlidingDFT(i32_t dftLength) noexcept;
	~GrSlidingDFT() noexcept;
	
	
	bool isDataValid() const noexcept { return _mDataValid; }
	bool push(r32_t value) noexcept;
};



#endif  /* __GrFFT_h__ */
