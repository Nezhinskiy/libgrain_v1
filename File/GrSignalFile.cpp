//
//  GrSignalFile.cpp
//  GrLib
//
//  Created by Roald Christesen on 25.02.16.
//

#include "GrSignalFile.h"
#include "GrApp.h"
#include "GrFile.h"
#include "GrSignal.h"



GrSignalFile::GrSignalFile(const GrString &filePath) : GrFile(filePath) {
}



GrSignalFile::~GrSignalFile() noexcept {}



void GrSignalFile::start(i32_t flags) {

    gr_err_t result = Gr::SUCCESS;

    CFStringRef filePath = nullptr;
    CFURLRef fileURL = nullptr;

    try {
        
        GrFile::start(flags);
        
        if (mReadFlag == true) {

            if (mExtAudioFileRef == nullptr) {
            
                gr_err_t errCode = Gr::ERR_NONE;

                filePath = CFStringCreateWithCString(kCFAllocatorDefault, mFilePath.utf8(), kCFStringEncodingUTF8);
                Gr::exc(!filePath, Gr::ERR_SPECIFIC);

                fileURL = CFURLCreateWithFileSystemPath(kCFAllocatorDefault, filePath, kCFURLPOSIXPathStyle, false);
                    
                // CFStringRef cs = CFURLGetString(fileURL);
                    
                OSStatus err = ExtAudioFileOpenURL(fileURL, &mExtAudioFileRef);
                Gr::exc(err, Gr::ERR_FILE_CANT_OPEN);
                Gr::exc(!mExtAudioFileRef, Gr::ERR_FILE_CANT_OPEN);

                mReadFlag = true;
            }
        }
    }
    catch (gr_err_t excValue) {
        result = excValue;
    }
    catch (...) {
        result = Gr::ERR_UNKNOWN;
    }


    if (filePath != nullptr) {
        CFRelease(filePath);
    }
    
    if (fileURL != nullptr) {
        CFRelease(fileURL);
    }
    

    Gr::exc(result != Gr::SUCCESS, result);
}



void GrSignalFile::setSignalToWrite(const GrSignal *signal) {

    if (signal) {
        setWriteSettings(signal->fileWriteSettings());
    }
	else {
        GrSignalFileWriteSettings writeSettings;
		writeSettings.mFileType = GrSignalFileType::AIFF;
		writeSettings.mBitsPerSample = 24;
		writeSettings.mFloatingPoint = false;
		setWriteSettings(writeSettings);
	}
}



void GrSignalFile::setWriteSettings(GrSignalFileWriteSettings writeSettings) {

	if (!mExtAudioFileRef) {
	
		mSignalFileWriteSettings = writeSettings;
		mExtAudioFileRef = nullptr;
		
		mWriteFlag = true;
	}
}



gr_err_t GrSignalFile::close() {

    if (mExtAudioFileRef)
		ExtAudioFileDispose(mExtAudioFileRef);
    
    return GrFile::close();
}



GrString GrSignalFile::fileTypeName() const noexcept {
	
	switch (mSignalFileType) {
		case GrSignalFileType::AIFF: return "AIFF";
		case GrSignalFileType::AIFC: return "AIFC";
		case GrSignalFileType::WAVE: return "WAVE";
		case GrSignalFileType::MP3: return "MP3";
		case GrSignalFileType::AAC: return "AAC";
		default: return "Unknown";
	}
}



r32_t GrSignalFile::signalDuration() const noexcept {

	if (mSignalSampleRate > 0.0 && mSignalSampleCount > 0)
		return (r32_t)((r64_t)mSignalSampleCount / mSignalSampleRate);

	return -1;
}



GrString GrSignalFile::signalInfoString() const noexcept {

    GrString result;

    result.appendFormatted(256,
                           "%s, %d channels at %.2f Hz, %d bits, %d samples, %.2f seconds",
                           fileTypeName().utf8(),
                           signalChannelCount(),
                           signalSampleRate(),
                           signalBitDepth(),
                           signalSampleCount(),
                           signalDuration());
    return result;
}



