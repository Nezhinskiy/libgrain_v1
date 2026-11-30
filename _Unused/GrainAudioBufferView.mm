//
//  GrainAudioBufferView.mm
//  GrainLib
//
//  Created by Roald Christesen on 21.03.14.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//

#include "GrainAudioBufferView.h"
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



GrainAudioBufferView::GrainAudioBufferView(GrainComponent *parent, const GrainRect &rect) : GrainComponent(parent, rect) {
	
	ivUIType = GrainUIType::AudioBufferView;
	ivNSView = [[GrainNSView alloc] initForUI:this rect:rect];

	ivCanGetFocus = true;

	ivLinePoints = (GrainVec2 *)malloc((size_t)ivMaxLineLength * sizeof(GrainVec2));

	removeSelection();
	manageRegionRectArray(64);


	// UI elements

	ivZoomInIcon = GrainApp::getIcon(GrainApp::IconIndex::TinyPlus);
	ivZoomOutIcon = GrainApp::getIcon(GrainApp::IconIndex::TinyMinus);
	ivArrowLeftIcon = GrainApp::getIcon(GrainApp::IconIndex::TinyLeftArrow);
	ivArrowRightIcon = GrainApp::getIcon(GrainApp::IconIndex::TinyRightArrow);
	

	// Colors
	
	ivLeftRegionColor.setHSV(135.0f / 360, 0.7f, 0.7f);
	ivRightRegionColor.setHSV(0.0f, 0.7f, 0.7f);
}



GrainAudioBufferView::~GrainAudioBufferView() {

	// TODO: !!!! Complete?
	
	GRAIN_RELEASE(ivAudioBuffer);
	
	free(ivLinePoints);
	
	delete ivZoomInIcon;
	delete ivZoomOutIcon;
	delete ivArrowLeftIcon;
	delete ivArrowRightIcon;

	delete[] ivRegionRectArray;

	free(ivSpectralData);
}



bool GrainAudioBufferView::setEnabled(bool enabled) noexcept {

	bool result = GrainComponent::setEnabled(enabled);
	
	if (ivVerticalScaleTextField)
		ivVerticalScaleTextField->setEnabled(enabled);
	if (ivVerticalScaleSlider)
		ivVerticalScaleSlider->setEnabled(enabled);

	return result;
}




void GrainAudioBufferView::manageRegionRectArray(int32_t n) noexcept {

	if (n > ivRegionRectArrayCapacity) {

		ivRegionRectArrayCapacity = n + 32;
		delete[] ivRegionRectArray;
		ivRegionRectArray = new GrainAudioRegionRect[ivRegionRectArrayCapacity];
	}
}



void GrainAudioBufferView::drawGrid(GrainGraphicContext &context, const GrainRect &dirtyRect) noexcept {

	if (!ivAudioBuffer)
		return;

	real32_t width = getWidth();
	real32_t height = getHeight();
	real64_t xStep = (real64_t)width / getSamplesInView() * ivGridWidthSamples;
	if (xStep < 10.0)
		return;

	int64_t startSampleIndex = ivLeftSampleIndex < 0 ? 0 : ivLeftSampleIndex - (ivLeftSampleIndex % ivGridWidthSamples);
	
	real64_t x = viewXFromSampleIndex((int32_t)startSampleIndex);

	GrainRect lineRect(x, 0.0f, 1.0f, height);
	GrainRGB gridColor = getUIColor(Grain::UI_COLOR_GRID);
	context.setFillColor(gridColor, 0.15f);

	int32_t lastSampleIndex = getLastSampleIndex();
	int32_t sampleIndex = (int32_t)startSampleIndex;

	while (x < width) {
		lineRect.ivX = x - 0.5f;
		context.fillRect(lineRect);

		sampleIndex += ivGridWidthSamples;
		if (sampleIndex >= lastSampleIndex)
			break;

		x += xStep;
	}
}



void GrainAudioBufferView::drawRegionHandles(GrainGraphicContext &context, const GrainRect &dirtyRect) noexcept {

	if (!ivAudioBuffer)
		return;

	GrainRGB bgColor = getUIColor(Grain::UI_COLOR_WAVE_BG);
	GrainRGB colors[GrainAudioRegion::COLOR_COUNT];

	colors[GrainAudioRegion::COLOR_INDEX_SELECTED] = getUIColor(Grain::UI_COLOR_WAVE);
	colors[GrainAudioRegion::COLOR_INDEX_NORMAL] = colors[GrainAudioRegion::COLOR_INDEX_SELECTED];
	colors[GrainAudioRegion::COLOR_INDEX_NORMAL].blend(bgColor, 0.5f);
	
	colors[GrainAudioRegion::COLOR_INDEX_LOCKED_SELECTED] = getUIColor(Grain::UI_COLOR_WAVE);
	colors[GrainAudioRegion::COLOR_INDEX_LOCKED] = colors[GrainAudioRegion::COLOR_INDEX_LOCKED_SELECTED];
	colors[GrainAudioRegion::COLOR_INDEX_LOCKED].blend(bgColor, 0.5f);


	GrainAudioRegionRect *regionRect = ivRegionRectArray;
	for (int32_t i = 0; i < ivRegionInViewCount; i++) {

		int32_t colorIndex = regionRect->ivRegion->getHandleColorIndex(regionRect->ivRegion == ivCurrentRegion);
		
		GrainRect rect = *regionRect;
		rect.ivX += 1;
		rect.ivWidth -= 2;
		
		context.setFillColor(colors[colorIndex], 0.4f);
		context.fillRect(rect, 2.0f);

		regionRect++;
	}
}



