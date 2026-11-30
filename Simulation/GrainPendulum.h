//
//  GrainPendulum.h
//  GrainLib
//
//  Created by Roald Christesen on 22.06.15.
//  Copyright (c) 2015 Roald Christesen. All rights reserved.
//

#ifndef GrainPendulum_h
#define GrainPendulum_h



#include "GrainTypes.h"
#include "GrainPendulum.h"
#include "GrainVec2.h"



class GrainPendulum
{
public:
	real64_t angleRad;		// Initial angle
	real64_t velocityRad;	// Angular velocity as radians per second
	real64_t length;		// Length of pendulum in m
	real64_t mass;			// Mass of pendulum in kg
	real32_t radius;		// Radius in m


public:
	GrainPendulum();
	GrainPendulum(real64_t angle, real64_t velocity, real64_t length, real64_t mass, real32_t radius);
	
	void set(real64_t angle, real64_t velocity, real64_t length, real64_t mass, real32_t radius);
	
	// log
	
	void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout);
};



class GrainDoublePendulum
{
public:
	enum
	{
		EQ_N = 4,		// Number of equations to be solved
	};
	

protected:
	GrainPendulum upperPendulum;
	GrainPendulum lowerPendulum;

	real64_t dt;
	real64_t gravity;
	real64_t _currTime;
	
	GrainVec2Triangle _triangle;


public:
	GrainDoublePendulum();
	GrainDoublePendulum(GrainPendulum *upperPendulum, GrainPendulum *lowerPendulum);
	~GrainDoublePendulum();
	
	void _init();
	
	real64_t getUpperAngle() { return upperPendulum.angleRad / GRAIN_DEG2RAD; }
	real64_t getLowerAngle() { return lowerPendulum.angleRad / GRAIN_DEG2RAD; }

	real64_t getUpperVelocity() { return upperPendulum.velocityRad / GRAIN_DEG2RAD; }
	real64_t getLowerVelocity() { return lowerPendulum.velocityRad / GRAIN_DEG2RAD; }

	real64_t getUpperLength() { return upperPendulum.length; }
	real64_t getLowerLength() { return lowerPendulum.length; }
	
	real64_t getUpperMass() { return upperPendulum.mass; }
	real64_t getLowerMass() { return lowerPendulum.mass; }

	real32_t getUpperRadius() { return upperPendulum.radius; }
	real32_t getLowerRadius() { return lowerPendulum.radius; }
	real32_t getMaxTotalRadius();

	
	void scaleUpperLength(real64_t scale) { upperPendulum.length *= scale; }
	void scaleLowerLength(real64_t scale) { lowerPendulum.length *= scale; }
	void scaleUpperMass(real64_t scale) { upperPendulum.mass *= scale; }
	void scaleLowerMass(real64_t scale) { lowerPendulum.mass *= scale; }
	
	GrainVec2Triangle *getTrianglePtr();
	real32_t getTrianlgeArea();
	real32_t getMaxTrianlgeArea();
	
	real32_t test1();
	real32_t test2(real32_t f);
	real32_t test3(real32_t f);
	
	
	bool stepTime(real64_t deltaTime);
	bool update(real64_t newTime);
	
	void derivs(real64_t xin, real64_t yin[], real64_t dydx[]);
	void rungeKutta(real64_t t, real64_t yin[], real64_t yout[], real64_t tStep);


	
	// log
	
	void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout);
};



#endif

