//
//  GrMIDI.cpp
//  GrLib
//
//  Created by Roald Christesen on 04.04.14.
//

//	TODO:...
//	Are there memory leaks in this class?
//	Handle pedals, controllers etc ...
//	Handle extended formats like the Yamaha Digital Piano Format

#include "GrMIDI.h"

#include <iostream>
#include <sys/types.h>
#include <sys/stat.h>

#import <CoreMIDI/CoreMIDI.h>



/*
 *	GrMIDI
 *
 ********************************************************************************/


GrMIDI::GrMIDI() noexcept {

    mDevices.reserve(32);
}



GrMIDI::~GrMIDI() noexcept {
}



/**
 *  @brief Scan through all MIDI devices.
 *
 *  Also gets information about devices, which are offline (not connected to the system).
 */
gr_err_t GrMIDI::scanAllDevices() noexcept {

    gr_err_t result = Gr::SUCCESS;

    i32_t n  = (i32_t)MIDIGetNumberOfDevices();

    for (i32_t i = 0; i < n; i++) {

        try {
            auto midiDevice = addDevice();
            Gr::exc(midiDevice == nullptr, Gr::ERR_SPECIFIC);

            midiDevice->_setCoreMIDIDevice(MIDIGetDevice(i));
        }
        catch (gr_err_t excValue) {
            // Todo: Message
            result = excValue;
        }
    }
    
    
    printf("All MIDI devices scanned. Found: %lu devices.\n", mDevices.size());
    for (auto &device : mDevices) {
        device.print();
    }

    return result;
}



GrMIDIDevice *GrMIDI::addDevice() noexcept {
    
    GrMIDIDevice *device = nullptr;

    try {
        mDevices.push_back(GrMIDIDevice());
        device = deviceAtIndex(deviceCount() - 1);
    }
    catch (const std::exception &e) {
        // Todo: Message to app
        device = nullptr;
    }
    
    return device;
}



GrMIDIDevice *GrMIDI::deviceAtIndex(i32_t index) noexcept {

    GrMIDIDevice *device = nullptr;

    if (index >= 0 && index < deviceCount()) {
        device = &mDevices[index];
    }

    return device;
}



GrMIDIDevice *GrMIDI::deviceWithName(const char *name) noexcept {

    GrMIDIDevice *device = nullptr;
    
    if (name != nullptr) {
        
    }
    
    return device;
}



/*
 *	GrMIDIEvent
 *
 ********************************************************************************/


const char *GrMIDIEvent::getEventName() {
	const char *names[] = {
		"Note Off",
		"Note On",
		"Poly Pressure",
		"Controller",
		"Program Change",
		"Channel Pressure",
		"Pitch Bend",
		"Unknown"
	};
	
	if (mType >= TYPE_FIRST && mType <= TYPE_LAST)
		return names[mType];

	return names[TYPE_LAST + 1];
}



