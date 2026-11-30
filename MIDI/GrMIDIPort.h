//
//  GrMIDIPort.h
//  GrLib
//
//  Created by Roald Christesen on 01.06.19.
//

#ifndef __GrMIDIPort_h__
#define __GrMIDIPort_h__

#include "Gr.h"

#import <CoreMIDI/CoreMIDI.h>



class GrMIDIClient;
class GrMIDIPacket;


typedef void (*GrMIDIPortHandlePacketFunction)(GrMIDIPacket *);


class GrMIDIPort {

public:

	enum class Type {
		Input = 0,
		Output,
	};

protected:
	bool mValid = false;
	i32_t mInputMessageCount = 0;
	
	MIDIPortRef _mCoreMidiPort;
	
public:
	GrMIDIPortHandlePacketFunction _mHandlePacketFunction = nullptr;
//	void (*_mHandlePacketFunction)(const GrMIDIPacket *packet) = nullptr;		// TODO
	
public:
	GrMIDIPort(const GrMIDIClient *client, const char *name, Type type) noexcept;
	
	void connectSource(i32_t uniqueID);
	void incMessageCount() { mInputMessageCount++; }
	void setPacketHandlerFunction(GrMIDIPortHandlePacketFunction function);
};



#endif  /* __GrMIDIPort_h__ */
