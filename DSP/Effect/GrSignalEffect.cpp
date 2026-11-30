//
//  GrSignalEffect.cpp
//  GrLib
//
//  Created by Roald Christesen on 13.09.15.
//

#include "GrSignalEffect.h"
#include "GrSignal.h"



void GrSignalEffect::setMix(r32_t mix) noexcept {
	
	mMix = Gr::clampReal32(mix);
}



void GrSignalEffect::apply(GrSignal *signal) noexcept {

	if (signal)
		apply(signal, 0, signal->lastSampleIndex());
}



void GrSignalEffect::apply(GrSignal *signal, i32_t startIndex, i32_t endIndex) noexcept {

	if (signal) {
		for (i32_t i = 0; i < signal->channelCount(); i++)
			applyToChannel(signal, i, startIndex, endIndex);
	}
}

