//
//  GrainAudioWaveSoundDefinition.h
//  Grain
//
//  Created by Roald Christesen on 30.05.15.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//

#ifndef GrainAudioWaveSoundDefinition_h
#define GrainAudioWaveSoundDefinition_h



#include "Grain.h"



class GrainAudioBuffer;
class GrainAudioRegion;



class GrainAudioWaveSoundDefinition
{
public:
	enum
	{
		REGION_ATTACK,
		REGION_WAVE1,
		REGION_WAVE2,
		REGION_WAVE3,
		REGION_WAVE4,
		REGION_WAVE5,
		REGION_WAVE6,
		REGION_WAVE7,
		REGION_WAVE8,
		REGION_RELEASE,
		
		REGION_ARRAY_SIZE,
	};
	
private:
	GrainAudioBuffer *audioBuffer;
	GrainAudioRegion *regionPtrArray[REGION_ARRAY_SIZE];
	
	
public:
	GrainAudioWaveSoundDefinition();
	~GrainAudioWaveSoundDefinition();
	

	GrainAudioBuffer *getAudioBuffer() { return audioBuffer; }
	void setAudioBuffer(GrainAudioBuffer *audioBuffer);
	
	bool isRegionIndex(int32_t regionIndex);
	bool isRegionDefined(int32_t regionIndex);
	bool isRegionUsed(GrainAudioRegion *region);
	GrainAudioRegion *getRegion(int32_t regionIndex);
	bool compareRegion(int32_t regionIndex, GrainAudioRegion *region);
	bool setRegion(int32_t regionIndex, GrainAudioRegion *region);
	bool addWaveRegion(GrainAudioRegion *region);
	static int _compareWaveRegion(const void *regionPtr0, const void *regionPtr1);
	void sortWaveRegions();
	bool isRegionSet(int32_t regionIndex);
	bool isAttackRegionSet();
	bool isReleaseRegionSet();

	bool canGetMoreWaves();
	
	
	// log
	
	void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout);
};


#endif
