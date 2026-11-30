//
//  GrLook.cpp
//  GrLib
//
//  Created by Roald Christesen on 02.05.15.
//

#include "GrLook.h"
#include "GrComponent.h"
#include "GrGraphicContext.h"
#include "GrSeparator.h"
#include "GrLabel.h"
#include "GrButton.h"
#include "GrIconButton.h"
#include "GrCheckBox.h"
#include "GrToggle.h"
#include "GrPopUpButton.h"
#include "GrTransportButton.h"
#include "GrStateSymbolButton.h"
#include "GrTextField.h"
#include "GrKnob.h"
#include "GrSlider.h"
#include "GrSpatSysControl.h"
#include "GrColorWheel.h"
#include "GrAudioLocationControl.h"
#include "GrIcon.h"
#include "GrGradient.h"
#include "GrLine.h"



/*
 *	Utils
 *
 ********************************************************************************/


void GrLook::disableColorMixed(GrRGB &fgColor, const GrRGB &bgColor, const GrRGB &viewColor) const noexcept {
	
	disableColorMixed(fgColor, bgColor, viewColor, mAlpha);
}



void GrLook::disableColorMixed(GrRGB &fgColor, const GrRGB &bgColor, const GrRGB &viewColor, r32_t mix) noexcept {

	GrRGB temp = bgColor;
	temp.setBlend(viewColor, mix);
	fgColor.setBlend(temp, 0.7f);
}



void GrLook::disableColor(GrRGB &fgColor, const GrRGB &bgColor) const noexcept {
	
	disableColor(fgColor, bgColor, mAlpha);
}



void GrLook::disableColor(GrRGB &bgColor, const GrRGB &viewColor, r32_t mix) noexcept {

	bgColor.setBlend(viewColor, mix);
}



void GrLook::drawBGRect(GrGraphicContext &gc, const GrRectd &rect, const GrRGB &bgColor, const GrRGB &borderColor, r32_t borderSize, r32_t radius) const noexcept {

    gc.setFillColor(bgColor);
		
	if (borderSize > 0) {
		GrRectd strokeRect(rect, borderSize * 0.5f);
        gc.addRoundRectPath(strokeRect, radius);
        gc.setStrokeColor(borderColor);
        gc.setStrokeWidth(borderSize);
        gc.drawPath();
	}
	else {
        gc.addRoundRectPath(rect, radius);
        gc.fillPath();
	}
}



void GrLook::drawBGRect(GrGraphicContext &gc, const GrRectd &rect, const GrRGB &bgColor, const GrRGB &borderColor, r32_t borderSize, r32_t radius1, r32_t radius2, r32_t radius3, r32_t radius4) const noexcept {
	
    gc.setFillColor(bgColor);
		
	if (borderSize > 0) {
		GrRectd strokeRect(rect, borderSize * 0.5f);
        gc.addRoundRectPath(strokeRect, radius1, radius2, radius3, radius4);
        gc.setStrokeColor(borderColor);
        gc.setStrokeWidth(borderSize);
        gc.drawPath();
	}
	else {
        gc.addRoundRectPath(rect, radius1, radius2, radius3, radius4);
        gc.fillPath();
	}
}



void GrLook::drawBGRoundBar(GrGraphicContext &gc, const GrRectd &rect, const GrRGB &bgColor, const GrRGB &borderColor, r32_t borderSize) const noexcept {
	
    gc.setFillColor(bgColor);
		
	if (borderSize > 0) {
		GrRectd buttonRect(rect, borderSize * 0.5f);
        gc.addRoundBarPath(buttonRect);
        gc.setStrokeColor(borderColor);
        gc.setStrokeWidth(borderSize);
        gc.drawPath();
	}
	else {
        gc.addRoundBarPath(rect);
        gc.fillPath();
	}
}



void GrLook::drawCircleSlider(GrGraphicContext &gc, r32_t offset, r32_t value, const GrVec2d &center, r32_t radius, r32_t trackSize, r32_t startAngle, r32_t angleSpan, const GrRGB &trackColor, const GrRGB &indicatorColor, const GrRGB &handleColor, bool enabled) const noexcept {

	r32_t innerRadius = radius - trackSize;


	// Draw track

	r32_t a1 = startAngle;
	r32_t a2 = offset > 0 ? startAngle + angleSpan * (value > offset ? offset : value) : startAngle;
	r32_t a3 = startAngle + angleSpan * (value > offset ? value : offset);
	r32_t a4 = startAngle + angleSpan;

	if (a2 > a1) {
        gc.setFillColor(trackColor);
        gc.fillRing(center, innerRadius, radius, a1, a2 - a1);
	}

	if (a3 < a4) {
        gc.setFillColor(trackColor);
        gc.fillRing(center, innerRadius, radius, a3, a4 - a3);
	}
		
		
	{
		GrVec2d v(radius - trackSize * 0.5f, 0);
		v.rotate(startAngle);
		v += center;
        gc.fillCircle(v, trackSize * 0.5f);
	}

	{
		GrVec2d v(radius - trackSize * 0.5f, 0);
		v.rotate(startAngle + angleSpan);
		v += center;
        gc.fillCircle(v, trackSize * 0.5f);
	}


	// Draw the indicator

	if (std::fabsf(a2 - a3) > FLT_EPSILON || !enabled) {
        gc.setFillColor(indicatorColor);
        gc.fillRing(center, innerRadius, radius, a2, a3 - a2);

		r32_t a = startAngle + value * angleSpan;
		bool flag = std::fabsf(a - a2) > std::fabsf(a - a3);
			

		if (flag || !enabled) {
			GrVec2d v(radius - trackSize * 0.5f, 0);
			v.rotate(a2);
			v += center;
            gc.fillCircle(v, trackSize * 0.5f);
		}
			
		if (!flag || !enabled) {
			GrVec2d v(radius - trackSize * 0.5f, 0);
			v.rotate(a3);
			v += center;
            gc.fillCircle(v, trackSize * 0.5f);
		}
	}


	// Draw the handle

	if (enabled) {
		GrVec2d v(radius - trackSize * 0.5f, 0);
		v.rotate(startAngle + value * angleSpan);
		v += center;
			
        gc.setFillColor(handleColor);
        gc.fillCircle(v, trackSize * 0.5f);
	}
}