const char *GrMIDIEvent::getControllerName() {
	const char *names[] = {
		// High resolution continuous controllers (MSB)
		"Bank Select MSB",
		"Modulation Wheel MSB",
		"Breath Controller MSB",
		"#3"
		"Foot Controller MSB",
		"Portamento Time MSB",
		"Data Entry MSB",
		"Channel Volume MSB",
		"Balance MSB",
		"#9",
		"Pan MSB",
		"Expression Controller MSB",
		"Effect Control 1 MSB",
		"Effect Control 2 MSB",
		"#14",
		"#15",
		"Gen Purpose Controller 1 MSB",
		"Gen Purpose Controller 2 MSB",
		"Gen Purpose Controller 3 MSB",
		"Gen Purpose Controller 4 MSB",
		"#20",
		"#21",
		"#22",
		"#23",
		"#24",
		"#25",
		"#26",
		"#27",
		"#28",
		"#29",
		"#30",
		"#31",

		// High resolution continuous controllers (LSB)
		"Bank Select LSB",
		"Modulation Wheel LSB",
		"Breath Controller LSB",
		"#35",
		"Foot Controller LSB",
		"Portamento Time LSB",
		"Data Entry LSB",
		"Channel Volume LSB",
		"Balance LSB",
		"#41",
		"Pan LSB",
		"Expression Controller LSB",
		"Effect Control 1 LSB",
		"Effect Control 2 LSB",
		"#46",
		"#47",
		"General Purpose Controller 1 LSB",
		"General Purpose Controller 2 LSB",
		"General Purpose Controller 3 LSB",
		"General Purpose Controller 4 LSB",
		"#52",
		"#53",
		"#54",
		"#55",
		"#56",
		"#57",
		"#58",
		"#59",
		"#60",
		"#61",
		"#62",
		"#63",

		// Switches
		"Sustain On/Off",
		"Portamento On/Off",
		"Sostenuto On/Off",
		"Soft Pedal On/Off",
		"Legato On/Off",
		"Hold 2 On/Off",
		
		// Low resolution continuous controllers
		"Sound Controller 1",
		"Sound Controller 2",
		"Sound Controller 3",
		"Sound Controller 4",
		"Sound Controller 5",
		"Sound Controller 6",
		"Sound Controller 7",
		"Sound Controller 8",
		"Sound Controller 9",
		"Sound Controller 10",
		"General Purpose Controller 5",
		"General Purpose Controller 6",
		"General Purpose Controller 7",
		"General Purpose Controller 8",
		"Portamento Control",
		"#85",
		"#86",
		"#87",
		"#88",
		"#89",
		"#90",
		"Effects 1 (Reverb Send Level)",
		"Effects 2 (Tremelo Depth)",
		"Effects 3 (Chorus Send Level)",
		"Effects 4 (Celeste Depth)",
		"Effects 5 (Phaser Depth)",
		
		// RPNs / NRPNs - (Detail)
		"Data Increment",
		"Data Decrement",
		"Non Registered Parameter Number (LSB)",
		"Non Registered Parameter Number (MSB)",
		"Registered Parameter Number (LSB)",
		"Registered Parameter Number (MSB)",
		"#102",
		"#103",
		"#104",
		"#105",
		"#106",
		"#107",
		"#108",
		"#109",
		"#110",
		"#111",
		"#112",
		"#113",
		"#114",
		"#115",
		"#116",
		"#117",
		"#118",
		"#119",
		
		// Channel Mode messages - (Detail)
		"All Sound Off",
		"Reset All Controllers",
		"Local Control On/Off",
		"All Notes Off",
		"Omni Mode Off (also causes ANO)",
		"Omni Mode On (also causes ANO)",
		"Mono Mode On (Poly Off; also causes ANO)",
		"Poly Mode On (Mono Off; also causes ANO)"
	};
	
	if (mType != TYPE_CONTROLLER)
		return "No Controller Event";

	if (mValue1 >= 0 && mValue1 <= 128)
		return names[mValue1];
	
	return "Unknown";
}



/*
 *	GrMIDIFile
 *
 ********************************************************************************/


GrMIDIFile::GrMIDIFile(const GrString &filePath) {

	mFilePath = strdup(filePath.utf8());
    Gr::exc(!mFilePath, Gr::ERR_MEM_CANT_ALLOCATE);
}



GrMIDIFile::~GrMIDIFile() {

	free(mData);
	free(mFilePath);

	if (mMIDITrackPointers) {
		for (i32_t i = 0; i < mMIDITrackChunkCount; i++)
			free(mMIDITrackPointers[i]);

		free(mMIDITrackPointers);
	}
}



gr_err_t GrMIDIFile::openForReading() {

	gr_err_t error = Gr::ERR_NONE;
	mFileSize = 0;

	try {
		// Open the file
		
		mFileStream.open(mFilePath, std::ios::in | std::ios::binary);
        Gr::exc(!mFileStream.is_open(), Gr::ERR_FILE_NOT_FOUND);
		

		// Get the size of the file
		
		struct stat results;
		if (stat(mFilePath, &results) == 0)
			mFileSize = results.st_size;
		else
            Gr::exc(Gr::ERR_FILE_NOT_FOUND);
	}
	catch (gr_err_t excValue) {
		error = excValue;
	}
	catch (...) {
		error = Gr::ERR_UNKNOWN;
	}
	
	return error;
}