bool GrainAudioBufferView::drawZeroCrossings(GrainGraphicContext &context, const GrainRect &dirtyRect) noexcept {

	if (!ivAudioBuffer)
		return false;


	if (ivMagnified || ivZoomFactor == 1) {

		GrainRGB gridColor = getUIColor(Grain::UI_COLOR_FG);
		context.setFillColor(gridColor, 0.3f);

		GrainRect rect(0.0f, 0.0f, 1.0f, getHeight());

		int64_t firstIndex = ivLeftSampleIndex < 0 ? 0 : ivLeftSampleIndex;
		if (firstIndex >= INT32_MAX)
			return false;
		
		real32_t x = viewXFromSampleIndex((int32_t)firstIndex);
		real32_t xNext = viewXFromSampleIndex((int32_t)firstIndex + 1);
		real32_t xStep = xNext - x;

		real32_t *s = ivAudioBuffer->getDataPtrReal32(ivChannel, (int32_t)firstIndex);
		int32_t sStep = ivAudioBuffer->getSampleStep();
		int32_t lastSampleIndex = getLastSampleIndex();
		
		for (int64_t i = firstIndex; i <= ivRightSampleIndex; i++) {
			if (i >= 1 && i <= lastSampleIndex) {
				
				real32_t prevValue = s[-sStep];

				if ((prevValue < 0.0f && *s >= 0.0f) || (prevValue > 0.0f && *s <= 0.0f)) {
					rect.ivX = x - 0.5f;
					context.fillRect(rect);
				}
			}
			
			if (i >= lastSampleIndex)
				break;
			
			x += xStep;
			s += sStep;
		}
		
		return true;
	}

	return false;
}



