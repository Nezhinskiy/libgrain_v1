//
//  GrainAudioInstrumentDrums.mm
//  GrainLab
//
//  Created by Roald Christesen on 14.05.15.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//


#include "GrainAudioInstrumentDrums.h"

#include "Grain.h"
#include "GrainLog.h"
#include "GrainAudio.h"
#include "GrainAudioRenderNote.h"
#include "GrainAudioNote.h"
#include "GrainAudioBuffer.h"
#include "GrainAudioWave.h"
#include "GrainAudioPartials.h"
#include "GrainBezier.h"



GrainAudioInstrumentDrumsSound::GrainAudioInstrumentDrumsSound()
{
	init();
}



GrainAudioInstrumentDrumsSound::~GrainAudioInstrumentDrumsSound()
{
	free(name);
	GRAIN_RELEASE(audioBuffer);
}



void GrainAudioInstrumentDrumsSound::set(GrainAudioInstrumentDrumsSoundFile *drumSoundFile)
{
	triggerPitch = drumSoundFile->triggerPitch;
	groupID = drumSoundFile->groupID;
	name = strdup(drumSoundFile->name);
	audioBuffer = GrainAudioBuffer::createFromFile(drumSoundFile->filePath, GrainDataType::Int16);
}


void GrainAudioInstrumentDrumsSound::init()
{
	triggerPitch = -1;		// Undefined
	groupID = 0;
	name = nullptr;
	audioBuffer = nullptr;
}


