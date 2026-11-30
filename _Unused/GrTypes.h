//
//  GrTypes.h
//  GrLib
//
//  Created by Roald Christesen on 15.06.12.
//  Copyright (c) 2012 Roald Christesen. All rights reserved.
//

#ifndef __GrTypes_h__
#define __GrTypes_h__


#include <stdint.h>
#include <stdlib.h>

#ifdef __cplusplus
#include <string>
#endif


	


	
	

class GrComponent;
class GrOb;
class GrMenu;
class GrTimer;
class GrRGB;
class GrHSV;
class GrView;



typedef void (*GrTimerAction)(GrTimer *timer, void *infoPtr);













/*
 *	GrClassID
 */
	
enum class GrClassID : int32_t {
	
	GrApp  = 0,

	GrOb,
	GrRefOb,

	GrArray,
	GrRefArray,
	GrPtrList,
	GrDynamicBuffer,
	GrRingBuffer,

	
	// Image
	
	GrImage,
	
	
	// Graphic
	
	GrFont,
	GrGradient,
	
	// Music
	
	GrMusicScore,
	GrMusicRenderNote,
	GrMusicRenderSegment,
	GrMusicScoreRenderer,
	
	// UI
	
	GrScreen,
	GrLook,
	GrMenu,

	// UI Component
	
	GrComponent,
	GrValueComponent,
	GrLabel,
	GrSeparator,
	GrButton,
	GrIconButton,
	GrStateSymbolButton,
	GrTransportButton,
	GrCheckBox,
	GrToggle,
	GrPopUpButton,
	GrTextField,
	GrKnob,
	GrColorWell,
	GrColorWheel,
	GrColorPaletteControl,
	GrGradientControl,
	GrSlider,
	GrProgressBar,
	GrAudioPositionControl,
	
	// UI View
	
	GrView,
	GrViewport,
	GrSplitView,
	GrScrollBar,
	GrScrollView,
	GrTableView,
	GrTableScrollAreaView,
	GrImageView,
	GrSignalView,
	GrSignalOverview,
	GrWaveView,
	GrPartialsView,
	GrBezierValueCurveView,
	GrAudioSampleMapView,
	GrAudioSampleSoundsTable,
	GrMusicScoreView,
	GrMusicSegmentView,
	GrModularSynthView,
	
	
	// Window
	
	GrWindow,
	GrAudioSampleMapEditorWindow,
	
	// DSP

	GrSignal,
	GrSignalRegion,
	GrWave,
	GrRGBLUT1,
	GrLUT2,
	GrLUT3,
	GrPartials,
	GrADSR,
	
	
	// Audio
	
	GrAudioFile,
	GrAudioPlayer,
	GrAudioDeviceSelector,
	GrAudioTuning,
	GrAudioPositionSystem,
	GrAudioInstrument,
	GrAudioSampleMap,
	GrModularSynth,
	GrSynthModule,
	GrSynthWire,
	GrSynthMainMixer,
	GrSynthMixer,
	GrSynthWaveOSC,
	GrSynthTrackingCurve,
	GrSynthSampler,
	GrSynthRandom,
	GrSynthOSC,
	GrSynthNoise,
	GrSynthModulation,
	GrSynthLFO,
	GrSynthGrainOSC,
	GrSynthFormantFilter,
	GrSynthFilter,
	GrSynthFFTFilter,
	GrSynthEnv,
	GrSynthEnsembleOSC,
	GrSynthConvolver,
	GrSynthCombine,
	GrSynthBlender,
	GrSynthAmp,
	GrSynthADSR,
	
	
	// Movie
	
	GrMovieFile,
	GrMovieDecoder,
	GrMovieFrame,
	GrQTMovieDecoder,
	GrFFmpegMovieDecoder,

	
	// File
	
	GrFile,
};


	
	
#endif
