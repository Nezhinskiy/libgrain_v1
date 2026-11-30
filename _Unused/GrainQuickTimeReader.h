//
//  GrainQuickTimeReader.h
//  GrainLib
//
//  Created by Roald Christesen on 27.06.14.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//

#ifndef _GrainQuickTimeReader_h__
#define _GrainQuickTimeReader_h__


#import <AVFoundation/AVFoundation.h>
#import <VideoToolbox/VideoToolbox.h>

#include "Grain.h"
#include "GrainTypes.h"
#include "GrainMem.h"
#include "GrainChain.h"
#include "GrainDataFile.h"
#include "GrainMovieDecoder.h"

#include <iostream>
#include <fstream>
#include <sys/types.h>
#include <sys/stat.h>




class GrainQuickTimeReader;


typedef struct
{
	uint32_t trackDuration;
	uint32_t mediaTime;
	int32_t mediaRate;
} GrainQuickTimeEditListItem;



typedef struct
{
	uint32_t size;
	fourcc_t type;
	uint8_t version;
	uint8_t flags[3];
	uint8_t *data;
} GrainQuickTimeDataReferenceItem;



class GrainQuickTimeUserDataItem : GrainChainElement {	// TODO: is GrainChainElement correct?

public:
	uint32_t size;
	fourcc_t type;
	
public:
	GrainQuickTimeUserDataItem();
};



// General Structure of a Sample Description
typedef struct {
	uint32_t descriptionSize;
	uint32_t dataFormat;
	uint16_t dataReferenceIndex;
} GrainQuickTimeGeneralSampleDescription;



// Video Sample Description
typedef struct {
	GrainQuickTimeGeneralSampleDescription generalDescription;

	uint16_t version;
	uint16_t revisionLevel;
	fourcc_t vendor;
	uint32_t temporalQuality;
	uint32_t spatialQuality;
	uint16_t width;
	uint16_t height;
	real32_t horizontalResolution;
	real32_t verticalResolution;
	uint32_t dataSize;
	uint16_t frameCount;
	uint16_t depth;
	int16_t colorTableID;

	// Extensions
	bool gamaAtomFound;
	bool fielAtomFound;
	bool mjqtAtomFound;
	bool mjhtAtomFound;
	bool esdsAtomFound;
	bool avcCAtomFound;
	bool paspAtomFound;
	bool colrAtomFound;
	bool clapAtomFound;
	
	real32_t gamma;
	fourcc_t colorParameterType;
	uint16_t primariesIndex;
	uint16_t transferFunctionIndex;
	uint16_t matrixIndex;
	uint8_t fieldCount;
	uint8_t fieldOrdering;
	uint32_t hSpacing;
	uint32_t vSpacing;
	int32_t apertureWidthN;
	int32_t apertureWidthD;
	int32_t apertureHeightN;
	int32_t apertureHeightD;
	int32_t horizOffN;
	int32_t horizOffD;
	int32_t vertOffN;
	int32_t vertOffD;
} GrainQuickTimeVideoSampleDescription;



// Sound Sample Description
typedef struct {

	GrainQuickTimeGeneralSampleDescription generalDescription;
	
	// Version 0
	uint16_t version;
	uint16_t revisionLevel;
	fourcc_t vendor;
	uint16_t numberOfChannels;
	uint16_t sampleSize;
	int16_t compressionID;
	uint16_t packetSize;
	int32_t sampleRate;
	
	// Version 1
	uint32_t samplesPerPacket;
	uint32_t bytesPerPacket;
	uint32_t bytesPerFrame;
	uint32_t bytesPerSample;

	// Version 2
	uint32_t reserved[4];

} GrainQuickTimeSoundSampleDescription;



typedef struct {

	GrainQuickTimeGeneralSampleDescription generalDescription;
	
	// Version 0
	uint16_t version;
	uint16_t revisionLevel;
	fourcc_t vendor;
	uint16_t always3;
	uint16_t always16;
	int16_t alwaysMinus2;
	uint16_t always0;
	uint32_t always65536;
	
	// Version 1
	uint32_t sizeOfStructOnly;
	real64_t audioSampleRate;
	uint32_t numAudioChannels;
	uint32_t always7F000000;
	
	// Version 2
	uint32_t constBitsPerChannel;
	uint32_t formatSpecificFlags;
	uint32_t constBytesPerAudioPacket;
	uint32_t constLPCMFramesPerAudioPacket;
	
} GrainQuickTimeSoundSampleDescription2;



