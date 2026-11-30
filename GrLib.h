//
//  GrLib.h
//  GrLib
//
//  Created by Roald Christesen on 09.02.15.
//

#import <Cocoa/Cocoa.h>

//! Project version number for GrLib.
FOUNDATION_EXPORT double GrLibVersionNumber;

//! Project version string for GrLib.
FOUNDATION_EXPORT const unsigned char GrLibVersionString[];




#import <Gr.h>


// Audio

#include <GrAudio.h>
#include <GrAudioDeviceController.h>
#include <GrAudioDeviceSelector.h>
#include <GrAudioPlayer.h>
#include <GrAudioRecorder.h>
#include <GrAudioSampleMap.h>
#include <GrAudioSampleSound.h>
#include <GrAudioTuning.h>
#include <GrAudioSpatSys.h>


// Audio > Instruments

#include <GrAudioInstrument.h>
#include <GrModularSynth.h>
#include <GrSynthADSR.h>
#include <GrSynthAmp.h>
#include <GrSynthBlender.h>
#include <GrSynthCombine.h>
#include <GrSynthConvolver.h>
#include <GrSynthEnsembleOsc.h>
#include <GrSynthEnv.h>
#include <GrSynthFFTFilter.h>
#include <GrSynthFilter.h>
#include <GrSynthFormantFilter.h>
#include <GrSynthGrainOsc.h>
#include <GrSynthLFO.h>
#include <GrSynthMainMixer.h>
#include <GrSynthMixer.h>
#include <GrSynthModulation.h>
#include <GrSynthModule.h>
#include <GrSynthNoise.h>
#include <GrSynthOsc.h>
#include <GrSynthRandom.h>
#include <GrSynthSampler.h>
#include <GrSynthTrackingCurve.h>
#include <GrSynthWaveOsc.h>
#include <GrSynthWire.h>


// App

#include <GrApp.h>

// Core

#include <GrHardware.h>
#include <GrSHA256.h>
#include <GrMemFixedSizePool.h>
#include <GrMessage.h>
#include <GrOSXUtils.h>
#include <GrUtils.h>


// DSP

#include <GrADSR.h>
#include <GrEnvelopeFollower.h>
#include <GrEQ21.h>
#include <GrFFT.h>
#include <GrFreqRange.h>
#include <GrLevelCurve.h>
#include <GrLUT1.h>
#include <GrLUT2.h>
#include <GrLUT3.h>
#include <GrPartials.h>
#include <GrNoise.h>
#include <GrPerlinNoise.h>
#include <GrOpenSimplexNoise.h>
#include <GrRGBLUT1.h>
#include <GrSignal.h>
#include <GrSmoothValue.h>
#include <GrTapTempo.h>
#include <GrWave.h>
#include <GrWeightedSamples.h>


// DSP > Effect

#include <GrSignalChorus.h>
#include <GrSignalEffect.h>


// DSP > Filter

#include <GrFilter.h>
#include <GrFilterAllPass.h>
#include <GrFilterBandPass.h>
#include <GrFilterButterworth.h>
#include <GrFilterLP.h>
#include <GrFilterLadder.h>


// Geo

#include <GrGeo.h>
#include <GrGeoShape.h>


// Extern


// Extern > Korg

// #include <GrKorgSyro.h>  Todo:!


// File

#include <GrFile.h>
#include <GrConfigFile.h>
#include <GrDataFile.h>
#include <GrDBaseFile.h>
#include <GrSignalFile.h>
#include <GrTTFFile.h>
#include <GrSVGFile.h>
#include <GrTiffFile.h>
#include <GrShapeFile.h>
#include <GrWavefrontObjFile.h>
#include <GrXYZFile.h>


// Graphic

#include <GrFont.h>
#include <GrGradient.h>
#include <GrGraphicCompoundPath.h>
#include <GrGraphicContext.h>
#include <GrGraphicPath.h>
#include <GrGraphicPathPoint.h>
#include <GrStrokeStyle.h>


// Image

#include <GrIcon.h>
#include <GrImage.h>
#include <GrDemosaic.h>


// Math

#include <GrMath.h>
#include <GrUniformRand.h>
#include <GrNumberSeries.h>


// MIDI

#include <GrMIDI.h>
#include <GrMIDIClient.h>
#include <GrMIDIDevice.h>
#include <GrMIDIPacket.h>
#include <GrMIDIPort.h>


// Movie

#include <GrMovieDecoder.h>
#include <GrMovieEncoder.h>
#include <GrMovieFile.h>
#include <GrMovieFrame.h>
#include <GrPixelFormat.h>

#include <GrQTMovieAtom.h>
#include <GrQTMovieDecoder.h>
#include <GrQTMovieEncoder.h>
#include <GrQTMovieTrack.h>
#include <GrQuickTime.h>

// #include <GrFFmpegMovieDecoder.h>    TODO:!!!!


// Music
#include <GrMusicEvent.h>
#include <GrMusicItem.h>
#include <GrMusicNote.h>
#include <GrMusicPart.h>
#include <GrMusicRenderNote.h>
#include <GrMusicRenderSegment.h>
#include <GrMusicScore.h>
#include <GrMusicScoreRenderer.h>
#include <GrMusicSection.h>
#include <GrMusicSegment.h>
#include <GrMusicTempo.h>
#include <GrMusicTrack.h>


// OpenGL TODO:!!!!
/*
#include <GrGL.h>
#include <GrGLFrameBuffer.h>
#include <GrGLTexture.h>
*/


// String