void GrLook::drawComponentBorder(GrGraphicContext &gc, GrComponent *component) const noexcept {
	
	if (component) {
		
		GrRectd boundsRect = component->boundsRect();
		GrRGB color = component->uiColor(Gr::UI_COLOR_LINE);
		r32_t borderSize = component->borderSize();
		borderSize = 1;
		
		GrRectd strokeRect(boundsRect, borderSize * 0.5f);
        gc.addRoundRectPath(strokeRect, component->radius());
        gc.setStrokeColor(color);
        gc.setStrokeWidth(borderSize);
        gc.strokePath();
	}
}



/*
 *	Separator
 *
 ********************************************************************************/


void GrLook::drawSeparator(GrGraphicContext &gc, GrSeparator *component) const noexcept {
	
	if (component) {
		
		GrRectd boundsRect = component->boundsRect();
		GrRGB color = component->uiColor(Gr::UI_COLOR_LINE);

        gc.setFillColor(color);
        gc.fillRect(boundsRect);
	}
}



/*
 *	Label
 *
 ********************************************************************************/


void GrLook::drawLabel(GrGraphicContext &gc, GrLabel *component) const noexcept {

	if (component) {

		
		GrRectd boundsRect = component->boundsRect();
		GrRGB labelColor = component->uiLabelColor();

		if (component->shouldFillBG()) {
			GrRGB fillColor = component->uiBGColor();
            gc.setFillColor(fillColor);
            gc.fillRoundRect(boundsRect, component->radius());
		}

        gc.drawTextInRect(component->textUtf8(), boundsRect, component->textAlignment(), component->font(), labelColor, component->isEnabled() ? 1 : mAlpha);
	}
}



/*
 *	Button
 *
 ********************************************************************************/


void GrLook::drawButton(GrGraphicContext &gc, GrButton *component) const noexcept {
	
	if (component) {

		GrRectd boundsRect = component->boundsRect();
		r32_t radius = component->radius();
		r32_t borderSize = component->borderSize();
		
		bool doesDrawAsButton = component->doesDrawAsButton();
		bool enabled = component->isEnabled();
		bool selected = component->isSelected();
		bool highlighted = component->isHighlighted();
		
		GrRGB viewColor = component->uiViewColor();
		GrRGB bgColor = component->uiBGColor();
		if (!doesDrawAsButton && !highlighted && !selected)
			bgColor = viewColor;
			
		GrRGB fgColor = component->uiFGColor();
		GrRGB borderColor = component->uiLineColor();
			
		if (!enabled) {
			disableColorMixed(fgColor, bgColor, viewColor);
			disableColor(borderColor, viewColor);
			disableColor(bgColor, viewColor);
		}
				
		if (doesDrawAsButton) {
			drawBGRect(gc, boundsRect, bgColor, borderColor, borderSize, radius);
		}
		
		if (component->hasText()) {
			GrRectd textRect = component->contentRect();
            gc.drawTextInRect(component->textUtf8(), textRect, GrAlignment::Center, component->font(), fgColor);
		}
	}
}



/*
 *	IconButton
 *
 ********************************************************************************/


