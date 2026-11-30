//
//  GrainAudioInstrumentNoise.h
//  Grain
//
//  Created by Roald Christesen on 25.04.15.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//

#ifndef __GrainAudioInstrumentNoise_h__
#define __GrainAudioInstrumentNoise_h__



#include "GrainAudioInstrument.h"
#include "Grain.h"



class GrainAudioWave;
class GrainAudioBuffer;



class GrainAudioInstrumentNoise : public GrainAudioInstrument {

private:

public:
	GrainAudioInstrumentNoise(int32_t sampleRate) noexcept;
	virtual ~GrainAudioInstrumentNoise() noexcept {}

	virtual const char *getClassName() const noexcept { return "GrainAudioInstrumentNoise"; }
	virtual GrainClassID getClassID() const noexcept { return GrainClassID::GrainAudioInstrumentNoise; }
	virtual void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout) const noexcept;
	
	
	// Must override these

	virtual grain_err_t render(const GrainMusicRenderNote *renderNote, int32_t *outSampleCount) noexcept;
};


#endif
