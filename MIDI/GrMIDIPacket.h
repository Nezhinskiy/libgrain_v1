//
//  GrMIDIPacket.h
//  GrLib
//
//  Created by Roald Christesen on 01.06.19.
//

#ifndef __GrMIDIPacket_h__
#define __GrMIDIPacket_h__

#include "Gr.h"

#import <CoreMIDI/CoreMIDI.h>



class GrMIDIClient;



class GrMIDIPacket {

public:
	i32_t mLength = 0;
	u64_t mTimeStamp = 0;
	u8_t *mData;
	
	u8_t getCode() { return mData[0] & 0xF0; }
	u8_t getChannel() { return mData[0] & 0xF; }
};



#endif  /* __GrMIDIPacket_h__ */
