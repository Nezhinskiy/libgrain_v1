//
//  GrainAudioPianoKeyboard.mm
//  GrainLab
//
//  Created by Roald Christesen on 18.05.15.
//  Copyright (c) 2015 Roald Christesen. All rights reserved.
//

#include "GrainAudioPianoKeyboard.h"
#include "GrainAudio.h"

#import "NSView+GrainNSViewExtension.h"




GrainAudioPianoKeyboard::GrainAudioPianoKeyboard()
{
	_initialized = false;
	
	setRange(GrainMusicNote(GrainAudio::C, 2), GrainMusicNote(GrainAudio::C, 4));
	
	setRect(GrainRect(0, 0, 640, 320));
	flipped = false;
	
	bgColor.set(0.1f, 0.3f, 0.4f);
	whiteKeyColor.set(0.9f);
	blackKeyColor.set(0.07f);
	markerColor.set(0.8f, 0.5f, 0.1f);
	intensityColor.set(0.2f, 0.8f, 0.4f);
	
	heightScale = 1.0f;
	fixHeightMode = false;
	fixHeight = 60;
	
	overlayIntensity = 0.0f;
	
	blackKeyRefSize.set(GRAIN_PIANO_BLACK_KEY_WIDTH, GRAIN_PIANO_BLACK_KEY_HEIGHT);
	whiteKeyRefSize.set(GRAIN_PIANO_WHITE_KEY_WIDTH, GRAIN_PIANO_WHITE_KEY_HEIGHT);
	
	clearIntensities();
	clearMarkers();
	
	_initialized = true;
	
	_updateKeys();
}



void GrainAudioPianoKeyboard::setRange(GrainMusicNote lowNote, GrainMusicNote highNote)
{
	lowPitch = lowNote.getPitch();
	highPitch = highNote.getPitch();
	
	
	// Swap, if neccessary
	
	if (lowPitch > highPitch)
	{
		int32_t temp = lowPitch; lowPitch = highPitch; highPitch = temp;
	}
	
	
	_updateKeys();
}



void GrainAudioPianoKeyboard::setRect(GrainRect rect)
{
	this->rect = rect;
	_updateDimensions();
}



void GrainAudioPianoKeyboard::setFlippedDrawing(bool flag)
{
	flipped = flag;
	_updateDimensions();
}



void GrainAudioPianoKeyboard::setHeightScale(real32_t scale)
{
	heightScale = scale;
	_updateDimensions();
}



void GrainAudioPianoKeyboard::useFixHeight(real32_t height)
{
	fixHeightMode = true;
	fixHeight = height;
	_updateDimensions();
}



void GrainAudioPianoKeyboard::useDynamicHeight()
{
	fixHeightMode = false;
	_updateDimensions();
}



void GrainAudioPianoKeyboard::setBGColor(GrainRGB color) { bgColor = color; }
void GrainAudioPianoKeyboard::setBlackKeyColor(GrainRGB color) { blackKeyColor = color; }
void GrainAudioPianoKeyboard::setWhiteKeyColor(GrainRGB color) { whiteKeyColor = color; }



void GrainAudioPianoKeyboard::setOverlayIntensity(real32_t intensity)
{
	overlayIntensity = intensity;
}



void GrainAudioPianoKeyboard::clearIntensities()
{
	for (int32_t i = 0; i < 128; i++)
		setIntensity(i, 0);
}



void GrainAudioPianoKeyboard::setIntensity(GrainMusicNote musicNote, uint8_t intensity)
{
	setIntensity(musicNote.getPitch(), intensity);
}



void GrainAudioPianoKeyboard::setIntensity(int32_t index, uint8_t intensity)
{
	if (index >= 0 && index < 128)
		intensityArray[index] = intensity;
}



uint8_t GrainAudioPianoKeyboard::getIntensity(int32_t index)
{
	return (index >= 0 && index < 128) ? intensityArray[index] : 0;
}



real32_t GrainAudioPianoKeyboard::getReal32Intensity(int32_t index)
{
	return (index >= 0 && index < 128) ? ((real32_t)intensityArray[index]) / 255.0f : 0.0f;
}



