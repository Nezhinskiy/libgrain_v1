//
//  GrainAudioWaveSoundDefinition.mm
//  Grain
//
//  Created by Roald Christesen on 30.05.15.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//


#include "GrainAudioWaveSoundDefinition.h"

#include "Grain.h"
#include "GrainLog.h"
#include "GrainAudio.h"
#include "GrainAudioBuffer.h"




GrainAudioWaveSoundDefinition::GrainAudioWaveSoundDefinition()
{
	audioBuffer = nullptr;

	for (int32_t i = 0; i < REGION_ARRAY_SIZE; i++)
		regionPtrArray[i] = nullptr;
}



GrainAudioWaveSoundDefinition::~GrainAudioWaveSoundDefinition()
{
}



void GrainAudioWaveSoundDefinition::setAudioBuffer(GrainAudioBuffer *audioBuffer)
{
	if (audioBuffer != this->audioBuffer)
	{
		this->audioBuffer = audioBuffer;
		
		for (int32_t i = 0; i < REGION_ARRAY_SIZE; i++)
			regionPtrArray[i] = nullptr;
	}
}




bool GrainAudioWaveSoundDefinition::isRegionIndex(int32_t regionIndex)
{
	return regionIndex >= 0 && regionIndex < REGION_ARRAY_SIZE;
}



bool GrainAudioWaveSoundDefinition::isRegionDefined(int32_t regionIndex)
{
	if (isRegionIndex(regionIndex))
		return regionPtrArray[regionIndex] != nullptr;
	return false;
}



bool GrainAudioWaveSoundDefinition::isRegionUsed(GrainAudioRegion *region)
{
	for (int32_t regionIndex = REGION_ATTACK; regionIndex <= REGION_RELEASE; regionIndex++)
	{
		if (regionPtrArray[regionIndex] == region)
			return true;
	}
	return false;
}



GrainAudioRegion *GrainAudioWaveSoundDefinition::getRegion(int32_t regionIndex)
{
	if (isRegionIndex(regionIndex))
		return regionPtrArray[regionIndex];
	return nullptr;
}



bool GrainAudioWaveSoundDefinition::compareRegion(int32_t regionIndex, GrainAudioRegion *region)
{
	if (isRegionIndex(regionIndex))
		return regionPtrArray[regionIndex] == region;
	return false;
}



bool GrainAudioWaveSoundDefinition::setRegion(int32_t regionIndex, GrainAudioRegion *region)
{
	if (isRegionUsed(region))
		return false;

	if (isRegionIndex(regionIndex))
	{
		if (regionPtrArray[regionIndex] != region)
		{
			regionPtrArray[regionIndex] = region;
			return true;
		}
	}

	return false;
}



bool GrainAudioWaveSoundDefinition::addWaveRegion(GrainAudioRegion *region)
{
	if (isRegionUsed(region))
		return false;

	for (int32_t regionIndex = REGION_WAVE1; regionIndex <= REGION_WAVE8; regionIndex++)
	{
		if (regionPtrArray[regionIndex] == nullptr)
		{
			regionPtrArray[regionIndex] = region;
			sortWaveRegions();
			return true;
		}
	}

	return false;
}



int GrainAudioWaveSoundDefinition::_compareWaveRegion(const void *regionPtr0, const void *regionPtr1)
{
	GrainAudioRegion *region0 = *(GrainAudioRegion **)regionPtr0;
	GrainAudioRegion *region1 = *(GrainAudioRegion **)regionPtr1;
	
	int64_t pos0 = region0 == nullptr ? INT64_MAX : region0->getLeft();
	int64_t pos1 = region1 == nullptr ? INT64_MAX : region1->getLeft();

	return (pos0 > pos1) ? 1 : (pos0 < pos1) ? -1 : 0;
}



void GrainAudioWaveSoundDefinition::sortWaveRegions()
{
	qsort((void *)&regionPtrArray[1], 8, sizeof(GrainAudioRegion *), GrainAudioWaveSoundDefinition::_compareWaveRegion);
}



bool GrainAudioWaveSoundDefinition::isRegionSet(int32_t regionIndex)
{
	return isRegionIndex(regionIndex) ? regionPtrArray[regionIndex] != nullptr : false;
}


bool GrainAudioWaveSoundDefinition::isAttackRegionSet() { return isRegionSet(REGION_ATTACK); }
bool GrainAudioWaveSoundDefinition::isReleaseRegionSet() { return isRegionSet(REGION_RELEASE); }



bool GrainAudioWaveSoundDefinition::canGetMoreWaves()
{
	for (int32_t regionIndex = REGION_WAVE1; regionIndex <= REGION_WAVE8; regionIndex++)
	{
		if (regionPtrArray[regionIndex] == nullptr)
			return true;
	}

	return false;
}








#pragma mark -
#pragma mark log

void GrainAudioWaveSoundDefinition::writeLog(const char *name, int16_t indent, FILE *stream)
{
	GrainLog(stream, indent, "%s\n", name != nullptr ? name : "GrainAudioWaveSoundDefinition");
	indent++;
	
//	GrainLog(stream, indent, "resolution: %d\n", resolution);
}
