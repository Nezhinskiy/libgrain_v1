//
//  GrainToggle.h
//  GrainLib
//
//  Created by Roald Christesen on 02.05.15.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//

#ifndef __GrainToggle_h__
#define __GrainToggle_h__



#include "GrainTypes.h"
#include "GrainNSToggle.h"
#include "GrainCheckBox.h"



class GrainToggle : public GrainCheckBox {
	
private:	

public:
	GrainToggle(GrainUIObject *parent, GrainRect rect, int32_t tag);
	~GrainToggle();
	
	const char *getClassName() { return "GrainToggle"; }
	GrainNSToggle *getNSToggle() { return (GrainNSToggle *)ivNSView; }

	virtual void draw();
	
	virtual void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout);
};



#endif
