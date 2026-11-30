//
//  GrainDraw.h
//  GrainLib
//
//  Created by Roald Christesen on 23.11.15.
//  Copyright (c) 2015 Roald Christesen. All rights reserved.
//

// TODO:!!!!!! Entfällt!!!

#ifndef __GrainDraw_h__
#define __GrainDraw_h__



#include "GrainTypes.h"
#include "GrainColor.h"
#include "GrainVec2.h"
#include "GrainFont.h"
#include "GrainLine.h"
#include "GrainRect.h"
#include "GrainPositioningRect.h"



class GrainStrokeStyle;



class GrainDraw {
	
public:
	static void saveState() noexcept { [[NSGraphicsContext currentContext] saveGraphicsState]; }
	static void restoreState() noexcept  { [[NSGraphicsContext currentContext] restoreGraphicsState]; }
	
	static void enableAntialiasing() noexcept { [[NSGraphicsContext currentContext] setShouldAntialias:YES]; }
	static void disableAntialiasing() noexcept { [[NSGraphicsContext currentContext] setShouldAntialias:NO]; }

	
	static void setLineWidth(real32_t width) noexcept;
	static void setLineCapStyle(GrainLineCapStyle capStyle) noexcept;
	static void setLineJoinStyle(GrainLineJoinStyle joinStyle) noexcept;
	static void setFlatness(real32_t flatness) noexcept;
	static void setLineMiterLimit(real32_t limit) noexcept;
	static void setWindingRule(GrainWindingRule windingRule) noexcept;

	
	// Color
	
	
	static void setClearColor() noexcept { [[NSColor clearColor] set]; }
	
	static void setDrawColor(real32_t r, real32_t g, real32_t b, real32_t alpha = 1.0f) noexcept {
		GrainRGB(r, g, b).setDrawColor(alpha);
	}

	static void setFillColor(real32_t r, real32_t g, real32_t b, real32_t alpha = 1.0f) noexcept {
		GrainRGB(r, g, b).setFillColor(alpha);
	}

	static void setStrokeColor(real32_t r, real32_t g, real32_t b, real32_t alpha = 1.0f) noexcept {
		GrainRGB(r, g, b).setStrokeColor(alpha);
	}

	
	
	// Bezier

	static void nsApplyStrokeStyle(NSBezierPath *bezierPath, const GrainStrokeStyle *strokeStyle = nullptr) noexcept;
	static void nsBezierPathDraw(NSBezierPath *bezierPath, GrainDrawMode drawMode) noexcept;
	
	static void nsBezierPathAppendArc(NSBezierPath *bezierPath, const GrainVec2 *center, real32_t radius, real32_t startAngle, real32_t endAngle, bool clockwise) noexcept;
	
	static void nsBezierPathBuildRing(NSBezierPath *bezierPath, const GrainVec2 *center, real32_t innerRadius, real32_t outerRadius, real32_t angle, real32_t span) noexcept;

	static void nsBezierPathBuildHorizontalConnection(NSBezierPath *bezierPath, const GrainVec2 *start, const GrainVec2 *end) noexcept;

};



#endif