gr_err_t GrSignalFile::scan() {
	
    if (mScanDone)
        return mScanErrCode;

    checkBeforeReading();
    Gr::exc(!mExtAudioFileRef, Gr::ERR_FILE_NO_HANDLE);
		

	mSignalFileType = GrSignalFileType::Unknown;
/* TODO:!!!!!
	if (hasAIFFSignature())
 mFileType = GrSignalFileType::AIFF;
	else if (hasAIFCSignature())
 mFileType = GrSignalFileType::AIFC;
	else if (hasWAVESignature())
 mFileType = GrSignalFileType::WAVE;
*/

	mSignalFileFormatId = 0;
	mSignalSampleRate = 0.0;
	mSignalFlags = 0x0;
	mSignalSampleCount = 0;
	mSignalChannelCount = 0;
	
	mSignalBytesPerPacket = 0;
	mSignalFramesPerPacket = 0;
	mSignalBytesPerFrame = 0;
	mSignalBitsPerChannel = 0;
	
	mScanErrCode = Gr::ERR_NONE;


	// Local variables
	
	OSStatus err = noErr;
	AudioStreamBasicDescription fileASBD;
	UInt32 propertySize = 0;
	SInt64 fileLengthInFrames = 0;
	
	try {

		// Get the input format

		propertySize = sizeof(fileASBD);
		err = ExtAudioFileGetProperty(mExtAudioFileRef, kExtAudioFileProperty_FileDataFormat, &propertySize, &fileASBD);
        Gr::exc(err, Gr::ERR_SIGNAL_UNKNOWN_FILE_FORMAT);

		
		mSignalFileFormatId = fileASBD.mFormatID;
		
        // printf("mFormatID = %dn", mFormatID);
		if (mSignalFileFormatId == '.mp3')
            mSignalFileType = GrSignalFileType::MP3;
		else if (mSignalFileFormatId == 'aac ')
            mSignalFileType = GrSignalFileType::AAC;


		mSignalSampleRate = fileASBD.mSampleRate;
		
		if (fileASBD.mFormatFlags & kAudioFormatFlagIsFloat)
			mSignalFlags |= FLAG_FLOAT;
		if (fileASBD.mFormatFlags & kAudioFormatFlagIsBigEndian)
			mSignalFlags |= FLAG_BIG_ENDIAN;
		if (fileASBD.mFormatFlags & kAudioFormatFlagIsSignedInteger)
			mSignalFlags |= FLAG_SIGNED_INT;
		if (fileASBD.mFormatFlags & kAudioFormatFlagIsPacked)
			mSignalFlags |= FLAG_PACKED;
		if (fileASBD.mFormatFlags & kAudioFormatFlagIsAlignedHigh)
			mSignalFlags |= FLAG_HIGH_ALIGNED;
		if (fileASBD.mFormatFlags & kAudioFormatFlagIsNonInterleaved)
			mSignalFlags |= FLAG_NON_INTERLEAVED;
		if (fileASBD.mFormatFlags & kAudioFormatFlagIsNonMixable)
			mSignalFlags |= FLAG_NON_MIXABLE;


		mSignalBytesPerPacket = fileASBD.mBytesPerPacket;
		mSignalFramesPerPacket = fileASBD.mFramesPerPacket;
		mSignalBytesPerFrame = fileASBD.mBytesPerFrame;
		mSignalChannelCount = fileASBD.mChannelsPerFrame;
		mSignalBitsPerChannel = fileASBD.mBitsPerChannel;


		// Get the total frame count = samples per channel
		
		propertySize = sizeof(fileLengthInFrames);
		err = ExtAudioFileGetProperty(mExtAudioFileRef, kExtAudioFileProperty_FileLengthFrames, &propertySize, &fileLengthInFrames);
        Gr::exc(err, Gr::ERR_SIGNAL_UNKNOWN_FILE_FORMAT);
		
        Gr::exc(fileLengthInFrames > INT32_MAX, Gr::ERR_UNSUPPORTED_SIZE);
		
		mSignalSampleCount = (i32_t)fileLengthInFrames;
	}
	catch (gr_err_t excValue) {
		mScanErrCode = excValue;
	}
	catch (...) {
		mScanErrCode = Gr::ERR_UNKNOWN;
	}
	

	mScanDone = true;

	return mScanErrCode;
}



