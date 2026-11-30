//
//  NSXMLElement+GrainXMLElementExtension.mm
//  
//
//  Created by Roald Christesen on 29.05.14.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//

#import "NSXMLElement+GrainXMLElementExtension.h"

#include "GrainHSV.h"
#include "GrainMatrix3.h"
#include "GrainCSVString.h"



@implementation NSXMLElement (GrainXMLElementExtension)



- (void)addComment:(NSString *)comment {
	[self addChild:[NSXMLNode commentWithStringValue:comment]];
}



- (void)addAttribute:(NSString *)name stringValue:(NSString *)value {
	[self addAttribute:[NSXMLNode attributeWithName:name stringValue:value]];
}



- (void)addAttribute:(NSString *)name flag:(bool)flag {
	[self addAttribute:[NSXMLNode attributeWithName:name stringValue:flag ? @"yes" : @"no"]];
}



- (NSXMLElement *)addElement:(NSString *)name {

	NSXMLElement *element = [[NSXMLElement alloc] initWithName:name];
	[self addChild:element];
	return element;
}



- (NSXMLElement *)addElement:(NSString *)name stringValue:(NSString *)value {

	NSXMLElement *element = [[NSXMLElement alloc] initWithName:name stringValue:value];
	[self addChild:element];
	return element;
}



- (NSXMLElement *)addInt32:(NSString *)name value:(int32_t)value {

	NSXMLElement *element = [[NSXMLElement alloc] initWithName:name];
	[element setStringValue:[NSString stringWithFormat:@"%d", value]];
	[self addChild:element];
	return element;
}



- (NSXMLElement *)addUInt32:(NSString *)name value:(uint32_t)value {

	NSXMLElement *element = [[NSXMLElement alloc] initWithName:name];
	[element setStringValue:[NSString stringWithFormat:@"%d", value]];
	[self addChild:element];
	return element;
}



- (NSXMLElement *)addInt64:(NSString *)name value:(int64_t)value {

	NSXMLElement *element = [[NSXMLElement alloc] initWithName:name];
	[element setStringValue:[NSString stringWithFormat:@"%lld", value]];
	[self addChild:element];
	return element;
}



- (NSXMLElement *)addUInt64:(NSString *)name value:(uint64_t)value {

	NSXMLElement *element = [[NSXMLElement alloc] initWithName:name];
	[element setStringValue:[NSString stringWithFormat:@"%lld", value]];
	[self addChild:element];
	return element;
}



- (NSXMLElement *)addReal32:(NSString *)name value:(real32_t)value {

	NSXMLElement *element = [[NSXMLElement alloc] initWithName:name];
	[element setStringValue:[NSString stringWithFormat:@"%g", value]];
	[self addChild:element];
	return element;
}



- (NSXMLElement *)addReal64:(NSString *)name value:(real64_t)value {

	NSXMLElement *element = [[NSXMLElement alloc] initWithName:name];
	[element setStringValue:[NSString stringWithFormat:@"%g", value]];
	[self addChild:element];
	return element;
}



- (NSXMLElement *)addReal32Tripple:(NSString *)name value1:(real32_t)value1 value2:(real32_t)value2 value3:(real32_t)value3 {

	NSXMLElement *element = [[NSXMLElement alloc] initWithName:name];
	[element setStringValue:[NSString stringWithFormat:@"%g,%g,%g", value1, value2, value3]];
	[self addChild:element];
	return element;
}



- (NSXMLElement *)addReal32Array:(NSString *)name valuePtr:(real32_t *)valuePtr count:(int32_t)count {

	NSMutableString *stringValue = [NSMutableString stringWithCapacity:1000];
	for (int32_t i = 0; i < count; i++)
		[stringValue appendString:[NSString stringWithFormat:i ? @",%g" : @"%g", valuePtr[i]]];
	
	NSXMLElement *element = [[NSXMLElement alloc] initWithName:name];
	[element setStringValue:stringValue];
	[self addChild:element];
	return element;
}



- (NSXMLElement *)addVec2:(NSString *)name vec:(GrainVec2)vec {
	return [self addReal32Array:name valuePtr:vec.getPtr() count:2];
}



- (NSXMLElement *)addMatrix3:(NSString *)name matrix:(GrainMatrix3)matrix {
	return [self addReal32Array:name valuePtr:matrix.getPtr() count:9];
}



- (NSXMLElement *)addRGB:(NSString *)name color:(GrainRGB)color {
	return [self addReal32Array:name valuePtr:color.getPtr() count:3];
}



- (NSXMLElement *)addHSV:(NSString *)name color:(GrainHSV)color {
	return [self addReal32Array:name valuePtr:color.getPtr() count:3];
}



- (NSXMLElement *)addLevelCurve:(NSString *)name curve:(GrainLevelCurve *)curve {
	if (curve)
		return [self addReal32Array:name valuePtr:curve->getPtr() count:6];
	else
		return [self addElement:name];
}



- (bool)isName:(NSString *)name {
	return ![[self name] compare:name];
}



- (int16_t)readInt16 { return (int16_t)[[self stringValue] intValue]; }
- (uint16_t)readUInt16 { return (uint16_t)[[self stringValue] intValue]; }
- (int32_t)readInt32 { return [[self stringValue] intValue]; }
- (uint32_t)readUInt32 { return (uint32_t)[[self stringValue] intValue]; }
- (real32_t)readReal32 { return [[self stringValue] floatValue]; }
- (real64_t)readReal64 { return [[self stringValue] doubleValue]; }



- (GrainVec2)readVec2 {
	return GrainVec2([[self stringValue] UTF8String]);
}



- (GrainMatrix3)readMatrix3 {
	return GrainMatrix3([[self stringValue] UTF8String]);
}



- (void)readReal32Array:(real32_t *)valuePtr count:(int32_t)count {

	GrainCSVString csvString([[self stringValue] UTF8String]);
	for (int32_t i = 0; i < count; i++)
		csvString.getReal32(&valuePtr[i]);
}



- (GrainRGB)readRGB {
	return GrainRGB([[self stringValue] UTF8String]);
}



- (GrainHSV)readHSV {
	return GrainHSV([[self stringValue] UTF8String]);
}



- (NSString *)readAttribute:(NSString *)name {

	NSXMLNode *node = [self attributeForName:name];
	if (node == nil)
		return @"";
	return [node stringValue];
}



- (bool)readBoolAttribute:(NSString *)name default:(bool)def {

	NSXMLNode *node = [self attributeForName:name];
	if (node == nil)
		return def;

	return [[node stringValue] isEqual:@"yes"];
}



@end
