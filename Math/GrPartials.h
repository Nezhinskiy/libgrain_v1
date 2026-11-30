//
//  GrPartials.h
//  GrLib
//
//  Created by Roald Christesen on 24.03.14.
//

#ifndef __GrPartials_h__
#define __GrPartials_h__

#include "GrRefOb.h"



class GrFreqRange;
class GrBezierValueCurve;
class GrEQ21;



class GrPartials : public GrRefOb {

	friend class GrSignal;

public:
	enum {
		MODE_AMPLITUDE = 0,
		MODE_PHASE
	};
		
private:
	i32_t mResolution = 0;
	r32_t *mAmplitudeData = nullptr;
	r32_t *mPhaseData = nullptr;
	size_t mDataSize = 0;
	bool mUseExternMem = false;
	
public:
	GrPartials(i32_t resolution) noexcept;
	GrPartials(i32_t resolution, r32_t *mem) noexcept;
	GrPartials(const GrPartials &partials) noexcept;
	virtual ~GrPartials() noexcept;
	
	virtual const char *className() const noexcept override { return "GrPartials"; }

	static i32_t dataSize(i32_t resolution) noexcept { return resolution * 2; }
	
	

	i32_t resolution() const noexcept { return mResolution; }

	bool hasData() const noexcept { return mAmplitudeData != nullptr; }
	bool isPartial(i32_t index) const noexcept { return index >= 0 && index < mResolution; }

	void partialAtIndex(i32_t index, r32_t &outAmplitude, r32_t &outPhase) const noexcept;
	r32_t amplitudeAtIndex(i32_t index) const noexcept;
    r32_t amplitudeLerpAtIndex(r32_t index) const noexcept;
    r32_t amplitudeLerpNormalizedAtIndex(r32_t t) const noexcept;
	void scaleAmplitudeAtIndex(i32_t index, r32_t scale) noexcept;
	r32_t phaseAtIndex(i32_t index) const noexcept;
	r32_t maxAmplitude() const noexcept;

	r32_t valueAtIndex(i32_t index, i16_t mode) const noexcept;


	void clear() noexcept;
	void clearAmplitudes() noexcept;
	void setAmplitudes(r32_t value) noexcept;
	void clearPhases() noexcept;
	void setPhases(r32_t value) noexcept;
	void sawtooth() noexcept;
	void square() noexcept;

	void setValueAtIndex(i32_t index, r32_t value, i16_t mode) noexcept;
	void setPartialAtIndex(i32_t index, r32_t amplitude, r32_t phase) noexcept;
	void setPartialsInRange(i32_t startIndex, i32_t endIndex, r32_t amplitude, r32_t phase) noexcept;
	void setAllPartials(r32_t amplitude, r32_t phase) noexcept;
	void setAmplitudeAtIndex(i32_t index, r32_t value) noexcept;
	void setAmplitudesInRange(i32_t startIndex, i32_t endIndex, r32_t value) noexcept;
	void setAllAmplitudes(r32_t value) noexcept;
	void setAllAmplitudes(const r32_t *values) noexcept;
	void addAmplitudeAtIndex(i32_t index, r32_t value) noexcept;
	void setPhaseAtIndex(i32_t index, r32_t value) noexcept;
	void rotatePhaseAtIndex(i32_t index, r32_t amount) noexcept;
	void setPhasesInRange(i32_t startIndex, i32_t endIndex, r32_t value) noexcept;
	void setAllPhases(r32_t value) noexcept;


	bool set(const GrPartials *partials) noexcept;
	bool mul(const GrPartials *partials) noexcept;
	bool complexMultiply(const GrPartials *partials) noexcept;
	bool add(const GrPartials *partials) noexcept;
	bool octaveUp() noexcept;
	bool interpolate(i32_t firstIndex, i32_t lastIndex, i16_t mode) noexcept;

	void normalizeAmplitude() noexcept;
	
	void setByFreqRange(const GrFreqRange &freqRange, i32_t sampleRate, r32_t amount = 1) noexcept;
	void setByBezierValueCurve(GrBezierValueCurve *bezierValueCurve, i32_t sampleRate, r32_t amount = 1, r32_t shift = 0) noexcept;
	void setByEQ21(const GrEQ21 &eq) noexcept;
};



#endif  /* __GrPartials_h__ */
