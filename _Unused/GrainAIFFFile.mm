//
//  GrainAIFFFile.mm
//  GrainLib
//
//  Created by Roald Christesen on 22.02.16.
//  Copyright 2012 - All rights reserved.
//

#include "GrainAIFFFile.h"
#include "GrainApp.h"
#include "GrainAudioBuffer.h"
#include "GrainLog.h"



GrainAIFFFile::GrainAIFFFile(const char *filePath, bool canOverwrite) : GrainFile(filePath, canOverwrite) {

	ivSampleType = SampleType::Int16;
	ivLittleEndianSampleFlag = false;
	ivCompressionName = nullptr;
}



GrainAIFFFile::~GrainAIFFFile() {

	free(ivCompressionName);
}



void GrainAIFFFile::writeLog(const char *name, int16_t indent, FILE *stream) {
	
	GrainFile::writeLog(name ? name : getClassName(), indent, stream);
	indent++;
	

	GrainLogInt32(stream, indent, "sampleType", (int32_t)ivSampleType);
	GrainLogBool(stream, indent, "littleEndianSampleFlag", ivLittleEndianSampleFlag);
	GrainLogBool(stream, indent, "aifcFlag", ivAIFCFlag);

	GrainLogInt32(stream, indent, "scanErrCode", ivScanErrCode);

	GrainLogInt32(stream, indent, "channelCount", ivChannelCount);
	GrainLogInt32(stream, indent, "frameCount", ivFrameCount);
	GrainLogInt32(stream, indent, "bitDepth", ivBitDepth);
	GrainLogInt32(stream, indent, "bytesPerSample", ivBytesPerSample);
	GrainLogReal64(stream, indent, "sampleRate", ivSampleRate);
	GrainLogFourCC(stream, indent, "compressionType", ivCompressionType);
	GrainLogString(stream, indent, "compressionName", ivCompressionName);
	GrainLogSize(stream, indent, "dataSize", ivDataSize);
	GrainLogInt64(stream, indent, "dataPos", ivDataPos);
}



void GrainAIFFFile::setCompressionName(const char *compressionName) {
	free(ivCompressionName);
	ivCompressionName = ivCompressionName ? strdup(compressionName) : nullptr;
}



