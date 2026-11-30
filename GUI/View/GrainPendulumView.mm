//
//  GrainPendulumView.mm
//  Grain
//
//  Created by Roald Christesen on 24.06.15.
//  Copyright 2012 Roald Christesen. All rights reserved.
//


#include "GrainPendulumView.h"
#include "Grain.h"
#include "GrainVec2.h"
#include "GrainApp.h"
#include "GrainPendulum.h"




@implementation GrainPendulumView



- (id)initForUI:(GrainRect)rect
{
	_doublePendulum = nullptr;

	_upperColor.black();
	_upperColor.crayolaOrange();
	_lowerColor.crayolaTeal();
	
	_linkLineWidth = 2.0f;
	_borderSizePercent = 0.1f;		// 10 %
	

	return [super initForUI:rect];
}



- (void)dealloc
{
	[super dealloc];
}



- (void)drawRect:(NSRect)dirtyRect
{
	NSGraphicsContext *gc = [NSGraphicsContext currentContext];
	[gc saveGraphicsState];

//	[self getColor:Grain::UI_COLOR_VIEW_BG].nsColorSet();
	
	GrainRGB color;
	color.crayolaOrchid();
	color.nsColorSet();

	NSRectFill(dirtyRect);
	
	
	if (_doublePendulum != nullptr)
	{
		GrainVec2Triangle *triangle = _doublePendulum->getTrianglePtr();
		real32_t pendulumMaxRadius = _doublePendulum->getMaxTotalRadius();
		
		real32_t sideLength0 = triangle->getSideLength(0);
		real32_t sideLength1 = triangle->getSideLength(1);
		real32_t sideLength2 = triangle->getSideLength(2);
		real32_t perimeter = triangle->getPerimeter();
		real32_t area = triangle->getArea();
		real32_t altitude0 = triangle->getAltitude(0);
		real32_t altitude1 = triangle->getAltitude(1);
		real32_t altitude2 = triangle->getAltitude(2);

//		printf("sideLength: %f, %f, %f\n", sideLength0, sideLength1, sideLength2);
//		printf("perimeter: %f\n", perimeter);
//		printf("area: %f\n", area);
//		printf("altitude: %f, %f, %f\n", altitude0, altitude1, altitude2);
		
//		printf("maxTrianlgeArea: %f\n", _doublePendulum->getMaxTrianlgeArea());
		real32_t h = area / _doublePendulum->getMaxTrianlgeArea();
//		printf("h: %f\n", h);

		
		GrainRect rect(0, 0, 40, _bounds.size.height * h);
		GrainRGB rectColor;
		rectColor.crayolaDollarBill();
		rectColor.nsColorSet();
		[self fillRect:&rect];
		

		real32_t upperRadius = _doublePendulum->getUpperRadius();
		real32_t lowerRadius = _doublePendulum->getLowerRadius();
	
		real32_t viewSize = MIN(_frame.size.width, _frame.size.height) * (1.0f - _borderSizePercent);
		real32_t viewRadius = viewSize / 2.0f;
		
		GrainVec2 center;	// = [self getCenter];

		real32_t va = fabs(_doublePendulum->getUpperVelocity());
		Grain::clampReal32(&va, 0, 300);
		va /= 300;

		real32_t vb = fabs(_doublePendulum->getLowerVelocity());
		Grain::clampReal32(&vb, 0, 300);
		vb /= 300;

		if (pendulumMaxRadius > 1.0f)
		{
			real32_t scale = viewRadius / pendulumMaxRadius;
		
			GrainVec2 a = triangle->p[1];
			GrainVec2 b = triangle->p[2];
			if (a.isNumber() && b.isNumber())
			{
				a.scale(scale);
				b.scale(scale);
				a.add(&center);
				b.add(&center);

				_linkColor.nsColorSet();
				[self drawLineFrom:&center to:&a lineWidth:_linkLineWidth];
				[self drawLineFrom:&a to:&b lineWidth:_linkLineWidth];
				[self drawLineFrom:&center to:&b lineWidth:1];

				_upperColor.nsColorSet();
				[self fillCircle:&a radius:upperRadius * scale * va];
				_lowerColor.nsColorSet();
				[self fillCircle:&b radius:lowerRadius * scale * vb];

				GrainVec2Triangle *triangle = _doublePendulum->getTrianglePtr();
				real32_t *p = &triangle->p[2].x;
				
				GrainRect rect(center.x + *p * scale, 0, 2, _bounds.size.height);
				_linkColor.nsColorSet();
				[self fillRect:&rect];
			}
		}
	}


	[gc restoreGraphicsState];
}



- (void)handleMouseDown:(NSEvent *)event
{
}



- (GrainDoublePendulum *)getDoublePendulum
{
	return _doublePendulum;
}



- (void)setDoublePendulum:(GrainDoublePendulum *)doublePendulum
{
	if (doublePendulum != _doublePendulum)
	{
		_doublePendulum = doublePendulum;
		[self setNeedsDisplay:YES];
	}
}



- (void)updatePendulum
{
	if (_doublePendulum != nullptr)
	{
		if (_doublePendulum->stepTime(0.05))
			[self setNeedsDisplay:YES];
	}
}



@end
