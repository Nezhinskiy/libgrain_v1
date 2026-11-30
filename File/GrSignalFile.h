//
//  GrSignalFile.h
//  GrLib
//
//  Created by Roald Christesen on 25.02.16.
//

#ifndef __GrSignalFile_h__
#define __GrSignalFile_h__

#include "Gr.h"
#include "GrFile.h"
#include "GrRefOb.h"
#include "GrString.h"

#import <AudioToolbox/AudioToolbox.h>



class GrSignal;



enum class GrSignalFileType {

	Unknown = -1,
	AIFF,
	AIFC,
	MP3,
	WAVE,
	AAC,	// Apple Advanced Audio Coding
};


typedef struct GrSignalFileWriteSettings {
	
    GrSignalFileType mFileType = GrSignalFileType::AIFF;
	i32_t mBitsPerSample = 24;
	bool mFloatingPoint = false;

} GrSignalFileWriteSettings;



class GrSignalFile : public GrFile {

public:

	enum {
		FLAG_FLOAT = 0x1,
		FLAG_BIG_ENDIAN = 0x2,
		FLAG_SIGNED_INT = 0x4,
		FLAG_PACKED = 0x8,
		FLAG_HIGH_ALIGNED = 0x10,
		FLAG_NON_INTERLEAVED = 0x20,
		FLAG_NON_MIXABLE = 0x40
	};
	
	enum {
		ERR_SCAN_FAILED = Gr::ERR_SPECIFIC,
		ERR_UNKNOWN_FORMAT,
        ERR_UNSUPPORTED_FORMAT_MP3,
		ERR_NO_SAMPLE_DATA,
		ERR_TO_MANY_CHANNELS,
		ERR_BUFFER_SETUP_FAILED,
		ERR_WRONG_CHANNEL_COUNT,
		ERR_WRONG_DATA_TYPE
	};

protected:

    GrSignalFileType mSignalFileType = GrSignalFileType::Unknown;

	fourcc_t mSignalFileFormatId = 0;
	r64_t mSignalSampleRate = 0.0;
	u32_t mSignalFlags = 0x0;
	i32_t mSignalSampleCount = 0;				// Number of samples per channel
	i16_t mSignalChannelCount = 0;			// Number of channels

	u32_t mSignalBytesPerPacket = 0;
	u32_t mSignalFramesPerPacket = 0;
	u32_t mSignalBytesPerFrame = 0;
	u32_t mSignalBitsPerChannel = 0;
	
	bool mScanDone = false;
	gr_err_t mScanErrCode = Gr::ERR_NONE;
    GrDataType mWriteDataType;

    GrSignalFileWriteSettings mSignalFileWriteSettings;
	ExtAudioFileRef mExtAudioFileRef = nullptr;

	
public:
    GrSignalFile(const GrString &filePath);
	~GrSignalFile() noexcept;

	virtual const char *className() const noexcept override { return "GrSignalFile"; }
	

    virtual void start(i32_t flags) override;

    void setSignalToWrite(const GrSignal *signal);
	void setWriteSettings(GrSignalFileWriteSettings writeSettings);

    gr_err_t close() override;


	GrString fileTypeName() const noexcept;
	r32_t signalDuration() const noexcept;

	fourcc_t signalFormatId() const noexcept { return mSignalFileFormatId; }
	r64_t signalSampleRate() const noexcept { return mSignalSampleRate; }
	u32_t signalSampleCount() const noexcept { return mSignalSampleCount; }
	i16_t signalChannelCount() const noexcept { return mSignalChannelCount; }
	u32_t signalBitDepth() const noexcept { return mSignalBitsPerChannel; }
	
	GrString signalInfoString() const noexcept;


	gr_err_t scan();

	void read(GrSignal *signal);
	void read(GrSignal *signal, i32_t offset, i32_t length);

	void write(const GrSignal *signal);
	void write(const GrSignal *signal, i32_t offset, i32_t length);

	static void logAudioStreamBasicDescription(AudioStreamBasicDescription *asbd, const char *name = nullptr, i16_t indent = 0, FILE *stream = stdout) noexcept;
	static void logAudioBufferList(AudioBufferList *abl, const char *name = nullptr, i16_t indent = 0, FILE *stream = stdout) noexcept;
};


#endif  /* __GrSignalFile_h__ */