gr_err_t GrMIDIFile::readData() {

	gr_err_t errCode = Gr::ERR_NONE;

	try {
		mData = (u8_t *)malloc((size_t)mFileSize);
		if (!mData) {
			mDataSize = 0;
            Gr::exc(Gr::ERR_MEM_CANT_ALLOCATE);
		}
		mDataSize = (size_t)mFileSize;
		mCurrDataLocation = 0;
		
		mFileStream.seekg(0);
		if (!mFileStream.read((char *)mData, mFileSize))
            Gr::exc(Gr::ERR_FILE_READ_ERROR);

		errCode = getFourCC(&mMIDIFileIdentifier);
		if (errCode)
			throw errCode;

		if (mMIDIFileIdentifier != HEADER_IDENTIFIER)
            Gr::exc(GrMIDIFile::ERR_MIDI_FILE_WRONG_HEADER);
		
		errCode = getInt32(&mMIDIHeaderLength);
		if (errCode)
			throw errCode;

		errCode = getInt16(&mMIDIHeaderFormat);
		if (errCode)
			throw errCode;


		errCode = getInt16(&mMIDITrackChunkCount);
		if (errCode)
			throw errCode;

		errCode = getInt16(&mMIDITiming);
		if (errCode)
			throw errCode;

		mMIDITimecodeTiming = mMIDITiming & 0x8000;
		if (mMIDITimecodeTiming) {
			// TODO: ....
		}
		else {
			mMIDITimePerBeat = mMIDITiming;
			printf("mMIDITimePerBeat: %d\n", mMIDITimePerBeat);
		}

		
		mCurrDataLocation = HEADER_CHUNK_SIZE + (size_t)mMIDIHeaderLength;
		
		mMIDITrackPointers = (GrMIDITrack **)malloc(sizeof(GrMIDITrack *) * (size_t)mMIDITrackChunkCount);
		for (i32_t i = 0; i < mMIDITrackChunkCount; i++)
			mMIDITrackPointers[i] = nullptr;

		for (i32_t i = 0; i < mMIDITrackChunkCount; i++) {
			mMIDITrackPointers[i] = new GrMIDITrack(this);
			mMIDITrackPointers[i]->init();
		}
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}
	catch (...) {
		errCode = Gr::ERR_UNKNOWN;
	}
	
	return errCode;
}



gr_err_t GrMIDIFile::close() {
	if (mFileStream.is_open())
		mFileStream.close();
	
	return Gr::ERR_NONE;
}



bool GrMIDIFile::canRead(size_t size) {
	return mCurrDataLocation + size <= mDataSize;
}



gr_err_t GrMIDIFile::getFourCC(fourcc_t *fourccOutput) {

	if (!canRead(4))
		return Gr::ERR_FILE_NO_MORE_DATA_TO_READ;

	u8_t value[4];
	value[0] = mData[mCurrDataLocation + 3];
	value[1] = mData[mCurrDataLocation + 2];
	value[2] = mData[mCurrDataLocation + 1];
	value[3] = mData[mCurrDataLocation];

	*fourccOutput = *((fourcc_t*)(value));
	mCurrDataLocation += 4;
	return Gr::ERR_NONE;
}



gr_err_t GrMIDIFile::getInt16(i16_t *output) {

	if (!canRead(2))
		return Gr::ERR_FILE_NO_MORE_DATA_TO_READ;
	
	u8_t value[2];
	value[0] = mData[mCurrDataLocation + 1];
	value[1] = mData[mCurrDataLocation];
	
	*output = *((i16_t*)value);
	mCurrDataLocation += 2;
	return Gr::ERR_NONE;
}



gr_err_t GrMIDIFile::getInt32(i32_t *output) {

	if (!canRead(4))
		return Gr::ERR_FILE_NO_MORE_DATA_TO_READ;
	
	u8_t value[4];
	value[0] = mData[mCurrDataLocation + 3];
	value[1] = mData[mCurrDataLocation + 2];
	value[2] = mData[mCurrDataLocation + 1];
	value[3] = mData[mCurrDataLocation];
	
	*output = *((i32_t*)value);
	mCurrDataLocation += 4;
	return Gr::ERR_NONE;
}



gr_err_t GrMIDIFile::getInt8(i8_t *output) {

	if (!canRead(1))
		return Gr::ERR_FILE_NO_MORE_DATA_TO_READ;
	
	*output = (i8_t)mData[mCurrDataLocation];
	mCurrDataLocation += 1;
	return Gr::ERR_NONE;
}



gr_err_t GrMIDIFile::getUInt8(u8_t *output) {

	if (!canRead(1))
		return Gr::ERR_FILE_NO_MORE_DATA_TO_READ;
	
	*output = (u8_t)mData[mCurrDataLocation];
	mCurrDataLocation += 1;
	return Gr::ERR_NONE;
}