void GrSignalFile::read(GrSignal *signal) {
	
	if (signal) {
		read(signal, 0, mSignalSampleCount);
	}
}



void GrSignalFile::read(GrSignal *signal, i32_t offset, i32_t length) {

    if (!mScanDone)
        scan();

    checkBeforeReading();
    Gr::exc(!mExtAudioFileRef, Gr::ERR_FILE_NO_HANDLE);

    Gr::exc(!signal || offset < 0 || length < 1, Gr::ERR_BAD_ARGS);
    Gr::exc(mScanErrCode != Gr::ERR_NONE, ERR_SCAN_FAILED);
    Gr::exc(mSignalSampleRate <= 0.0 || mSignalChannelCount <= 0, ERR_UNKNOWN_FORMAT);
    Gr::exc(mSignalSampleCount <= 0.0, ERR_NO_SAMPLE_DATA);
    Gr::exc(mSignalChannelCount > GrSignal::MAX_CHANNEL_COUNT, ERR_TO_MANY_CHANNELS);
    Gr::exc(offset >= mSignalSampleCount,Gr::ERR_BAD_ARGS);

	if (offset + length > mSignalSampleCount)
		length = mSignalSampleCount - offset;
	
    Gr::exc(length < 0, Gr::ERR_BAD_ARGS);

	
	GrDataType dataType = signal->dataType();

	if (signal->setUp(mSignalChannelCount, (i32_t)mSignalSampleRate, dataType, length))
        Gr::exc(ERR_BUFFER_SETUP_FAILED);

	
	gr_err_t errCode = Gr::ERR_NONE;
	OSStatus err = noErr;
	
	AudioStreamBasicDescription fileASBD;
	AudioStreamBasicDescription clientASBD;
	
	UInt32 propertySize;

	try {

		// Get the input format
		
		propertySize = sizeof(fileASBD);
		err = ExtAudioFileGetProperty(mExtAudioFileRef, kExtAudioFileProperty_FileDataFormat, &propertySize, &fileASBD);
        Gr::exc(err, Gr::ERR_FILE_READ_ERROR);
		
//		GrLogFourCC(stdout, 0, "READ FORMAT", (fourcc_t)fileASBD.mFormatID);		// TODO: ....
//		GrSignal::logAudioStreamBasicDescription(&fileASBD);	// TODO: ...
		
		
		// Set the client format
		
		i32_t nChannels = (i32_t)fileASBD.mChannelsPerFrame;
		i32_t bytesPerSample = (i32_t)Gr::dataTypeSize(dataType);
		
		clientASBD = fileASBD;
		clientASBD.mSampleRate = fileASBD.mSampleRate;
		clientASBD.mFormatID = kAudioFormatLinearPCM;
		clientASBD.mFormatFlags = kAudioFormatFlagIsPacked;
		clientASBD.mBitsPerChannel = (UInt32)(bytesPerSample * 8);
		clientASBD.mChannelsPerFrame = fileASBD.mChannelsPerFrame;
		clientASBD.mFramesPerPacket = 1;
		clientASBD.mBytesPerPacket = clientASBD.mBytesPerFrame = (UInt32)(nChannels * bytesPerSample);
		
		/* For interleaved sample data this would be necessary
		 clientASBD.mBytesPerPacket = clientASBD.mBytesPerFrame = (UInt32)bytesPerSample;
		 clientASBD.mFormatFlags |= kAudioFormatFlagIsNonInterleaved;
		 */
		if (dataType == GrDataType::Real32)
			clientASBD.mFormatFlags |= kAudioFormatFlagIsFloat;
		else
			clientASBD.mFormatFlags |= kAudioFormatFlagIsSignedInteger;
		

//		GrSignal::logAudioStreamBasicDescription(&clientASBD);	// TODO: ...
		
		
		propertySize = sizeof(clientASBD);
		err = ExtAudioFileSetProperty(mExtAudioFileRef, kExtAudioFileProperty_ClientDataFormat, propertySize, &clientASBD);
        Gr::exc(err, Gr::ERR_SPECIFIC + 1);


		// Read all the data into memory
		
		AudioBufferList bufList;
		bufList.mNumberBuffers = 1;
		bufList.mBuffers[0].mNumberChannels = clientASBD.mChannelsPerFrame;
		bufList.mBuffers[0].mData = signal->dataPtr();
		bufList.mBuffers[0].mDataByteSize = (UInt32)(length * clientASBD.mBytesPerFrame);

//		GrSignal::logAudioBufferList(&bufList);	// TODO: ...

		UInt32 loadedPackets = (UInt32)length;

		ExtAudioFileSeek(mExtAudioFileRef, offset);
		err = ExtAudioFileRead(mExtAudioFileRef, &loadedPackets, &bufList);
        Gr::exc(err, Gr::ERR_FILE_READ_ERROR);
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}
	catch (...) {
		errCode = Gr::ERR_UNKNOWN;
	}
	
    Gr::exc(errCode, errCode);
}



