//
//  GrSignalEffect.h
//  GrLib
//
//  Created by Roald Christesen on 13.09.15.
//

#ifndef __GrSignalEffect_h__
#define __GrSignalEffect_h__

#include "GrRefOb.h"



class GrSignal;



class GrSignalEffect : public GrRefOb {

protected:
	r32_t mMix = 0.5f;


public:
	GrSignalEffect() noexcept {}
	~GrSignalEffect() noexcept {}
	

	void setMix(r32_t mix) noexcept;
	
	void apply(GrSignal *signal) noexcept;
	void apply(GrSignal *signal, i32_t startIndex, i32_t endIndex) noexcept;
	
	virtual void applyToChannel(GrSignal *signal, i16_t channel, i32_t startIndex, i32_t endIndex) noexcept {}
};



#endif  /* __GrSignalEffect_h__ */