// Timecode Sample Description
typedef struct {

	GrainQuickTimeGeneralSampleDescription generalDescription;
	
	int32_t flags;
	uint32_t timeScale;
	uint32_t frameDuration;
	uint8_t numberOfFrames;
	// TODO: sourceReference;
	
} GrainQuickTimeTimecodeSampleDescription;



typedef struct {
	uint64_t offset;
	uint32_t size;
} GrainQuickTimeSampleInfo;



typedef struct {
	uint32_t firstSampleIndex;
	uint64_t offset;
	uint64_t size;
} GrainQuickTimeChunkInfo;



typedef struct {
	uint32_t firstChunk;
	uint32_t samplesPerChunk;
	uint32_t sampleDescriptionID;
} GrainQuickTimeSamplesToChunkItem;



typedef struct {
	uint32_t sampleCount;
	uint32_t sampleDuration;
} GrainQuickTimeTimeToSampleItem;




class GrainQuickTimeAtom : public GrainChainElement {

public:
	GrainQuickTimeReader *reader;
	GrainMovieFile *file;
	GrainQuickTimeAtom *parentAtom;

	int32_t depth;
	bool full;
	bool container;
	uint64_t filePos;	// Position in file
	uint64_t size;
	fourcc_t type;
	char typeStr[GRAIN_FOURCC_STRING_LENGTH];
	GrainChain childAtomsChain;

public:
	GrainQuickTimeAtom(GrainQuickTimeReader *reader);
	GrainQuickTimeAtom(GrainQuickTimeAtom *parentAtom);
	GrainQuickTimeAtom(GrainQuickTimeAtom *parentAtom, fourcc_t atomType, uint64_t atomFilePos, uint64_t atomSize);
	virtual ~GrainQuickTimeAtom();
	
	GrainQuickTimeAtom *addChildAtom(fourcc_t atomType, uint64_t atomFilePos, uint64_t atomSize);
	GrainQuickTimeAtom *getFirstChildAtom();	

	bool isParentAtomOfType(fourcc_t atomType);
	GrainQuickTimeAtom *getParentAtom();
	GrainQuickTimeAtom *getAncestorAtomByType(fourcc_t atomType);
	GrainQuickTimeAtom *getChildAtomByType(fourcc_t atomType);
	GrainQuickTimeAtom *getDescendantAtomByTypePath(const char *atomTypePath);
	GrainQuickTimeAtom *getChildOfAncestorAtomByType(fourcc_t childAtomType, fourcc_t ancestorAtomType);

	GrainQuickTimeAtom *getPrev();
	GrainQuickTimeAtom *getNext();

	void deepPrint();
	virtual void print();
	virtual void printSpecific();
	
	virtual void writeLog(const char *name = NULL, int16_t indent = 0, FILE *stream = stdout);
	virtual void writeLogSpec(int16_t indent = 0, FILE *stream = stdout);
};



class GrainQuickTimeFullAtom : public GrainQuickTimeAtom
{
public:
	uint8_t version;
	uint8_t flags[3];
	
public:
	GrainQuickTimeFullAtom(GrainQuickTimeAtom *parentAtom);
	virtual ~GrainQuickTimeFullAtom();
	
	void readVersionAndFlags();

	virtual void writeLogSpec(int16_t indent = 0, FILE *stream = stdout);
};



// File Type Atom
class GrainQuickTimeAtom_ftyp : public GrainQuickTimeAtom
{
public:
	fourcc_t majorBrand;
	uint8_t minorVersion[4];
	int32_t compatibleBrandsCount;
	fourcc_t *compatibleBrands;

public:
	GrainQuickTimeAtom_ftyp(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize);
	virtual ~GrainQuickTimeAtom_ftyp();
	
	virtual void writeLog(const char *name = NULL, int16_t indent = 0, FILE *stream = stdout);
};


// Movie Header Atom
class GrainQuickTimeAtom_mvhd : public GrainQuickTimeFullAtom
{
public:
	uint32_t creationTime;
	uint32_t modificationTime;
	uint32_t timeScale;
	uint32_t duration;
	real64_t preferredRate;
	real32_t preferredVolume;
	// TODO: Matrix
	uint32_t previewTime;
	uint32_t previewDuration;
	uint32_t posterTime;
	uint32_t selectionTime;
	uint32_t selectionDuration;
	uint32_t currentTime;
	uint32_t nextTrackID;
	
public:
	GrainQuickTimeAtom_mvhd(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize);
	virtual ~GrainQuickTimeAtom_mvhd();
	
