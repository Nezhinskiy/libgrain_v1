//
//  GrainAudioPos.h
//  GrainLib
//
//  Created by Roald Christesen on 19.07.15.
//  Copyright (c) 2015 Roald Christesen. All rights reserved.
//

#ifndef __GrainAudioPos_h__
#define __GrainAudioPos_h__



#include "GrainTypes.h"
#include "GrainObject.h"



class GrainAudioPos {

public:
	int32_t ivBeat;
	real32_t ivDistance;


public:
	GrainAudioPos();
	GrainAudioPos(real64_t pos);
	GrainAudioPos(int32_t beat, real32_t distance);

	void set(real64_t pos);
	void set(int32_t beat, real32_t distance);
	void add(real32_t value);
	
	real64_t getPos();
};



#endif
