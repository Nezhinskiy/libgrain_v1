//
//  GrainColor_r32.h
//
//  Created by Roald Christesen on 18.11.15.
//
//

#ifndef __GrainColor_r32_h__
#define __GrainColor_r32_h__



#include "GrainTypes.h"
#include "GrainObject.h"



class GrainColor_r32 : GrainObject {

public:
	GrainColorModel colorModel;
	real32_t components[4];
	
public:
	GrainColor_r32();
	GrainColor_r32(GrainColorModel colorModel);
	GrainColor_r32(GrainColor_r32 *color);
	
	virtual const char *getClassName() { return "GrainColor_r32"; }

	
	GrainColorModel getColorModel() { return colorModel; }

	void set(GrainColorModel colorModel, real32_t c0, real32_t c1, real32_t c2, real32_t c3);
	void set(real32_t c0, real32_t c1, real32_t c2);
	void set(real32_t c0, real32_t c1, real32_t c2, real32_t c3);
	void setRGB(real32_t r, real32_t g, real32_t b);

	void convertToModel(GrainColorModel colorModel);

	void read3(real32_t *out);
	void read4(real32_t *out);

	
	virtual void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout);
};


#endif