	virtual void writeLog(const char *name = NULL, int16_t indent = 0, FILE *stream = stdout);
};



// Track Header Atom
class GrainQuickTimeAtom_tkhd : public GrainQuickTimeFullAtom
{
public:
	uint32_t creationTime;
	uint32_t modificationTime;
	uint32_t trackID;
	uint32_t duration;
	uint16_t layer;
	uint16_t alternateGroup;
	real32_t volume;
	// TODO: Matrix
	real32_t trackWidth;
	real32_t trackHeight;
	
public:
	GrainQuickTimeAtom_tkhd(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize);
	virtual ~GrainQuickTimeAtom_tkhd();
	
	virtual void writeLog(const char *name = NULL, int16_t indent = 0, FILE *stream = stdout);
};



// Track Clean Aperture Dimensions Atom
class GrainQuickTimeAtom_clef : public GrainQuickTimeFullAtom
{
public:
	real32_t width;
	real32_t height;
	
public:
	GrainQuickTimeAtom_clef(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize);
	virtual ~GrainQuickTimeAtom_clef();
	
	virtual void writeLog(const char *name = NULL, int16_t indent = 0, FILE *stream = stdout);
};



// Track Production Aperture Dimensions Atom
class GrainQuickTimeAtom_prof : public GrainQuickTimeFullAtom
{
public:
	real32_t width;
	real32_t height;
	
public:
	GrainQuickTimeAtom_prof(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize);
	virtual ~GrainQuickTimeAtom_prof();
	
	virtual void writeLog(const char *name = NULL, int16_t indent = 0, FILE *stream = stdout);
};



// Track Encoded Pixels Dimensions Atom
class GrainQuickTimeAtom_enof : public GrainQuickTimeFullAtom
{
public:
	real32_t width;
	real32_t height;
	
public:
	GrainQuickTimeAtom_enof(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize);
	virtual ~GrainQuickTimeAtom_enof();
	
	virtual void writeLog(const char *name = NULL, int16_t indent = 0, FILE *stream = stdout);
};



// Edit List Atoms
class GrainQuickTimeAtom_elst : public GrainQuickTimeFullAtom
{
public:
	uint32_t numberOfEntries;
	GrainQuickTimeEditListItem *items;
	
public:
	GrainQuickTimeAtom_elst(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize);
	virtual ~GrainQuickTimeAtom_elst();
	
	virtual void printSpecific();
	
	virtual void writeLog(const char *name = NULL, int16_t indent = 0, FILE *stream = stdout);
};



// Media Header Atoms
class GrainQuickTimeAtom_mdhd : public GrainQuickTimeFullAtom
{
public:
	uint32_t creationTime;
	uint32_t modificationTime;
	uint32_t timeScale;
	uint32_t duration;
	uint16_t language;
	uint16_t quality;
	
public:
	GrainQuickTimeAtom_mdhd(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize);
	virtual ~GrainQuickTimeAtom_mdhd();
	
	virtual void writeLog(const char *name = NULL, int16_t indent = 0, FILE *stream = stdout);
};



// Handler Reference Atoms
class GrainQuickTimeAtom_hdlr : public GrainQuickTimeFullAtom
{
public:
	fourcc_t componentType;
	fourcc_t componentSubType;
	fourcc_t componentManufacturer;
	uint32_t componentFlags;
	uint32_t componentFlagsMask;
	char *componentName;
	
public:
	GrainQuickTimeAtom_hdlr(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize);
	virtual ~GrainQuickTimeAtom_hdlr();

	virtual void printSpecific();

	virtual void writeLog(const char *name = NULL, int16_t indent = 0, FILE *stream = stdout);
};



// Video Media Information Header Atoms
class GrainQuickTimeAtom_vmhd : public GrainQuickTimeFullAtom
{
public:
	uint16_t graphicsMode;
	uint16_t opColor[3];

public:
	GrainQuickTimeAtom_vmhd(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize);
	virtual ~GrainQuickTimeAtom_vmhd();
	
	virtual void writeLog(const char *name = NULL, int16_t indent = 0, FILE *stream = stdout);
};



// Data Reference Atoms
class GrainQuickTimeAtom_dref : public GrainQuickTimeFullAtom
{
public:
	uint32_t numberOfEntries;
	GrainQuickTimeDataReferenceItem *items;
	
public:
	GrainQuickTimeAtom_dref(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize);
	virtual ~GrainQuickTimeAtom_dref();
	
