//
//  GrainAudioBufferView.h
//  GrainLib
//
//  Created by Roald Christesen on 21.03.14.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//

#ifndef __GrainAudioBufferView_h__
#define __GrainAudioBufferView_h__



#include "GrainComponent.h"



class GrainAudioBuffer;
class GrainAudioRegion;
class GrainAudioRegionRect;
class GrainAudioPlayer;
class GrainRGB;

class GrainSlider;
class GrainIconButton;



class GrainAudioBufferView : public GrainComponent {

public:
	enum class DragMode : int16_t {
		Nothing = 0,
		ZoomView,
		RegionLeft,
		RegionRight,
		Select
	};

	
protected:
	GrainAudioBuffer *ivAudioBuffer = nullptr;			// Audio buffer data
	GrainAudioRegion *ivCurrentRegion = nullptr;		// Active region
	int16_t ivChannel = 0;								// The channel being displayed

	int32_t ivMaxLineLength = 4096 * 128;				// Maximum number of horizontal pixels
	GrainVec2 *ivLinePoints = nullptr;					// Sample values, one value per pixel horizontally
	int32_t ivLinePointsToDrawCount = 0;				// Number of line points to draw

	// Layout

	int32_t ivVerticalBorder = 20;						// Border pixels at top and bottom
	real32_t ivVerticalScale = 1.0f;					// Scaling the wave height
	real32_t ivRememberedVerticalScale = 1.0f;			//
	
	bool ivMagnified = false;							// Set to true, if more than one pixel per sample
	int32_t ivZoomFactor = 1;							// Can be 1, 2, 4, 8 ...
	int64_t ivLeftSampleIndex = 0;						// Sample index at 0
	int64_t ivRightSampleIndex = 0;						// Sample index at x + w - 1
	int64_t ivRememberedLeftSampleIndex;				// Used for scrolling
	
	int32_t ivHomeSampleIndex[2] = { 0, 0 };
	
	int32_t ivSelectionSampleIndex[2];					// Current selection, -1 means no selection
	
	int32_t ivRegionRectArrayCapacity = 0;
	GrainAudioRegionRect *ivRegionRectArray = nullptr;
	int32_t ivRegionHandleSize = 6;
	int32_t ivRegionHandleMinWidth = 4;
	int32_t ivRegionHandleSpacing = 2;
	int32_t ivRegionInViewCount = 0;

	int32_t ivGridWidthSamples = 44100;

	bool ivShowZeroCrossing = false;
	bool ivShowGrid = false;
	bool ivShowRegions = true;
	bool ivCanSelect = true;
	
	DragMode ivDragMode;
	int32_t ivRememberedSampleIndex;
	
	
	// Colors
	
	GrainRGB ivLeftRegionColor;
	GrainRGB ivRightRegionColor;

	
	// UI elements
	
	GrainIcon *ivZoomInIcon = nullptr;
	GrainIcon *ivZoomOutIcon = nullptr;
	GrainIcon *ivArrowLeftIcon = nullptr;
	GrainIcon *ivArrowRightIcon = nullptr;

	GrainRect ivUIIconRect[4];

	GrainSlider *ivVerticalScaleSlider = nullptr;
	GrainTextField *ivVerticalScaleTextField = nullptr;

	
	// Variables are used as constants
	
	int32_t ivMagnifyMax = 32;
	int32_t ivDemagnifyMax = pow(2, 20);
	int32_t ivRegionMinDistance = 32;
	
	
	// Variables for spectral view

	int32_t ivSpectralFFTResolution = 4096;
	int32_t ivSpectralDisplayResolution = 1024;
	int32_t ivSpectralSegmentCount = 0;
	uint16_t *ivSpectralData = nullptr;		// Partial amplitude values for spectral view


	// Debug

	int32_t ivDebugLinePointsToDrawCountMaxUsed = 0;	// For debugging
	int64_t ivDebugStep = 0;
	int32_t ivDebugLineX = 0;
	
	
public:
	GrainAudioBufferView(GrainComponent *parent, const GrainRect &rect);
	~GrainAudioBufferView();

	virtual const char *getClassName() const noexcept override { return "GrainAudioBufferView"; }
	virtual GrainClassID getClassID() const noexcept override { return GrainClassID::GrainAudioBufferView; }
	
	
	virtual bool setEnabled(bool enabled) noexcept override;
	virtual void draw(const GrainRect &dirtyRect) noexcept override;
	