grain_err_t GrainAIFFFile::saveAudioBuffer(GrainAudioBuffer *audioBuffer) {
	
	if (!audioBuffer)
		return Grain::ERR_BAD_ARGS;


	grain_err_t errCode = Grain::ERR_NONE;
	

	ivBitDepth = 0;
	ivBytesPerSample = 0;
	ivCompressionType = 'NONE';
	free(ivCompressionName);

	switch (ivSampleType) {
		case SampleType::Int16:
			ivBitDepth = 16;
			ivBytesPerSample = 2;
			if (ivLittleEndianSampleFlag) {
				ivCompressionType = 'sowt';
				ivCompressionName = strdup("PCM, 16 bit, little-endian");
			}
			else
				ivCompressionName = strdup("PCM, 16 bit");
			break;
		
		case SampleType::Int24:
			ivBitDepth = 24;
			ivBytesPerSample = 3;
			if (ivLittleEndianSampleFlag) {
				ivCompressionType = 'sowt';
				ivCompressionName = strdup("PCM, 24 bit, little-endian");
			}
			else
				ivCompressionName = strdup("PCM, 24 bit");
			break;
		
		case SampleType::Int32:
			ivBitDepth = 32;
			ivBytesPerSample = 4;
			if (ivLittleEndianSampleFlag) {
				ivCompressionType = 'sowt';
				ivCompressionName = strdup("PCM, 32 bit, little-endian");
			}
			else
				ivCompressionName = strdup("PCM, 32 bit");
			break;

		case SampleType::Real32:
			ivBitDepth = 32;
			ivBytesPerSample = 4;
			ivCompressionType = 'FL32';
			ivCompressionName = strdup("IEEE 32-bit float");
			break;
			
		case SampleType::Undefined:
			return ERR_AIFF_UNSUPPORTED_SAMPLE_TYPE;
	}


	ivAIFCFlag = ivCompressionType != 'NONE';

	ivChannelCount = audioBuffer->getChannelCount();
	ivFrameCount = (uint32_t)audioBuffer->getSampleCount();
	ivSampleRate = audioBuffer->getSampleRate();
	ivDataSize = (size_t)ivChannelCount * (size_t)ivFrameCount * (ivBytesPerSample);
	
	
	try {
		openForWriting();


		// Form chunk (container)

		uint32_t formSize = 4;	// 4 bytes for the formType, usually 'AIFF'

		writeFourCC('FORM');
		writeUInt32(formSize);
		writeFourCC(ivAIFCFlag ? 'AIFC' : 'AIFF');


		if (ivAIFCFlag) {

			// Format Version chunk
		
			writeFourCC('FVER');
			writeUInt32(4);	// Always 18
			writeUInt32(AIFC_VERSION_1);
			formSize += 12;
		}
			

		// Common chunk

		int32_t compressionNameLength = ivCompressionName ? (int32_t)strlen(ivCompressionName) + 1 : 0;
		uint32_t chunkSize = 18;
		if (ivAIFCFlag) {
			chunkSize += 4 + compressionNameLength;
			if (chunkSize % 2)
				chunkSize++;
		}

		writeFourCC('COMM');
		writeUInt32(chunkSize);
		writeInt16(ivChannelCount);
		writeUInt32(ivFrameCount);
		writeInt16(ivBitDepth);
		writeReal64asReal80(ivSampleRate);
		formSize += 8 + chunkSize;

		if (ivAIFCFlag) {

			writeFourCC(ivCompressionType);
			writePascalStr(ivCompressionName);
			if (compressionNameLength % 2) {
				writeUInt8(0);	// Padding zero
			}
		}

		
		// Sound Data chunk

		writeFourCC('SSND');
		writeUInt32((uint32_t)ivDataSize + 8);
		writeUInt32(0);			// offset
		writeUInt32(0);			// blockSize
		
		formSize += 16;

		if (ivLittleEndianSampleFlag)
			setLittleEndian();

		switch (ivSampleType) {
			case SampleType::Int16:
				for (int32_t sampleIndex = 0; sampleIndex < audioBuffer->getSampleCount(); sampleIndex++) {
					for (int16_t channel = 0; channel < audioBuffer->getChannelCount(); channel++)
						writeInt16(audioBuffer->getSampleAtChannel(channel, sampleIndex) * INT16_MAX);
				}
				break;

			case SampleType::Int24:
				{
					real32_t sc = (real32_t)0x7fffffL + 0.49999;
					for (int32_t sampleIndex = 0; sampleIndex < audioBuffer->getSampleCount(); sampleIndex++) {
						for (int16_t channel = 0; channel < audioBuffer->getChannelCount(); channel++) {
							int32_t v = audioBuffer->getSampleAtChannel(channel, sampleIndex) * sc;
							uint8_t *p = (uint8_t *)&v;
								writeUInt8(p[2]);
								writeUInt8(p[1]);
								writeUInt8(p[0]);
						}
					}
				}
				break;

			case SampleType::Int32:
				for (int32_t sampleIndex = 0; sampleIndex < audioBuffer->getSampleCount(); sampleIndex++) {
					for (int16_t channel = 0; channel < audioBuffer->getChannelCount(); channel++)
						writeInt32(audioBuffer->getSampleAtChannel(channel, sampleIndex) * INT32_MAX);
				}
				break;
				
			case SampleType::Real32:
				for (int32_t sampleIndex = 0; sampleIndex < audioBuffer->getSampleCount(); sampleIndex++) {
					for (int16_t channel = 0; channel < audioBuffer->getChannelCount(); channel++)
						writeReal32(audioBuffer->getSampleAtChannel(channel, sampleIndex));
				}
				break;
				
			default:
				break;
		}

		setBigEndian();
		
		
		formSize += (uint32_t)ivDataSize;
		

		// Finish

		setPos(4);
		writeUInt32(formSize);
		
		close();
	}
	catch (grain_err_t excErrCode) {
	}
	catch (...) {
	}


	return errCode;
}