void GrLook::drawIconButton(GrGraphicContext &gc, GrIconButton *component) const noexcept {
	
	if (!component)
		return;
	

	// Get colors

	i32_t bgColorIndex = Gr::UI_COLOR_BG;
	i32_t fgColorIndex = Gr::UI_COLOR_FG;
	i32_t borderColorIndex = Gr::UI_COLOR_BG;
	
	bool enabled = component->isEnabled();
	bool selected = component->isSelected();
	bool highlighted = component->isHighlighted();
	
	GrIconButton::Style style = component->style();

	
	i32_t setColorIndex = Gr::uiGetColorOffset(selected, highlighted);
	
	switch (style) {
		case GrIconButton::Style::Simple:
			fgColorIndex = setColorIndex + Gr::UI_COLOR_SWITCH_FIRST;
			break;
			
		case GrIconButton::Style::Button:
		case GrIconButton::Style::CircleButton:
			borderColorIndex = enabled ? Gr::UI_COLOR_LINE : Gr::UI_COLOR_LINE;	// TODO:-----
			
		case GrIconButton::Style::CircleSelect:
		case GrIconButton::Style::Tab1:
		case GrIconButton::Style::Tab2:
			bgColorIndex = setColorIndex + Gr::UI_COLOR_BG_FIRST;
			fgColorIndex = setColorIndex + Gr::UI_COLOR_FG_FIRST;
			break;
			
		case GrIconButton::Style::Circle:
			fgColorIndex = fgColorIndex = setColorIndex + Gr::UI_COLOR_FG_FIRST;
			if (setColorIndex == Gr::UI_COLOR_OFFSET_NORMAL)
				borderColorIndex = Gr::UI_COLOR_LINE;
			else if (setColorIndex == Gr::UI_COLOR_OFFSET_NORMAL)	// TODO:-----
				borderColorIndex = Gr::UI_COLOR_LINE;	// TODO:-----
			else
				borderColorIndex = setColorIndex + Gr::UI_COLOR_SWITCH_FIRST;
			break;
			
		default:
			break;
	}

	GrRGB viewColor = component->uiViewColor();
	GrRGB bgColor = component->uiColor(bgColorIndex);
	GrRGB fgColor = component->uiColor(fgColorIndex);
	GrRGB borderColor = component->uiColor(borderColorIndex);

	if (!enabled) {
		disableColorMixed(fgColor, bgColor, viewColor);
		disableColorMixed(borderColor, bgColor, viewColor);
		disableColor(bgColor, viewColor);
	}
	
	r32_t alpha = GrApp::uiDisabledAlpha(component->isEnabled());

	
	// Draw the background and the border
	
	r32_t borderSize = component->borderSize();
	r32_t radius = component->radius();

	GrRectd boundsRect = component->boundsRect();
	boundsRect.inset(borderSize / 2);
	GrRectd centeredSquare = boundsRect.centeredSquare();
	
	
	if (style == GrIconButton::Style::Circle) {
		if (borderSize > FLT_EPSILON) {
			centeredSquare.inset(borderSize / 2);
            gc.setStrokeWidth(borderSize);
            gc.setStrokeColor(borderColor);
            gc.strokeOval(centeredSquare);
		}
	}
	else if (style == GrIconButton::Style::Button) {
        gc.setFillColor(bgColor);
        gc.fillRoundRect(boundsRect, radius);
		if (borderSize > FLT_EPSILON) {
            gc.setStrokeWidth(borderSize);
            gc.setStrokeColor(fgColor);
            gc.strokePath();
		}
	}
	else if (style == GrIconButton::Style::CircleButton) {
        gc.setFillColor(bgColor);
        gc.fillOval(centeredSquare);
		if (borderSize > FLT_EPSILON) {
            gc.setStrokeWidth(borderSize);
            gc.setStrokeColor(fgColor);
            gc.strokeOval(centeredSquare);
		}
	}
	else if (style == GrIconButton::Style::CircleSelect) {
		if (highlighted || selected) {
            gc.setFillColor(bgColor);
            gc.fillOval(centeredSquare);
		}
	}
	else if (style == GrIconButton::Style::Tab1) {
		if (highlighted || selected) {
            gc.setFillColor(bgColor);
            gc.fillOval(centeredSquare);
			if (borderSize > FLT_EPSILON) {
                gc.setStrokeColor(fgColor);
                gc.strokeOval(centeredSquare);
			}
		}
	}


	// Draw the icon

	const GrIcon *icon = component->icon();
	const GrIcon *altIcon = component->altIcon();
	if (selected && altIcon)
		icon = altIcon;
	if (icon) {
		GrRectd iconRect = icon->getCenteredRect(boundsRect);
        gc.drawIcon(icon, iconRect, fgColor, alpha);
	}
}



/*
 *	CheckBox
 *
 ********************************************************************************/


void GrLook::drawCheckBox(GrGraphicContext &gc, GrCheckBox *component) const noexcept {

	if (!component)
		return;

	if (component->doesDrawAsButton()) {
		drawButton(gc, component);
		return;
	}
	
	
	GrRectd boundsRect = component->boundsRect();
	r32_t radius = component->radius();
	r32_t checkSize = component->checkSize();
	GrBorderd padding = component->padding();
	
	bool enabled = component->isEnabled();
	bool selected = component->isSelected();
	bool highlighted = component->isHighlighted();

	i32_t radioGroup = component->radioGroup();

	GrRGB viewColor = component->uiViewColor();
	GrRGB bgColor = component->uiBGColor(false, false);
	GrRGB markColor = component->GrComponent::uiColor(Gr::UI_COLOR_BG_SELECTED);
	GrRGB statusColor = GrRGB::statusColor(selected, highlighted, bgColor, markColor);

	if (!enabled) {
		disableColorMixed(statusColor, bgColor, viewColor);
		disableColor(bgColor, viewColor);
	}
	
	if (component->hasText()) {

		GrRGB labelColor = component->uiLabelColor();
		r32_t alpha = GrApp::uiDisabledAlpha(component->isEnabled());
	
		GrRectd textRect = boundsRect;
		textRect.mX += checkSize + padding.mLeft;
		textRect.mWidth -= checkSize + padding.mLeft;
		
        gc.drawTextInRect(component->textUtf8(), textRect, component->textAlignment(), component->font(), labelColor, alpha);
	}

	GrRectd checkRect(0, (boundsRect.mHeight - checkSize) / 2, checkSize, checkSize);

	if (radioGroup != 0)
		radius = checkRect.mWidth / 2;

    gc.setFillColor(bgColor);
		
	if (radioGroup != 0)
        gc.fillOval(checkRect);
	else
        gc.fillRoundRect(checkRect, radius);

	if (selected || highlighted) {

		GrRectd statusRect = checkRect;
		r32_t insetSize = highlighted ? 3 : 2;
		if (radioGroup != 0)
			insetSize -= 1;
		statusRect.inset(insetSize);

        gc.setFillColor(statusColor);
		
		if (radioGroup != 0)
            gc.fillOval(statusRect);
		else
            gc.fillRect(statusRect);
	}
}
	