	virtual void handleMouseDown(const GrainEvent &event) noexcept override;
	virtual void handleMouseDrag(const GrainEvent &event) noexcept override;
	virtual void handleMouseUp(const GrainEvent &event) noexcept override;
	virtual void handleScrollWheel(const GrainEvent &event) noexcept override;
	virtual void handleKeyDown(const GrainEvent &event) noexcept override;

	virtual void setByComponent(GrainComponent *component) noexcept override;
	
	
	void drawGrid(GrainGraphicContext &context, const GrainRect &dirtyRect) noexcept;
	void drawRegionHandles(GrainGraphicContext &context, const GrainRect &dirtyRect) noexcept;
	bool drawZeroCrossings(GrainGraphicContext &context, const GrainRect &dirtyRect) noexcept;
	void drawInspector(GrainGraphicContext &context, const GrainRect &dirtyRect) noexcept;
	
	
	void manageRegionRectArray(int32_t n) noexcept;
	void setShowZeroCrossings(bool showZeroCrossings) noexcept;
	bool getShowZeroCrossings() noexcept;
	
	void setShowGrid(bool showGrid) noexcept;
	bool getShowGrid() const noexcept;
	
	void setShowRegions(bool showRegions) noexcept;
	bool getShowRegions() const noexcept;
	
	void setCanSelect(bool canSelect) noexcept;
	bool getCanSelect() const noexcept;
	
	void setVerticalScaleTextField(GrainTextField *textField) noexcept;
	void setVerticalScaleSlider(GrainSlider *slider) noexcept;
	
	
	void updateRepresentations() noexcept override;
	
	
	
	bool hasSelection() const noexcept;
	void removeSelection() noexcept;
	
	int32_t getLastSampleIndex() const noexcept;

	int32_t getZoomFactor() const noexcept { return ivZoomFactor; }
	int64_t getLeftSampleIndex() const noexcept { return ivLeftSampleIndex; }
	int64_t getRightSampleIndex() const noexcept { return ivRightSampleIndex; }
	int64_t getCenterSampleIndex() const noexcept {
		return ivLeftSampleIndex + (ivRightSampleIndex - ivLeftSampleIndex) / 2; }
	bool setLeftSampleIndex(int64_t index) noexcept;
	
	real32_t getVerticalScale() const noexcept { return ivVerticalScale; }
	void setVerticalScale(real32_t scale) noexcept;
	
	void zoomUpToOneSamplePerPixel() noexcept;
	
	bool isSampleInView(int32_t index) const noexcept;
	bool isRegionInView(GrainAudioRegion *region) const noexcept;
	
	void slipRegionLeft() noexcept;
	void slipRegionRight() noexcept;
	void scrollLeft() noexcept;
	void scrollRight() noexcept;
	void scrollToMouse() noexcept;
	void centerAtIndex(int64_t index) noexcept;
	void zoomIn(int16_t mode) noexcept;
	void zoomOut(int16_t mode) noexcept;
	void zoomToRegion(GrainAudioRegion *region) noexcept;
	void zoomLeft(int32_t leftSampleIndex, int32_t rightSampleIndex) noexcept;
	void zoomRegion() noexcept;
	void zoomFit() noexcept;
	void showRegionLeft() noexcept;
	void showRegionRight() noexcept;
	void setRegionLeftToMouseX() noexcept;
	void setRegionRightToMouseX() noexcept;
	void addRegionAtSelection() noexcept;
	void toggleRegionLock() noexcept;
	
	
	void fitHorizontal() noexcept;
	
	void setAudioBuffer(GrainAudioBuffer *buffer) noexcept;
	GrainAudioBuffer *getAudioBuffer() const noexcept;
	GrainAudioRegion *getCurrentAudioRegion() const noexcept;
	bool hasRegion() const noexcept;
	bool selectRegion(GrainAudioRegion *region) noexcept;
	bool isRegionLeftInView() const noexcept;
	bool isRegionRightInView() const noexcept;
	bool isRegionInView() const noexcept;
	real32_t getRegionLeftX() const noexcept;
	real32_t getRegionRightX() const noexcept;
	void getRegionRect(GrainAudioRegion *region, GrainRect &outRect) const noexcept;
	GrainRect getRegionHandleRect(GrainAudioRegion *region) const noexcept;
	void setChannel(int16_t channel) noexcept;
	int16_t getChannel() const noexcept;
	
	
	real32_t viewXFromSampleIndex(int32_t index) const noexcept;
	int64_t sampleIndexFromViewX(real32_t x) const noexcept;
	int64_t getSamplesInView() const noexcept;
	real64_t getSamplesPerPixel() const noexcept;
	real64_t getSamplesForWidth(real32_t width) const noexcept;
	
	
	void _updateValues() noexcept;
};



#endif
