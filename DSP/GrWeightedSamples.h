//
//  GrWeightedSamples.h
//  GrLib
//
//  Created by Roald Christesen on 19.03.15.
//

#ifndef __GrWeightedSamples_h__
#define __GrWeightedSamples_h__

#include "Gr.h"



class GrBezier;



class GrWeightedSamples {

public:
	enum {
		MIN_RESOLUTION = 2,
		MAX_RESOLUTION = INT32_MAX
	};
	
	enum {
		ERR_RESOLUTION_NOT_ALLOWED = Gr::ERR_SPECIFIC
	};
	
private:
	i32_t mResolution = 0;
	i32_t mMaxResolution = 0;
	r32_t *mSamples = nullptr;
	r32_t *mWeights = nullptr;
	bool mUseExternMem = false;

	
public:
	GrWeightedSamples(i32_t resolution) noexcept;
	GrWeightedSamples(i32_t resolution, r32_t *mem) noexcept;
	~GrWeightedSamples() noexcept;

	
	// Get

	i32_t getResolution() const noexcept { return mResolution; }
	const r32_t *getSamplesPtr() const noexcept { return mSamples; }
	const r32_t *getWeightsPtr() const noexcept { return mWeights; }
	r32_t getSample(i32_t index) const noexcept;
	r32_t getWeight(i32_t index) const noexcept;
	void getMinMaxY(r32_t *outMinY, r32_t *outMaxY) const noexcept;


	// Set

	void clear() noexcept;
	gr_err_t setResolution(i32_t resolution) noexcept;
	void setSample(i32_t index, r32_t value) noexcept;
	void setWeight(i32_t index, r32_t weight) noexcept;
	void addSample(r32_t value, i32_t index, i32_t resolution) noexcept;
	void addWeightedSample(i32_t index, r32_t value, r32_t weight) noexcept;
	void addBezier(const GrBezier &bezier, i32_t bezierResolution) noexcept;
	
	
	//
	
	void finish() noexcept;
	r32_t lookUp(r32_t t) const noexcept;
	
};



#endif  /* __GrWeightedSamples_h__ */
