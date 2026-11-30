//
//  GrMIDI.h
//  GrLib
//
//  Created by Roald Christesen on 04.04.14.
//

#ifndef __GrMIDI_h__
#define __GrMIDI_h__

#include "Gr.h"
#include "GrString.h"
#include "GrMIDIDevice.h"
#include "GrRefList.h"

#include <fstream>



class GrMIDIFile;
class GrMIDIEvent;



class GrMIDI {

public:
	enum Code : u8_t {
		NoteOn = 144,
		NoteOff = 128,
		ControlChange = 176,
		PitchBendChange = 224
	};

protected:
    std::vector<GrMIDIDevice> mDevices;
    
public:
    GrMIDI() noexcept;
    ~GrMIDI() noexcept;

    gr_err_t scanAllDevices() noexcept;
    i32_t deviceCount() noexcept { return (i32_t)mDevices.size(); }
    
    GrMIDIDevice *addDevice() noexcept;

    GrMIDIDevice *deviceAtIndex(i32_t index) noexcept;
    GrMIDIDevice *deviceWithName(const char *name) noexcept;
};



class GrMIDIEventData {

public:
	enum {
		DATA_TYPE_NOTE = 0,
		DATA_TYPE_CONTROLLER
	};

public:
	u8_t mDataType = GrMIDIEventData::DATA_TYPE_CONTROLLER;
	i8_t mChannel = -1;
	i64_t mTime = -1;
	i8_t mType = -1;
	u8_t mValue1 = 0;
	u8_t mValue2 = 0;
	
public:
	GrMIDIEventData() {}
};



class GrMIDINoteData {
	
public:
	u8_t mDataType = GrMIDIEventData::DATA_TYPE_NOTE;
	i8_t mChannel = -1;
	i8_t mPitch = 0;
	i64_t mOnTime = -1;
	i64_t mOffTime = -1;
	i8_t mOnVelocity = 0;
	i8_t mOffVelocity = 0;

public:
	GrMIDINoteData() {}
};



class GrMIDITimeSMPTE {
	
public:
	u8_t mHour = 0;
	u8_t mMinute = 0;
	u8_t mSecond = 0;
	u8_t mFPS = 0;
	u8_t mFPSFraction = 0;

public:
	GrMIDITimeSMPTE() {}
};



class GrMIDITimeSignature {
	
public:
	u8_t mNumerator = 4;
	u8_t mDenominator = 4;
	u8_t mValue1 = 24;
	u8_t mValue2 = 8;

public:
	GrMIDITimeSignature() {}
};



class GrMIDIKeySignature {

public:
	i8_t mCount = 0;
	bool mMinor = false;
	
public:
	GrMIDIKeySignature() {}
};



class GrMIDITrack {

public:
	enum {
		COUNTER_NOTE_OFF = 0,
		COUNTER_NOTE_ON,
		COUNTER_POLY_PRESSURE,
		COUNTER_CONTROLLER,
		COUNTER_PROGRAM_CHANGE,
		COUNTER_CHANNEL_PRESSURE,
		COUNTER_PITCH_BEND,
		
		// Issues

		COUNTER_NOTE_OFF_WITHOUT_NOTE_ON,
		COUNTER_UNKNOWN_MIDI_COMMAND,
		
		COUNTER_LENGTH,
		
		FIRST_ISSUE_COUNTER = COUNTER_NOTE_OFF_WITHOUT_NOTE_ON,
		LAST_ISSUE_COUNTER = COUNTER_UNKNOWN_MIDI_COMMAND
	};
	
	
private:
	GrMIDIFile *mMIDIFile;
	size_t mDataLocation = 0;
	i32_t mLength = 0;

	i16_t mSequenceNumber = 0;
	i32_t mMicrosecondsPerBeat = 0;
	r64_t mBPM = 0.0;
	char *mCopyright = nullptr;
	char *mTrackName = nullptr;
	char *mInstrumentName = nullptr;
	char *mDeviceName = nullptr;
	GrMIDITimeSMPTE mSMPTEOffset;
	
	i32_t mCounters[COUNTER_LENGTH];
	
	void *mCallbackRefCon = nullptr;
	void (*mAddNoteCallbackFunction)(GrMIDITrack *track, void *note) =  nullptr;
	
	
public:
	GrMIDITrack(GrMIDIFile *midiFile);
	~GrMIDITrack();
	
	void setDataLocation(size_t location) { mDataLocation = location; }
	gr_err_t init();
	gr_err_t read();
	void hexDump(FILE *stream = stdout);
	
	void resetCounters();
	void stepCounter(i32_t index);
	i32_t getCounterValue(i32_t index) const noexcept;
	i32_t getIssuesCount() const noexcept;
	

