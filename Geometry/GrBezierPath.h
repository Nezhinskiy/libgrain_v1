//
//  GrBezierPath.h
//  GrLib
//
//  Created by Roald Christesen on 30.04.14.
//

#ifndef __GrBezierPath_h__
#define __GrBezierPath_h__



#include "Gr.h"
#import <Cocoa/Cocoa.h>



@class GrNSView;



class GrBezierPath {

public:
	enum
	{
		PATH_MOVE = 0x7FFFFFFF,
		PATH_LINE = 0x7FFFFFFE,
		PATH_CURVE = 0x7FFFFFFD,
		PATH_CLOSE = 0x7FFFFFFC,
		PATH_END = 0x7FFFFFFB,
		
		RAW_COMMAND_MAX = PATH_MOVE,
		RAW_COMMAND_MIN = PATH_END
	};
	
	enum
	{
		PRESET_APPLE_LOGO = 0,
		PRESET_KNOB,
		PRESET_CAMERA,
		PRESET_TAG,
		PRESET_SPEAKER,
		
		PRESET_COUNT,
		
		PRESET_FIRST = 0,
		PRESET_LAST = PRESET_COUNT - 1
	};
	
private:
    i32_t mDataSize = 0;
	i32_t *mData = nullptr;
	
public:
    GrBezierPath(i32_t *rawData);
    GrBezierPath(GrBezierPath *bezierPath);
    GrBezierPath(i32_t preset);
	~GrBezierPath();
	
	bool usable();
	void getMinMax(r64_t *minX, r64_t *minY, r64_t *maxX, r64_t *maxY);
	void fit(r64_t width, r64_t height, bool centering, bool flipX, bool flipY);
    bool isRawCommand(i32_t value) { return value <= RAW_COMMAND_MAX && value >= RAW_COMMAND_MIN; }
	NSBezierPath *getNSBezierPath();
};



#endif  /* __GrBezierPath_h__ */
