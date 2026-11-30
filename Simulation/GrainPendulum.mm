//
//  GrainPendulum.mm
//  GrainLib
//
//  Created by Roald Christesen on 22.06.15.
//  Copyright (c) 2015 Roald Christesen. All rights reserved.
//

#include "GrainPendulum.h"
#include "Grain.h"
#include "GrainLog.h"
#include "GrainVec2.h"



GrainPendulum::GrainPendulum()
{
	set(0.0, 0.0, 1.0, 1.0, 0.25f);
}



GrainPendulum::GrainPendulum(real64_t angle, real64_t velocity, real64_t length, real64_t mass, real32_t radius)
{
	set(angle, velocity, length, mass, radius);
}



void GrainPendulum::set(real64_t angle, real64_t velocity, real64_t length, real64_t mass, real32_t radius)
{
	this->angleRad = angle * GRAIN_DEG2RAD;
	this->velocityRad = velocity * GRAIN_DEG2RAD;
	this->length = length;
	this->mass = mass;
	this->radius = radius;
}



#pragma mark -
#pragma mark log

void GrainPendulum::writeLog(const char *name, int16_t indent, FILE *stream)
{
	GrainLog(stream, indent, "%s\n", name != nullptr ? name : "GrainPendulum");
	indent++;
	
	GrainLog(stream, indent, "angleRad: %f, velocityRad: %f, length: %f m, mass: %f kg, radius: %f\n",
			 angleRad, velocityRad, length, mass, radius);
}



GrainDoublePendulum::GrainDoublePendulum()
{
	upperPendulum.set(0.30, 0.0, 4, 1, 0.25f);
	lowerPendulum.set(0.30, 0.0, 3, 1, 0.4f);

	_init();
}



GrainDoublePendulum::GrainDoublePendulum(GrainPendulum *upperPendulum, GrainPendulum *lowerPendulum)
{
	if (upperPendulum != nullptr)
		this->upperPendulum = *upperPendulum;
	else
		this->upperPendulum.set(0.0, 0.0, 1.0, 1.0, 0.25f);

	if (lowerPendulum != nullptr)
		this->lowerPendulum = *lowerPendulum;
	else
		this->lowerPendulum.set(0.0, 0.0, 1.0, 1.0, 0.25f);

	_init();
}



GrainDoublePendulum::~GrainDoublePendulum()
{
	
}



void GrainDoublePendulum::_init()
{
	dt = 0.005;	// Grain::clampReal64(dt, 0.0001, DBL_MAX);
	gravity = 9.81;

	_currTime = 0.0;
}



real32_t GrainDoublePendulum::getMaxTotalRadius()
{
	real32_t r1 = upperPendulum.length + lowerPendulum.length + lowerPendulum.radius;
	real32_t r2 = upperPendulum.length + upperPendulum.radius;
	
	return MAX(r1, r2);
}



GrainVec2Triangle *GrainDoublePendulum::getTrianglePtr()
{
	return &_triangle;
}



real32_t GrainDoublePendulum::getTrianlgeArea()
{
	return _triangle.getArea();
}



real32_t GrainDoublePendulum::getMaxTrianlgeArea()
{
	return upperPendulum.length * lowerPendulum.length / 2.0f;
}



real32_t GrainDoublePendulum::test1()
{
	real32_t x0 = _triangle.p[1].x;
	real32_t x1 = _triangle.p[2].x;
	real32_t l = lowerPendulum.length;
	
	if (x0 < x1)
		return -(x1 - x0) / l;
	return (x0 - x1) / l;
	
//	return (lowerPendulum.velocityRad + lowerPendulum.velocityRad);
}



real32_t GrainDoublePendulum::test2(real32_t f)
{
	GrainVec2 a(0.0f, upperPendulum.length);
	a.rotateRad(upperPendulum.angleRad * f);
	
	real32_t v = a.x / upperPendulum.length;
	return isnan(v) ? 0.0f : v;
}



real32_t GrainDoublePendulum::test3(real32_t f)
{
	GrainVec2 b(0.0f, lowerPendulum.length);
	b.rotateRad(lowerPendulum.angleRad * f);
	
	real32_t v = b.x / lowerPendulum.length;
	return isnan(v) ? 0.0f : v;
}



bool GrainDoublePendulum::stepTime(real64_t deltaTime)
{
	if (deltaTime <= 0.0)
		return false;
	
	return update(_currTime + deltaTime);
}



