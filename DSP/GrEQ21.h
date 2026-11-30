//
//  GrEQ21.h
//	GrLib
//
//  Created by Roald Christesen on 30.01.18.
//  Copyright 2018 Roald Christesen. All rights reserved.
//

#ifndef __GrEQ21_h__
#define __GrEQ21_h__

#include "Gr.h"



class GrFreqRange;



class GrEQ21 {

public:
	enum {
		BAND_COUNT = 21,
		LAST_BAND_INDEX = BAND_COUNT - 1
	};
	
protected:
	r32_t mLevels[BAND_COUNT];
	static i32_t gFrequencies[BAND_COUNT];
	
public:
	GrEQ21() noexcept;
	

	r32_t getLevel(i32_t bandIndex) const noexcept { return isBandIndex(bandIndex) ? mLevels[bandIndex] : 0.0; }
	bool isBandIndex(i32_t bandIndex) const noexcept { return bandIndex >= 0 && bandIndex < BAND_COUNT; }
	
	void setLevel(i32_t bandIndex, r32_t level) noexcept;
	void addLevel(i32_t bandIndex, r32_t level) noexcept;
	void mulLevel(i32_t bandIndex, r32_t level) noexcept;
		
	void add(const GrEQ21 &eq) noexcept;
	void mul(const GrEQ21 &eq) noexcept;
		
	static void getFreqRange(i32_t bandIndex, GrFreqRange &outFreqRange) noexcept;
};



#endif