void GrSignalFile::write(const GrSignal *signal) {
	
	if (signal) {
		write(signal, 0, signal->length());
	}
}



void GrSignalFile::write(const GrSignal *signal, i32_t offset, i32_t length) {
	
    Gr::exc(!mWriteFlag, Gr::ERR_FILE_CANT_WRITE);
    Gr::exc(!signal || offset < 0 || length < 1, Gr::ERR_BAD_ARGS);
    Gr::exc(offset >= signal->length(), Gr::ERR_BAD_ARGS);

	if (offset + length > signal->length())
		length = signal->length() - offset;

    Gr::exc(length < 0, Gr::ERR_BAD_ARGS);


	gr_err_t errCode = Gr::ERR_NONE;
	OSStatus err = noErr;

	
	CFStringRef filePath = nullptr;
	CFURLRef fileURL = nullptr;


	try {
	
		if (!mExtAudioFileRef) {
			
			mSignalSampleRate = signal->sampleRate();
			mSignalChannelCount = signal->channelCount();
			mWriteDataType = signal->dataType();

			filePath = CFStringCreateWithCString(kCFAllocatorDefault, mFilePath.utf8(), kCFStringEncodingUTF8);
            Gr::exc(!filePath, Gr::ERR_SPECIFIC);
			
			fileURL = CFURLCreateWithFileSystemPath(kCFAllocatorDefault, filePath, kCFURLPOSIXPathStyle, false);
	
			AudioStreamBasicDescription clientASBD;
			clientASBD.mSampleRate = mSignalSampleRate;
			clientASBD.mFormatID = kAudioFormatLinearPCM;
			clientASBD.mFormatFlags = kAudioFormatFlagIsPacked;

			if (GrApp::isBigEndian())
				clientASBD.mFormatFlags |= kAudioFormatFlagIsBigEndian;

			if (signal->dataTypeIsInteger())
				clientASBD.mFormatFlags |= kAudioFormatFlagIsSignedInteger;
			else
				clientASBD.mFormatFlags |= kAudioFormatFlagIsFloat;
				
			// kAudioFormatFlagIsNonInterleaved	is not set, because audio buffers always are interleaved
				
			clientASBD.mBytesPerPacket = signal->bytesPerSample() * mSignalChannelCount;
			clientASBD.mFramesPerPacket = 1;
			clientASBD.mBytesPerFrame = signal->bytesPerSample() * mSignalChannelCount;
			clientASBD.mChannelsPerFrame = mSignalChannelCount;
			clientASBD.mBitsPerChannel = signal->bitsPerSample();
			clientASBD.mReserved = 0;

			i32_t fileBytesPerSample = 0;
			switch (mSignalFileWriteSettings.mBitsPerSample) {
				case 8:	 fileBytesPerSample = 1; break;
				case 16: fileBytesPerSample = 2; break;
				case 24: fileBytesPerSample = 3; break;
				case 32: fileBytesPerSample = 4; break;
				default:
                    Gr::exc(Gr::ERR_BAD_ARGS);
			}


			AudioStreamBasicDescription fileASBD = { 0 };
            AudioFileTypeID fileType = 0;   // Undefined
			
			if (mSignalFileWriteSettings.mFileType == GrSignalFileType::AAC) {
				
				fileType = kAudioFileM4AType;
					
                // Here we specify the M4A format
				fileASBD.mSampleRate = mSignalSampleRate;
				fileASBD.mFormatID = kAudioFormatMPEG4AAC;
				fileASBD.mFormatFlags = kMPEG4Object_AAC_Main;
				fileASBD.mChannelsPerFrame = mSignalChannelCount;
				fileASBD.mBytesPerPacket = 0;
				fileASBD.mBytesPerFrame = 0;
				fileASBD.mFramesPerPacket = 1024;
				fileASBD.mBitsPerChannel = 0;
				fileASBD.mReserved = 0;
			}
			else if (mSignalFileWriteSettings.mFileType == GrSignalFileType::AIFF ||
                     mSignalFileWriteSettings.mFileType == GrSignalFileType::AIFC) {

				fileType = mSignalFileWriteSettings.mFloatingPoint ? kAudioFileAIFCType : kAudioFileAIFFType;
				FillOutASBDForLPCM(fileASBD, mSignalSampleRate, mSignalChannelCount,
                                   mSignalFileWriteSettings.mBitsPerSample, mSignalFileWriteSettings.mBitsPerSample,
                                   mSignalFileWriteSettings.mFloatingPoint, true);
			}
			else if (mSignalFileWriteSettings.mFileType == GrSignalFileType::WAVE) {
				
				fileType = kAudioFileWAVEType;
				FillOutASBDForLPCM(fileASBD, mSignalSampleRate, mSignalChannelCount,
                                   mSignalFileWriteSettings.mBitsPerSample, mSignalFileWriteSettings.mBitsPerSample,
                                   mSignalFileWriteSettings.mFloatingPoint, false);
			}
            else if (mSignalFileWriteSettings.mFileType == GrSignalFileType::MP3) {

                // As in july 2023, apple frameworks can not save audio in mp3 format
                Gr::exc(ERR_UNSUPPORTED_FORMAT_MP3);
            }

            			
			err = ExtAudioFileCreateWithURL(fileURL,					// inURL
											fileType,					// inFileType
											&fileASBD,					// inStreamDesc
											nullptr,					// inChannelLayout
											kAudioFileFlags_EraseFile,	// inFlags
											&mExtAudioFileRef);		    // outExtAudioFile

            Gr::exc(err != noErr, Gr::ERR_FILE_CANT_CREATE);

			err = ExtAudioFileSetProperty(mExtAudioFileRef, kExtAudioFileProperty_ClientDataFormat, sizeof(clientASBD), &clientASBD);
            Gr::exc(err != noErr, Gr::ERR_FILE_CANT_WRITE);

			mWriteDataType = signal->dataType();

            logAudioStreamBasicDescription(&clientASBD, "client_asbd");
            logAudioStreamBasicDescription(&fileASBD, "file_asbd");
        }

        Gr::exc(signal->channelCount() != mSignalChannelCount, ERR_WRONG_CHANNEL_COUNT);
        Gr::exc(signal->dataType() != mWriteDataType, ERR_WRONG_DATA_TYPE);

		AudioBufferList bufList;
		bufList.mNumberBuffers = 1;
		bufList.mBuffers[0].mNumberChannels = (UInt32)mSignalChannelCount;
		bufList.mBuffers[0].mDataByteSize = (UInt32)signal->bytesPerSample() * signal->channelCount() * length;
		bufList.mBuffers[0].mData = signal->dataPtr(0, offset);

        logAudioBufferList(&bufList);
		err = ExtAudioFileWrite(mExtAudioFileRef, length, &bufList);
        Gr::exc(err != noErr, Gr::ERR_FILE_CANT_WRITE);

	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}
	catch (...) {
		// printf("unknown error!");
		errCode = Gr::ERR_UNKNOWN;
	}

	if (filePath)
		CFRelease(filePath);

	if (fileURL)
		CFRelease(fileURL);

	if (errCode)
        Gr::excOnError(errCode);
}