	virtual void writeLog(const char *name = NULL, int16_t indent = 0, FILE *stream = stdout);
};



// Sample Description Atoms
class GrainQuickTimeAtom_stsd : public GrainQuickTimeFullAtom
{
public:
	uint32_t componentSubType;

	uint32_t numberOfEntries;
	uint32_t descriptionEntrySize;	// Size of one entry of the description
	void *descriptionData;			// Accessed through methods getVideoSampleDescriptionPtr...,
	
public:
	GrainQuickTimeAtom_stsd(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize);
	virtual ~GrainQuickTimeAtom_stsd();

	
	GrainQuickTimeGeneralSampleDescription *getGeneralSampleDescriptionPtr(uint32_t index);
	GrainQuickTimeVideoSampleDescription *getVideoSampleDescriptionPtr(uint32_t index);
	GrainQuickTimeSoundSampleDescription *getSoundSampleDescriptionPtr(uint32_t index);
	GrainQuickTimeTimecodeSampleDescription *getTimecodeSampleDescriptionPtr(uint32_t index);

	
	virtual void writeLog(const char *name = NULL, int16_t indent = 0, FILE *stream = stdout);
};



// Time-to-Sample Atoms
class GrainQuickTimeAtom_stts : public GrainQuickTimeFullAtom
{
public:
	uint32_t numberOfEntries;
	GrainQuickTimeTimeToSampleItem *items;

	// Not a atom variables
	uint32_t sampleDuration;		// When greater than 0, then all samples have the same duration
	uint32_t totalSampleCount;		// Count the total number of samples

public:
	GrainQuickTimeAtom_stts(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize);
	virtual ~GrainQuickTimeAtom_stts();

	virtual void writeLog(const char *name = NULL, int16_t indent = 0, FILE *stream = stdout);
};



// Sample-to-Chunk Atoms
class GrainQuickTimeAtom_stsc : public GrainQuickTimeFullAtom
{
public:
	uint32_t numberOfEntries;
	GrainQuickTimeSamplesToChunkItem *items;

public:
	GrainQuickTimeAtom_stsc(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize);
	virtual ~GrainQuickTimeAtom_stsc();

	virtual void writeLog(const char *name = NULL, int16_t indent = 0, FILE *stream = stdout);
};



// Sample Size Atoms
class GrainQuickTimeAtom_stsz : public GrainQuickTimeFullAtom
{
public:
	uint32_t sampleSize;
	uint32_t numberOfEntries;
	uint32_t *sampleSizeTable;

	// Not a atom variables
	uint64_t totalSampleSize;

public:
	GrainQuickTimeAtom_stsz(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize);
	virtual ~GrainQuickTimeAtom_stsz();
	
	virtual void writeLog(const char *name = NULL, int16_t indent = 0, FILE *stream = stdout);
};



// Chunk Offset Atoms - 32 bit
class GrainQuickTimeAtom_stco : public GrainQuickTimeFullAtom
{
public:
	uint32_t numberOfEntries;
	uint64_t *chunkOffsetTable;
	
public:
	GrainQuickTimeAtom_stco(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize);
	virtual ~GrainQuickTimeAtom_stco();
	
	virtual void writeLog(const char *name = NULL, int16_t indent = 0, FILE *stream = stdout);
};



// Chunk Offset Atoms - 64 bit
class GrainQuickTimeAtom_co64 : public GrainQuickTimeFullAtom
{
public:
	uint32_t numberOfEntries;
	uint64_t *chunkOffsetTable;
	
public:
	GrainQuickTimeAtom_co64(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize);
	virtual ~GrainQuickTimeAtom_co64();
	
	virtual void writeLog(const char *name = NULL, int16_t indent = 0, FILE *stream = stdout);
};



// Sound Media Information Header Atoms
class GrainQuickTimeAtom_smhd : public GrainQuickTimeFullAtom
{
public:
	real32_t balance;
	
public:
	GrainQuickTimeAtom_smhd(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize);
	virtual ~GrainQuickTimeAtom_smhd();
	
	virtual void writeLog(const char *name = NULL, int16_t indent = 0, FILE *stream = stdout);
};



// Base Media Info Atoms
class GrainQuickTimeAtom_gmin : public GrainQuickTimeFullAtom
{
public:
	uint16_t graphicsMode;
	uint16_t opColor[3];
	real32_t balance;
	uint16_t reserved;
	
public:
	GrainQuickTimeAtom_gmin(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize);
	virtual ~GrainQuickTimeAtom_gmin();
	
