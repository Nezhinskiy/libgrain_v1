//
//  GrMIDIClient.h
//  GrLib
//
//  Created by Roald Christesen on 01.06.19.
//

#ifndef __GrMIDIClient_h__
#define __GrMIDIClient_h__

#include "Gr.h"
#include "GrMIDIPort.h"

#import <CoreMIDI/CoreMIDI.h>



class GrMIDIClient {
	
	friend class GrMIDIPort;

protected:
	bool mValid = false;
	MIDIClientRef _mCoreMidiClient;
	
public:
	GrMIDIClient(const char *name) noexcept;

	GrMIDIPort *addInputPort(const char *name) noexcept;
	
	void notifyChange() noexcept;
	
	
};



#endif  /* __GrMIDIClient_h__ */
