//
//  GrainToggle.mm
//  Grain
//
//  Created by Roald Christesen on 02.05.15.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//

#include "GrainToggle.h"
#include "Grain.h"
#include "GrainLog.h"



GrainToggle::GrainToggle(GrainUIObject *parent, GrainRect rect, int32_t tag)
: GrainCheckBox(parent, rect, nullptr, 0) {
	
	ivPadding = 3.0f;

	ivUIType = GrainUIType::Toggle;
	ivNSText = nil;

	ivNSView = [[GrainNSToggle alloc] initForUI:this];

	setRect(rect);
}



GrainToggle::~GrainToggle() {
}



void GrainToggle::draw() {
	
	GrainDraw::saveState();
	

	ivBorderSize = 0.0f;

	
	GrainRect rect = getRect();
	real32_t diameter = rect.ivHeight - 2 * ivPadding;
	
	GrainRGB bgColor = getBGColor(ivEnabled, false, false);
	int32_t markColorIndex = ivSelected ? Grain::UI_COLOR_BG_SELECTED : Grain::UI_COLOR_FG_SELECTED;
	GrainRGB markColor = getColor(markColorIndex);
	GrainRGB statusColor = GrainRGB::getStatusColor(ivEnabled, true, ivHighlighted, bgColor, markColor);
	int32_t borderColorIndex = Grain::uiGetLineColor(ivEnabled);
	GrainRGB borderColor = getColor(borderColorIndex);
	

	GrainRect rect1(&rect, ivBorderSize);
	bgColor.setDrawColor();
	rect1.fillRect(rect1.ivHeight / 2.0f);

	if (ivBorderSize > 0.0f) {
		GrainRect rect2(&rect, ivBorderSize / 2);
		borderColor.setDrawColor();
		GrainDraw::setLineWidth(ivBorderSize);
		rect2.strokeRect(rect2.ivHeight / 2.0f);
	}

	
	// Indicator
	
	real32_t x = ivSelected ? rect.ivWidth - ivPadding - diameter : ivPadding;
	if (ivHighlighted)
		x = (rect.ivWidth - diameter) / 2;
	GrainRect statusRect(x, ivPadding, diameter, diameter);
	
	statusColor.setDrawColor();
	statusRect.fillOval();
	
	
	GrainDraw::restoreState();
}



void GrainToggle::writeLog(const char *name, int16_t indent, FILE *stream) {
	
	GrainCheckBox::writeLog(name, indent, stream);
	
	indent++;
	//	GrainLog(stream, indent, "width x height: %d * %d\n", this->width, this->height);
}


