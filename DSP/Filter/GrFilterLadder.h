//
//  GrFilterLadder.h
//	GrLib
//
//  Created by Roald Christesen on 30.09.16.
//

#ifndef __GrFilterLadder_h__
#define __GrFilterLadder_h__

#include "GrFilter.h"



class GrFilterLadder : public GrFilter {

protected:
	r64_t mFreq = 8000.0;		// Cutoff frequency in Hz
	r64_t mResonance = 0.0;		// Resonance, 0 - 1
	r64_t mDrive = 0.0;

	r64_t _m_ipi = 0.0;
	r64_t _m_kfc = 0.0;
	r64_t _m_kf = 0.0;
	r64_t _m_kfcr = 0.0;
	r64_t _m_kacr = 0.0;
	r64_t _m_k2vg = 0.0;
	r64_t _m_az1 = 0.0;            // Filter delays
	r64_t _m_az2 = 0.0;
	r64_t _m_az3 = 0.0;
	r64_t _m_az4 = 0.0;
	r64_t _m_az5 = 0.0;
    r64_t _m_ay1 = 0.0;
    r64_t _m_ay2 = 0.0;
    r64_t _m_ay3 = 0.0;
	r64_t _m_ay4 = 0.0;
	r64_t _m_amf = 0.0;
	r64_t _m_i2v = 40000.0;		// Twice the 'thermal voltage of a transistor'


public:
	GrFilterLadder() noexcept : GrFilterLadder(44100) {}
	GrFilterLadder(i32_t sampleRate) noexcept;
	~GrFilterLadder() noexcept;


	virtual void setFreq(r32_t freq) noexcept override { setFreq(freq, 0.0f); }
	virtual void setFreq(r32_t freq, r32_t resonance) noexcept override;
	
	virtual void reset() noexcept override;
	virtual r32_t process(r32_t input) noexcept override;
};



#endif  /* __GrFilterLadder_h__ */
