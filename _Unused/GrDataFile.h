//
//  GrDataFile.h
//  GrLib
//
//  Created by Roald Christesen on 22.03.13.
//  Copyright (c) 2013 Roald Christesen. All rights reserved.
//

#ifndef __GrDataFile_h__
#define __GrDataFile_h__

#include "Gr.h"
#include "GrFile.h"
#include "GrString.h"
#include "GrCSVString.h"



class GrMD5;
class GrRGB;
class GrFont;


class GrDataFileProperty {

public:
	enum {
		FLAG_REQUIRED = 0x1,

		UNKNOWN_ID = -1
	};
	
	char *ivName = nullptr;
	int16_t ivID = -1;
	uint16_t ivFlags = 0x0;
};


class GrDataFilePropertyTable {

public:
	int32_t ivLength = 0;
	GrDataFileProperty *ivTable = nullptr;
	
	const char *getPropertyName(int16_t propertyID) noexcept {
		
		if (ivTable) {
			if (propertyID >= 0 && propertyID < ivLength)
				return ivTable[propertyID].ivName;
		}
		return "";
	}

	int16_t getPropertyIDFromName(const char *propertyName) noexcept {

		for (int32_t i = 0; i < ivLength; i++) {
			if (strcmp(propertyName, ivTable[i].ivName) == 0)
				return ivTable[i].ivID;
		}

		return GrDataFileProperty::UNKNOWN_ID;
	}

	bool allRequiredFound(int16_t *propertyIDTable, int32_t length) noexcept {

		int32_t requiredN = 0;
		int32_t foundN = 0;
		if (propertyIDTable) {
			for (int32_t i = 0; i < ivLength; i++) {
				printf("i = %d, ivID = %d, %s, %d\n", i, ivTable[i].ivID, ivTable[i].ivName, ivTable[i].ivFlags);
				if (ivTable[i].ivFlags & GrDataFileProperty::FLAG_REQUIRED) {
					requiredN++;
					printf("   yes\n");
					for (int32_t j = 0; j < length; j++) {
						if (propertyIDTable[j] == ivTable[i].ivID) {
							printf("   j = %d\n", j);
							foundN++;
							break;
						}
					}
				}
			}
		}
		printf("foundN = %d, requiredN = %d\n", foundN, requiredN);
		return foundN == requiredN;
	}
};



class GrDataFile : public GrFile {

public:
	enum {
		BUFFER_SIZE	= 100000,
		MAX_PROPERTIES_COUNT = 50
	};
	
private:
	GrString *ivStringBuffer = nullptr;
	GrString *ivKeyString = nullptr;
	GrString *ivValueString = nullptr;
	GrCSVString ivCSVLine;
	int32_t ivCurrentLineNumber = 0;
	bool ivNextThrowsException = false;

	int32_t ivReadValuePos = -1;	// Nothing to read

public:
	GrDataFile(const char *filePath, bool canOverwrite = false) noexcept;
	~GrDataFile() noexcept;


	char *getFilePath() const noexcept { return ivFilePath; }
	GrString *getStringBuffer() const noexcept { return ivStringBuffer; }
	const char *getBufferPtr() const noexcept { return ivStringBuffer ? ivStringBuffer->getUTF8StrPtr() : nullptr; }
	int32_t getCurrentLineNumber() const noexcept { return ivCurrentLineNumber; }
	const char *getCurrentLine() const noexcept { return ivCSVLine.getData(); }

	void openForReading();
	void openForWriting();

	bool getNextThrowsException() const noexcept { return ivNextThrowsException; }
	bool setNextThrowsException(bool value) noexcept {
		bool remembered = ivNextThrowsException;
		ivNextThrowsException = value;
		return remembered;
	}
		
	bool checkFileType(const char *key, const char *type, int32_t &outVersion);

	bool readLine();
	
	bool hasKey() const noexcept { return ivKeyString ? ivKeyString->getLength() > 0 : false;}
	const char *getKeyPtr() noexcept;
	bool isKey(const char *str) noexcept;
	int32_t getKeyID(const GrKeyValue *table, int32_t length) noexcept;

	bool nextBool(bool &outValue) {
		bool result = ivCSVLine.nextBool(outValue);
		if (ivNextThrowsException && !result)
			GR_THROW(Gr::ERR_CSV_CANT_READ);
		return result;
	}

	bool nextInt8(int8_t &outValue) {
		bool result = ivCSVLine.nextInt8(outValue);
		if (ivNextThrowsException && !result)
			GR_THROW(Gr::ERR_CSV_CANT_READ);
		return result;
	}

	bool nextUInt8(uint8_t &outValue) {
		bool result = ivCSVLine.nextUInt8(outValue);
		if (ivNextThrowsException && !result)
			GR_THROW(Gr::ERR_CSV_CANT_READ);
		return result;
	}
	
	bool nextInt16(int16_t &outValue) {
		bool result = ivCSVLine.nextInt16(outValue);
		if (ivNextThrowsException && !result)
			GR_THROW(Gr::ERR_CSV_CANT_READ);
		return result;
	}

	bool nextUInt16(uint16_t &outValue) {
		bool result = ivCSVLine.nextUInt16(outValue);
		if (ivNextThrowsException && !result)
			GR_THROW(Gr::ERR_CSV_CANT_READ);
		return result;
	}

	bool nextInt32(int32_t &outValue) {
		bool result = ivCSVLine.nextInt32(outValue);
		if (ivNextThrowsException && !result)
			GR_THROW(Gr::ERR_CSV_CANT_READ);
		return result;
	}

