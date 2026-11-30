//
//  GrainFTPClientEventData.h
//  Grain UI Demo
//
//  Created by Roald Christesen on 04.07.15.
//  Copyright (c) 2015 Grain. All rights reserved.
//



#import <Foundation/Foundation.h>

#include "GrainFTPClient.h"



@interface GrainFTPClientEventData : NSObject
{
@public
	GrainFTPClient *ftpClient;
	int32_t clientMode;
	int32_t eventType;
}

@end
