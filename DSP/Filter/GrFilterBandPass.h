//
//  GrFilterBandPass.h
//	GrLib
//
//  Created by Roald Christesen on 07.09.17.
//

#ifndef __GrFilterBandPass_h__
#define __GrFilterBandPass_h__

#include "GrFilter.h"



class GrFilterBandPass : public GrFilter {

public:
	enum class FilterType : i32_t {
		BandPass1 = 0
	};


protected:
	FilterType mFilterType;
	r64_t mLowFreq;
	r64_t mHighFreq;
	
	r64_t _m_a1, _m_b1, _m_b2;
	r64_t _m_x1, _m_x2, _m_y1, _m_y2;

public:
	GrFilterBandPass() noexcept : GrFilterBandPass(44100) {}
	GrFilterBandPass(i32_t sampleRate) noexcept;
	GrFilterBandPass(i32_t sampleRate, FilterType filterType, r32_t lowFreq, r32_t highFreq) noexcept;
	~GrFilterBandPass() noexcept;


	const char *getFilterTypeNamePtr() const noexcept;
	
	void setFilterType(FilterType filterType) noexcept;
	virtual void setFreqRange(r32_t lowFreq, r32_t highFreq) noexcept override;

	virtual void reset() noexcept override;
	virtual r32_t process(r32_t input) noexcept override;
};



#endif  /* __GrFilterBandPass_h__ */