	virtual void writeLog(const char *name = NULL, int16_t indent = 0, FILE *stream = stdout);
};



// User Data Atoms
class GrainQuickTimeAtom_udta : public GrainQuickTimeAtom
{
public:
	GrainChain userDataList;
	
public:
	GrainQuickTimeAtom_udta(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize);
	virtual ~GrainQuickTimeAtom_udta();
	
	virtual void writeLog(const char *name = NULL, int16_t indent = 0, FILE *stream = stdout);
};



// Track Load Settings Atoms
class GrainQuickTimeAtom_load : public GrainQuickTimeAtom
{
public:
	uint32_t preloadStartTime;
	uint32_t preloadDuration;
	uint32_t preloadFlags;
	uint32_t defaultHints;
	
public:
	GrainQuickTimeAtom_load(GrainQuickTimeAtom *parentAtom, uint64_t atomFilePos, uint64_t atomSize);
	virtual ~GrainQuickTimeAtom_load();
	
	virtual void writeLog(const char *name = NULL, int16_t indent = 0, FILE *stream = stdout);
};




/*
 *	GrainQuickTimeTrack
 *
 ********************************************************************************/
#pragma mark -
#pragma mark GrainQuickTimeTrack



class GrainQuickTimeTrack : public GrainChainElement
{
	friend class GrainQuickTimeReader;
	friend class GrainMovieAssetScanner;
	
public:
	enum class TrackType : int16_t {
		Undefined = 0,
		Video = 1,
		Audio = 2,
		Timecode = 3
	};

private:
	GrainQuickTimeReader *reader;
	TrackType trackType;

	uint32_t creationTime;
	uint32_t modificationTime;
	uint32_t trackID;
	uint32_t duration;
	uint16_t layer;
	uint16_t alternateGroup;
	int16_t volume;
	int32_t trackWidth;
	int32_t trackHeight;

	uint8_t mediaVersion;
	uint8_t mediaFlags[3];
	uint32_t mediaCreationTime;
	uint32_t mediaModificationTime;
	uint32_t mediaTimeScale;
	uint32_t mediaDuration;
	uint16_t mediaLanguage;
	uint16_t mediaQuality;
	uint32_t mediaFrameRate;
	int32_t mediaCodec;				// One of Grain::VIDEO_CODEC_... or Grain::AUDIO_CODEC_
	fourcc_t mediaCodecFourcc;

	fourcc_t componentType;
	fourcc_t componentSubType;
	char *componentName;

	int16_t audioChannelCount;
	int16_t audioSampleBitDepth;
	
	uint32_t totalSampleCount;
	uint64_t totalSampleSize;
	uint32_t sampleSize;			// If this is not 0, then all samples have the same size
	uint32_t sampleDuration;		// If this is not 0, then all samples have the same duration

	uint32_t chunkCount;
	GrainQuickTimeChunkInfo *chunkInfoTable;
	GrainQuickTimeSampleInfo *sampleInfoTable;
	uint32_t maxSampleSize;			// Size of the largest sample
	bool chunksAreContiguous;

	
	GrainQuickTimeAtom_stsd *sampleDescriptionAtom;
	GrainQuickTimeAtom_stsc *sampleToChunkAtom;
	GrainQuickTimeAtom_stts *timeToSampleAtom;
	GrainQuickTimeAtom_stsz *sampleSizeAtom;
	GrainQuickTimeAtom_stco *chunkOffsetAtom;
	GrainQuickTimeAtom_co64 *chunkOffset64Atom;

	
	// For video tracks

	VTDecompressionSessionRef videoDecompressionSession;
	CMVideoFormatDescriptionRef videoFormatDescription;

	// For timecode tracks
	
	bool timecodeDropFrame;
	bool timecode24HourMax;
	bool timecodeNegaticeTimesOK;
	bool timecodeCounter;
	uint32_t timecodeNumberOfFrames;	
	
	
public:
	GrainQuickTimeTrack(GrainQuickTimeReader *reader);
	~GrainQuickTimeTrack();

	const char *getTrackTypeStr();
	
	bool isVideoTrack();
	bool isAudioTrack();
	bool isTimecodeTrack();
	
	bool isTimecodeDropFrame();
	bool isTimecode24HourMax();
	bool isTimecodeNegaticeTimesOK();
	bool isTimecodeCounter();
	uint32_t getTimecodeNumberOfFrames();

