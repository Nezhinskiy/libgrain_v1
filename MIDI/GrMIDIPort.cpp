//
//  GrMIDIPort.cpp
//  GrLib
//
//  Created by Roald Christesen on 01.06.19.
//

#include "GrMIDIPort.h"
#include "GrMIDIClient.h"
#include "GrMIDIPacket.h"



void __midiInputCallback(const MIDIPacketList *list, void *procRef, void *srcRef) {

	GrMIDIPort *port = (GrMIDIPort *)procRef;
	port->incMessageCount();

	if (list->numPackets == 1) {

		if (port->_mHandlePacketFunction != nullptr) {

			const MIDIPacket *p = &list->packet[0];

			GrMIDIPacket packet;
			packet.mLength = p->length;
			packet.mTimeStamp = p->timeStamp;
			packet.mData = (u8_t *)p->data;

			port->_mHandlePacketFunction(&packet);
		}
	}
}



GrMIDIPort::GrMIDIPort(const GrMIDIClient *client, const char *name, Type type) noexcept {

	if (client) {
		OSStatus result = 0;
		CFStringRef _name = CFStringCreateWithCString(kCFAllocatorDefault, name, kCFStringEncodingUTF8);
		if (type == Type::Input) {
			result = MIDIInputPortCreate(client->_mCoreMidiClient, _name, __midiInputCallback, this, &_mCoreMidiPort);
		}
		mValid = result == 0;
		CFRelease(_name);
	}
}



void GrMIDIPort::connectSource(i32_t uniqueID) {

	MIDIObjectRef endPoint;
	MIDIObjectType foundObj;

	OSStatus result = MIDIObjectFindByUniqueID(uniqueID, &endPoint, &foundObj);
	result = MIDIPortConnectSource(_mCoreMidiPort, endPoint, NULL);
}



void GrMIDIPort::setPacketHandlerFunction(GrMIDIPortHandlePacketFunction function) {

	_mHandlePacketFunction = function;
}
