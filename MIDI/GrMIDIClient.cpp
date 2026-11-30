//
//  GrMIDIClient.cpp
//  GrLib
//
//  Created by Roald Christesen on 01.06.19.
//

#include "GrMIDIClient.h"



void __midiNotifyProc(const MIDINotification *message, void *refCon) {

	GrMIDIClient *midiClient = (GrMIDIClient *)refCon;
	midiClient->notifyChange();
}



GrMIDIClient::GrMIDIClient(const char *name) noexcept {

	CFStringRef _name = CFStringCreateWithCString(kCFAllocatorDefault, name, kCFStringEncodingUTF8);
	OSStatus result = MIDIClientCreate(_name, __midiNotifyProc, this, &_mCoreMidiClient);

	mValid = result == 0;

	CFRelease(_name);
}



GrMIDIPort *GrMIDIClient::addInputPort(const char *name) noexcept {

	return new GrMIDIPort(this, name, GrMIDIPort::Type::Input);
}



void GrMIDIClient::notifyChange() noexcept {

	printf("MIDI notifyChange called!\n");		// TODO!!!
}