#include <GrString.h>
#include <GrCSVString.h>


// Time

#include <GrCalendar.h>
#include <GrDateTime.h>
// #include <GrNSTimerHandler.h>
#include <GrTimer.h>
#include <GrTimeStamp.h>


// Types

#include <GrFlags.h>
#include <GrFix.h>
#include <GrVec2.h>
#include <GrVec3.h>
#include <GrMat3.h>
#include <GrMat4.h>
#include <GrRect.h>
#include <GrLine.h>

#include <GrRGB.h>
#include <GrRGBA.h>
#include <GrHSV.h>
#include <GrYUV.h>
#include <GrCIExyY.h>
#include <GrCIExyY.h>
#include <GrLMS.h>
#include <GrColor.h>
#include <GrNamedColor.h>
#include <GrColorSet.h>
#include <GrCDL.h>
#include <GrWhitePoint.h>

#include <GrOb.h>
#include <GrRefOb.h>
#include <GrParamSetupData.h>

#include <GrArray.h>
#include <GrRefList.h>
#include <GrDataArray.h>
#include <GrDynamicBuffer.h>
#include <GrKeyData.h>
#include <GrByteData.h>

#include <GrBezier.h>
#include <GrBezierValueCurve.h>
#include <GrCatmullRomCurve.h>

#include <GrMesh3Object.h>
#include <GrMesh3Vertex.h>
#include <GrMesh3Triangle.h>

#include <GrBorder.h>
#include <GrDimension.h>
#include <GrPos.h>
#include <GrPosRect.h>
#include <GrQuadrilateral.h>
#include <GrRangeRect.h>
#include <GrRangeCube.h>
#include <GrRingBuffer.h>


// 3d

#include <Gr3dObject.h>
#include <Gr3dScene.h>
#include <Gr3dRay.h>
#include <Gr3dBox.h>
#include <Gr3dSphere.h>
#include <Gr3dTriMesh.h>
#include <Gr3dMicrophone.h>
#include <Gr3dRayEmitter.h>
#include <GrAcousticMaterial.h>


// Metal

#include <GrMetalLibrary.h>
#include <GrMetalMat4.h>
#include <GrMetalObject.h>
#include <GrMetalProjView.h>


// UI

#include <GrEvent.h>
#include <GrLook.h>
#include <GrScreen.h>


// GUI > Components

#include <GrAudioLocationControl.h>
#include <GrButton.h>
#include <GrCheckBox.h>
#include <GrColorPaletteControl.h>
#include <GrColorWell.h>
#include <GrColorWheel.h>
#include <GrComponent.h>
#include <GrGradientControl.h>
#include <GrIconButton.h>
#include <GrKnob.h>
#include <GrLabel.h>
#include <GrPopUpButton.h>
#include <GrProgressBar.h>
#include <GrSeparator.h>
#include <GrSimpleSlider.h>
#include <GrSlider.h>
#include <GrStateSymbolButton.h>
#include <GrTextField.h>
#include <GrToggle.h>
#include <GrTransportButton.h>
#include <GrValueComponent.h>
#include <GrSpatSysControl.h>


// GUI > Menu

#include <GrMenu.h>


// GUI > Views

#include <GrBezierValueCurveView.h>
#include <GrImageView.h>
#include <GrMetalView.h>
#include <GrPartialsView.h>
#include <GrPopover.h>
#include <GrScrollBar.h>
#include <GrScrollView.h>
#include <GrSignalView.h>
#include <GrSignalOverview.h>
#include <GrSplitView.h>
#include <GrTableView.h>
#include <GrView.h>
#include <GrViewport.h>
#include <GrWaveView.h>
#include <GrAudioSpatView.h>


// UI > View > Audio

#include <GrAudioSampleSoundsTable.h>
#include <GrAudioSpatView.h>


// UI > View > Audio > Instrument

#include <GrModularSynthEditor.h>
#include <GrModularSynthView.h>
#include <GrSynthADSREditor.h>
#include <GrSynthAmpEditor.h>
#include <GrSynthBlenderEditor.h>
#include <GrSynthCombineEditor.h>
#include <GrSynthConnectorEditor.h>
#include <GrSynthConvolverEditor.h>
#include <GrSynthEditor.h>
#include <GrSynthEnsembleOscEditor.h>
#include <GrSynthEnvEditor.h>
#include <GrSynthFFTFilterEditor.h>
#include <GrSynthFilterEditor.h>
#include <GrSynthFormantFilterEditor.h>
#include <GrSynthGrainOscEditor.h>
#include <GrSynthLFOEditor.h>
#include <GrSynthMainMixerEditor.h>
#include <GrSynthMixerEditor.h>
#include <GrSynthModulationEditor.h>
#include <GrSynthNoiseEditor.h>
#include <GrSynthOscEditor.h>
#include <GrSynthRandomEditor.h>
#include <GrSynthSamplerEditor.h>
#include <GrSynthTrackingCurveEditor.h>
#include <GrSynthWaveOscEditor.h>
#include <GrSynthWireEditor.h>


// UI > View - Music

#include <GrMusicScoreView.h>
#include <GrMusicSegmentView.h>
#include <GrMusicSegmentViewport.h>

 
// UI > Window

#include <GrAudioSampleMapEditorWindow.h>
#include <GrOpenPanel.h>
#include <GrPanel.h>
#include <GrSavePanel.h>
#include <GrWindow.h>


// Scripting

#include <GrScripting.h>

#include <lua.hpp>
#include <lua.h>
#include <lualib.h>
#include <lauxlib.h>