/*
 *	Toggle
 *
 ********************************************************************************/


void GrLook::drawToggle(GrGraphicContext &gc, GrToggle *component) const noexcept {
	
	if (!component)
		return;
	

	GrRectd boundsRect = component->boundsRect();
	GrBorderd padding = component->padding();
	r32_t diameter = boundsRect.mHeight - 2 * padding.mLeft;
	r32_t borderSize = component->borderSize();

	bool enabled = component->isEnabled();
	bool selected = component->isSelected();
	bool highligted = component->isHighlighted();
	
	GrRGB bgColor = component->uiBGColor(false, highligted);
	GrRGB fgColor = component->uiFGColor(selected, highligted);
	GrRGB borderColor = component->uiLineColor();

	if (!enabled) {
		GrRGB viewColor = component->uiViewColor();
		disableColorMixed(fgColor, bgColor, viewColor);
		disableColorMixed(borderColor, bgColor, viewColor);
		disableColor(bgColor, viewColor);
	}

	drawBGRoundBar(gc, boundsRect, bgColor, borderColor, borderSize);


	// Indicator
	
	r32_t x = selected ? boundsRect.mWidth - padding.mLeft - diameter : padding.mLeft;
	if (highligted)
		x = (boundsRect.mWidth - diameter) / 2;
	GrRectd statusRect(x, padding.mLeft, diameter, diameter);
		
    gc.setFillColor(fgColor);
    gc.fillOval(statusRect);
}



/*
 *	PopUpButton
 *
 ********************************************************************************/


void GrLook::drawPopUpBezel(GrGraphicContext &gc, GrPopUpButton *component) const noexcept {
	
	if (!component)
		return;
	
	
	GrRectd boundsRect = component->boundsRect();
	r32_t borderSize = component->borderSize();
	r32_t radius = component->radius();
	
	bool enabled = component->isEnabled();
	bool highlighted = component->isHighlighted();
	
	GrRGB bgColor = component->uiBGColor(false, highlighted);
	GrRGB fgColor = component->uiFGColor(false, highlighted);
	GrRGB borderColor = component->uiLineColor();

	if (!enabled) {
		GrRGB viewColor = component->uiViewColor();
		disableColorMixed(fgColor, bgColor, viewColor);
		disableColor(borderColor, viewColor);
		disableColor(bgColor, viewColor);
	}
	
	drawBGRect(gc, boundsRect, bgColor, borderColor, borderSize, radius);

	
	// Draw arrow
	
	GrRectd arrowRect(boundsRect.mWidth - 16, std::roundf(boundsRect.mHeight / 2 - 2), 9, 5);

    gc.setFillColor(fgColor);
    gc.fillTriangle(arrowRect, GrDirection::TopToBottom);
}



void GrLook::drawPopUpText(GrGraphicContext &gc, GrPopUpButton *component, const GrRectd &rect, const char *text) const noexcept {
	
	if (component) {

		drawPopUpBezel(gc, component);

		bool enabled = component->isEnabled();
		bool highlighted = component->isHighlighted();
	
		GrRGB fgColor = component->uiFGColor(false, highlighted);
		if (!enabled) {
			GrRGB viewColor = component->uiViewColor();
			GrRGB bgColor = component->uiBGColor(false, highlighted);
			disableColorMixed(fgColor, bgColor, viewColor);
		}

        gc.drawTextInRect(text, rect, GrAlignment::Left, component->font(), fgColor);
	}
}



/*
 *	TransportButton
 *
 ********************************************************************************/


void GrLook::drawTransportButton(GrGraphicContext &gc, GrTransportButton *component) const noexcept {
	
	if (!component)
		return;
	
	
	GrRectd boundsRect = component->boundsRect();
	GrVec2d center = boundsRect.center();
	r32_t minSize = boundsRect.shortSide();
	
	bool enabled = component->isEnabled();

	GrRGB bgColor =	component->uiBGColor();
	GrRGB fgColor = component->uiFGColor();
	GrRGB borderColor = component->uiLineColor();

	if (!enabled) {
		GrRGB viewColor = component->uiViewColor();
		disableColorMixed(fgColor, bgColor, viewColor);
		disableColorMixed(borderColor, bgColor, viewColor);
		disableColor(bgColor, viewColor);
	}

	
	r32_t radius = component->radius();
	
	
    gc.setFillColor(bgColor);
    gc.fillRoundRect(boundsRect, radius);

	
    gc.setFillColor(fgColor);

	
	// Draw Symbol
	
	switch (component->type()) {

		case GrTransportButton::Type::Play:
			
			if (component->isPlaying()) {
				if (component->isPlayButtonGoesStop()) {
					r32_t size = minSize / 2.5f;
                    gc.fillRect(center.mX - size / 2, center.mY - size / 2, size, size);
				}
				else {
					r32_t size = minSize / 2;
					r32_t barWidth = size / 3;
					
					GrRectd rect(center.mX - barWidth * 1.5f, center.mY - size / 2, barWidth, size);
                    gc.fillRect(rect);
					rect.mX = center.mX + barWidth * 1.5f - barWidth;
                    gc.fillRect(rect);
				}
			}
			else {
				r32_t size = minSize / 2;
				GrRectd rect(center.mX - size / 2, center.mY - size / 2, size, size);
                gc.fillTriangle(rect, GrDirection::LeftToRight);
			}
			break;

		case GrTransportButton::Type::Pause:
		case GrTransportButton::Type::ToStart:
		case GrTransportButton::Type::ToEnd:
		case GrTransportButton::Type::Rewind:
		case GrTransportButton::Type::FastForward:
		case GrTransportButton::Type::Rec:
		case GrTransportButton::Type::Next:
		case GrTransportButton::Type::Previous:
			// Todo implement ...

		default:
			break;
	}
}



