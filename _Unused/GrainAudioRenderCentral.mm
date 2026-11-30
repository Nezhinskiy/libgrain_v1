//
//  GrainAudioRenderCentral.mm
//  Grain
//
//  Created by Roald Christesen on 18.05.16.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//

#include "GrainAudioRenderCentral.h"
#include "GrainMusicRenderSegment.h"
#include "GrainAudioBuffer.h"
#include "GrainMusicNote.h"
#include "GrainAudioInstrument.h"
#include "GrainAudio.h"
#include "Grain.h"
#include "GrainLog.h"




GrainAudioRenderCentral::GrainAudioRenderCentral() noexcept : GrainRefOb() {

}



GrainAudioRenderCentral::~GrainAudioRenderCentral() noexcept {

}



void GrainAudioRenderCentral::writeLog(const char *name, int16_t indent, FILE *stream) const noexcept {

	GrainRefOb::writeLog(name ? name : "GrainAudioRenderCentral", indent, stream);
	
	GrainLog log(stream, indent);
	
//	log.int64("ivStartPos", ivStartPos);
}