void GrainAudioBufferView::draw(const GrainRect &dirtyRect) noexcept {

	GrainGraphicContext context(this);
	context.save();


	_updateValues();


	GrainRect boundsRect = getBoundsRect();
	
	real32_t width = boundsRect.ivWidth;
	real32_t height = boundsRect.ivHeight;
	real32_t center = height / 2;
	real32_t yScale = (height - ivVerticalBorder) / 2 * ivVerticalScale;	// 10 pixels empty at top and bottom

	for (int32_t i = 0; i < 4; i++)
		ivUIIconRect[i].zero();		// All icons are invisible at the beginning


	// Set colors

	GrainRGB gridColor = getUIColor(Grain::UI_COLOR_GRID);
	GrainRGB subGridColor = getUIColor(Grain::UI_COLOR_SUBGRID);
	GrainRGB selectionColor = getUIColor(Grain::UI_COLOR_EDITOR_COLOR1);
	GrainRGB regionLineColor = getUIColor(Grain::UI_COLOR_EDITOR_FG);
	GrainRGB lockedRegionLineColor = regionLineColor;	// TODO:!!!!
	
	GrainRGB bgColor = getUIColor(Grain::UI_COLOR_WAVE_BG);
	GrainRGB bgSelectedColor = getUIColor(Grain::UI_COLOR_WAVE_BG_SELECTED);
	GrainRGB fgColor = getUIColor(Grain::UI_COLOR_EDITOR_FG);
	GrainRGB waveColor = getUIColor(Grain::UI_COLOR_WAVE);

	if (!ivEnabled) {
		waveColor.blend(bgColor, 0.7f);
	}
	

	real32_t dimAlpha = 0.5f;


	
	// Draw the background
	
	context.setFillColor(bgColor);
	context.fillRect(boundsRect);

	
	if (ivAudioBuffer) {
		
		bool showRegion = ivEnabled && ivShowRegions && hasRegion();
		real32_t regionLeftX, regionRightX;
		
		if (showRegion) {
			
			// Active region background highlight
			
			regionLeftX = getRegionLeftX();
			regionRightX = getRegionRightX();
			
			context.setFillColor(bgSelectedColor);
			context.fillRect(regionLeftX, 0, regionRightX - regionLeftX, height);
		}

		
		// Infinity db line

		GrainRect lineRect(0.0f, center - 0.5f, width, 1.0f);
		context.setFillColor(fgColor, 0.4f);
		context.fillRect(lineRect);

		
		// 0 db lines
		
		lineRect.ivY = (center + yScale) - 0.5f;
		context.fillRect(lineRect);
		lineRect.ivY = (center - yScale) - 0.5f;
		context.fillRect(lineRect);


		if (ivLinePointsToDrawCount > 2) {

			if (ivShowZeroCrossing && ivEnabled)
				drawZeroCrossings(context, dirtyRect);
			
			if (ivShowGrid && ivEnabled)
				drawGrid(context, dirtyRect);


			// Draw the wave

			context.moveToPoint(ivLinePoints[0].ivX, center - ivLinePoints[0].ivY * yScale);
			
			for (int32_t i = 1; i < ivLinePointsToDrawCount; i++) {
				context.lineToPoint(ivLinePoints[i].ivX, center - ivLinePoints[i].ivY * yScale);
			}

			real32_t alpha = ivMagnified ? 1.0f : Grain::clampedReal32(1.0f / pow(ivZoomFactor, 1.0 / 8), 0.7f, 1.0f);
			
			real32_t strokeWidth = 1.0f;
			if (ivMagnified) {
				if (ivZoomFactor > 8)
					strokeWidth = 1.0f;
				if (ivZoomFactor > 2)
					strokeWidth = 2.0f;
				else if (ivZoomFactor > 1)
					strokeWidth = 1.5f;
			}

			context.setStrokeColor(waveColor, alpha);
			context.setStrokeWidth(strokeWidth);
			context.setStrokeJoinStyle(GrainGraphicContext::StrokeJoin::Round);
			context.strokePath();

			
			if (ivMagnified && ivZoomFactor > 8) {

				// Draw a dot at each sample value

				context.setFillColor(waveColor);
				for (int32_t i = 0; i < ivLinePointsToDrawCount; i++) {
					context.fillCircle(ivLinePoints[i].ivX, center - yScale * ivLinePoints[i].ivY, 2.5f);
				}
			}
			
			
			if (showRegion) {
				
				context.setFillColor(bgColor, dimAlpha);
				
				GrainRect dimRect(0.0f, 0.0f, 0.0f, boundsRect.ivHeight);
	
				if (regionLeftX > 0.0f) {
					dimRect.ivWidth = regionLeftX;
					context.fillRect(dimRect);
				}
				
				if (regionRightX < boundsRect.ivWidth) {
					dimRect.ivX = regionRightX;
					dimRect.ivWidth = boundsRect.ivWidth - regionRightX;
					context.fillRect(dimRect);
				}
			}
				
			

			// Highlight selection
			
			if (ivEnabled && ivCanSelect && hasSelection()) {
				
				real32_t x1 = viewXFromSampleIndex(ivSelectionSampleIndex[0]);
				real32_t x2 = viewXFromSampleIndex(ivSelectionSampleIndex[1]);
				
				GrainFont *font = GrainApp::getSmallUIFont();
				
				GrainRect dragRect(x1, 8, x2 - x1, height - 16);
				drawDragRect(context, dragRect);
				
				GrainRect textRect(0, height - 24, 100, 20);
				char buffer[100];
				textRect.ivX = ((x1 < x2) ? x1 : x2) - 100 - 6;
				if (ivSelectionSampleIndex[0] < ivSelectionSampleIndex[1])
					sprintf(buffer, "%d", ivSelectionSampleIndex[0]);
				else
					sprintf(buffer, "%d", ivSelectionSampleIndex[1]);
				context.drawTextInRect(buffer, textRect, font, fgColor, 1.0f, GrainAlignment::Right);

				if (ivSelectionSampleIndex[1] > ivSelectionSampleIndex[0])
					sprintf(buffer, "%d", ivSelectionSampleIndex[1]);
				else
					sprintf(buffer, "%d", ivSelectionSampleIndex[0]);
				textRect.ivX = ((x1 > x2) ? x1 : x2) + 6;
				context.drawTextInRect(buffer, textRect, font, fgColor, 1.0f, GrainAlignment::Left);
				
				textRect.ivX = dragRect.getCenterX() - 50;
				textRect.ivY = 4;
				sprintf(buffer, "%d", abs(ivSelectionSampleIndex[0] - ivSelectionSampleIndex[1]));
				context.drawTextInRect(buffer, textRect, font, fgColor, 1.0f, GrainAlignment::Center);
			}
			
			
			// Region handles
			
			if (ivEnabled && ivShowRegions)
				drawRegionHandles(context, dirtyRect);

			
			// Active region
			
			if (ivEnabled && ivShowRegions && hasRegion()) {

				GrainRect iconRect;
				real32_t iconSize = 18;
				real32_t iconRadius = 3;
				GrainRGB iconBGColor = bgColor;
				GrainRGB iconBorderColor = fgColor;
				GrainRGB iconColor(0.0f);
				GrainIcon *zoomIcon = (ivZoomFactor >= ivMagnifyMax && ivMagnified) ? ivZoomOutIcon : ivZoomInIcon;
				
				real32_t lineWidth = 2.0f;
				GrainRect lineRect(0.0f, 0.0f, lineWidth, height);

				real32_t leftX = viewXFromSampleIndex(ivCurrentRegion->getLeft());
				real32_t rightX = viewXFromSampleIndex(ivCurrentRegion->getRight());
				real32_t w = 10.0f;
				real32_t r = 7.0f;
				real32_t iconOffs = 0;
				if (rightX - leftX < r * 2)
					iconOffs = (r * 2 - (rightX - leftX)) / 2;
				
				
				if (leftX > -w && leftX < width + w) {
					
					lineRect.ivX = leftX - lineWidth;
					context.setFillColor(ivLeftRegionColor);
					context.fillRect(lineRect);

					if (!ivCurrentRegion->isLocked()) {
						
						iconRect.set(leftX - iconSize, height - 30, iconSize);
						ivUIIconRect[0] = iconRect;
						context.drawIconInRoundRect(ivArrowRightIcon, iconRect, 0, 0, iconRadius, iconRadius,
													ivLeftRegionColor, iconColor, iconBorderColor,
													0.0f, 1.0f, 1.0f, 0.5f);

						iconRect.ivY -= iconSize + 2;
						ivUIIconRect[1] = iconRect;
						context.drawIconInRoundRect(zoomIcon, iconRect, 0, 0, iconRadius, iconRadius,
													ivLeftRegionColor, iconColor, iconBorderColor,
													0.0f, 1.0f, 1.0f, 0.5f);
					}
				}

				
				if (rightX > -w && rightX < width + w) {

					lineRect.ivX = rightX;
					context.setFillColor(ivRightRegionColor);
					context.fillRect(lineRect);

					if (!ivCurrentRegion->isLocked()) {
						
						iconRect.set(rightX, height - 30, iconSize);
						ivUIIconRect[2] = iconRect;
						context.drawIconInRoundRect(ivArrowLeftIcon, iconRect, iconRadius, iconRadius, 0, 0,
													ivRightRegionColor, iconColor, iconBorderColor,
													0.0f, 1.0f, 1.0f, 0.5f);
						
						iconRect.ivY -= iconSize + 2;
						ivUIIconRect[3] = iconRect;
						context.drawIconInRoundRect(zoomIcon, iconRect, iconRadius, iconRadius, 0, 0,
													ivRightRegionColor, iconColor, iconBorderColor,
													0.0f, 1.0f, 1.0f, 0.5f);
					}
				}
			}
		}
	}
	else {
		drawCenteredMessage(context, "Nothing connected", nullptr, getUIFGColor());
	}


	if (GrainApp::isDebugInfoInViews()) {

		GrainVec2 pos(10.0f, 10.0f);
		char buffer[256];

		sprintf(buffer, "magnified: %s, zoomFactor: %d", Grain::getBoolString(ivMagnified), ivZoomFactor);
		context.drawDebugText(buffer, pos);

		sprintf(buffer, "zoomFactor: %d", ivZoomFactor);
		context.drawDebugText(buffer, pos);

		sprintf(buffer, "leftSampleIndex: %lld, rightSampleIndex: %lld", ivLeftSampleIndex, ivRightSampleIndex);
		context.drawDebugText(buffer, pos);

		sprintf(buffer, "linePointsToDrawCount: %d", ivLinePointsToDrawCount);
		context.drawDebugText(buffer, pos);

		sprintf(buffer, "linePointsToDrawCountMaxUsed: %d, debugLineX: %d, debugStep: %lld",
				ivDebugLinePointsToDrawCountMaxUsed, ivDebugLineX, ivDebugStep);
		context.drawDebugText(buffer, pos);

		sprintf(buffer, "samplesInView: %lld", getSamplesInView());
		context.drawDebugText(buffer, pos);

		sprintf(buffer, "samples per pixel: %f @ 192 KHz", getSamplesPerPixel() / 44100.0 * 192000.0);
		context.drawDebugText(buffer, pos);

		if (ivAudioBuffer) {

			char subBuffer[200];
			Grain::timeStringFromSeconds(getSamplesInView() / ivAudioBuffer->getSampleRate() / 192 * 44.1, subBuffer);

			sprintf(buffer, "can display: %s @ 192 KHz", subBuffer);
			context.drawDebugText(buffer, pos);

			real64_t ppi = 118;
			real64_t totalWidth = (real64_t)ivAudioBuffer->getSampleCount() / getSamplesPerPixel() * 2.54 / ppi;
			if (totalWidth < 100)
				sprintf(buffer, "total waveform width: %.1f cm @ 118 ppi", totalWidth);
			else
				sprintf(buffer, "total waveform width: %.1f m @ 118 ppi", totalWidth / 100);
			context.drawDebugText(buffer, pos);
		}
	}

	drawFocusFrame(context);

	context.restore();
}