/*
 *	StateSymbolButton
 *
 ********************************************************************************/


void GrLook::drawStateSymbolButton(GrGraphicContext &gc, GrStateSymbolButton *component) const noexcept {
	
	if (!component)
		return;
	
	
	GrRectd boundsRect = component->boundsRect();
	GrVec2d center = boundsRect.center();
	r32_t minSize = boundsRect.shortSide();
	
	GrRGB fgColor = component->uiColor(Gr::UI_COLOR_FG);
	r32_t alpha = 1;
	
	if (!component->isEnabled()) {
		alpha = 0.2f;
	}
	else if (component->isHighlighted()) {
		alpha = 0.7f;
	}
	
    gc.setStrokeColor(fgColor, alpha);
    gc.setStrokeWidth(1.5f);
    gc.setStrokeCapStyle(GrStrokeCapStyle::Round);


	// Draw Symbol
	
	switch (component->symbol()) {
			
		case GrStateSymbolButton::Symbol::OnOff:
            gc.strokeCircle(center, minSize * 0.4f);
			if (component->isSelected()) {
                gc.strokeLine(center.mX, center.mY - minSize * 0.2f, center.mX, center.mY + minSize * 0.2f);
			}
			break;
			
		default:
			break;
	}
}



/*
 *	TextField
 *
 ********************************************************************************/


void GrLook::drawTextFieldBG(GrGraphicContext &gc, GrTextField *component) const noexcept {
	
	if (component) {

		r32_t borderSize = component->borderSize();
		r32_t radius = component->radius();
		
		GrRectd boundsRect = component->boundsRect();
		GrRGB bgColor = component->uiTextFieldBGColor(false);
		GrRGB borderColor = component->uiLineColor();
		
		if (!component->isEnabled()) {
			GrRGB viewColor = component->uiViewColor();
			disableColor(borderColor, viewColor, mAlpha);
			disableColor(bgColor, viewColor, mAlpha);
		}
		
		drawBGRect(gc, boundsRect, bgColor, borderColor, borderSize, radius);
	}
}



void GrLook::drawTextFieldSelectionBG(GrGraphicContext &gc, GrTextField *component, r32_t x1, r32_t x2) const noexcept {

	if (component) {
		
		GrRectd rect = component->contentRect();
		rect.mX = x1;
		rect.mWidth = x2 - x1;

		GrRGB color = component->uiTextFieldBGColor(true);

		if (!component->isEnabled()) {
			GrRGB viewColor = component->uiViewColor();
			disableColor(color, viewColor, mAlpha);
		}
		
        gc.setFillColor(color);
        gc.fillRect(rect);
	}
}



void GrLook::drawTextFieldCursor(GrGraphicContext &gc, GrTextField *component, r32_t x) const noexcept {
	
	if (component) {
		
		GrRectd rect = component->contentRect();
		rect.mX = x - 1;
		rect.mWidth = 2;
		
		GrRGB color = component->uiColor(Gr::UI_COLOR_TEXTFIELD_IBEAM);
		if (!component->isEnabled()) {
			GrRGB viewColor = component->uiViewColor();
			disableColor(color, viewColor, mAlpha);
			color.setBlend(viewColor, mInvAlpha);
		}
		
        gc.setFillColor(color);
        gc.fillRect(rect);
	}
}



/*
 *	Knob
 *
 ********************************************************************************/


