//
//  GrainPluck.h
//	GrainLib
//
//  Created by Roald Christesen on 13.03.16.
//
//

#ifndef __GrainPluck_h__
#define __GrainPluck_h__



#include "GrainTypes.h"
#include "Grain.h"
#include <stdlib.h>



class GrainAudioBuffer;
class GrainFilterButterworth;
class GrainFilterAllPass;



class GrainPluckDelayLine {
	
public:
	int32_t ivSampleRate;
	int32_t ivMaxLength;
	int32_t ivLength;
	int32_t ivIndex;
	int32_t ivLastIndex;
	real32_t *ivData;
	
public:
	GrainPluckDelayLine(int32_t sampleRate, int32_t maxLength);

	virtual void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout) const noexcept;

	void setLength(int32_t length);
	void set(real32_t *values, real32_t scale);
	real32_t access(int32_t relativeIndex);
	
	static int32_t lengthForFreq(int32_t ivSampleRate, real32_t freq) { return ivSampleRate / freq / 2 + 1; }

	void updateRight(real32_t v);
	void updateLeft(real32_t v);
};



class GrainPluck {
	
protected:
	int32_t ivSampleRate;
	real32_t ivAmplitude;
	real32_t ivFreq;
	real32_t ivLowestFreq;
	real32_t ivPickPos;
	real32_t ivPickupPos;
	real32_t ivDuration;
	
	int32_t ivSampleCount;
	int32_t ivDelayLineLength;
	int32_t ivMaxDelayLineLength;
	int32_t ivPickSampleIndex;
	int32_t ivPickupSampleIndex;
	
	GrainAudioBuffer *ivRenderBuffer;
	GrainPluckDelayLine *ivRightDelayLine;
	GrainPluckDelayLine *ivLeftDelayLine;
	
	GrainFilterButterworth *ivBridgeFilter;
	GrainFilterAllPass *ivBridgeAllPassFilter;
	GrainFilterButterworth *ivNutFilter;
	
public:
	GrainPluck(int32_t sampleRate, real32_t lowestFreq);

	virtual void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout) const noexcept;

	void setFreq(real32_t freq) { ivFreq = freq; }
	void setPickPos(real32_t pickPos) { ivPickPos = Grain::clampedReal32(pickPos, 0.0001f, 0.9999f); }
	void setPickupPos(real32_t pickupPos) { ivPickupPos = Grain::clampedReal32(pickupPos, 0.0001f, 0.9999f); }
	void setFilterFreq(real32_t bridgeLP, real32_t bridgeAP, real32_t nutHP);
	
	void setDelayLineLength(int32_t delayLineLength);
	void initString();
	real32_t nextSample();
	
	void resetBridge();
	void resetNut();
	real32_t bridgeReflection(real32_t v);
	real32_t nutReflection(real32_t v);
	
	void pluck(int32_t maxSampleCount, GrainAudioBuffer *outAudioBuffer);
};






#endif