#pragma mark -
#pragma mark Mouse


void GrainAudioBufferView::handleMouseDown(const GrainEvent &event) noexcept {

	ivDragMode = DragMode::Nothing;
	
	GrainVec2 mouseDownPos = event.getMouseDownPos();
	
	if (!ivAudioBuffer)
		return;

	if (event.isAltPressedOnly()) {
		
		ivDragMode = DragMode::ZoomView;
		ivRememberedVerticalScale = ivVerticalScale;
		ivRememberedLeftSampleIndex = ivLeftSampleIndex;
		return;
	}
	

	for (int32_t i = 0; i < 4; i++) {
		
		if (ivUIIconRect[i].hit(mouseDownPos)) {
		
			switch (i) {
				case 0:	showRegionRight(); break;
				case 2:	showRegionLeft(); break;
					
				case 1:
					if (ivZoomFactor >= ivMagnifyMax && ivMagnified)
						zoomFit();
					else {
						ivZoomFactor = ivMagnifyMax;
						ivMagnified = true;
						showRegionLeft();
					}
					break;

				case 3:
					if (ivZoomFactor >= ivMagnifyMax && ivMagnified)
						zoomFit();
					else {
						ivZoomFactor = ivMagnifyMax;
						ivMagnified = true;
						showRegionRight();
					}
					break;
			}

			return;
		}
	}

	
	if (ivShowRegions && hasRegion()) {
		
		if (!ivCurrentRegion->isLocked()) {
			real32_t leftRegionDistance  = fabs(mouseDownPos.ivX - getRegionLeftX());
			real32_t rightRegionDistance = fabs(mouseDownPos.ivX - getRegionRightX());

			if (leftRegionDistance < 8 && leftRegionDistance < rightRegionDistance) {
		
				ivRememberedSampleIndex = ivCurrentRegion->getLeft();
				ivDragMode = DragMode::RegionLeft;
				return;
			}
			
			if (rightRegionDistance < 8 && rightRegionDistance < leftRegionDistance) {
				
				ivRememberedSampleIndex = ivCurrentRegion->getRight();
				ivDragMode = DragMode::RegionRight;
				return;
			}
		}
	}

	
	if (ivShowRegions) {
		for (int32_t i = 0; i < ivRegionInViewCount; i++) {
			GrainAudioRegionRect *regionRect = &(ivRegionRectArray[i]);
			if (mouseDownPos.hit(ivRegionRectArray[i])) {
				if (regionRect->ivRegion != ivCurrentRegion) {
					ivCurrentRegion = regionRect->ivRegion;
					fireAction();
					needsDisplay();
				}
				return;
			}
		}
	}
	
	
	if (ivCanSelect) {
		int64_t sampleIndex = sampleIndexFromViewX(mouseDownPos.ivX);
		Grain::clampInt64(sampleIndex, 0, getLastSampleIndex());
		ivSelectionSampleIndex[0] = (int32_t)sampleIndex;
		ivSelectionSampleIndex[1] = -1;
		ivDragMode = DragMode::Select;
		
		needsDisplay();
		return;
	}
}



void GrainAudioBufferView::handleMouseDrag(const GrainEvent &event) noexcept {

	int32_t deltaSamples = getSamplesForWidth(event.getMouseDragDeltaX());


	if (ivShowRegions && hasRegion()) {

		int32_t leftSampleIndex = ivCurrentRegion->getLeft();
		int32_t rightSampleIndex = ivCurrentRegion->getRight();
		int32_t newSampleIndex = ivRememberedSampleIndex + deltaSamples;

		switch (ivDragMode) {
				
			case DragMode::RegionLeft:
				if (newSampleIndex < rightSampleIndex - ivRegionMinDistance) {
					ivCurrentRegion->setLeft(newSampleIndex);
					fireAction();
					needsDisplay();
					return;
				}
				else {
					ivCurrentRegion->setLeft(rightSampleIndex - ivRegionMinDistance);
					fireAction();
					needsDisplay();
					return;
				}
			    break;

			case DragMode::RegionRight:
				if (newSampleIndex > leftSampleIndex + ivRegionMinDistance) {
					ivCurrentRegion->setRight(newSampleIndex);
					fireAction();
					needsDisplay();
					return;
				}
				else {
					ivCurrentRegion->setRight(leftSampleIndex + ivRegionMinDistance);
					fireAction();
					needsDisplay();
					return;
				}
				break;
				
			default:
				break;
		}
	}


	if (ivDragMode == DragMode::ZoomView) {
		
		real32_t deltaY = event.getMouseDragDeltaY();
		real32_t zoomFactor = deltaY >= 0.0f ? 1.0f / (1.0f + deltaY / 100.0f) : 1.0f - deltaY / 100.0f;
		ivVerticalScale = ivRememberedVerticalScale *zoomFactor;

		fireAction();
		needsDisplay();
		
		return;
	}
	
	
	if (ivDragMode == DragMode::Select) {
		
		int64_t sampleIndex = sampleIndexFromViewX(event.getMouseX());
		Grain::clampInt64(sampleIndex, 0, getLastSampleIndex());
		ivSelectionSampleIndex[1] = (int32_t)sampleIndex;
		
		needsDisplay();

		return;
	}
}



void GrainAudioBufferView::handleMouseUp(const GrainEvent &event) noexcept {

	ivDragMode = DragMode::Nothing;
}



void GrainAudioBufferView::handleScrollWheel(const GrainEvent &event) noexcept {

	int32_t deltaSamples = event.getDeltaX() * getSamplesPerPixel() * GrainApp::getScrollWheelSpeed();

	if (!ivMagnified)
		deltaSamples = (int32_t)round((real32_t)deltaSamples / ivZoomFactor) * ivZoomFactor;
	ivLeftSampleIndex -= deltaSamples;

	fireAction();
	needsDisplay();
}



