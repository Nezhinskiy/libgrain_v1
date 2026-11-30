//
//  GrainAudioPos.mm
//  GrainLib
//
//  Created by Roald Christesen on 19.07.15.
//  Copyright (c) 2015 Roald Christesen. All rights reserved.
//

#include "GrainAudioPos.h"



GrainAudioPos::GrainAudioPos() {
	ivBeat = 0;
	ivDistance = 0.0f;
}



GrainAudioPos::GrainAudioPos(real64_t pos) {
	set(pos);
}



GrainAudioPos::GrainAudioPos(int32_t beat, real32_t distance) {
	set(beat, distance);
}



void GrainAudioPos::set(real64_t pos) {
	ivBeat = (int32_t)pos;
	ivDistance = (real32_t)(pos - ivBeat);
	if (ivDistance < 0.0f) {
		ivBeat -= 1;
		ivDistance += 1.0f;
	}
}



void GrainAudioPos::set(int32_t beat, real32_t distance) {
	if (distance >= 1.0f) {
		beat += (int32_t)distance;
		distance -= (int32_t)distance;
	}
	else if (distance < 0.0f) {
		beat += (int32_t)distance - 1;
		distance = 1.0f + (distance - (int32_t)distance);
	}
	
	ivBeat = beat;
	ivDistance = distance;
}



void GrainAudioPos::add(real32_t value) {
	set(ivBeat, ivDistance + value);
}



real64_t GrainAudioPos::getPos() {
	return ivBeat + ivDistance;
}