void GrLook::drawKnob(GrGraphicContext &gc, GrKnob *component) const noexcept {

	if (component) {

		r32_t normalizedValue = component->normalizedValue();
		r32_t normalizedOffsetValue = component->normalizedOffsetValue();

		bool enabled = component->isEnabled();

		GrRectd boundsRect = component->boundsRect();
		GrRectd trackRect = component->trackRect();
		GrRectd knobRect = component->knobRect();
	
		GrVec2d center = knobRect.center();
		r32_t radius = trackRect.radius();
		
		r32_t trackSize = GR_MIN(radius / 1.8f, component->trackSize());
		r32_t trackStartAngle = 90.0f + component->trackAngleOffset();
		r32_t trackAngleSpan = component->trackAngleSpan();
	
		bool filled = component->shouldFillBG();

		GrRGB viewColor = component->uiViewColor();
		GrRGB bgColor = filled ? component->uiColor(Gr::UI_COLOR_BG) : viewColor;
		GrRGB fgColor = component->uiColor(Gr::UI_COLOR_FG);
		GrRGB trackColor = component->uiTrackColor();
		GrRGB indicatorColor = component->uiIndicatorColor();
		GrRGB handleColor = component->uiHandleColor();

		if (!enabled) {

			disableColorMixed(fgColor, bgColor, viewColor);
			disableColorMixed(trackColor, bgColor, viewColor);
			disableColorMixed(indicatorColor, bgColor, viewColor);
			disableColorMixed(handleColor, bgColor, viewColor);
			disableColor(bgColor, viewColor);
		}

		if (filled) {
            gc.setFillColor(bgColor);
            gc.fillCircle(center, boundsRect.shortSide() / 2);
		}


		drawCircleSlider(gc, normalizedOffsetValue, normalizedValue,
						 center, radius,
						 trackSize, trackStartAngle, trackAngleSpan,
						 trackColor, indicatorColor, handleColor, enabled);
	

		// Draw the text in the center
	
		if (component->shouldDisplayValue()) {
		
			GrRGB textColor = component->uiColor(Gr::UI_COLOR_FG);
			if (!enabled)
				textColor.setBlend(bgColor, mInvAlpha);
			GrRectd textRect = component->knobRect();
			textRect.mY += component->textYOffset();

			char buffer[GrFix::STR_BUFFER_SIZE];
			GrFix value = component->value();
			value.toStr(buffer, GrFix::STR_BUFFER_SIZE, component->displayPrecision());

            gc.drawTextInRect(buffer, textRect, component->textAlignment(), component->font(), textColor);
		}
	}
}



/*
 *	Slider
 *
 ********************************************************************************/