void GrainAudioBufferView::handleKeyDown(const GrainEvent &event) noexcept {

	if (event.isSingleKeyChar()) {

		switch (event.getKeyChar()) {
				
			case GrainEvent::Key_Function_LeftArrow:
				if (event.isAltPressedOnly())
					slipRegionRight();
				else
					scrollRight();
				break;
				
			case GrainEvent::Key_Function_RightArrow:
				if (event.isAltPressedOnly())
					slipRegionLeft();
				else
					scrollLeft();
				break;
				
			case '+':
				if (event.isAltPressedOnly())
					zoomIn(1);
				else if (event.isControlPressedOnly())
					zoomIn(-1);
				else
					zoomIn(0);
				break;
				
			case '-':
				if (event.isAltPressedOnly())
					zoomOut(1);
				else if (event.isControlPressedOnly())
					zoomOut(-1);
				else
					zoomOut(0);
				break;

			case 'r': zoomRegion(); break;
			case 'f': zoomFit(); break;
			case 'c': scrollToMouse(); break;
			case 's': showRegionLeft(); break;
			case 'e': showRegionRight(); break;
			case 'i': setRegionLeftToMouseX(); break;
			case 'o': setRegionRightToMouseX(); break;
			case 'n': addRegionAtSelection(); break;
			case 'l': toggleRegionLock(); break;
				
			default:
				break;
		}
	}
}



void GrainAudioBufferView::setByComponent(GrainComponent *component) noexcept {

	if (component == ivVerticalScaleSlider) {
		GrainFix value = ivVerticalScaleSlider->getValue();
		ivVerticalScale = value.getReal32();
		if (ivVerticalScaleTextField)
			ivVerticalScaleTextField->setValue(value);

		fireAction();
		needsDisplay();
	}
	else if (component == ivVerticalScaleTextField) {
		GrainFix value = ivVerticalScaleTextField->getValue();
		ivVerticalScale = value.getReal32();
		if (ivVerticalScaleSlider)
			ivVerticalScaleSlider->setValue(value);
		
		fireAction();
		needsDisplay();
	}
}



void GrainAudioBufferView::setShowZeroCrossings(bool showZeroCrossings) noexcept {

	if (showZeroCrossings != ivShowZeroCrossing) {

		ivShowZeroCrossing = showZeroCrossings;
		needsDisplay();
	}
}


bool GrainAudioBufferView::getShowZeroCrossings() noexcept {
	
	return ivShowZeroCrossing;
}



void GrainAudioBufferView::setShowGrid(bool showGrid) noexcept {

	ivShowGrid = showGrid;
	needsDisplay();
}


bool GrainAudioBufferView::getShowGrid() const noexcept {
	
	return ivShowGrid;
}



void GrainAudioBufferView::setShowRegions(bool showRegions) noexcept {

	ivShowRegions = showRegions;
	needsDisplay();
}



bool GrainAudioBufferView::getShowRegions() const noexcept {

	return ivShowRegions;
}



void GrainAudioBufferView::setCanSelect(bool canSelect) noexcept {
	
	ivCanSelect = canSelect;
}



bool GrainAudioBufferView::getCanSelect() const noexcept {
	
	return ivCanSelect;
}



void GrainAudioBufferView::setVerticalScaleTextField(GrainTextField *textField) noexcept {

	ivVerticalScaleTextField = textField;
	if (textField) {
		textField->setValueRangeInt32(1, 20);
		textField->setStepReal80(0.01, 1);
		textField->setTextAlignment(GrainAlignment::Right);
		textField->setStepFlipMode(false);
		textField->setReceiverComponent(this);
		updateRepresentations();
	}
}



void GrainAudioBufferView::setVerticalScaleSlider(GrainSlider *slider) noexcept {
	
	ivVerticalScaleSlider = slider;
	if (slider) {
		slider->setUpReal80(1, 20, 1, 1, 0.01, 1);
		slider->setReceiverComponent(this);
		slider->setContinuousUpdate(isContinuousUpdate());
		updateRepresentations();
	}
}



void GrainAudioBufferView::updateRepresentations() noexcept {

	if (ivVerticalScaleTextField)
		ivVerticalScaleTextField->setValueReal32(getVerticalScale());

	if (ivVerticalScaleSlider)
		ivVerticalScaleSlider->setValueReal32(getVerticalScale());
}



bool GrainAudioBufferView::hasSelection() const noexcept{

	return ivSelectionSampleIndex[0] >= 0 && ivSelectionSampleIndex[1] >= 0;
}



void GrainAudioBufferView::removeSelection() noexcept {
	
	ivSelectionSampleIndex[0] = -1;
	ivSelectionSampleIndex[1] = -1;
	fireAction();
	needsDisplay();
}



int32_t GrainAudioBufferView::getLastSampleIndex() const noexcept {

	return ivAudioBuffer ? ivAudioBuffer->getLastSampleIndex() : 0;
}



#pragma mark -
#pragma mark Getters/Setters



bool GrainAudioBufferView::setLeftSampleIndex(int64_t index) noexcept {
	
	if (!ivAudioBuffer)
		ivLeftSampleIndex = 0;

	if (index > getLastSampleIndex())
		index = getLastSampleIndex();

	if (index != ivLeftSampleIndex) {
		ivLeftSampleIndex = index;
		fireAction();
		needsDisplay();
	}
	
	return ivAudioBuffer != nullptr;
}



void GrainAudioBufferView::setVerticalScale(real32_t scale) noexcept {
	
	ivVerticalScale = scale;
	needsDisplay();
	updateRepresentations();
}



void GrainAudioBufferView::zoomUpToOneSamplePerPixel() noexcept {
	
	if (ivMagnified)
		return;

	ivMagnified = false;
	ivZoomFactor = 1;

	fireAction();
	needsDisplay();
}



bool GrainAudioBufferView::isSampleInView(int32_t index) const noexcept {
	
	return index >= ivLeftSampleIndex && index <= ivRightSampleIndex;
}