	uint32_t getMediaTimeScale();
	uint32_t getMediaDuration();

	int32_t getVideoFrameWidth();
	int32_t getVideoFrameHeight();
	void getVideoFrameDimension(int32_t *width, int32_t *height);
	
	uint32_t getTotalSampleCount();
	uint32_t getSampleDuration();
	uint32_t getMaxSampleSize();
	uint8_t *allocSampleBuffer();

	void setComponentName(const char *name);
	
	
	uint64_t getSampleOffset(uint32_t sampleIndex);

	grain_err_t setUpVideoDecompressionSession();
	grain_err_t readTimecodeForEdit(uint32_t editIndex, int32_t *timecode);
	grain_err_t readVideoSampleAtFrameIndex(uint32_t frameIndex, uint8_t *data, uint32_t *size);
	grain_err_t decodeVideoFrame(CFAllocatorRef allocator, uint32_t frameIndex, uint8_t *data, uint32_t size, GrainFlexMem *frameMem);

	
	
	GrainQuickTimeTrack *getPrev();
	GrainQuickTimeTrack *getNext();
	
	grain_err_t _buildTables();
	
	void writeLog(const char *name = NULL, int16_t indent = 0, FILE *stream = stdout);
};



class GrainQuickTimeReader : public GrainMovieDecoder {

	friend class GrainQuickTimeTrack;

private:
	uint64_t moovAtomEndPos;	// Where the file ends as soon as the 'moov' atom is present

	bool scanDone;
	bool tracksBuildDone;
	bool continueScanning;
	bool regularMoovEndFound;

	GrainQuickTimeAtom *rootAtom;
	int32_t atomCount;

	uint64_t mdatTotalSize;

	int32_t videoTrackCount;
	int32_t audioTrackCount;
	int16_t audioChannelCount;
	int32_t timecodeTrackCount;

	GrainChain trackChain;
	GrainQuickTimeTrack *videoTrack;	// For fast access to video data
	GrainQuickTimeTrack *audioTrack1;	// For fast access to audio data of track 1
	GrainQuickTimeTrack *audioTrack2;	// For fast access to audio data of track 2
	
	grain_err_t errCode;	// TODO: ....


public:
	GrainQuickTimeReader(GrainMovieFile *movieFile);
	~GrainQuickTimeReader();
	
	virtual const char *getClassName() { return "GrainQuickTimeReader"; }
	virtual int32_t getClassID() { return (int32_t)GrainClassID::GrainMovieFile; }
	void writeLog(const char *name = NULL, int16_t indent = 0, FILE *stream = stdout);

	
	
	void freeAtomData();
	
	grain_err_t scan();
	static grain_err_t scanRange(GrainQuickTimeReader *reader, GrainQuickTimeAtom *rootAtom, uint64_t fileStartPos, uint64_t fileEndPos);
	bool isScanning();
	void stopScanning();
	
	void deepPrint();
	
	grain_err_t buildTracks();
	int32_t getTrackCount();
	GrainQuickTimeTrack *getFirstTrack();
	GrainQuickTimeTrack *getTrack(int32_t trackIndex);
	GrainQuickTimeTrack *getFirstVideoTrack();
	GrainQuickTimeTrack *getTimecodeTrack();

	
	virtual int32_t getVideoTrackCount();
	virtual int32_t getAudioTrackCount();
	virtual int32_t getTimecodeTrackCount();

	virtual uint32_t getVideoTimeScale();
	virtual uint32_t getVideoFrameDuration();
	virtual int32_t getVideoFrameCount();

	virtual int32_t getVideoFrameWidth();
	virtual int32_t getVideoFrameHeight();
	
	virtual int16_t getAudioChannelCount();
	virtual int16_t getAudioBitDepth();
	virtual int32_t getAudioSampleRate();

	
	uint64_t getFileSize();
	uint64_t getFilePos();
	void setFilePos(uint64_t pos);

	void setErrCode(grain_err_t errCode);
	void clearErrCode();

	void readVersionAndFlags(uint8_t *version, uint8_t *flags);

	grain_err_t readAtom(GrainQuickTimeReader *reader, GrainQuickTimeAtom *rootAtom, uint64_t fileStartPos, uint64_t fileEndPos);
	
	
	virtual grain_err_t readVideoFrame(uint32_t frameIndex, GrainFlexMem *frameMem, GrainFlexMem *bufferMem);
};


#endif
