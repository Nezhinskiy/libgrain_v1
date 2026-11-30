//
//  GrainAudioWaveSetDefinition.mm
//  Grain
//
//  Created by Roald Christesen on 30.05.15.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//


#include "GrainAudioWaveSetDefinition.h"

#include "Grain.h"
#include "GrainLog.h"
#include "GrainAudio.h"




GrainAudioWaveSetDefinition::GrainAudioWaveSetDefinition()
{
}



GrainAudioWaveSetDefinition::~GrainAudioWaveSetDefinition()
{
}





#pragma mark -
#pragma mark log

void GrainAudioWaveSetDefinition::writeLog(const char *name, int16_t indent, FILE *stream)
{
	GrainLog(stream, indent, "%s\n", name != nullptr ? name : "GrainAudioWaveSetDefinition");
	indent++;
	
//	GrainLog(stream, indent, "resolution: %d\n", resolution);
}
