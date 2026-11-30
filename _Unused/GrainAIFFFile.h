//
//  GrainAIFFFile.h
//  GrainLib
//
//  Created by Roald Christesen on 22.02.16.
//  Copyright 2012 - All rights reserved.
//

#ifndef __GrainAIFFFile_h__
#define __GrainAIFFFile_h__



#import <Cocoa/Cocoa.h>

#include "Grain.h"
#include "GrainFile.h"
#include "GrainTypes.h"



class GrainAudioBuffer;



class GrainAIFFChunk {

public:
	fourcc_t ivID;
	uint32_t ivSize;
};



class GrainAIFFChunk_FORM : public GrainAIFFChunk {
	
public:
	fourcc_t ivFormType;
};



class GrainAIFFChunk_COMM : public GrainAIFFChunk {

public:
	int16_t ivNumChannels;			// Number of audio channels
	uint32_t ivNumSampleFrames; 	// Number of sample frames = samples per channel
	int16_t ivSampleSize;			// Bits per sample
	real80_t ivSampleRate;			// Sample frames per second
	fourcc_t ivCompressionType;		// Compression type ID code
	char ivCompressionName[256];
};



class GrainAIFFChunk_SSND : public GrainAIFFChunk {

public:
	uint32_t ivOffset;
	uint32_t ivBlockSize;
};




class GrainAIFFFile : public GrainFile {

public:

	enum class SampleType : int16_t {
		Undefined = -1,
		Int16,
		Int24,
		Int32,
		Real32
	};
	
	
	enum {
		AIFC_VERSION_1 = 0xA2805140
	};
	
	enum {
		ERR_AIFF_FORM_CHUNK_NOT_FOUND = Grain::ERR_SPECIFIC + 1,
		ERR_AIFF_COMM_CHUNK_NOT_FOUND,
		ERR_AIFF_UNSUPPORTED_FILE_TYPE,
		ERR_AIFF_UNSUPPORTED_SAMPLE_TYPE,
	};
	
protected:
	SampleType ivSampleType;
	bool ivLittleEndianSampleFlag;
	bool ivAIFCFlag;
	grain_err_t ivScanErrCode;

	//

	int16_t ivChannelCount;			// Number of audio channels
	uint32_t ivFrameCount; 			// Number of sample frames = samples per channel
	int16_t ivBitDepth;				// Bits per sample
	int16_t ivBytesPerSample;		// Bytes per sample
	real64_t ivSampleRate;			// Sample frames per second
	fourcc_t ivCompressionType;		// Compression type ID code
	char *ivCompressionName;
	size_t ivDataSize;				// Size of sample data in bytes
	int64_t ivDataPos;				// Position of sample data in file

public:
	GrainAIFFFile(const char *filePath, bool canOverwrite = false);
	~GrainAIFFFile();

	virtual const char *getClassName() { return "GrainAIFFFile"; }
	virtual int32_t getClassID() { return (int32_t)GrainClassID::GrainAIFFFile; }
	virtual void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout);

	SampleType getSampleType() { return ivSampleType; }
	void setSampleType(SampleType sampleType) { ivSampleType = sampleType; }
	
	bool getLittleEndianSampleFlag() { return ivLittleEndianSampleFlag; }
	void useBigEndianForSampleData() { ivLittleEndianSampleFlag = false; }
	void useLitteEndianForSampleData() { ivLittleEndianSampleFlag = true; }
	
	
	void setCompressionName(const char *compressionName);
	
	grain_err_t saveAudioBuffer(GrainAudioBuffer *audioBuffer);
	grain_err_t scan();
};



#endif