gr_err_t GrMIDIFile::get24BitValue(i32_t *output) {

	if (!canRead(3))
		return Gr::ERR_FILE_NO_MORE_DATA_TO_READ;
	
	u8_t byte1 = (u8_t)mData[mCurrDataLocation + 2];
	u8_t byte2 = (u8_t)mData[mCurrDataLocation + 1];
	u8_t byte3 = (u8_t)mData[mCurrDataLocation + 0];

	*output = (byte3 << 16) | (byte2 << 8) | byte1;
	mCurrDataLocation += 3;
	return Gr::ERR_NONE;
}



gr_err_t GrMIDIFile::getSMPTE(GrMIDITimeSMPTE *output) {

	if (!output)
		return Gr::ERR_BAD_ARGS;
	
	if (!canRead(5))
		return Gr::ERR_FILE_NO_MORE_DATA_TO_READ;
	
	output->mHour = (u8_t)mData[mCurrDataLocation];
	output->mMinute = (u8_t)mData[mCurrDataLocation + 1];
	output->mSecond = (u8_t)mData[mCurrDataLocation + 2];
	output->mFPS = (u8_t)mData[mCurrDataLocation + 3];
	output->mFPSFraction = (u8_t)mData[mCurrDataLocation + 4];
	
	mCurrDataLocation += 5;
	return Gr::ERR_NONE;
}



gr_err_t GrMIDIFile::getTimeSignature(GrMIDITimeSignature *output) {

	if (!output)
		return Gr::ERR_BAD_ARGS;
	
	if (!canRead(4))
		return Gr::ERR_FILE_NO_MORE_DATA_TO_READ;
	
	output->mNumerator = (u8_t)mData[mCurrDataLocation];
	output->mDenominator = (u8_t)mData[mCurrDataLocation + 1];
	output->mValue1 = (u8_t)mData[mCurrDataLocation + 2];
	output->mValue2 = (u8_t)mData[mCurrDataLocation + 3];
	
	mCurrDataLocation += 4;
	return Gr::ERR_NONE;
}



gr_err_t GrMIDIFile::getKeySignature(GrMIDIKeySignature *output) {

	if (!output)
		return Gr::ERR_BAD_ARGS;
	
	if (!canRead(2))
		return Gr::ERR_FILE_NO_MORE_DATA_TO_READ;
	
	output->mCount = (i8_t)mData[mCurrDataLocation];
	output->mMinor = (u8_t)mData[mCurrDataLocation + 1] > 0;
	
	mCurrDataLocation += 2;
	return Gr::ERR_NONE;
}



gr_err_t GrMIDIFile::getText(i32_t length, char **output) {

	if (!output)
		return Gr::ERR_BAD_ARGS;
	
	if (!canRead((size_t)length))
		return Gr::ERR_FILE_NO_MORE_DATA_TO_READ;
	
	*output = (char *)malloc((size_t)length + 1);
	for (i32_t i = 0; i < length; i++) {
		(*output)[i] = (char)mData[mCurrDataLocation];
		mCurrDataLocation += 1;
	}
	
	(*output)[length] = 0;

	return Gr::ERR_NONE;
}



gr_err_t GrMIDIFile::getVariableLengthValue(i32_t *output) {

	u8_t part;
	i32_t value = 0;
	i32_t length = 0;
	
	do {
		if (mCurrDataLocation >= mDataSize - 1)
			return Gr::ERR_FILE_NO_MORE_DATA_TO_READ;

		part = (u8_t)mData[mCurrDataLocation];
		mCurrDataLocation++;

		value = (value << 7) + (part & 0x7F);
		length++;

	} while (part & 0x80);	// Check continuation bit

	*output = value;
	
	return Gr::ERR_NONE;
}



GrMIDITrack *GrMIDIFile::getTrack(i32_t trackIndex) {
	
	if (!isTrackIndex(trackIndex) || !mMIDITrackPointers)
		return nullptr;

	return mMIDITrackPointers[trackIndex];
}



gr_err_t GrMIDIFile::readTrack(i32_t trackIndex) {

	GrMIDITrack *track = getTrack(trackIndex);
	if (!track)
		return Gr::ERR_BAD_ARGS;

	track->read();
	
	return Gr::ERR_NONE;
}




/*
 *	GrMIDITrack
 *
 ********************************************************************************/


