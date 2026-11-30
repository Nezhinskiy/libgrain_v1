//
//  GrainAudioView.mm
//  GrainLib
//
//  Created by Roald Christesen on 26.09.17.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//

#include "GrainAudioView.h"
#include "GrainFix.h"
#include "GrainNSView.h"
#include "GrainGraphicContext.h"
#include "GrainAudioBuffer.h"
#include "GrainApp.h"
#include "GrainIcon.h"
#include "GrainSlider.h"
#include "GrainTextField.h"
#include "GrainRect.h"
#include "GrainPosRect.h"
#include "GrainGradient.h"



GrainAudioView::GrainAudioView(GrainComponent *parent, GrainRect rect) : GrainComponent(parent, rect) {
	
	ivUIType = GrainUIType::AudioBufferView;
	ivNSView = [[GrainNSView alloc] initForUI:this rect:rect];
	
	setPadding(10);

	ivCanGetFocus = true;
}



GrainAudioView::~GrainAudioView() {

	GRAIN_RELEASE(ivAudioBuffer);
	free(ivSampleData);
}



bool GrainAudioView::setEnabled(bool enabled) noexcept {

	return false;
}



void GrainAudioView::draw(GrainRect dirtyRect) noexcept {

	GrainGraphicContext context(this);
	context.save();

	
	// Geometry

	GrainRect boundsRect = getBoundsRect();
	
	
	real32_t width = boundsRect.ivWidth;
	real32_t height = boundsRect.ivHeight;
	real32_t center = height / 2;
	real32_t verticalPadding = ivPadding.getHeight();
	real32_t yScale = (height - verticalPadding) / 2;
	
	
	// Colors
	
//	GrainRGB gridColor = getUIColor(Grain::UI_COLOR_GRID);
//	GrainRGB subGridColor = getUIColor(Grain::UI_COLOR_SUBGRID);
//	GrainRGB selectionColor = getUIColor(Grain::UI_COLOR_EDITOR_COLOR1);
//	GrainRGB regionLineColor = getUIColor(Grain::UI_COLOR_EDITOR_FG);
//	GrainRGB lockedRegionLineColor = regionLineColor;	// TODO:!!!!
	
	GrainRGB bgColor = getUIColor(Grain::UI_COLOR_WAVE_BG);
//	GrainRGB bgSelectedColor = getUIColor(Grain::UI_COLOR_WAVE_BG_SELECTED);
	GrainRGB fgColor = getUIColor(Grain::UI_COLOR_EDITOR_FG);
//	GrainRGB waveColor = getUIColor(Grain::UI_COLOR_WAVE);
	
	if (!ivEnabled) {
//		waveColor.blend(&bgColor, 0.7f);
	}



	// Fill background
	
	context.setFillColor(&bgColor);
	context.fillRect(&boundsRect);
	
	
	
	if (ivAudioBuffer) {
		
		int32_t firstSampleIndex = (int32_t)ivSampleOffset - 1;
		if (firstSampleIndex < 0)
			firstSampleIndex = 0;
		int32_t samplesPerPixel = (int32_t)getSamplesPerPixel();

			
		real32_t *s = ivAudioBuffer->getDataPtrReal32At(ivChannel, firstSampleIndex);
		int32_t sampleStep = getSamplesPerPixel();
		int32_t sStep = ivAudioBuffer->getSampleStep() * sampleStep;
		if (s) {
			
			real64_t x = xFromSampleIndex(firstSampleIndex);
			context.moveToPoint(x, center + *s * yScale);
		
			int32_t sampleCount = ivAudioBuffer->getSampleCount();

			for (int32_t sampleIndex = firstSampleIndex + sampleStep; sampleIndex < sampleCount; sampleIndex += sampleStep) {
				real64_t x = xFromSampleIndex(sampleIndex);
				context.lineToPoint(x, center + *s * yScale);
				s += sStep;
			}
		
			context.setStrokeColor(&fgColor, 1.0f);
			context.setStrokeWidth(2);
			context.setStrokeJoinStyle(GrainGraphicContext::StrokeJoin::Round);
			context.strokePath();
		}
	
		{
			GrainVec2 pos(10.0f, 10.0f);
			char buffer[256];
			
			sprintf(buffer, "firstSampleIndex: %d, %d", firstSampleIndex, samplesPerPixel);
			context.drawDebugText(buffer, &pos);
			
			sprintf(buffer, "ivSampleOffset: %f", ivSampleOffset);
			context.drawDebugText(buffer, &pos);
			
			sprintf(buffer, "ivSampleWidth: %f", ivSampleWidth);
			context.drawDebugText(buffer, &pos);
			
			sprintf(buffer, "ivSampleIndexAtMouseDown: %f", ivSampleIndexAtMouseDown);
			context.drawDebugText(buffer, &pos);

			sprintf(buffer, "samplesPerPixel: %f", getSamplesPerPixel());
			context.drawDebugText(buffer, &pos);
		}
	}

	
	drawFocusFrame(&context);

	context.restore();
}