	bool nextUInt32(uint32_t &outValue) {
		bool result = ivCSVLine.nextUInt32(outValue);
		if (ivNextThrowsException && !result)
			GR_THROW(Gr::ERR_CSV_CANT_READ);
		return result;
	}

	bool nextInt64(int64_t &outValue) {
		bool result = ivCSVLine.nextInt64(outValue);
		if (ivNextThrowsException && !result)
			GR_THROW(Gr::ERR_CSV_CANT_READ);
		return result;
	}

	bool nextReal32(real32_t &outValue) {
		bool result = ivCSVLine.nextReal32(outValue);
		if (ivNextThrowsException && !result)
			GR_THROW(Gr::ERR_CSV_CANT_READ);
		return result;
	}

	bool nextReal64(real64_t &outValue) {
		bool result = ivCSVLine.nextReal64(outValue);
		if (ivNextThrowsException && !result)
			GR_THROW(Gr::ERR_CSV_CANT_READ);
		return result;
	}

	bool nextFix(GrFix &outValue) {
		bool result = ivCSVLine.nextFix(outValue);
		if (ivNextThrowsException && !result)
			GR_THROW(Gr::ERR_CSV_CANT_READ);
		return result;
	}

	bool nextFourCC(fourcc_t &outFourCC) {
		bool result = ivCSVLine.nextUInt32((uint32_t &)outFourCC);
		if (ivNextThrowsException && !result)
			GR_THROW(Gr::ERR_CSV_CANT_READ);
		return result;
	}
		
	bool nextMD5(GrMD5 &outMD5);

	bool nextStr(char **outStr) {
		bool result = ivCSVLine.nextStr(outStr);
		if (ivNextThrowsException && !result)
			GR_THROW(Gr::ERR_CSV_CANT_READ);
		return result;
	}
	
	bool nextFlags(GrFlags &outFlags) {
		bool result = ivCSVLine.nextFlags(outFlags);
		if (ivNextThrowsException && !result)
			GR_THROW(Gr::ERR_CSV_CANT_READ);
		return result;
	}

	bool nextVec2(GrVec2f &outVec) {
		bool result = ivCSVLine.nextVec2(outVec);
		if (ivNextThrowsException && !result)
			GR_THROW(Gr::ERR_CSV_CANT_READ);
		return result;
	}

	bool nextVec2(GrVec2d &outVec) {
		bool result = ivCSVLine.nextVec2(outVec);
		if (ivNextThrowsException && !result)
			GR_THROW(Gr::ERR_CSV_CANT_READ);
		return result;
	}

	bool nextRGB(GrRGB &outColor) {
		bool result = ivCSVLine.nextRGB(outColor);
		if (ivNextThrowsException && !result)
			GR_THROW(Gr::ERR_CSV_CANT_READ);
		return result;
	}

	bool optionalNextBool(bool &outValue) noexcept { return ivCSVLine.nextBool(outValue); }
	bool optionalNextInt8(int8_t &outValue) noexcept { return ivCSVLine.nextInt8(outValue); }
	bool optionalNextUInt8(uint8_t &outValue) noexcept { return ivCSVLine.nextUInt8(outValue); }
	bool optionalNextInt16(int16_t &outValue) noexcept { return ivCSVLine.nextInt16(outValue); }
	bool optionalNextUInt16(uint16_t &outValue) noexcept { return ivCSVLine.nextUInt16(outValue); }
	bool optionalNextInt32(int32_t &outValue) noexcept { return ivCSVLine.nextInt32(outValue); }
	bool optionalNextUInt32(uint32_t &outValue) noexcept { return ivCSVLine.nextUInt32(outValue); }
	bool optionalNextInt64(int64_t &outValue) noexcept { return ivCSVLine.nextInt64(outValue); }
	bool optionalNextReal32(real32_t &outValue) noexcept { return ivCSVLine.nextReal32(outValue); }
	bool optionalNextReal64(real64_t &outValue) noexcept { return ivCSVLine.nextReal64(outValue); }
	bool optionalNextFix(GrFix &outValue) noexcept { return ivCSVLine.nextFix(outValue); }
	bool optionalNextFourCC(fourcc_t &outValue) noexcept;
	bool optionalNextMD5(GrMD5 &outMD5) noexcept;
	bool optionalNextStr(char **outStr) noexcept { return ivCSVLine.nextStr(outStr); }
	bool optionalNextFlags(GrFlags &outFlags) noexcept { return ivCSVLine.nextFlags(outFlags); }
	bool optionalNextVec2(GrVec2f &outVec) noexcept { return ivCSVLine.nextVec2(outVec); }
	bool optionalNextRGB(GrRGB &outColor) noexcept { return ivCSVLine.nextRGB(outColor); }

	GrFont *buildFont() noexcept;


	gr_err_t buildPropertyTable(GrDataFilePropertyTable *propertyTable, int32_t &outTotalPropertyCount, int32_t &outKnownPropertyCount, int16_t *outPropertyTable) noexcept;
		
	static void checkReadableDataFile(GrDataFile *dataFile);
	static void checkWriteableDataFile(GrDataFile *dataFile);
	static GrDataFile *createReadableFile(const char *filePath);
	static GrDataFile *createWriteableFile(const char *filePath, bool canOverwrite = false);

	
	void writeProperties(const char *key, GrDataFilePropertyTable *propertyTable) noexcept;
};


#endif
