//
//  GrainAudioPianoKeyboard.h
//  GrainLab
//
//  Created by Roald Christesen on 18.05.15.
//  Copyright (c) 2015 Roald Christesen. All rights reserved.
//

#ifndef GrainAudioPianoKeyboard_h
#define GrainAudioPianoKeyboard_h



#include "GrainTypes.h"
#include "Grain.h"
#include "GrainDimension.h"
#include "GrainRect.h"
#include "GrainColor.h"
#include "GrainMusicNote.h"

#import <AudioToolbox/AudioToolbox.h>



class GrainAudioPianoKeyboard
{
private:
	int32_t lowPitch;
	int32_t highPitch;
	
	GrainRect rect;				// Position and dimension of drawing
	bool flipped;				// Upside down, when set to true
	
	GrainRGB bgColor;			// Background color
	GrainRGB whiteKeyColor;
	GrainRGB blackKeyColor;
	GrainRGB markerColor;
	GrainRGB intensityColor;
	
	GrainDimension blackKeyRefSize;
	GrainDimension whiteKeyRefSize;
	
	GrainDimension whiteKeySize;
	GrainDimension blackKeySize;
	real32_t heightScale;
	
	bool fixHeightMode;
	real32_t fixHeight;
	
	real32_t overlayIntensity;
	
	int32_t _keyCount;
	int32_t _blackKeyCount;
	int32_t _whiteKeyCount;
	
	bool _initialized;
	
	uint8_t intensityArray[128];	// Intensity value for each MIDI pitch from 0 to 127
	bool markerArray[128];			// Marker set/not set for each MIDI pitch from 0 to 127
	
	
public:
	GrainAudioPianoKeyboard();
	
	
	void setRange(GrainMusicNote lowNote, GrainMusicNote highNote);
	void setRect(GrainRect rect);
	void setFlippedDrawing(bool flag);
	void setHeightScale(real32_t heightScale);
	void useFixHeight(real32_t height);
	void useDynamicHeight();
	void setBGColor(GrainRGB color);
	void setBlackKeyColor(GrainRGB color);
	void setWhiteKeyColor(GrainRGB color);
	void setOverlayIntensity(real32_t intensity);
	
	void clearIntensities();
	void setIntensity(GrainMusicNote musicNote, uint8_t intensity);
	void setIntensity(int32_t index, uint8_t intensity);
	uint8_t getIntensity(int32_t index);
	real32_t getReal32Intensity(int32_t index);
	
	void clearMarkers();
	void mark(int32_t index);
	void unmark(int32_t index);
	void mark(GrainMusicNote musicNote);
	void setMarker(int32_t index, bool flag);
	bool isMarked(int32_t index);
	
	GrainRect getRect();
	bool isFlippedDrawing();
	
	int32_t getLowPitch();
	int32_t getHighPitch();
	
	GrainRGB getBGColor();
	GrainRGB getBlackKeyColor();
	GrainRGB getWhiteKeyColor();
	GrainRGB getMarkerColor();
	GrainRGB getIntensityColor();
	real32_t getOverlayIntensity();
	
	
	int32_t getBlackKeyCount();
	int32_t getWhiteKeyCount();
	int32_t getKeyCount();
	
	GrainDimension getBlackKeySize();
	GrainDimension getWhiteKeySize();
	
	
	void _updateKeys();
	void _updateDimensions();
	
	
	void draw(NSView *view);
};



#endif