grain_err_t GrainAIFFFile::scan() {

	grain_err_t errCode = Grain::ERR_NONE;

	GrainAIFFChunk_FORM formChunk;
	GrainAIFFChunk_COMM commChunk;
	GrainAIFFChunk_SSND ssndChunk;

	bool formFound = false;
	bool commFound = false;
	bool ssndFound = false;

	
	// Default values

	ivSampleType = SampleType::Undefined;
	ivLittleEndianSampleFlag = false;
	ivAIFCFlag = false;
	
	ivScanErrCode = Grain::ERR_NONE;

	ivChannelCount = 0;
	ivFrameCount = 0;
	ivBitDepth = 0;
	ivBytesPerSample = 0;
	ivSampleRate = 0.0;
	ivCompressionType = 0;
	free (ivCompressionName);
	ivDataSize = 0;
	ivDataPos = 0;

	
	try {

		bool running = true;

		while (running) {
			
			fourcc_t chunkID = readFourCC();
			uint32_t chunkSize = readUInt32();

			int64_t pos = getPos();
		
			if (chunkID == 'FORM') {
				
				if (pos > 8)
					throw (grain_err_t)ERR_AIFF_FORM_CHUNK_NOT_FOUND;

				formChunk.ivID = chunkID;
				formChunk.ivSize = chunkSize;
				formChunk.ivFormType = readFourCC();
				ivAIFCFlag = formChunk.ivFormType == 'AIFC';
				formFound = true;
			}
			else {
				if (!formFound)
					throw (grain_err_t)ERR_AIFF_FORM_CHUNK_NOT_FOUND;

				if (chunkID == 'COMM') {
					commChunk.ivNumChannels = readInt16();
					commChunk.ivNumSampleFrames = readUInt32();
					commChunk.ivSampleSize = readInt16();
					commChunk.ivSampleRate = readReal80AsReal64();
					
					if (ivAIFCFlag) {
						commChunk.ivCompressionType = readFourCC();
						uint8_t nameLength = readUInt8();
						readStr(nameLength, commChunk.ivCompressionName);
						commChunk.ivCompressionName[nameLength] = 0;
					}
					else {
						commChunk.ivCompressionType = 'NONE';
						commChunk.ivCompressionName[0] = 0;
					}
				
					commFound = true;
				}
				else if (chunkID == 'SSND') {
					ssndChunk.ivOffset = readUInt32();
					ssndChunk.ivBlockSize = readUInt32();
					ivDataPos = getPos();
					ssndFound = true;
				}

				if (pos + chunkSize >= getSize())
					running = false;
				else
					setPos(pos + chunkSize);
			}
		}	// End of while (running)
		
		
		if (!formFound)
			throw (grain_err_t)ERR_AIFF_FORM_CHUNK_NOT_FOUND;

		if (!commFound)
			throw (grain_err_t)ERR_AIFF_COMM_CHUNK_NOT_FOUND;
		
		ivChannelCount = commChunk.ivNumChannels;
		ivFrameCount = commChunk.ivNumSampleFrames;
		ivBitDepth = commChunk.ivSampleSize;
		ivSampleRate = commChunk.ivSampleRate;
		ivCompressionType = commChunk.ivCompressionType;
		setCompressionName(commChunk.ivCompressionName);

		switch (ivCompressionType) {
			case 'NONE':
			case 'sowt':
				if (ivBitDepth == 16) {
					ivSampleType = SampleType::Int16;
					ivBytesPerSample = 2;
				}
				else if (ivBitDepth == 24) {
					ivSampleType = SampleType::Int24;
					ivBytesPerSample = 3;
				}
				else if (ivBitDepth == 32) {
					ivSampleType = SampleType::Int32;
					ivBytesPerSample = 4;
				}
				else
					throw (grain_err_t)ERR_AIFF_UNSUPPORTED_FILE_TYPE;
			    break;
				
			case 'in24':
			case 'IN24':
				if (ivBitDepth != 24)
					throw (grain_err_t)ERR_AIFF_UNSUPPORTED_FILE_TYPE;
				ivSampleType = SampleType::Int24;
				ivBytesPerSample = 3;
				break;

			case 'in32':
			case 'IN32':
				if (ivBitDepth != 32)
					throw (grain_err_t)ERR_AIFF_UNSUPPORTED_FILE_TYPE;
				ivSampleType = SampleType::Int32;
				ivBytesPerSample = 4;
				break;

			case 'FL32':
			case 'fl32':
				if (ivBitDepth != 32)
					throw (grain_err_t)ERR_AIFF_UNSUPPORTED_FILE_TYPE;
				ivSampleType = SampleType::Real32;
				ivBytesPerSample = 4;
				break;
				
			default:
				throw (grain_err_t)ERR_AIFF_UNSUPPORTED_FILE_TYPE;
		}

		ivDataSize = (size_t)ivChannelCount * (size_t)ivFrameCount * (ivBytesPerSample);
	}
	catch (grain_err_t excErrCode) {
		ivScanErrCode = excErrCode;
	}
	catch (...) {
		ivScanErrCode = Grain::ERR_UNKOWN;
	}

	
	writeLog();
	
	return errCode;
}