bool GrainDoublePendulum::update(real64_t newTime)
{
	if (newTime <= _currTime)
		return false;

	real64_t yIn[EQ_N], yOut[EQ_N];
	real64_t tDelta = newTime - _currTime;

	yIn[0] = upperPendulum.angleRad;
	yIn[1] = upperPendulum.velocityRad;
	yIn[2] = lowerPendulum.angleRad;
	yIn[3] = lowerPendulum.velocityRad;

	rungeKutta(_currTime, yIn, yOut, tDelta);

	upperPendulum.angleRad = yOut[0];
	upperPendulum.velocityRad = yOut[1];
	lowerPendulum.angleRad = yOut[2];
	lowerPendulum.velocityRad = yOut[3];

	GrainVec2 *a = &_triangle.p[1];
	GrainVec2 *b = &_triangle.p[2];

	a->set(0.0f, upperPendulum.length);
	a->rotateRad(upperPendulum.angleRad);

	b->set(0.0f, lowerPendulum.length);
	b->rotateRad(lowerPendulum.angleRad);
	b->add(a);


	_currTime = newTime;

	return true;
}



void GrainDoublePendulum::derivs(real64_t x, real64_t y[], real64_t dydx[])
{
	// Function to fill array of derivatives dydx at x
	
	real64_t m1 = upperPendulum.mass;
	real64_t m2 = lowerPendulum.mass;
	real64_t mSum = m1 + m2;
	
	real64_t l1 = upperPendulum.length;
	real64_t l2 = lowerPendulum.length;


	real64_t d = y[2] - y[0];
	real64_t cd = cos(d);
	real64_t sd = sin(d);

	dydx[0] = y[1];

	real64_t den1 = (m1 + m2) * l1 - m2 * l1 * cd * cd;
	dydx[1] = (m2 * l1 * y[1] * y[1] * sd * cd
			+ m2 * gravity * sin(y[2]) * cd + m2 * l2 * y[3] * y[3] * sd
			- mSum * gravity * sin(y[0])) / den1;
	
	dydx[2] = y[3];
	
	real64_t den2 = (l2 / l1) * den1;
	dydx[3] = (-m2 * l2 * y[3] * y[3] * sd * cd
			+ mSum * gravity * sin(y[0]) * cd
			- mSum * l1 * y[1] * y[1] * sd
			- mSum * gravity * sin(y[2])) / den2;
}



void GrainDoublePendulum::rungeKutta(real64_t t, real64_t yin[], real64_t yout[], real64_t tStep)
{
	// Fourth order Runge-Kutta

 	real64_t dydx[EQ_N], dydxt[EQ_N], yt[EQ_N], k1[EQ_N], k2[EQ_N], k3[EQ_N], k4[EQ_N];
	real64_t th = t + 0.5 * tStep;


	// First step
	
	derivs(t, yin, dydx);
	for (int32_t i = 0; i < EQ_N; i++)
	{
		k1[i] = tStep * dydx[i];
		yt[i] = yin[i] + 0.5 * k1[i];
	}
	
	
	// Second step
	
	derivs(th, yt, dydxt);
	for (int32_t i = 0; i < EQ_N; i++)
	{
		k2[i] = tStep * dydxt[i];
		yt[i] = yin[i] + 0.5 * k2[i];
	}
	

	// Third step

	derivs(th, yt, dydxt);
	for (int32_t i = 0; i < EQ_N; i++)
	{
		k3[i] = tStep * dydxt[i];
		yt[i] = yin[i] + k3[i];
	}
	
	
	// Fourth step
	
	derivs(t + tStep, yt, dydxt);
	for (int32_t i = 0; i < EQ_N; i++)
	{
		k4[i] = tStep * dydxt[i];
		yout[i] = yin[i] + k1[i] / 6.0 + k2[i] / 3.0 + k3[i] / 3.0 + k4[i] / 6.0;
	}
}



#pragma mark -
#pragma mark log

void GrainDoublePendulum::writeLog(const char *name, int16_t indent, FILE *stream)
{
	GrainLog(stream, indent, "%s\n", name != nullptr ? name : "GrainDoublePendulum");
	indent++;
	
	GrainLog(stream, indent, "upperPendulum angleRad: %f, velocityRad: %f, length: %f m, mass: %f kg\n",
			 upperPendulum.angleRad, upperPendulum.velocityRad,
			 upperPendulum.length, upperPendulum.mass);
	GrainLog(stream, indent, "lowerPendulum angleRad: %f, velocityRad: %f, length: %f m, mass: %f kg\n",
			 lowerPendulum.angleRad, lowerPendulum.velocityRad,
			 lowerPendulum.length, lowerPendulum.mass);

	GrainLog(stream, indent, "dt: %f\n", dt);
	GrainLog(stream, indent, "gravity: %f\n", gravity);
	GrainLog(stream, indent, "_currTime: %f\n", _currTime);
	GrainLog(stream, indent, "_triangle.p[1] pos: %f, %f\n", _triangle.p[1].x, _triangle.p[1].y);
	GrainLog(stream, indent, "_triangle.p[2] pos: %f, %f\n", _triangle.p[2].x, _triangle.p[2].y);
}