void GrainAudioPianoKeyboard::clearMarkers()
{
	for (int32_t i = 0; i < 128; i++)
		setMarker(i, false);
}



void GrainAudioPianoKeyboard::mark(int32_t index) { setMarker(index, true); }
void GrainAudioPianoKeyboard::unmark(int32_t index) { setMarker(index, false); }



void GrainAudioPianoKeyboard::mark(GrainMusicNote musicNote)
{
	setMarker(musicNote.getPitch(), true);
}



void GrainAudioPianoKeyboard::setMarker(int32_t index, bool flag)
{
	if (index >= 0 && index < 128)
		markerArray[index] = flag;
}



bool GrainAudioPianoKeyboard::isMarked(int32_t index)
{
	return (index >= 0 && index < 128) ? markerArray[index] : false;
}




GrainRect GrainAudioPianoKeyboard::getRect() { return rect; }
bool GrainAudioPianoKeyboard::isFlippedDrawing() { return flipped; }


int32_t GrainAudioPianoKeyboard::getLowPitch() { return lowPitch; }
int32_t GrainAudioPianoKeyboard::getHighPitch() { return highPitch; }


GrainRGB GrainAudioPianoKeyboard::getBGColor() { return bgColor; }
GrainRGB GrainAudioPianoKeyboard::getBlackKeyColor() { return blackKeyColor; }
GrainRGB GrainAudioPianoKeyboard::getWhiteKeyColor() { return whiteKeyColor; }
GrainRGB GrainAudioPianoKeyboard::getMarkerColor() { return markerColor; }
GrainRGB GrainAudioPianoKeyboard::getIntensityColor() { return intensityColor; }
real32_t GrainAudioPianoKeyboard::getOverlayIntensity() { return overlayIntensity; }


int32_t GrainAudioPianoKeyboard::getBlackKeyCount() { return _blackKeyCount; }
int32_t GrainAudioPianoKeyboard::getWhiteKeyCount() { return _whiteKeyCount; }
int32_t GrainAudioPianoKeyboard::getKeyCount() { return _keyCount; }

GrainDimension GrainAudioPianoKeyboard::getBlackKeySize() { return blackKeySize; }
GrainDimension GrainAudioPianoKeyboard::getWhiteKeySize() { return whiteKeySize; }



void GrainAudioPianoKeyboard::_updateKeys()
{
	if (_initialized)
	{
		_keyCount = highPitch - lowPitch + 1;
		_blackKeyCount = GrainAudio::pitchCountBlackKeys(lowPitch, highPitch);
		_whiteKeyCount = _keyCount - _blackKeyCount;
	}
	
	_updateDimensions();
}



void GrainAudioPianoKeyboard::_updateDimensions()
{
	if (_initialized)
	{
		int32_t whiteN = MAX(_whiteKeyCount, 1);
		
		whiteKeySize.width = rect.width / whiteN;
		blackKeySize.width = whiteKeySize.width / whiteKeyRefSize.width * blackKeyRefSize.width;
		
		if (fixHeightMode)
		{
			whiteKeySize.height = fixHeight;
			if (whiteKeySize.width / whiteKeySize.height < whiteKeyRefSize.width / whiteKeyRefSize.height)
			{
				whiteKeySize.height = whiteKeySize.width / whiteKeyRefSize.width * whiteKeyRefSize.height * heightScale;
				blackKeySize.height = blackKeySize.width / blackKeyRefSize.width * blackKeyRefSize.height * heightScale;
			}
			else
				blackKeySize.height = fixHeight / whiteKeyRefSize.height * blackKeyRefSize.height;
		}
		else
		{
			whiteKeySize.height = whiteKeySize.width / whiteKeyRefSize.width * whiteKeyRefSize.height * heightScale;
			blackKeySize.height = blackKeySize.width / blackKeyRefSize.width * blackKeyRefSize.height * heightScale;
		}
		
		rect.height = whiteKeySize.height;
	}
}



