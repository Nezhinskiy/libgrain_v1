//
//  GrRGBLUT1.h
//  GrLib
//
//  Created by Roald Christesen on 05.02.14.
//

#ifndef __GrRGBLUT1_h__
#define __GrRGBLUT1_h__

#include "Gr.h"
#include "GrRefOb.h"



class GrGradient;
class GrRGB;



class GrRGBLUT1 : public GrRefOb {

public:
	enum {
		MIN_RESOLUTION = 2,
		MAX_RESOLUTION = 8192,
		DEFAULT_RESOLUTION = 512
	};
	
private:
	i32_t mResolution = 0;
	i32_t mMaxResolution = 0;
	i32_t mMaxIndex = 0;
	GrRGB *mSamples = nullptr;
	
	
public:
	GrRGBLUT1(i32_t resolution) noexcept;
	~GrRGBLUT1() noexcept;

	virtual const char *className() const noexcept { return "GrRGBLUT1"; }

	
	i32_t getResolution() const noexcept { return mResolution; }
	i32_t getMaxResolution() const noexcept { return mMaxResolution; }
	i32_t getMaxIndex() const noexcept { return mMaxIndex; }
	const GrRGB *getSamplesPtr() const noexcept { return mSamples; }
	GrRGB *getMutableSamplesPtr() const noexcept { return mSamples; }

	bool setResolution(i32_t resolution) noexcept;
	bool shrink() noexcept;
	void updateByGradient(GrGradient *gradient) noexcept;
	void smooth() noexcept;
	void lookUp(r32_t pos, GrRGB &outColor) const noexcept;
};



#endif  /* __GrRGBLUT1_h__ */