void GrLook::drawSlider(GrGraphicContext &gc, GrSlider *component) const noexcept {
	
	if (!component)
		return;


	GrRectd boundsRect = component->boundsRect();
	GrRectd handleRect;
	
	GrSlider::SliderType sliderType = component->sliderType();
//	GrSlider::HandleType handleType = component->getHandleType();		// TODO
	
	bool enabled = component->isEnabled();
	bool horizontal = component->isHorizontal();
	
	r64_t offsetValue = component->offsetValue().real64();
	r64_t minValue = component->minValue().real64();
	r64_t maxValue = component->maxValue().real64();
	
	r64_t offsetPos = component->normalizedOffsetValue();
	r64_t handlePos = component->normalizedValue();
	
	bool indicatorVisibility = component->isIndicatorVisible();
	
	bool hasGradient = component->hasGradient();
	GrGradient *gradient = component->gradient();
	
	r32_t handleSize = component->handleSize();
	r32_t trackSize = component->trackSize();


	GrRectd trackRect;
	GrRectd indicatorRect;

	r32_t handleRadius;
	r32_t trackRadius = 0;
	r32_t trackMargin = 0;
	r32_t min, max, length;
	
	
	
	// Compute the positions and dimensions
	
	if (horizontal) {
		
		if (handleSize > boundsRect.mHeight)
			handleSize = boundsRect.mHeight;
		handleRadius = handleSize / 2;
			
		if (trackSize > boundsRect.mHeight)
			trackSize = boundsRect.mHeight;
		trackRadius = trackSize / 2;
				
		trackMargin = handleRadius - trackRadius;
				
		if (trackMargin > 0) {
			trackRect.set(trackMargin, boundsRect.mHeight / 2 - trackRadius, boundsRect.mWidth - 2 * trackMargin, trackSize);
			min = 0;
			max = boundsRect.mWidth - handleSize;
		}
		else {
			trackMargin = 0;
			trackRect.set(0, boundsRect.mHeight / 2 - trackRadius, boundsRect.mWidth, trackSize);
			min = trackRadius - handleRadius;
			max = boundsRect.mWidth - (trackRadius - handleRadius) - handleSize;
		}
		
		length = max - min;
		
		
		handleRect.set(min + handlePos * length, (boundsRect.mHeight - handleSize) / 2, handleSize, handleSize);
		
		r32_t indicatorX0 = min + offsetPos * length + handleRadius;
		r32_t indicatorX1 = handleRect.centerX();
		if (offsetValue == minValue)
			indicatorX0 = 0;
		else if (offsetValue == maxValue)
			indicatorX0 = boundsRect.mWidth;
		if (indicatorX0 > indicatorX1)
			Gr::swapReal32(indicatorX0, indicatorX1);
		
		indicatorRect.set(indicatorX0, trackRect.mY, indicatorX1 - indicatorX0, trackRect.mHeight);
	}
	else {	// vertical
		
		if (handleSize > boundsRect.mWidth)
			handleSize = boundsRect.mWidth;
		handleRadius = handleSize / 2;
			
		if (trackSize > boundsRect.mWidth)
			trackSize = boundsRect.mWidth;
		trackRadius = trackSize / 2;
				
		trackMargin = handleRadius - trackRadius;
				
		if (trackMargin > 0) {
			trackRect.set(boundsRect.mWidth / 2 - trackRadius, trackMargin, trackSize, boundsRect.mHeight - 2 * trackMargin);
			min = 0;
			max = boundsRect.mHeight - handleSize;
		}
		else {
			trackMargin = 0;
			trackRect.set(boundsRect.mWidth / 2 - trackRadius, 0, trackSize, boundsRect.mHeight);
			min = trackRadius - handleRadius;
			max = boundsRect.mHeight - (trackRadius - handleRadius) - handleSize;
		}
		
		length = max - min;
		
		handleRect.set((boundsRect.mWidth - handleSize) / 2, max - handlePos * length, handleSize, handleSize);
		
		r32_t indicatorY0 = max - offsetPos * length + handleRadius;
		r32_t indicatorY1 = handleRect.centerY();
		if (offsetValue == minValue)
			indicatorY0 = boundsRect.mHeight;
		else if (offsetValue == maxValue)
			indicatorY0 = 0;
		if (indicatorY0 < indicatorY1)
			Gr::swapReal32(indicatorY0, indicatorY1);
		
		indicatorRect.set(trackRect.mX, indicatorY0, trackRect.mWidth, indicatorY1 - indicatorY0);
	}
	
	
	// Collect all colors
	
	GrRGB viewColor = component->uiViewColor();
	GrRGB trackColor = component->uiTrackColor();
	GrRGB indicatorColor = component->uiIndicatorColor();
	GrRGB handleColor = component->uiHandleColor();
	
	GrRGB customColor = component->color();
	
	if (sliderType == GrSlider::SliderType::Normal && customColor.isValidUiColor()) {
		trackColor.setBlend(customColor, viewColor, 0.7f);
		indicatorColor = customColor;
	}
	
	if (!enabled) {
		trackColor.setBlend(viewColor, mInvAlpha);
		indicatorColor.setBlend(viewColor, mInvAlpha);
		handleColor.setBlend(viewColor, mInvAlpha);
	}
	
	
	bool handleInside = handleRadius < trackRadius;
	if (handleInside && hasGradient) {
		if (enabled)
			handleColor.black();
		if (hasGradient)
			indicatorVisibility = false;
	}
	
	
	// Draw the track
	
	if (trackSize >= 0.5f) {

        gc.save();

        gc.beginPath();
        gc.addRoundBarPath(trackRect);
        gc.clipPath();
		
		if (enabled && hasGradient) {
			
			// Gradient
			
			GrVec2d startPos;
			GrVec2d endPos;
			if (horizontal) {
				startPos.set(min, 0);
				endPos.set(max, 0);
			}
			else {
				startPos.set(0, max);
				endPos.set(0, min);
			}
			gradient->draw(gc, startPos, endPos);
		}
		else {
			
            gc.setFillColor(trackColor);
            gc.fillRect(trackRect);
			
			if (indicatorVisibility) {
                gc.setFillColor(indicatorColor);
                gc.fillRect(indicatorRect);
			}
		}
		
        gc.restore();
	}
	
	
	// Draw the handle
	
	if (hasGradient && component->handleType() == GrSlider::HandleType::ColorCircle) {
		
		GrRGB color = component->uiColor(Gr::UI_COLOR_VIEW);
		
        gc.setFillColor(color);
        gc.fillOval(handleRect);
		
		gradient->lookUpColor(handlePos, color);
        gc.setFillColor(color);
		
		GrRectd rect = handleRect;
		rect.inset(2);
        gc.fillOval(rect);
	}
    else if (component->handleType() == GrSlider::HandleType::Fader) {
        
        gc.setFillColor(handleColor);
        GrRectd rect = handleRect;
        if (component->isVertical()) {
            r64_t w = Gr::minOfReal64(component->width(), component->maxWidth());
            rect.mX = component->centerX() - w / 2;
            rect.mWidth = w;
        }
        else {
            r64_t h = Gr::minOfReal64(component->height(), component->maxHeight());
            rect.mY = component->centerY() - h / 2;
            rect.mHeight = h;
        }
        gc.fillRoundRect(rect, component->radius());
    }
    else {
     
        gc.setFillColor(handleColor);
        gc.fillOval(handleRect);
    }
	
	
	component->setHandleRect(handleRect);
}



/*
 *    ColorWheel
 *
 ********************************************************************************/