bool GrainAudioBufferView::isRegionInView(GrainAudioRegion *region) const noexcept {
	
	if (region)
		return !(region->getRight() < ivLeftSampleIndex || region->getLeft() > ivRightSampleIndex);
	
	return false;
}



void GrainAudioBufferView::slipRegionLeft() noexcept {
	
	if (isRegionInView()) {
		ivCurrentRegion->slipLeft();
		centerAtIndex(ivCurrentRegion->getCenter());
	}
}



void GrainAudioBufferView::slipRegionRight() noexcept {
	
	if (isRegionInView()) {
		ivCurrentRegion->slipRight();
		centerAtIndex(ivCurrentRegion->getCenter());
	}
}



void GrainAudioBufferView::scrollLeft() noexcept {
	
	if (ivMagnified)
		ivLeftSampleIndex += (int32_t)(getWidth() / 4) / ivZoomFactor;
	else
		ivLeftSampleIndex += (int32_t)(getWidth() / 4 * ivZoomFactor);
	
	fireAction();
	needsDisplay();
}



void GrainAudioBufferView::scrollRight() noexcept {
	
	if (ivMagnified)
		ivLeftSampleIndex -= (int32_t)(getWidth() / 4 / ivZoomFactor);
	else
		ivLeftSampleIndex -= (int32_t)(getWidth() / 4 * ivZoomFactor);
	
	fireAction();
	needsDisplay();
}



void GrainAudioBufferView::scrollToMouse() noexcept {
	
	ivLeftSampleIndex = sampleIndexFromViewX(getMouseX()) - getSamplesInView() / 2;

	fireAction();
	needsDisplay();
}



void GrainAudioBufferView::centerAtIndex(int64_t index) noexcept {
	
	ivLeftSampleIndex = index - getSamplesInView() / 2;

	fireAction();
	needsDisplay();
}



void GrainAudioBufferView::zoomIn(int16_t mode) noexcept {
	
	int32_t newZoomFactor = ivZoomFactor;

	if (ivZoomFactor == 1) {
		newZoomFactor = 2;
		ivMagnified = true;
	}
	else if (ivMagnified) {
		if (ivZoomFactor < ivMagnifyMax)
			newZoomFactor *= 2;
	}
	else
		newZoomFactor /= 2;


	if (newZoomFactor != ivZoomFactor) {

		ivZoomFactor = newZoomFactor;

		if (hasRegion()) {

			int32_t leftIndex = ivCurrentRegion->getLeft();
			int32_t rightIndex = ivCurrentRegion->getRight();

			if (mode < 0 && isSampleInView(leftIndex))
				ivLeftSampleIndex += ((int64_t)leftIndex - ivLeftSampleIndex) / 2;
			else if (mode > 0 && isSampleInView(rightIndex))
				ivLeftSampleIndex += ((int64_t)rightIndex - ivLeftSampleIndex) / 2;
			else if (mode == 0)
				ivLeftSampleIndex += (getCenterSampleIndex() - ivLeftSampleIndex) / 2;
		}
		else
			ivLeftSampleIndex += (getCenterSampleIndex() - ivLeftSampleIndex) / 2;

		fireAction();
		needsDisplay();
	}
}



void GrainAudioBufferView::zoomOut(int16_t mode) noexcept {
	
	int32_t newZoomFactor = ivZoomFactor;

	if (ivMagnified && ivZoomFactor == 2) {
		newZoomFactor = 1;
		ivMagnified = false;
	}
	else if (ivMagnified)
		newZoomFactor /= 2;
	else if (ivZoomFactor < ivDemagnifyMax)
		newZoomFactor *= 2;


	if (newZoomFactor == ivZoomFactor)
		return;
	

	ivZoomFactor = newZoomFactor;
	
	if (hasRegion()) {
		int32_t leftIndex = ivCurrentRegion->getLeft();
		int32_t rightIndex = ivCurrentRegion->getRight();

 		if (mode < 0 && isSampleInView(leftIndex))
			ivLeftSampleIndex -= ((int64_t)leftIndex - ivLeftSampleIndex);
		else if (mode > 0 && isSampleInView(rightIndex))
			ivLeftSampleIndex -= ((int64_t)rightIndex - ivLeftSampleIndex);
		else if (mode == 0)
			ivLeftSampleIndex -= (getCenterSampleIndex() - ivLeftSampleIndex);
	}
	else
		ivLeftSampleIndex -= (getCenterSampleIndex() - ivLeftSampleIndex);

	fireAction();
	needsDisplay();
}



void GrainAudioBufferView::zoomRegion() noexcept {
	
	zoomToRegion(ivCurrentRegion);
}



void GrainAudioBufferView::zoomFit() noexcept {
	
	if (hasSelection())
		zoomLeft(ivSelectionSampleIndex[0], ivSelectionSampleIndex[1]);
	else
		zoomLeft(ivHomeSampleIndex[0], ivHomeSampleIndex[1]);
}



void GrainAudioBufferView::zoomToRegion(GrainAudioRegion *region) noexcept {
	
	if (!region)
		region = ivCurrentRegion;
	
	if (!region)
		return;
	
	zoomLeft(region->getLeft(), region->getRight());
}



void GrainAudioBufferView::zoomLeft(int32_t leftSampleIndex, int32_t rightSampleIndex) noexcept {
	
	if (!ivAudioBuffer)
		return;

	Grain::clampInt32(leftSampleIndex, 0, getLastSampleIndex());
	Grain::clampInt32(rightSampleIndex, 0, getLastSampleIndex());
	
	if (leftSampleIndex >= rightSampleIndex) {
		int32_t temp = leftSampleIndex;
		leftSampleIndex = rightSampleIndex;
		rightSampleIndex = temp;
	}
		
	int32_t sampleCount = rightSampleIndex - leftSampleIndex + 1;
	if (sampleCount < 1)
		return;

	
	bool done = false;
	for (int32_t zoomFactor = ivMagnifyMax; zoomFactor > 1; zoomFactor /= 2) {
		int32_t n = (int32_t)(getWidth() / zoomFactor);
		if (sampleCount < n) {
			ivZoomFactor = zoomFactor;
			ivMagnified = true;
			done = true;
			break;
		}
	}
	
	if (!done) {
		for (int32_t zoomFactor = 1; zoomFactor <= ivDemagnifyMax; zoomFactor *= 2) {
			int64_t n = (int64_t)getWidth() * zoomFactor;
			if (sampleCount < n) {
				ivZoomFactor = zoomFactor;
				ivMagnified = false;
				done = true;
				break;
			}
		}
	}
	
	ivLeftSampleIndex = leftSampleIndex - (getSamplesInView() - sampleCount) / 2;
	
	fireAction();
	needsDisplay();
}



