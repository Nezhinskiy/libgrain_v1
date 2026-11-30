//
//  GrUniformRand.cpp
//  GrLib
//
//  Created by Roald Christesen on 02.02.18.
//

#include "GrUniformRand.h"



void GrUniformRand::setUp(r64_t min, r64_t max) noexcept {
	
	auto seed = std::chrono::system_clock::now().time_since_epoch().count();
	_mGenerator.seed((unsigned int)seed);
	
	if (min > max) {
		r64_t temp = min;
		min = max;
		max = temp;
	}
	
	_mUniform = std::uniform_real_distribution<r64_t>(min, max);
}

