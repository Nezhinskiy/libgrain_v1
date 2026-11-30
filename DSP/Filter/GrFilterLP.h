//
//  GrFilterLP.h
//	GrLib
//
//  Created by Roald Christesen on 09.09.15.
//

#ifndef __GrFilterLP_h__
#define __GrFilterLP_h__

#include "GrFilter.h"



class GrFilterLP : public GrFilter {

protected:
	r32_t mFreq = 8000.0f;			// Cutoff frequency in Hz
	r32_t mResonance = 0.0f;		// Resonance, 0 - 1

	r64_t _m_q;
	r64_t _m_stage[4];
	r64_t _m_delay[4];
	r64_t _m_p;
	r64_t _m_k;
	r64_t _m_t1;
	r64_t _m_t2;
	
public:
	GrFilterLP() noexcept : GrFilterLP(44100) {}
	GrFilterLP(i32_t sampleRate) noexcept;
	~GrFilterLP() noexcept;

	virtual void setFreq(r32_t freq) noexcept override { setFreq(freq, mResonance); }
	virtual void setFreq(r32_t freq, r32_t resonance) noexcept override;
	
	virtual void reset() noexcept override;
	virtual r32_t process(r32_t input) noexcept override;
};



#endif  /* __GrFilterLP_h__ */
