//
//  GrainAudioInstrumentWavesView.h
//  Grain
//
//  Created by Roald Christesen on 30.05.15.
//  Copyright 2015 Roald Christesen. All rights reserved.
//


#ifndef GrainAudioInstrumentWavesView_h
#define GrainAudioInstrumentWavesView_h


#include "GrainVec2.h"
#include "GrainNSView.h"



class GrainAudioInstrumentWave;



@interface GrainAudioInstrumentWavesView : GrainNSView
{
	GrainAudioInstrumentWave *_instrument;
}


- (id)initForUI:(GrainRect)rect;

- (void)setInstrument:(GrainAudioInstrumentWave *)instrument;


@end



#endif