	GrMIDIFile *getMIDIFile() const noexcept { return mMIDIFile; }
	
	const char *getCopyright() const noexcept { return mCopyright ? mCopyright : ""; }
	const char *getTrackName() const noexcept { return mTrackName ? mTrackName : ""; }
	const char *getInstrumentName() const noexcept { return mInstrumentName ? mInstrumentName : ""; }
	const char *getDeviceName() const noexcept { return mDeviceName ? mDeviceName : ""; }

	
	void setAddNoteCallbackFunction(void (*function)(GrMIDITrack *track, void *data), void *refCon);
	void *getCallbackRefCon();
	void pushEventToCallback(GrMIDIEvent *event, i64_t absTime);
};





class GrMIDIEvent {

public:
	enum {
		TYPE_NOTE_UNKNOWN = -1,
		TYPE_NOTE_OFF = 0,
		TYPE_NOTE_ON,
		TYPE_POLY_PRESSURE,
		TYPE_CONTROLLER,
		TYPE_PROGRAM_CHANGE,
		TYPE_CHANNEL_PRESSURE,
		TYPE_PITCH_BEND,
		
		TYPE_FIRST = TYPE_NOTE_OFF,
		TYPE_LAST = TYPE_PITCH_BEND
	};
	
public:
	i32_t mDeltaTime = 0;
	i8_t mType = TYPE_NOTE_UNKNOWN;
	u8_t mChannel = 0;
	u8_t mValue1 = 0;
	u8_t mValue2 = 0;
	
public:
	GrMIDIEvent() {}
	
	const char *getEventName();
	const char *getControllerName();
};




class GrMIDIFile {

public:
	enum {
		ERR_MIDI_FILE_SPECIFIC = Gr::ERR_SPECIFIC,
		ERR_MIDI_FILE_WRONG_HEADER
	};
	
	enum {
		HEADER_CHUNK_SIZE = 8,
		TRACK_CHUNK_SIZE = 8
	};

	enum {
		HEADER_IDENTIFIER = 'MThd',
		TRACK_IDENTIFIER = 'MTrk'
	};

	enum {
		FORMAT_UNKNOWN = -1,
		FORMAT_SINGLE_TRACK = 0,
		FORMAT_MULTI_TRACK = 1,
		FORMAT_MULTIPLE_SONG = 2
	};
	
	
private:
	char *mFilePath;
	u8_t *mData = nullptr;
	size_t mDataSize = 0;
	size_t mCurrDataLocation = 0;		// Current location for data access
	
	fourcc_t mMIDIFileIdentifier = '    ';
	i32_t mMIDIHeaderLength = 0;
	i16_t mMIDIHeaderFormat = FORMAT_UNKNOWN;
	i16_t mMIDITrackChunkCount = 0;
	i16_t mMIDITiming = 0;
	i16_t mMIDITimePerBeat = 0;
	bool mMIDITimecodeTiming = false;
	GrMIDITrack **mMIDITrackPointers = nullptr;

	std::fstream mFileStream;
	std::streamsize mFileSize = 0;

	
public:
	GrMIDIFile(const GrString &filePath);
	~GrMIDIFile();

	gr_err_t openForReading();
	gr_err_t readData();
	gr_err_t close();
	
	bool canRead(size_t size);
	gr_err_t getFourCC(fourcc_t *fourccOutput);
	gr_err_t getInt16(i16_t *output);
	gr_err_t getInt32(i32_t *output);
	gr_err_t getInt8(i8_t *output);
	gr_err_t getUInt8(u8_t *output);
	gr_err_t get24BitValue(i32_t *output);
	gr_err_t getSMPTE(GrMIDITimeSMPTE *output);
	gr_err_t getTimeSignature(GrMIDITimeSignature *output);
	gr_err_t getKeySignature(GrMIDIKeySignature *output);
	gr_err_t getText(i32_t length, char **output);
	gr_err_t getVariableLengthValue(i32_t *output);


	size_t getCurrDataLocation() { return mCurrDataLocation; }
	void setCurrDataLocation(size_t location) { mCurrDataLocation = location; }
	void stepCurrDataLocation(size_t step) { mCurrDataLocation += step; }
	i16_t getTimePerBeat() { return mMIDITimePerBeat; }
	i32_t getTrackCount() { return mMIDITrackChunkCount; }
	bool isTrackIndex(i32_t trackIndex) { return trackIndex >= 0 && trackIndex < getTrackCount(); }


	GrMIDITrack *getTrack(i32_t trackIndex);
	gr_err_t readTrack(i32_t trackIndex);
};



#endif  /* __GrMIDI_h__ */
