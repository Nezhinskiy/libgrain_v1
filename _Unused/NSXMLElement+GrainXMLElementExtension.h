//
//  NSXMLElement+GrainXMLElementExtension.h
//  
//
//  Created by Roald Christesen on 29.05.14.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//

#import <Foundation/Foundation.h>

#include "GrainTypes.h"
#include "GrainColor.h"
#include "GrainVec2.h"
#include "GrainMatrix3.h"
#include "GrainLevelCurve.h"



@interface NSXMLElement (GrainXMLElementExtension)


- (void)addComment:(NSString *)comment;

- (void)addAttribute:(NSString *)name stringValue:(NSString *)value;
- (void)addAttribute:(NSString *)name flag:(bool)flag;

- (NSXMLElement *)addElement:(NSString *)name;
- (NSXMLElement *)addElement:(NSString *)name stringValue:(NSString *)value;
- (NSXMLElement *)addInt32:(NSString *)name value:(int32_t)value;
- (NSXMLElement *)addUInt32:(NSString *)name value:(uint32_t)value;
- (NSXMLElement *)addInt64:(NSString *)name value:(int64_t)value;
- (NSXMLElement *)addUInt64:(NSString *)name value:(uint64_t)value;
- (NSXMLElement *)addReal32:(NSString *)name value:(real32_t)value;
- (NSXMLElement *)addReal64:(NSString *)name value:(real64_t)value;
- (NSXMLElement *)addReal32Tripple:(NSString *)name value1:(real32_t)value1 value2:(real32_t)value2 value3:(real32_t)value3;
- (NSXMLElement *)addReal32Array:(NSString *)name valuePtr:(real32_t *)valuePtr count:(int32_t)count;

- (NSXMLElement *)addVec2:(NSString *)name vec:(GrainVec2)vec;
- (NSXMLElement *)addMatrix3:(NSString *)name matrix:(GrainMatrix3)matrix;
- (NSXMLElement *)addRGB:(NSString *)name color:(GrainRGB)color;
- (NSXMLElement *)addHSV:(NSString *)name color:(GrainHSV)color;
- (NSXMLElement *)addLevelCurve:(NSString *)name curve:(GrainLevelCurve *)curve;

- (bool)isName:(NSString *)name;
- (int16_t)readInt16;
- (uint16_t)readUInt16;
- (int32_t)readInt32;
- (uint32_t)readUInt32;
- (real32_t)readReal32;
- (real64_t)readReal64;
- (GrainVec2)readVec2;
- (GrainMatrix3)readMatrix3;
- (void)readReal32Array:(real32_t *)valuePtr count:(int32_t)count;
- (GrainRGB)readRGB;
- (GrainHSV)readHSV;
- (NSString *)readAttribute:(NSString *)name;
- (bool)readBoolAttribute:(NSString *)name default:(bool)def;


@end