GrainAudioInstrumentDrums::GrainAudioInstrumentDrums(int32_t sampleRate) : GrainAudioInstrument(sampleRate)
{
	GrainAudioInstrumentDrumsSoundFile drumSoundFiles[] =
	{
		{	35, 0, (char *)"Acoustic Bass Drum",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/BassDrums1/bassdrum12.wav" },
		{	36, 0, (char *)"Bass Drum 1",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/BassDrums2/bassdrum51.wav" },
		{	37, 0, (char *)"Side Stick",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/SnareDrums4/snaredrum169.wav" },
		{	38, 0, (char *)"Acoustic Snare",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/SnareDrums1/snaredrum2.wav" },
		{	39, 0, (char *)"Hand Clap",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/FreeDrumKits.net - Chris Brown Drum Kit/Trapaholic Claps/Trapaholic Clap (15).wav" },
		{	40, 0, (char *)"Electric Snare",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/FreeDrumKits.net - Chris Brown Drum Kit/Trapaholic Snares/Trapaholic Snare (14).wav" },
		{	41, 0, (char *)"Low Floor Tom",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/TomTomDrums/tomtomdrum10.wav" },
		{	42, 1, (char *)"Closed Hi-Hat",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/HiHats1/hihat29.wav" },
		{	43, 0, (char *)"High Floor Tom",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/TomTomDrums/tomtomdrum9.wav" },
		{	44, 1, (char *)"Pedal Hi-Hat",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/HiHats1/hihat31.wav" },
		{	45, 0, (char *)"Low Tom",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/TomTomDrums/tomtomdrum8.wav" },
		{	46, 1, (char *)"Open Hi-Hat",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/HiHats1/hihat30.wav" },
		{	47, 0, (char *)"Low-Mid Tom",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/TomTomDrums/tomtomdrum7.wav" },
		{	48, 0, (char *)"Hi-Mid Tom",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/TomTomDrums/tomtomdrum6.wav" },
		{	49, 0, (char *)"Crash Cymbal 1",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/Cymbals1/cymbal8.wav" },
		{	50, 0, (char *)"High Tom",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/TomTomDrums/tomtomdrum1.wav" },
		{	51, 0, (char *)"Ride Cymbal 1",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/Cymbals1/cymbal9.wav" },
		{	52, 0, (char *)"Chinese Cymbal",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/Cymbals2/cymbalcrash9.wav" },
		{	53, 0, (char *)"Ride Bell",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/Cymbals1/cymbal9.wav" },
		{	54, 0, (char *)"Tambourine",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/Tambourines/tambourine1.wav" },
		{	55, 0, (char *)"Splash Cymbal",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/Cymbals2/cymbalcrash3.wav" },
		{	56, 0, (char *)"Cowbell",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/Cowbells/cowbell1.wav" },
		{	57, 0, (char *)"Crash Cymbal 2",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/Cymbals1/cymbal3.wav" },
		{	58, 0, (char *)"Vibraslap",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/Rattles/rattle10.wav" },
		{	59, 0, (char *)"Ride Cymbal 2",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/Cymbals1/cymbal9.wav" },
		{	60, 0, (char *)"Hi Bongo",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/Bongos/bongo3.wav" },
		{	61, 0, (char *)"Low Bongo",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/Bongos/bongo1.wav" },
		{	62, 2, (char *)"Mute Hi Conga",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/Congas/conga4.wav" },
		{	63, 2, (char *)"Open Hi Conga",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/Congas/conga3.wav" },
		{	64, 0, (char *)"Low Conga",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/Congas/conga1.wav" },
		{	65, 0, (char *)"High Timbale",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/Congas/conga9.wav" },
		{	66, 0, (char *)"Low Timbale",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/Congas/conga10.wav" },
		{	67, 0, (char *)"High Agogo",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/FreeDrumKits.net - Chris Brown Drum Kit/Trapaholic Snaps/Trapaholic Snap (1).wav" },
		{	68, 0, (char *)"Low Agogo",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/FreeDrumKits.net - Chris Brown Drum Kit/Trapaholic Snaps/Trapaholic Snap (2).wav" },
		{	69, 0, (char *)"Cabasa",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/FreeDrumKits.net - Chris Brown Drum Kit/Trapaholic Snaps/Trapaholic Snap (5).wav" },
		{	70, 0, (char *)"Maracas",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/FreeDrumKits.net - Chris Brown Drum Kit/Trapaholic Snaps/Trapaholic Snap (4).wav" },
		{	71, 3, (char *)"Short Whistle",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/Cymbals1/cymbal9.wav" },
		{	72, 3, (char *)"Long Whistle",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/Cymbals1/cymbal9.wav" },
		{	73, 4, (char *)"Short Guiro",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/Cymbals1/cymbal9.wav" },
		{	74, 4, (char *)"Long Guiro",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/Cymbals1/cymbal9.wav" },
		{	75, 0, (char *)"Claves",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/Cymbals1/cymbal9.wav" },
		{	76, 0, (char *)"Hi Wood Block",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/Cymbals1/cymbal9.wav" },
		{	77, 0, (char *)"Low Wood Block",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/Cymbals1/cymbal9.wav" },
		{	78, 5, (char *)"Mute Cuica",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/Cymbals1/cymbal9.wav" },
		{	79, 5, (char *)"Open Cuica",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/Cymbals1/cymbal9.wav" },
		{	80, 6, (char *)"Mute Triangle",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/Cymbals1/cymbal9.wav" },
		{	81, 6, (char *)"Open Triangle",
			(char *)"/Volumes/Data/Musik/MIDI and Sound/Samples/DrumSamples/Cymbals1/cymbal9.wav" },
		{	-1, 0, nullptr, nullptr },
	};


	for (int32_t i = 0; i < SOUND_IN_SET_COUNT; i++)
		sounds[i].init();


	int32_t i = 0;
	while (drumSoundFiles[i].triggerPitch >= 0)
	{
		int32_t triggerPitch = drumSoundFiles[i].triggerPitch;
		if (triggerPitch >= LOWEST_SOUND_PITCH && triggerPitch <= HIGHEST_SOUND_PITCH)
		{
			int32_t soundIndex = triggerPitch - LOWEST_SOUND_PITCH;
			if (soundIndex >= 0 && soundIndex <= SOUND_IN_SET_COUNT)
				sounds[soundIndex].set(&drumSoundFiles[i]);
		}
		i++;
	}
}



grain_err_t GrainAudioInstrumentDrums::render(GrainAudioRenderNote *renderNote, int32_t *outSampleCount)
{
	GrainAudioNote *note = renderNote->getNote();
	if (note == nullptr)
		return SERR_NO_NOTE;

	GrainAudioBuffer *renderBuffer = renderNote->getRenderBuffer();
	if (renderBuffer == nullptr)
		return SERR_NO_RENDER_BUFFER;


	int64_t notePos, noteDuration;
	note->getPosAndDuration(&notePos, &noteDuration);



	// TODO: transform timing to Score

//	int32_t sampleRate = renderBuffer->getSampleRate();
//	real32_t freqScale = renderNote->getFreqScale();
//	real32_t minFreq = renderNote->getMinFreq();


	int32_t pitch = round(note->getPitch());
	int32_t soundIndex = pitch - LOWEST_SOUND_PITCH;
	
//	printf("soundIndex: %d, pitch: %d, pos: %lld, duration: %lld\n", soundIndex, pitch, notePos, noteDuration);
	if (soundIndex < 0 || soundIndex >= SOUND_IN_SET_COUNT)
	{
		*outSampleCount = 0;
		return Grain::SUCCESS;	// TODO: Is this an error?
	}
	
	
	GrainAudioBuffer *audioBuffer = sounds[soundIndex].audioBuffer;
	if (audioBuffer == nullptr)
	{
		*outSampleCount = 0;
		return Grain::SUCCESS;
	}

	int64_t samplesNeeded = audioBuffer->getSampleCount();
	int32_t bufferLength = (int32_t)samplesNeeded;

	
	if (renderBuffer->growIfNeeded(bufferLength))
		return SERR_UBABLE_TO_GROW_RENDER_BUFFER;

//	GrainLUT1 *pitchLUT = renderNote->getPitchLUT();
//	pitchLUT->setResolution(bufferLength);


	renderBuffer->clear();
	renderBuffer->copyAll(audioBuffer, 0, 0);
	real32_t a = GrainAudio::levelToAmplitude(note->velocity);
	renderBuffer->scale(a);

	
	*outSampleCount = audioBuffer->getSampleCount();
	
	return Grain::ERR_NONE;
}



#pragma mark -
#pragma mark log

void GrainAudioInstrumentDrums::writeLog(const char *name, int16_t indent, FILE *stream)
{
	GrainLog(stream, indent, "%s\n", name != nullptr ? name : "GrainAudioInstrumentDrums");
	indent++;
}