void GrainAudioBufferView::showRegionLeft() noexcept {
	
	if (hasRegion()) {
		zoomUpToOneSamplePerPixel();

		int32_t leftIndex = ivCurrentRegion->getLeft();
		real32_t borderWidth = MIN(100, getWidth() / 6.0);
		ivLeftSampleIndex = leftIndex - getSamplesForWidth(borderWidth);
		
		fireAction();
		needsDisplay();
	}
}



void GrainAudioBufferView::showRegionRight() noexcept {
	
	if (hasRegion()) {
		zoomUpToOneSamplePerPixel();

		int32_t rightIndex = ivCurrentRegion->getRight();
		real32_t borderWidth = MIN(100, getWidth() / 6.0);
		ivLeftSampleIndex = rightIndex - getSamplesInView() + getSamplesForWidth(borderWidth);
		
		fireAction();
		needsDisplay();
	}
}



void GrainAudioBufferView::setRegionLeftToMouseX() noexcept {
	
	if (hasRegion()) {
		int64_t leftIndex = sampleIndexFromViewX(getMouseX());
		Grain::clampInt64(leftIndex, 0, getLastSampleIndex() - 1);
		int64_t rightIndex = ivCurrentRegion->getRight();
		Grain::clampInt64(rightIndex, leftIndex + 1, getLastSampleIndex());

		ivCurrentRegion->setLeftAndRight((int32_t)leftIndex, (int32_t)rightIndex);

		fireAction();
		needsDisplay();
	}
}



void GrainAudioBufferView::setRegionRightToMouseX() noexcept {
	
	if (hasRegion()) {
		int64_t rightIndex = sampleIndexFromViewX(getMouseX());
		Grain::clampInt64(rightIndex, 1, getLastSampleIndex());
		int64_t leftIndex = ivCurrentRegion->getLeft();
		Grain::clampInt64(leftIndex, 0, rightIndex - 1);

		ivCurrentRegion->setLeftAndRight((int32_t)leftIndex, (int32_t)rightIndex);
		
		fireAction();
		needsDisplay();
	}
}



void GrainAudioBufferView::addRegionAtSelection() noexcept {
	
	if (hasSelection() && ivAudioBuffer) {
		
		ivCurrentRegion = (GrainAudioRegion *)ivAudioBuffer->addRegion(nullptr, -1, ivSelectionSampleIndex[0], ivSelectionSampleIndex[1]);
		removeSelection();
		
		fireAction();
		needsDisplay();
	}
}



void GrainAudioBufferView::toggleRegionLock() noexcept {
	
	if (hasRegion()) {
		ivCurrentRegion->toggleLocked();
		needsDisplay();
	}
}



void GrainAudioBufferView::fitHorizontal() noexcept{

	// TODO: !!!!
}



void GrainAudioBufferView::setAudioBuffer(GrainAudioBuffer *buffer) noexcept {

	removeSelection();
	
	ivHomeSampleIndex[0] = 0;
	ivHomeSampleIndex[1] = 0;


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
		ivHomeSampleIndex[1] = getLastSampleIndex();
		ivGridWidthSamples = ivAudioBuffer->getSampleRate();
	}
	else {
		ivCurrentRegion = nullptr;
	}
	
	needsDisplay();
}



GrainAudioBuffer *GrainAudioBufferView::getAudioBuffer() const noexcept {
	
	return ivAudioBuffer;
}



GrainAudioRegion *GrainAudioBufferView::getCurrentAudioRegion() const noexcept {
	
	return hasRegion() ? ivCurrentRegion : nullptr;
}



bool GrainAudioBufferView::hasRegion() const noexcept {
	
	return ivAudioBuffer && ivCurrentRegion;
}



bool GrainAudioBufferView::selectRegion(GrainAudioRegion *region) noexcept {
	
	if (!ivAudioBuffer)
		return false;

	if (ivCurrentRegion == region)
		return false;

	
	GrainAudioRegion *r = (GrainAudioRegion *)ivAudioBuffer->getFirstRegion();
	while (r) {
		if (r == region) {
			ivCurrentRegion = region;
			needsDisplay();
			return true;
		}

		r = (GrainAudioRegion *)r->getNext();
	}
	
	return false;
}



bool GrainAudioBufferView::isRegionLeftInView() const noexcept {

	return hasRegion() ? isSampleInView(ivCurrentRegion->getLeft()) : false;
}



bool GrainAudioBufferView::isRegionRightInView() const noexcept {

	return hasRegion() ? isSampleInView(ivCurrentRegion->getRight()) : false;
}



bool GrainAudioBufferView::isRegionInView() const noexcept {

	if (hasRegion())
		return isSampleInView(ivCurrentRegion->getLeft()) & isSampleInView(ivCurrentRegion->getLeft());
	return false;
}



real32_t GrainAudioBufferView::getRegionLeftX() const noexcept {

	return hasRegion() ? viewXFromSampleIndex(ivCurrentRegion->getLeft()) : 0.0f;
}



real32_t GrainAudioBufferView::getRegionRightX() const noexcept {

	return hasRegion() ? viewXFromSampleIndex(ivCurrentRegion->getRight()) : 0.0f;
}



void GrainAudioBufferView::getRegionRect(GrainAudioRegion *region, GrainRect &outRect) const noexcept {
	
	if (region) {
		real32_t x0 = viewXFromSampleIndex(region->getLeft());
		real32_t x1 = viewXFromSampleIndex(region->getRight());
		outRect.set(x0, 0, x1 - x0, getHeight());
	}
}



GrainRect GrainAudioBufferView::getRegionHandleRect(GrainAudioRegion *region) const noexcept {
	
	if (!region)
		return GrainRect();
	
	real32_t x0 = viewXFromSampleIndex(region->getLeft());
	real32_t x1 = viewXFromSampleIndex(region->getRight());
	real32_t width = x1 - x0;
	return GrainRect(x0, 12, MAX(width, ivRegionHandleMinWidth), ivRegionHandleSize);
}



