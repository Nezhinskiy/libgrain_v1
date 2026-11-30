//
//  GrFilter.h
//	GrLib
//
//  Created by Roald Christesen on 16.09.15.
//

/**
 *  @brief Superclass for implementing DSP filters.
 *
 *  The GrFilter class serves as a base class for implementing digital signal processing (DSP) filters. It encapsulates common functionality related to filter management, customization, and parameter changes.
 *
 *  A digital filter is a mathematical algorithm or software component used to modify or manipulate digital signals. It operates on discrete-time signals, represented as a sequence of discrete samples or values.
 *
 *  The primary purpose of a digital filter is to modify the characteristics of a signal by selectively attenuating or amplifying specific frequencies or frequency ranges.
 */


#ifndef __GrFilter_h__
#define __GrFilter_h__

#include "GrRefOb.h"
#include <math.h>



class GrFilter : public GrRefOb {

protected:
	i32_t mSampleRate = 44100;      //!< Samples per sesond, importent for many filter functions
    bool mInverted = false;         //!< Determines whether the filtered output is subtracted or added to the original input
	bool mValid = true;             //!< If set to true, the filter is invalid an must not be used
	
	r64_t _mPiDividedBySampleRate = M_PI / 44100.0f;
	r64_t _mNyquistFreq = 22050.0f;
	bool _mHasResonance = false;    //!< If set to true, the filter has a resonance parameter
	bool _mHasRange = false;        //!< If set to true, the filter has a range parameter

public:
	GrFilter(i32_t sampleRate) noexcept {
		setSampleRate(sampleRate);
	}

	~GrFilter() noexcept {}


	i32_t getSampleRate() const noexcept { return mSampleRate; }
    void setSampleRate(i32_t sampleRate) noexcept {
        mSampleRate = sampleRate < 1 ? 1 : sampleRate;
        _mNyquistFreq = 0.5 * mSampleRate;
        _mPiDividedBySampleRate = M_PI / mSampleRate;
    }


    virtual i32_t getOutputDelay() const noexcept { return 0; }

	bool isInverted() const noexcept { return mInverted; }
    void setInverted(bool inverted) noexcept { mInverted = inverted; }

    bool isValid() const noexcept { return mValid; }

	virtual bool hasResonance() noexcept { return _mHasResonance; }
	virtual bool hasFreqRange() noexcept { return _mHasRange; }
	
    virtual r32_t getFreq() const noexcept { return 1000.0f; }
	virtual void setFreq(r32_t freq) noexcept {}
    virtual void setFreq(r32_t freq, r32_t resonance) noexcept { setFreq(freq); }
	virtual void setFreqRange(r32_t lowFreq, r32_t highFreq) noexcept {}

    virtual r32_t getFeedback() const noexcept { return 0.0f; }
    virtual void setFeedback(r32_t amount, bool phaseInverted) noexcept {};

    virtual i32_t getStageCount() const noexcept { return 0; }
    virtual void setStageCount(i32_t stageCount) noexcept {};
    

    /**
     *  @brief Resets the filter state for processing a new signal.
     *
     *  This method is intended to be implemented by derived classes.
     *  It should reset any internal state variables or buffers used by the filter.
     */
	virtual void reset() noexcept {}
    

    /**
     *  @brief Process a single sample through the filter.
     *
     *  This method is intended to be implemented by derived classes. It should be called
     *  sequentially for each sample to be processed.
     *
     *  @param input A single input sample to be filtered.
     *  @return The filtered output sample.
     */
	virtual r32_t process(r32_t input) noexcept { return 0; }
    
    

    // Utilities
    
    inline static r32_t saturate(r32_t input) {
        return 0.5f * (std::fabs(input + 0.95f) - std::fabs(input - 0.95f));
    }

    inline static r32_t saturate(float input, float threshold) {
      return 0.5 * (std::fabs(input + threshold) - std::fabs(input - threshold));
    }

    inline static r32_t limit(r32_t input, r32_t bound) {
        if (input < 0.0) {
            return -limit(-input, bound);
        }
        r32_t v = bound - input;
        return bound - (v + std::fabs(v)) * 0.5;
    }

    inline static r32_t lerp(r32_t a, r32_t b, r32_t f) {
        return (1.0f - f) * a + f * b;
    }
};



#endif  /* __GrFilter_h__ */