void GrainAudioView::handleMouseDown(const GrainEvent *event) noexcept {

	ivSampleIndexAtMouseDown = sampleIndexAtX(event->getMouseX());
	ivSampleOffsetAtMouseDown = ivSampleOffset;
//	GrainVec2 mouseDownPos = event->getMouseDownPos();
	needsDisplay();
}



void GrainAudioView::handleMouseDrag(const GrainEvent *event) noexcept {
	
//	real32_t dy = event->getMouseDragDeltaY();
//	real32_t scale = pow(2, dy / 20);
	
//	real64_t sampleIndexAtMouse = sampleIndexAtX(event->getMouseX());

	ivSampleOffset = ivSampleOffsetAtMouseDown - event->getMouseDragDeltaX() * getSamplesPerPixel();
	needsDisplay();
}



void GrainAudioView::handleMouseUp(const GrainEvent *event) noexcept {
}



void GrainAudioView::handleScrollWheel(const GrainEvent *event) noexcept {
}



void GrainAudioView::handleKeyDown(const GrainEvent *event) noexcept {
}



void GrainAudioView::setByComponent(GrainComponent *component) noexcept {
}



real64_t GrainAudioView::sampleIndexAtX(real32_t x) const noexcept {
	
	return ivSampleOffset + ivSampleWidth * normalizedContentX(x);
}



real64_t GrainAudioView::xFromSampleIndex(int32_t index) const noexcept {

	return (index - ivSampleOffset) / ivSampleWidth * getContentWidth() + ivPadding.ivLeft;
}



real64_t GrainAudioView::getSamplesPerPixel() const noexcept {
	
	real32_t contentWidth = getContentWidth();
	return contentWidth > 0.0f ? ivSampleWidth / contentWidth : 1.0;
}



void GrainAudioView::setAudioBuffer(GrainAudioBuffer *buffer) noexcept {
	
//	removeSelection();
	
	if (buffer) {
		if (buffer->getDataType() != GrainDataType::Real32)		// TODO: Support other data types
			buffer = nullptr;
	}


	GRAIN_RELEASE(ivAudioBuffer);

	ivAudioBuffer = buffer;
	ivCurrentRegion = nullptr;
	
	if (ivAudioBuffer) {

		GRAIN_RETAIN(ivAudioBuffer);
		ivCurrentRegion = (GrainAudioRegion *)ivAudioBuffer->getFirstRegion();

		ivSampleOffset = 0;
		ivSampleWidth = ivSampleCount = ivAudioBuffer->getSampleCount();

		if (ivSampleCount > ivSampleDataCapacity) {
			ivSampleDataCapacity = ivSampleCount;
			ivSampleData = (real32_t *)realloc(ivSampleData, sizeof(real32_t) * ivSampleDataCapacity * 2);
			if (!ivSampleData)
				ivSampleDataCapacity = 0;
		}
	}
	else {

		ivCurrentRegion = nullptr;
	}
	
	needsDisplay();
}