void GrLook::drawSpatSysControl(GrGraphicContext &gc, GrSpatSysControl *component) const noexcept {

    if (component) {

        bool enabled = component->isEnabled();
        bool filled = component->shouldFillBG();
        GrRectd activeRect = component->activeRect();
        GrVec2d center = activeRect.center();
        r32_t radius = activeRect.radius();
        r64_t min = component->minValue().real64();
        r64_t max = component->maxValue().real64();
        r64_t padding = component->handleSize() / 2;
        r64_t top = component->height() - component->handleSize() - padding;
        r64_t bottom = component->handleSize() + padding;
        r64_t x1 = activeRect.x();
        r64_t x2 = activeRect.x2();
        
        GrRGB viewColor = component->uiViewColor();
        GrRGB bgColor = filled ? component->uiColor(Gr::UI_COLOR_BG) : viewColor;
        GrRGB fgColor = component->uiColor(Gr::UI_COLOR_FG);
        GrRGB trackColor = component->uiTrackColor();
        GrRGB indicatorColor = component->uiIndicatorColor();
        GrRGB handleColor = component->uiHandleColor();

        if (!enabled) {
            disableColorMixed(fgColor, bgColor, viewColor);
            disableColorMixed(trackColor, bgColor, viewColor);
            disableColorMixed(indicatorColor, bgColor, viewColor);
            disableColorMixed(handleColor, bgColor, viewColor);
            disableColor(bgColor, viewColor);
        }

        gc.setFillColor(trackColor);
        gc.fillCircle(center, radius);

        if (component->mode() == GrSpatSysControl::Mode::Distance) {
            
            if (component->defaultValue() < component->maxValue()) {
                gc.setStrokeColor(fgColor, 0.25f);
                gc.setStrokeWidth(1.5);
                GrFix r = GrFix::remap(min, max, 0, radius, component->defaultValue());
                gc.strokeCircle(center, r.real64());
            }
            
            gc.setStrokeColor(indicatorColor);
            gc.setStrokeWidth(component->handleSize());
            r64_t r = Gr::remap(min, max, component->handleSize() / 2, radius - component->handleSize() / 2, component->value().real32());
            gc.strokeCircle(center, r);
        }
        else if (component->mode() == GrSpatSysControl::Mode::Elevation) {

            gc.setStrokeColor(fgColor, 0.25f);
            gc.setStrokeWidth(1.5);
            r64_t y = Gr::remap(min, max, top, bottom, component->offsetValue().real64());
            gc.strokeHorizontalLine(x1, x2, y);

            r64_t y2 = Gr::remap(min, max, top, bottom, 1);
            gc.strokeCircle(component->center(), std::fabs(y2 - y));

            gc.setFillColor(indicatorColor);
            gc.setStrokeWidth(component->handleSize());
            y = Gr::remap(min, max, top, bottom, component->value().real32());
            gc.fillCircle(activeRect.centerX(), y, component->handleSize());
        }
    }
}



/*
 *	ColorWheel
 *
 ********************************************************************************/


void GrLook::drawColorWheel(GrGraphicContext &gc, GrColorWheel *component) const noexcept {
	
	if (component) {

		bool filled = component->shouldFillBG();
		bool enabled = component->isEnabled();

		GrVec2d center = component->GrComponent::center();

		GrRGB viewColor = component->uiViewColor();
		GrRGB bgColor = filled ? component->uiColor(Gr::UI_COLOR_BG) : viewColor;
		GrRGB trackColor = component->uiTrackColor();
		GrRGB indicatorColor = component->uiIndicatorColor();
		GrRGB handleColor = component->uiHandleColor();
	
	
		if (!enabled) {
			disableColorMixed(trackColor, bgColor, viewColor);
			disableColorMixed(indicatorColor, bgColor, viewColor);
			disableColorMixed(handleColor, bgColor, viewColor);
			disableColor(bgColor, viewColor);
		}

		drawCircleSlider(gc,
						 0, component->trackValue(),
						 center, component->trackOuterRadius(), component->trackSize(),
						 component->trackStartAngle(), component->trackAngleSpan(),
						 trackColor, trackColor, handleColor, component->isEnabled());

		if (!enabled)
            gc.setAlpha(mAlpha);

        gc.fillColorWheel(center, component->hueOuterRadius(), component->hueInnerRadius());
        gc.setAlpha(1);
	}
}



/*
 *	AudioLocationControl
 *
 ********************************************************************************/


void GrLook::drawAudioLocationControl(GrGraphicContext &gc, GrAudioLocationControl *component) const noexcept {

	if (!component)
		return;

    gc.save();

	bool enabled = component->isEnabled();
	bool simpleMode = component->isSimpleMode();

	GrRectd contentRect = component->contentRect();
	GrRectd controlRect = contentRect.centeredSquare();
	GrVec2d center = controlRect.center();
	r32_t radius = controlRect.radius();

	GrRGB lineColor = component->uiLineColor();
	GrRGB handleColor = component->uiHandleColor();
	GrRGB viewColor = component->uiViewColor();
	
	
    gc.clipOval(controlRect);

	if (enabled && !simpleMode) {
		// Fill with color gradient
        gc.fillAudioLocationControl(center, radius + 2);
		handleColor.black();
	}

	if (!enabled) {
		handleColor.setBlend(viewColor, 0.8f);
		lineColor.setBlend(viewColor, 0.8f);
	}

	if (enabled) {
        gc.setStrokeColor(lineColor, 0.1f);
        gc.setStrokeWidth(1.5f);
		GrLined line(0, 4, 0, radius - 8);

		for (r32_t angle = 0.0f; angle < 360.0f; angle += 45.0f) {
			GrLined l = line;
			l.rotate(angle);
			l.translate(center);
            gc.strokeLine(l);
		}
	}
	
	GrVec2d pos = component->audioPosInView();
	
    gc.setStrokeWidth(1.5f);
    gc.setStrokeColor(handleColor);
    gc.strokeCircle(pos, 5);

	GrVec2d circleCenter;
    gc.setStrokeColor(handleColor, 0.5f);
	
    gc.restore();

	if (!enabled || simpleMode) {
		controlRect.inset(0.5f);
        gc.setStrokeWidth(1);
        gc.setStrokeColor(lineColor);
        gc.strokeOval(controlRect);
	}
	
	r32_t angle = component->audioAngle().real32();
	r32_t distance = component->audioDistance().real32();
	GrRectd textRect(10, 10, controlRect.mWidth, 20);
	char text[200];
	snprintf(text, 200, "%f, %f", angle, distance);
    gc.drawTextInRect(text, textRect, GrAlignment::Left, component->font(), GrRGB::gWhite);
}