void GrSignalFile::logAudioStreamBasicDescription(AudioStreamBasicDescription *asbd, const char *name, i16_t indent, FILE *stream) noexcept {

    std::cout << "AudioStreamBasicDescription " << name << std::endl;

	if (!asbd) {
        std::cout << "  NULL\n";
	}
	else {
        std::cout << "  sample rate: " << asbd->mSampleRate << std::endl;
        std::cout << "  format id: " << asbd->mFormatID << std::endl;
        std::cout << "  format flags: " << asbd->mFormatFlags << std::endl;
		
        if (asbd->mFormatFlags & kAudioFormatFlagIsFloat) {
            std::cout << "    float\n";
        }
        if (asbd->mFormatFlags & kAudioFormatFlagIsBigEndian) {
            std::cout << "    big endian\n";
        }
        if (asbd->mFormatFlags & kAudioFormatFlagIsSignedInteger) {
            std::cout << "    signed integer\n";
        }
		if (asbd->mFormatFlags & kAudioFormatFlagIsPacked) {
            std::cout << "    is packed\n";
        }
		if (asbd->mFormatFlags & kAudioFormatFlagIsAlignedHigh) {
            std::cout << "    aligned high\n";
        }
		if (asbd->mFormatFlags & kAudioFormatFlagIsNonInterleaved) {
            std::cout << "    non interleaved\n";
        }
		if (asbd->mFormatFlags & kAudioFormatFlagIsNonMixable) {
            std::cout << "    non mixable\n";
        }
        
        std::cout << "  bytes per packet: " << asbd->mBytesPerPacket << std::endl;

        std::cout << "  frames per packet: " << asbd->mFramesPerPacket << std::endl;
        std::cout << "  bytes per frame: " << asbd->mBytesPerFrame << std::endl;
		std::cout << "  channels per frame: " << asbd->mChannelsPerFrame << std::endl;
		std::cout << "  bits per channel: " << asbd->mBitsPerChannel << std::endl;
		std::cout << "  reserved: " << asbd->mReserved << std::endl;
	}
}


void GrSignalFile::logAudioBufferList(AudioBufferList *abl, const char *name, i16_t indent, FILE *stream) noexcept {
	
    std::cout << "AudioBufferList:\n";

	if (!abl) {
        std::cout << "  NULL\n";
	}
	else {

        std::cout << "  number buffers: " << abl->mNumberBuffers << std::endl;
		for (u32_t i = 0; i < abl->mNumberBuffers; i++) {

            std::cout << "    buffer index: " << i << std::endl;
            std::cout << "      number of channels: " << abl->mBuffers[i].mNumberChannels << std::endl;
            std::cout << "      data byte size: " << abl->mBuffers[i].mDataByteSize << std::endl;
            std::cout << "      has data: " << (abl->mBuffers[i].mData != nullptr) << std::endl;
		}
	}
}