GrMIDITrack::GrMIDITrack(GrMIDIFile *midiFile) {

	mMIDIFile = midiFile;

	resetCounters();
}



GrMIDITrack::~GrMIDITrack() {
	
	free(mCopyright);
	free(mTrackName);
	free(mInstrumentName);
	free(mDeviceName);
}



gr_err_t GrMIDITrack::init() {

	mDataLocation = mMIDIFile->getCurrDataLocation() + GrMIDIFile::TRACK_CHUNK_SIZE;

	fourcc_t trackIdentifier;
	gr_err_t errCode = mMIDIFile->getFourCC(&trackIdentifier);
	if (errCode)
		return errCode;
	
	if (trackIdentifier != GrMIDIFile::TRACK_IDENTIFIER)
		return Gr::ERR_FILE_BAD_CONTENT;
	
	errCode = mMIDIFile->getInt32(&mLength);
	if (errCode)
		return errCode;

//	printf("Track dataLocation: %zu\n", mDataLocation);
//	printf("Track length: %d\n", mLength);
	
	mMIDIFile->stepCurrDataLocation((size_t)mLength);

	return Gr::ERR_NONE;
}



void GrMIDITrack::hexDump(FILE *stream) {

	mMIDIFile->setCurrDataLocation(mDataLocation);
	
	
	char buffer[200];
	for (i32_t i = 0; i < 20 * 4 + 2 + 20; i++)
		buffer[i] = ' ';
	buffer[20 * 4 + 2 + 20] = 0;
	char *p1 = buffer;
	char *p2 = &buffer[20 * 4 + 2];
	
	int column = 0;
	for (i32_t i = 0; i < mLength; i++) {
		u8_t v;
		mMIDIFile->getUInt8(&v);
		char hex[10];
		snprintf(hex, 10, "%02X", v);
		*p1++ = hex[0];
		*p1++ = hex[1];
		p1 += 2;
		*p2++ = (char)v;

		column++;
		if (column == 19) {
			for (i32_t i = 0; i < 20 * 4 + 20; i++)
				buffer[i] = ' ';
			column = 0;
			p1 = buffer;
			p2 = &buffer[20 * 4 + 2];
		}
	}
}



void GrMIDITrack::resetCounters() {
	for (i32_t i = 0; i < COUNTER_LENGTH; i++)
		mCounters[i] = 0;
}



void GrMIDITrack::stepCounter(i32_t index) {
	if (index >= 0 && index < COUNTER_LENGTH)
		mCounters[index]++;
}



i32_t GrMIDITrack::getCounterValue(i32_t index) const noexcept {
	if (index >= 0 && index < COUNTER_LENGTH)
		return mCounters[index];
	return -1;
}



i32_t GrMIDITrack::getIssuesCount() const noexcept {
	i32_t n = 0;
	for (i32_t i = FIRST_ISSUE_COUNTER; i <= LAST_ISSUE_COUNTER; i++)
		n += mCounters[i];
	return n;
}



