//
//  GrainDraw.mm
//  GrainLib
//
//  Created by Roald Christesen on 23.11.15.
//  Copyright (c) 2015 Roald Christesen. All rights reserved.
//

#include "Grain.h"
#include "GrainAudio.h"
#include "GrainDraw.h"
#include "GrainRect.h"
#include "GrainRGB.h"
#include "GrainStrokeStyle.h"

#import <Cocoa/Cocoa.h>



void GrainDraw::setLineWidth(real32_t width) noexcept {
	[NSBezierPath setDefaultLineWidth:width];
}



void GrainDraw::setLineCapStyle(GrainLineCapStyle capStyle) noexcept {
	
	switch (capStyle) {
		case GrainLineCapStyle::Butt: [NSBezierPath setDefaultLineCapStyle:NSButtLineCapStyle]; break;
		case GrainLineCapStyle::Round: [NSBezierPath setDefaultLineCapStyle:NSRoundLineCapStyle]; break;
		case GrainLineCapStyle::Square: [NSBezierPath setDefaultLineCapStyle:NSSquareLineCapStyle]; break;
	}
}



void GrainDraw::setLineJoinStyle(GrainLineJoinStyle joinStyle) noexcept {
	
	switch (joinStyle) {
		case GrainLineJoinStyle::Round: [NSBezierPath setDefaultLineJoinStyle:NSRoundLineJoinStyle]; break;
		case GrainLineJoinStyle::Miter: [NSBezierPath setDefaultLineJoinStyle:NSMiterLineJoinStyle]; break;
		case GrainLineJoinStyle::Bevel: [NSBezierPath setDefaultLineJoinStyle:NSBevelLineJoinStyle]; break;
	}
}



void GrainDraw::setFlatness(real32_t flatness) noexcept {
	[NSBezierPath setDefaultFlatness:flatness];
}



void GrainDraw::setLineMiterLimit(real32_t limit) noexcept {
	[NSBezierPath setDefaultMiterLimit:limit];
}



void GrainDraw::setWindingRule(GrainWindingRule windingRule) noexcept {

	switch (windingRule) {
		case GrainWindingRule::NoneZero: [NSBezierPath setDefaultWindingRule:NSNonZeroWindingRule]; break;
		case GrainWindingRule::EvenOdd: [NSBezierPath setDefaultWindingRule:NSEvenOddWindingRule]; break;
	}
}



/*
 *	BezierPath
 *
 ********************************************************************************/



void GrainDraw::nsApplyStrokeStyle(NSBezierPath *bezierPath, const GrainStrokeStyle *strokeStyle) noexcept {
	
	if (strokeStyle) {
		strokeStyle->applyToNSBezierPath(bezierPath);
	}
}



void GrainDraw::nsBezierPathDraw(NSBezierPath *bezierPath, const GrainDrawMode drawMode) noexcept {

	if (bezierPath != nil) {
		switch (drawMode) {
			case GrainDrawMode::Fill: [bezierPath fill]; break;
			case GrainDrawMode::Stroke: [bezierPath stroke]; break;
			case GrainDrawMode::AddClip: [bezierPath addClip]; break;
		}
	}
}




void GrainDraw::nsBezierPathAppendArc(NSBezierPath *bezierPath, const GrainVec2 *center, real32_t radius, real32_t startAngle, real32_t endAngle, bool clockwise) noexcept {
	
	if (bezierPath != nil && center)
		[bezierPath appendBezierPathWithArcWithCenter:center->getNSPoint()
											   radius:radius
										   startAngle:startAngle
											 endAngle:endAngle
											clockwise:clockwise];
}



void GrainDraw::nsBezierPathBuildRing(NSBezierPath *bezierPath, const GrainVec2 *center, real32_t innerRadius, real32_t outerRadius, real32_t angle, real32_t span) noexcept {

	if (bezierPath != nil && center && span > 0.0f) {

		real32_t endAngle = angle + span;

		GrainDraw::nsBezierPathAppendArc(bezierPath, center, outerRadius, angle, endAngle, false);
		GrainDraw::nsBezierPathAppendArc(bezierPath, center, innerRadius, endAngle, angle, true);
		[bezierPath closePath];
	}
}



void GrainDraw::nsBezierPathBuildHorizontalConnection(NSBezierPath *bezierPath, const GrainVec2 *start, const GrainVec2 *end) noexcept {

	if (start && end && bezierPath != nil) {

		real32_t a = fabsf(end->ivX - start->ivX) / 2.0f;
		if (a < 8.0f)
			a = 8.0f;

		[bezierPath moveToPoint:start->getNSPoint()];
		[bezierPath curveToPoint:end->getNSPoint()
				   controlPoint1:NSMakePoint(start->ivX + a, start->ivY)
				   controlPoint2:NSMakePoint(end->ivX - a, end->ivY)];
	}
}

