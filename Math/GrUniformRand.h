//
//  GrUniformRand.h
//	GrLib
//
//  Created by Roald Christesen on 02.02.18.
//

#ifndef __GrUniformRand_h__
#define __GrUniformRand_h__



#include "Gr.h"
#include <random>
#include <cmath>
#include <chrono>



class GrUniformRand {

protected:
	std::mt19937 _mGenerator;
	std::uniform_real_distribution<r64_t> _mUniform;
	
public:
	GrUniformRand() noexcept { setUp(0.0, 1.0); }
	GrUniformRand(r64_t min, r64_t max) noexcept { setUp(min, max); }

	void setUp(r64_t min, r64_t max) noexcept;
	
	r64_t next() noexcept { return _mUniform(_mGenerator); }
};



#endif  /* __GrUniformRand_h__ */