gr_err_t GrMIDITrack::read() {

	GrMIDINoteData noteDataArray[16][128];	// One instance for each possible pitch in all 16 MIDI-channels
	
	for (i32_t c = 0; c < 16; c++) {
		for (i32_t p = 0; p < 128; p++) {
			noteDataArray[c][p].mDataType = GrMIDIEventData::DATA_TYPE_NOTE;
			noteDataArray[c][p].mChannel = (i8_t)c;
			noteDataArray[c][p].mPitch = (i8_t)p;
			noteDataArray[c][p].mOnTime = -1;		// Mark as unpressed
		}
	}

	mMIDIFile->setCurrDataLocation(mDataLocation);
	
	gr_err_t errCode = Gr::ERR_NONE;

	bool endOfTrack = false;
	bool sysexMode = false;
	
	i64_t absTime = 0;

	i32_t time = 0;
	u8_t status = 0;
	u8_t newStatus;
	u8_t metaType;
	i32_t metaLength;
	

	while (!endOfTrack) {
		if (!sysexMode) {
			errCode = mMIDIFile->getVariableLengthValue(&time);
			if (errCode)
				return errCode;
			absTime += time;
		}

		
		errCode = mMIDIFile->getUInt8(&newStatus);
		if (errCode)
			return errCode;
		
		if (newStatus & 0x80)
			status = newStatus;
		else
			mMIDIFile->stepCurrDataLocation((size_t)-1);
		
		if (status == 0xF0 || (status == 0xF7 && sysexMode)) {
			
			// Sysex event or Sysex continuation event

			i32_t sysexLength;
			mMIDIFile->getVariableLengthValue(&sysexLength);

			size_t nextDataLocation = mMIDIFile->getCurrDataLocation() + (size_t)sysexLength;

			sysexMode = true;
			for (i32_t i = 0; i < sysexLength; i++) {
				u8_t v;
				mMIDIFile->getUInt8(&v);		// TODO: ....
			}

			mMIDIFile->setCurrDataLocation(nextDataLocation - 1);
			u8_t lastByte;
			mMIDIFile->getUInt8(&lastByte);
			if (lastByte == 0xF7)	// End of Sysex
				sysexMode = false;
		}
		else if (status == 0xF7) {

			// Escape sequences
			
			i32_t dataLength;
			mMIDIFile->getVariableLengthValue(&dataLength);

			mMIDIFile->stepCurrDataLocation((size_t)dataLength);
		}
		else if (status >= 0xF1 && status <= 0xFE) {
		}
		else if (status >= 0x80 && status <= 0xEF) {
			u8_t eventType = status & 0xF0;
			
			GrMIDIEvent event;
			event.mDeltaTime = time;
			event.mChannel = status & 0xF;
			mMIDIFile->getUInt8(&event.mValue1);
			

			switch (eventType) {
				case 0x80:
					{
						stepCounter(COUNTER_NOTE_OFF);
						event.mType = GrMIDIEvent::TYPE_NOTE_OFF;
						mMIDIFile->getUInt8(&event.mValue2);
						GrMIDINoteData *noteData = &noteDataArray[event.mChannel][event.mValue1];
						if (noteData->mOnTime >= 0) {
							noteData->mOffTime = absTime;
							noteData->mOffVelocity = (i8_t)event.mValue2;
							
							if (mAddNoteCallbackFunction)
								mAddNoteCallbackFunction(this, noteData);

							noteData->mOnTime = -1;	// Mark as unpressed
						}
						else
							stepCounter(COUNTER_NOTE_OFF_WITHOUT_NOTE_ON);
					}
					break;

				case 0x90:
					{
						// Note on with velocity 0 are note off
						stepCounter(event.mValue2 == 0 ? COUNTER_NOTE_OFF : COUNTER_NOTE_ON);
						event.mType = GrMIDIEvent::TYPE_NOTE_ON;
						mMIDIFile->getUInt8(&event.mValue2);
					
						GrMIDINoteData *noteData = &noteDataArray[event.mChannel][event.mValue1];

						if (event.mValue2 == 0 && noteData->mOnTime >= 0) {
							noteData->mOffTime = absTime;
							noteData->mOffVelocity = (i8_t)event.mValue2;
						
							if (mAddNoteCallbackFunction)
								mAddNoteCallbackFunction(this, noteData);

							noteData->mOnTime = -1;	// Mark as unpressed
						}
						else {
							noteData->mOnTime = absTime;
							noteData->mOnVelocity = (i8_t)event.mValue2;
						}
					}
					break;
				
				case 0xA0:
					stepCounter(COUNTER_POLY_PRESSURE);
					event.mType = GrMIDIEvent::TYPE_POLY_PRESSURE;
					mMIDIFile->getUInt8(&event.mValue2);
					pushEventToCallback(&event, absTime);
					break;
				
				case 0xB0:
					stepCounter(COUNTER_CONTROLLER);
					event.mType = GrMIDIEvent::TYPE_CONTROLLER;
					mMIDIFile->getUInt8(&event.mValue2);
					pushEventToCallback(&event, absTime);
					break;
				
				case 0xC0:
					stepCounter(COUNTER_PROGRAM_CHANGE);
					event.mType = GrMIDIEvent::TYPE_PROGRAM_CHANGE;
					pushEventToCallback(&event, absTime);
					break;
				
				case 0xD0:
					stepCounter(COUNTER_CHANNEL_PRESSURE);
					event.mType = GrMIDIEvent::TYPE_CHANNEL_PRESSURE;
					pushEventToCallback(&event, absTime);
					break;
				
				case 0xE0:
					stepCounter(COUNTER_PITCH_BEND);
					event.mType = GrMIDIEvent::TYPE_PITCH_BEND;
					pushEventToCallback(&event, absTime);
					break;
			}
		}
		else if (status == 0xFF) {
			
			// Meta event
			
			errCode = mMIDIFile->getUInt8(&metaType);
			if (errCode)
				return errCode;

			errCode = mMIDIFile->getVariableLengthValue(&metaLength);
			if (errCode)
				return errCode;
			
			switch (metaType) {
				case 0x00:	// Sequence Number
					mMIDIFile->getInt16(&mSequenceNumber);
					break;
				
				case 0x01:	// Text
					char *text;
					mMIDIFile->getText(metaLength, &text);
					free(text);
					break;
				
				case 0x02:	// Copyright
					mMIDIFile->getText(metaLength, &mCopyright);
					break;
				
				case 0x03:	// Sequence / Track Name
					mMIDIFile->getText(metaLength, &mTrackName);
					break;
				
				case 0x04:	// Instrument Name
					mMIDIFile->getText(metaLength, &mInstrumentName);
					break;
				
				case 0x05:	// Lyric
					char *lyric;
					mMIDIFile->getText(metaLength, &lyric);	// TODO: ...
					free(lyric);
					break;
				
				case 0x06:	// Marker
					char *marker;
					mMIDIFile->getText(metaLength, &marker);	// TODO: ...
					free(marker);
					break;
				
				case 0x07:	// Cue Point
					char *cuePoint;
					mMIDIFile->getText(metaLength, &cuePoint);	// TODO: ...
					free(cuePoint);
					break;
				
				case 0x08:	// Program Name
					char *programName;
					mMIDIFile->getText(metaLength, &programName);	// TODO: ...
					free(programName);
					break;
				
				case 0x09:	// Device Name
					mMIDIFile->getText(metaLength, &mDeviceName);
					break;
				
				case 0x20:	// MIDI Channel Prefix
					u8_t midiChannelPrefix;
					mMIDIFile->getUInt8(&midiChannelPrefix);
					break;
				
				case 0x21:	// MIDI Port
					u8_t midiPort;
					mMIDIFile->getUInt8(&midiPort);
					break;
				
				case 0x2F:	// End of Track
					endOfTrack = true;
					break;
				
				case 0x51:	// Tempo
					mMIDIFile->get24BitValue(&mMicrosecondsPerBeat);
					mBPM = 60.0 / ((r64_t)mMicrosecondsPerBeat / GR_AUDIO_TPS);
					break;
				
				case 0x54:	// SMPTE Offset
					mMIDIFile->getSMPTE(&mSMPTEOffset);
					break;
				
				case 0x58:	// Time Signature
					{
						GrMIDITimeSignature timeSignature;
						mMIDIFile->getTimeSignature(&timeSignature);
					}
					break;
				
				case 0x59:	// Key Signature
					{
						GrMIDIKeySignature keySignature;
						mMIDIFile->getKeySignature(&keySignature);
					}
					break;

				case 0x7F:	// Sequencer Specific Event
					mMIDIFile->stepCurrDataLocation((size_t)mLength);
					break;

				default:	// Unknown event
					mMIDIFile->stepCurrDataLocation((size_t)mLength);
					break;
			}
		}
		else {
			stepCounter(COUNTER_UNKNOWN_MIDI_COMMAND);
//			return Gr::ERR_FILE_BAD_CONTENT;
		}
	}

	return Gr::ERR_NONE;
}



void GrMIDITrack::setAddNoteCallbackFunction(void (*function)(GrMIDITrack *track, void *note), void *refCon) {
	mCallbackRefCon = refCon;
	mAddNoteCallbackFunction = function;
}



void *GrMIDITrack::getCallbackRefCon() {
	return mCallbackRefCon;
}



void GrMIDITrack::pushEventToCallback(GrMIDIEvent *event, i64_t absTime) {
	GrMIDIEventData eventData;
	
	eventData.mDataType = GrMIDIEventData::DATA_TYPE_CONTROLLER;
	eventData.mChannel = event->mChannel;
	eventData.mTime = absTime;
	eventData.mType = event->mType;
	eventData.mValue1 = event->mValue1;
	eventData.mValue2 = event->mValue2;

//	printf("MIDI event: type: %d, value1: %d, value2: %d\n", eventData.mType, eventData.mValue1, eventData.mValue2);

	if (mAddNoteCallbackFunction)
		mAddNoteCallbackFunction(this, &eventData);
}
