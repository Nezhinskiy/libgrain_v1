//
//  GrainAudioView.h
//  GrainLib
//
//  Created by Roald Christesen on 26.09.17.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//

#ifndef __GrainAudioView_h__
#define __GrainAudioView_h__



#include "GrainComponent.h"



class GrainAudioBuffer;
class GrainAudioRegion;
class GrainAudioRegionRect;
class GrainAudioPlayer;
class GrainRGB;

class GrainSlider;
class GrainIconButton;



class GrainAudioView : public GrainComponent {

public:
	enum class DragMode {
	};

	
protected:
	GrainAudioBuffer *ivAudioBuffer = nullptr;			// Audio buffer data
	GrainAudioRegion *ivCurrentRegion = nullptr;		// Active region
	int16_t ivChannel = 0;								// The channel being displayed
	
	real64_t ivSampleOffset = 0;						// First visible sample index on the left side
	real64_t ivSampleWidth = 100;						// Visible samples in view
	real32_t ivScale = 1.0f;

	real64_t ivSampleIndexAtMouseDown;					// Used for scaling etc.
	real64_t ivSampleOffsetAtMouseDown;
	
	real32_t *ivSampleData = nullptr;
	int32_t ivSampleDataCapacity = 0;
	int32_t ivSampleCount = 0;
	

public:
	GrainAudioView(GrainComponent *parent, GrainRect rect);
	~GrainAudioView();

	virtual const char *getClassName() const noexcept override { return "GrainAudioView"; }
	virtual GrainClassID getClassID() const noexcept override { return GrainClassID::GrainAudioView; }
	
	
	virtual bool setEnabled(bool enabled) noexcept override;
	virtual void draw(GrainRect dirtyRect) noexcept override;
	
	virtual void handleMouseDown(const GrainEvent *event) noexcept override;
	virtual void handleMouseDrag(const GrainEvent *event) noexcept override;
	virtual void handleMouseUp(const GrainEvent *event) noexcept override;
	virtual void handleScrollWheel(const GrainEvent *event) noexcept override;
	virtual void handleKeyDown(const GrainEvent *event) noexcept override;

	virtual void setByComponent(GrainComponent *component) noexcept override;
	
	real64_t xFromSampleIndex(int32_t index) const noexcept;
	real64_t sampleIndexAtX(real32_t x) const noexcept;
	real64_t getSamplesPerPixel() const noexcept;
	
	
	void setAudioBuffer(GrainAudioBuffer *buffer) noexcept;
};



#endif