void GrainAudioPianoKeyboard::draw(NSView *view)
{
	if (view == nil)
		return;

	GrainRect rect = this->getRect();
		
	GrainRGB bgColor = this->getBGColor();
	GrainRGB blackKeyColor = this->getBlackKeyColor();
	GrainRGB whiteKeyColor = this->getWhiteKeyColor();
	GrainRGB markerColor = this->getMarkerColor();
	GrainRGB intensityColor = this->getIntensityColor();
		
	int32_t lowPitch = this->getLowPitch();
	int32_t highPitch = this->getHighPitch();
		
	GrainDimension blackKeySize = this->getBlackKeySize();
	GrainDimension whiteKeySize = this->getWhiteKeySize();
		
		
	bgColor.nsColorSet();
	GrainRect bgRect = rect;
	bgRect.height = whiteKeySize.height;
	bgRect.nsFill();
		
		
	GrainRect whiteKeyRect(rect.x + 0.75f, rect.y, whiteKeySize.width - 1.5f, whiteKeySize.height);
	GrainRect blackKeyRect(rect.x - blackKeySize.width / 2, rect.y, blackKeySize.width, blackKeySize.height);
	if (this->isFlippedDrawing())
		blackKeyRect.y = blackKeyRect.y + whiteKeySize.height - blackKeySize.height;
		
	real32_t whiteMarkerRadius = whiteKeySize.width * 0.3f;
	real32_t blackMarkerRadius = whiteMarkerRadius;
		
		
	// Draw the white keys
		
	GrainVec2 markerPos(0, whiteKeyRect.getSecondY() - whiteMarkerRadius - (whiteKeyRect.width - whiteMarkerRadius * 2) / 2);
	if (this->isFlippedDrawing())
		markerPos.y = whiteKeyRect.y + whiteMarkerRadius + (whiteKeyRect.width - whiteMarkerRadius * 2) / 2;
		
	GrainRGB keyColor;
		
	for (int32_t i = lowPitch; i <= highPitch; i++)
	{
		if (GrainAudio::pitchIsWhiteKey(i))
		{
			keyColor.blend(&whiteKeyColor, &intensityColor, this->getReal32Intensity(i));
			keyColor.nsColorSet();
				
			whiteKeyRect.nsFill();
				
			if (this->isMarked(i))
			{
				markerPos.x = whiteKeyRect.getCenterX();
				markerColor.nsColorSet();
				[view fillCircle:&markerPos radius:whiteMarkerRadius];
			}
				
			whiteKeyRect.x += whiteKeySize.width;
		}
	}
		
		
	// Draw the black keys
		
	markerPos.set(0.0f, (real32_t)(blackKeyRect.getSecondY() - blackMarkerRadius - (whiteKeyRect.width - blackMarkerRadius * 2) / 2));
	if (this->isFlippedDrawing())
		markerPos.y = blackKeyRect.y + blackMarkerRadius + (whiteKeyRect.width - blackMarkerRadius * 2) / 2;
		
	for (int32_t i = lowPitch; i <= highPitch; i++)
	{
		if (GrainAudio::pitchIsBlackKey(i))
		{
			GrainRect rect = blackKeyRect;
				
			bgColor.nsColorSet();
			rect.nsFill();
				
			rect.x += 1.5f;
			rect.width -= 3.0f;
			rect.height -= 1.5f;
				
			keyColor.blend(&blackKeyColor, &intensityColor, this->getReal32Intensity(i));
			keyColor.nsColorSet();
				
			rect.nsFill();
				
			if (this->isMarked(i))
			{
				markerPos.x = blackKeyRect.getCenterX();
				markerColor.nsColorSet();
				[view fillCircle:&markerPos radius:blackMarkerRadius];
			}
		}
		else
			blackKeyRect.x += whiteKeySize.width;
	}
		
		
		
	if (this->getOverlayIntensity() > 0.0f)
	{
		// Draw overlay color, to dim the drawing against the background
			
		bgColor.nsColorSet(this->getOverlayIntensity());
		[NSBezierPath fillRect:rect.getNSRect()];
	}
}









