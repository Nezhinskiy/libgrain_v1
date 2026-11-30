//
//  GrainAudioInstrumentWave.h
//  GrainLab
//
//  Created by Roald Christesen on 18.05.15.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//

#ifndef __GrainAudioInstrumentWave_h__
#define __GrainAudioInstrumentWave_h__



#include "GrainAudioInstrument.h"
#include "GrainBezier.h"
#include "Grain.h"



class GrainAudioWave;
class GrainAudioBuffer;



class GrainAudioInstrumentWave : public GrainAudioInstrument {

public:
	enum {
		MAX_WAVE_COUNT = 64,
		MAX_WAVETABLE_SIZE = 128,

		MIN_PITCH = 0,
		MAX_PITCH = 127,
		PITCH_COUNT = 128,
		
		LOOP_MODE_FORWARD = 0,
		LOOP_MODE_BACKWARD,
		LOOP_MODE_BOTH,
		LOOP_MODE_RANDOM,

		LOOP_MODE_FIRST = LOOP_MODE_FORWARD,
		LOOP_MODE_LAST = LOOP_MODE_RANDOM
	};

	
private:
	GrainAudioWave *ivWavePtrArray[MAX_WAVE_COUNT];				// Pointers to the waveforms
	int32_t ivWaveCount = 0;

	int32_t ivWaveTableSize;
	int32_t ivWaveTableIndexArray[MAX_WAVETABLE_SIZE];
	real32_t ivWaveTableDurationArray[MAX_WAVETABLE_SIZE];		// Millisecond
	int32_t ivWaveTableLoopIndex;
	int16_t ivWaveTableLoopMode;

	GrainBezierCurve *ivPitchADSR = nullptr;
	GrainBezierCurve *ivAmplitudeADSR = nullptr;
	GrainBezierCurve *ivFilterFreqADSR = nullptr;
	GrainBezierCurve *ivFilterResonanceADSR = nullptr;
	GrainBezierCurve *ivLFO1FreqADSR = nullptr;
	GrainBezierCurve *ivLFO1DepthADSR = nullptr;
	GrainBezierCurve *ivLFO2FreqADSR = nullptr;
	GrainBezierCurve *ivLFO2DepthADSR = nullptr;

	GrainLUT1 *ivPitchLUT = nullptr;
	GrainLUT1 *ivAmplitudeLUT = nullptr;
	GrainLUT1 *ivFilterFreqLUT = nullptr;
	GrainLUT1 *ivFilterResonanceLUT = nullptr;
	GrainLUT1 *ivLFO1FreqLUT = nullptr;
	GrainLUT1 *ivLFO1DepthLUT = nullptr;
	GrainLUT1 *ivLFO2FreqLUT = nullptr;
	GrainLUT1 *ivLFO2DepthLUT = nullptr;

	
	GrainBezierCurve *ivKeyTrackingCurve = nullptr;

	
public:
	GrainAudioInstrumentWave(int32_t sampleRate) noexcept;
	virtual ~GrainAudioInstrumentWave() noexcept;

	
	virtual const char *getClassName() const noexcept { return "GrainAudioInstrumentWave"; }
	virtual GrainClassID getClassID() const noexcept { return GrainClassID::GrainAudioInstrumentWave; }
	virtual void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout) const noexcept;

	
	void _initSin1();	//
	void _initSaw1();	//

	
	grain_err_t addWave(int32_t resolution, int32_t *outIndex) noexcept;
	GrainAudioWave *getWave(int32_t index) const noexcept;

	grain_err_t initWaveTable(int16_t pitch);

	
	
	virtual void setAttackTime(real32_t value) noexcept;
	virtual void setDecayTime(real32_t value) noexcept;
	virtual void setReleaseTime(real32_t value) noexcept;

/*
	
	GrainBezierCurve *getPitchCurve() { return ivPitchADSR ? ivPitchADSR->getCurve() : nullptr; }
	GrainBezierCurve *getAmplitudeCurve() { return amplitudeADSR != nullptr ? amplitudeADSR->getCurve() : nullptr; }
	GrainBezierCurve *getFilterFreqCurve() { return filterFreqADSR != nullptr ? filterFreqADSR->getCurve() : nullptr; }
	GrainBezierCurve *getFilterResonanceCurve() { return filterResonanceADSR != nullptr ? filterResonanceADSR->getCurve() : nullptr; }
	GrainBezierCurve *getLFO1FreqCurve() { return lfo1FreqADSR != nullptr ? lfo1FreqADSR->getCurve() : nullptr; }
	GrainBezierCurve *getLFO1DepthCurve() { return lfo1DepthADSR != nullptr ? lfo1DepthADSR->getCurve() : nullptr; }
	GrainBezierCurve *getLFO2FreqCurve() { return lfo2FreqADSR != nullptr ? lfo2FreqADSR->getCurve() : nullptr; }
	GrainBezierCurve *getLFO2DepthCurve() { return lfo2DepthADSR != nullptr ? lfo2DepthADSR->getCurve() : nullptr; }
*/

	
	// Must override these

	virtual grain_err_t render(const GrainMusicRenderNote *renderNote, int32_t *outSampleCount) noexcept;
};


#endif
