//
//  GrFilterButterworth.h
//	GrLib
//
//  Created by Roald Christesen on 09.06.15.
//

#ifndef __GrFilterButterworth_h__
#define __GrFilterButterworth_h__

#include "GrFilter.h"



//
//	Second order low pass filter
//	Second order high pass filter
//	Fourth order band pass filter
//	Fourth order band stop filter
//
//	Algorithms taken from http://www.exstrom.com/journal/sigproc/
//



class GrFilterButterworth : public GrFilter {

public:
	enum class FilterType : i16_t {
		LowPass = 0,	// 2nd order low pass
		HighPass,		// 2nd order high pass
		BandPass,		// 4th order band pass
		BandStop		// 4th order band stop
	};


protected:
	FilterType mFilterType;
	r64_t mFreq;			// Cutoff frequency in Hz used in low pass and high pass
	r64_t mLowFreq;			// Low cutoff frequency in Hz used in band pass and band stop
	r64_t mHighFreq;		// High cutoff frequency in Hz used in band pass and band stop
	
	r64_t mR, mS;
	r64_t mA, mD1, mD2, mD3, mD4;
	r64_t mW[5];
	

public:
	GrFilterButterworth() noexcept : GrFilterButterworth(44100) {}
	GrFilterButterworth(i32_t sampleRate) noexcept;
	GrFilterButterworth(i32_t sampleRate, FilterType filterType, r32_t freq) noexcept;
	~GrFilterButterworth() noexcept;


	const char *getFilterTypeNamePtr() const noexcept;

	void setFilterType(FilterType filterType) noexcept;
	virtual void setFreq(r32_t freq) noexcept override;
	virtual void setFreq(r32_t freq, r32_t resonance) noexcept override { setFreq(freq); }
	virtual void setFreqRange(r32_t lowFreq, r32_t highFreq) noexcept override;

	virtual void reset() noexcept override;
	virtual r32_t process(r32_t input) noexcept override;
};



#endif  /* __GrFilterButterworth_h__ */