void GrainAudioBufferView::setChannel(int16_t channel) noexcept {
	
	if (ivAudioBuffer) {
		int16_t c = Grain::clampedInt16(channel, 0, ivAudioBuffer->getChannelCount() - 1);
		if (c != ivChannel) {
			ivChannel = c;
			needsDisplay();
		}
	}
}



int16_t GrainAudioBufferView::getChannel() const noexcept {
	
	return ivAudioBuffer ? Grain::clampedInt16(ivChannel, 0, ivAudioBuffer->getChannelCount() - 1) : 0;
}



real32_t GrainAudioBufferView::viewXFromSampleIndex(int32_t index) const noexcept {
	
	real64_t x = (index - ivLeftSampleIndex);
	ivMagnified ? x *= ivZoomFactor : x /= ivZoomFactor;
	return x;
}



int64_t GrainAudioBufferView::sampleIndexFromViewX(real32_t x) const noexcept {
	
	if (ivMagnified)
		return (int64_t)round((real64_t)x / ivZoomFactor + ivLeftSampleIndex);
	return (int64_t)round((x * ivZoomFactor)) + ivLeftSampleIndex;
}



real64_t GrainAudioBufferView::getSamplesPerPixel() const noexcept {
	
	return getSamplesForWidth(1);
}



real64_t GrainAudioBufferView::getSamplesForWidth(real32_t width) const noexcept {
	return ivMagnified ? width / ivZoomFactor : width * ivZoomFactor;
}



int64_t GrainAudioBufferView::getSamplesInView() const noexcept {
	
	if (ivMagnified)
		return (int64_t)((real64_t)getWidth() / ivZoomFactor + 1.0);
	return ((int64_t)getWidth() * ivZoomFactor);
}




void GrainAudioBufferView::_updateValues() noexcept {

	if (!ivAudioBuffer)
		return;

	int64_t samplesInView = getSamplesInView();
	
	int64_t minLeftSampleIndex = -samplesInView;
	if (ivLeftSampleIndex < minLeftSampleIndex)
		ivLeftSampleIndex = minLeftSampleIndex;

	
	int64_t iStep = 1;
	real64_t xf = 1.0f;
	
	if (ivMagnified) {
		xf = 1.0f * ivZoomFactor;
	}
	else {
		if (ivZoomFactor > 8192)
			iStep = 2048;
		else if (ivZoomFactor > 2048)
			iStep = 512;
		else if (ivZoomFactor > 256)
			iStep = 64;
		else if (ivZoomFactor > 32)
			iStep = 8;

		xf = 1.0f / ivZoomFactor * iStep;
	}
	
	ivDebugStep = iStep;
	
	int64_t sampleStep = ivAudioBuffer->getSampleStep() * iStep;

	int32_t lastSampleIndex = getLastSampleIndex();
	int32_t firstVisibleSampleIndex = (int32_t)Grain::clampedInt64(ivLeftSampleIndex, 0, lastSampleIndex);
	
	if (!ivMagnified && ivZoomFactor > 1) {

		// When zoomed out, then modify 'firstVisibleSampleIndex' to avoid line flickering
		
		firstVisibleSampleIndex = (firstVisibleSampleIndex / ivZoomFactor) * ivZoomFactor;
	}
	

	real32_t *s = (real32_t *)ivAudioBuffer->getDataPtr(ivChannel, firstVisibleSampleIndex);

	real32_t xEnd = (int32_t)getWidth() + 1;

	bool lineStarted = false;
	int32_t loopIndex = 0;
	int32_t linePointIndex = 0;

	for (int64_t i = ivLeftSampleIndex; i < lastSampleIndex; i += iStep) {

		real32_t x = xf * loopIndex;
		if (x > xEnd)
			break;

		if (i >= 0 && i <= lastSampleIndex)	{			// Valid sample index?
		
			if (linePointIndex >= ivMaxLineLength) {	// Should never happen!
				break;
			}

			real32_t v = *s;
			if (GRAIN_IS_NAN(v))
				v = 0.0f;
			if (v > 100.0f)
				v = 100.0f;
			else if (v < -100.0f)
				v = -100.0f;
			ivLinePoints[linePointIndex].ivX = x;
			ivLinePoints[linePointIndex].ivY = v;
			s += sampleStep;

			if (!lineStarted) {
				ivDebugLineX = x;		// Remember the x position for curve drawing
				lineStarted = true;
			}

			linePointIndex++;
		}
		
		loopIndex++;
	}


	ivRightSampleIndex = ivLeftSampleIndex + loopIndex * iStep;
	ivLinePointsToDrawCount = linePointIndex;


	if (ivLinePointsToDrawCount > ivDebugLinePointsToDrawCountMaxUsed)	// For debugging
		ivDebugLinePointsToDrawCountMaxUsed = ivLinePointsToDrawCount;
	

	// Update region handles

	manageRegionRectArray(ivAudioBuffer->getRegionCount());
	if (ivRegionRectArray) {
		ivAudioBuffer->sortRegions();

		int32_t index = 0;
		GrainAudioRegion *region = (GrainAudioRegion *)ivAudioBuffer->getFirstRegion();
		while (region) {
			GrainAudioRegionRect *regionRect = &ivRegionRectArray[index];
			GrainRect rect = getRegionHandleRect(region);	// regionRect
			regionRect->set(rect);
			regionRect->ivRegion = region;

			index++;
			region = (GrainAudioRegion *)region->getNext();
		}

		ivRegionInViewCount = index;
		

		// Adjust y position, so that regions do not overlap
		
		bool yChanged;
		do {
			yChanged = false;
			for (int32_t i = 0; i < ivRegionInViewCount - 1; i++) {
				GrainAudioRegionRect *rectA = &ivRegionRectArray[i];
				for (int32_t j = i + 1; j < ivRegionInViewCount; j++) {
					GrainAudioRegionRect *rectB = &ivRegionRectArray[j];
					if (rectB->ivX > rectA->getX2()) {
						break;
					}

					if (rectA->hit(*rectB)) {
						rectB->ivY = rectA->ivY + ivRegionHandleSize + ivRegionHandleSpacing;
						yChanged = true;
					}
				}
			}
		} while (yChanged);
	}
}
