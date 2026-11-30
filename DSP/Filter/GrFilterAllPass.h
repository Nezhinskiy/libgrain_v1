//
//  GrFilterAllPass.h
//	GrLib
//
//  Created by Roald Christesen on 16.09.15.
//

/**
 *  @brief A feedback allpass filter with variable feedback amount and up to 10 stages.
 *
 *  The allpass filter is a signal processing filter that maintains equal gain for all frequencies but alters the phase relationship among them. Unlike most types of filters that attenuate certain frequencies, the allpass filter allows all frequencies to pass through without changing their amplitude.
 *
 *  This implementation supports up to 10 stages, and the feedback amount can be adjusted dynamically to control the filter's characteristics.
 */

#ifndef __GrFilterAllPass_h__
#define __GrFilterAllPass_h__

#include "GrFilter.h"



class GrFilterAllPass : public GrFilter {

protected:
	r64_t mFreq;                    //!< Filter frequence in Hz
	r64_t mFeedbackAmount;          //!< Feedback amount in range 0 to 1
	bool mFeedbackPhaseInverted;    //!< If set to true, the phase will be inverted
	i32_t mStageCount;              //!< Number of feedback stages

	r64_t _mCoef;
	r64_t _mFeedbackF;
	bool _mFeedbackFlag;
	
	r64_t _mLx[10];
	r64_t _mLy[10];

	
public:
	GrFilterAllPass() noexcept : GrFilterAllPass(44100) {}
	GrFilterAllPass(i32_t sampleRate) noexcept;
	~GrFilterAllPass() noexcept;


    virtual r32_t getFreq() const noexcept override { return mFreq; }
    virtual void setFreq(r32_t freq) noexcept override;

    virtual r32_t getFeedback() const noexcept override { return mFeedbackAmount; }
    virtual void setFeedback(r32_t amount, bool phaseInverted) noexcept override;
	
    virtual i32_t getStageCount() const noexcept override { return mStageCount; }
    virtual void setStageCount(i32_t stageCount) noexcept override;
	
    bool getFeedbackPhaseInverted() const noexcept { return mFeedbackPhaseInverted; }


	virtual void reset() noexcept override;
	virtual r32_t process(r32_t input) noexcept override;
};



#endif  /* __GrFilterAllPass_h__ */
