//
//  GrDataFile.cpp
//  GrLib
//
//  Created by Roald Christesen on 22.03.13.
//  Copyright (c) 2013 Roald Christesen. All rights reserved.
//

#include "GrDataFile.h"
#include "GrMD5.h"
#include "GrColor.h"
#include "GrFont.h"
#include "GrString.h"
#include "GrApp.h"



GrDataFile::GrDataFile(const char *filePath, bool canOverwrite) noexcept : GrFile(filePath, canOverwrite) {

	ivStringBuffer = new GrString(512);
	ivKeyString = new GrString();
	ivValueString = new GrString();
}



GrDataFile::~GrDataFile() noexcept {

	delete ivStringBuffer;
	delete ivKeyString;
	delete ivValueString;
}



void GrDataFile::openForReading() {

	GrFile::openForReading(true, false);
}



void GrDataFile::openForWriting() {
	
	GrFile::openForWriting(true, false);
}



bool GrDataFile::checkFileType(const char *key, const char *type, int32_t &outVersion) {

	readLine();

	if (!key || !type)
		return false;

	if (strcmp(key, getKeyPtr()))
		return false;


	char *typeStr = nullptr;
	ivCSVLine.nextStr(&typeStr);

	if (char *typeStr = ivCSVLine.getStr()) {
		if (strcmp(type, typeStr))
			return false;
	}
	
	if (outVersion)
		outVersion = 0;

	ivCSVLine.nextInt32(outVersion);

	return true;
}



bool GrDataFile::readLine() {

	char utf8Buffer[5] = { 0, 0, 0, 0, 0 };
	int32_t utf8SymbolLength = 0;
	int32_t utf8Index = 0;


	if (!_ivFileHandle)
		GR_THROW(Gr::ERR_FILE_NO_HANDLE);

	if (!ivStringBuffer)
		GR_THROW(Gr::ERR_MEM_CANT_ALLOCATE);
	
	ivStringBuffer->clear();
	
	while (true) {

		int c = fgetc(_ivFileHandle);
		if (c < 0)	// EOF
			return false;

		if (utf8SymbolLength < 1) {
			
			if (c == 10 || c == 13)	// Carriage Return or New Line
				break;

			utf8SymbolLength = GrString::utf8SymbolLength(c);
			if (utf8SymbolLength < 1)
				GR_THROW(Gr::ERR_WRONG_UTF8_CODING);

			if (utf8SymbolLength == 1) {
				if (!ivStringBuffer->appendChar((char)c))
					GR_THROW(Gr::ERR_SPECIFIC + 1);
				utf8SymbolLength = 0;
			}
		}

		if (utf8Index < utf8SymbolLength) {

			utf8Buffer[utf8Index] = c;
			utf8Buffer[utf8Index + 1] = 0;
			utf8Index++;

			if (utf8Index == utf8SymbolLength) {
				utf8Buffer[utf8Index] = 0;	// EOS
				utf8SymbolLength = 0;
				utf8Index = 0;
				
				if (!ivStringBuffer->append(utf8Buffer))
					GR_THROW(Gr::ERR_SPECIFIC + 1);
			}
		}
	}

	
	int32_t keyLength = ivStringBuffer->findChar(':');
	if (keyLength < 1) {
		ivReadValuePos = 0;
		ivKeyString->clear();
	}
	else {
		ivKeyString->set(*ivStringBuffer, 0, keyLength);
		ivKeyString->trim();
		ivReadValuePos = (int32_t)keyLength + 1;
	}
	
	ivCSVLine.setLine(ivStringBuffer->getUTF8StrPtr());
	ivCSVLine.skipKey();
	
	ivCurrentLineNumber++;

	return true;
}



const char *GrDataFile::getKeyPtr() noexcept {
	return ivKeyString->getUTF8StrPtr();
}



bool GrDataFile::isKey(const char *str) noexcept {
	
	if (str) {
		if (const char *key = getKeyPtr()) {
			return strcmp(str, key) == 0;
		}
	}
	
	return false;
}



int32_t GrDataFile::getKeyID(const GrKeyValue *table, int32_t length) noexcept {

	if (ivReadValuePos < 0)
		return -1;

	if (!table)
		return -1;
	
	const char *key = getKeyPtr();
	if (!key)
		return -1;
	
	for (int32_t i = 0; i < length; i++) {
		if (!strcmp(table[i].key, key))
			return table[i].value;
	}

	return -1;
}



bool GrDataFile::nextMD5(GrMD5 &outMD5) {

	char *str = nullptr;
	bool result = ivCSVLine.nextStr(&str);
	if (ivNextThrowsException && !result)
		GR_THROW(Gr::ERR_CSV_CANT_READ);

	if (strlen(str) != GrMD5::HEX_STRING_LENGTH) {
		if (ivNextThrowsException)
			GR_THROW(Gr::ERR_CSV_CANT_READ);
		return false;
	}

	outMD5.fromHexStr(str);

	return result;
}



bool GrDataFile::optionalNextMD5(GrMD5 &outMD5) noexcept {
	
	char *str = nullptr;
	bool result = false;
	if (ivCSVLine.nextStr(&str)) {
		if (strlen(str) == GrMD5::HEX_STRING_LENGTH) {
			outMD5.fromHexStr(str);
			result = true;
		}
	}

	return result;
}




GrFont *GrDataFile::buildFont() noexcept {
	
	char fontName[1000];
	ivCSVLine.nextStr(1000, fontName);

	char fontExtension[100];
	ivCSVLine.nextStr(1000, fontExtension);

	real32_t fontSize = 0;
	nextReal32(fontSize);

	if (strlen(fontName) > 0 && strlen(fontExtension) > 0 && fontSize > 0) {

		gr_err_t errCode = GrApp::activateFrameworkFont(fontName, fontExtension);
		if (errCode == Gr::SUCCESS)
			return new GrFont(fontName, fontSize);
	}

	return nullptr;
}



gr_err_t GrDataFile::buildPropertyTable(GrDataFilePropertyTable *propertyTable, int32_t &outPropertyCount, int32_t &outKnownPropertyCount, int16_t *outPropertyTable)  noexcept {
	

	if (!propertyTable)
		return Gr::ERR_BAD_ARGS;

	if (!outPropertyTable)
		return Gr::ERR_NULL_DATA;
	
	outPropertyCount = 0;
	outKnownPropertyCount = 0;
	

	bool propertyFoundTable[MAX_PROPERTIES_COUNT];
	Gr::setBool(propertyFoundTable, MAX_PROPERTIES_COUNT, 1, false);

	int32_t n = propertyTable->ivLength;
	
	char *value = nullptr;
	do {
		value = nullptr;
		ivCSVLine.nextStr(&value);
		
		if (value) {
			
			if (outKnownPropertyCount >= MAX_PROPERTIES_COUNT)
				return Gr::ERR_FILE_TO_MANY_PROPERTIES;

			outPropertyCount++;

			int16_t propertyID = propertyTable->getPropertyIDFromName(value);
			
			if (propertyID >= 0 && propertyID < n) {	// Known property?
				if (propertyFoundTable[propertyID])
					return Gr::ERR_FILE_MULTIPLE_PROPERTY;
				
				propertyFoundTable[propertyID] = true;

				outPropertyTable[outKnownPropertyCount] = propertyID;
				outKnownPropertyCount++;
			}
		}
	} while (value != nullptr);

	
	if (!propertyTable->allRequiredFound(outPropertyTable, outPropertyCount)) {
		return Gr::ERR_FILE_PROPERTY_NOT_FOUND;
	}

	return Gr::SUCCESS;
}



void GrDataFile::checkReadableDataFile(GrDataFile *dataFile) {
	
	if (!dataFile)
		GR_THROW(Gr::ERR_FILE_NO_DATA_FILE);
	
	if (!dataFile->canRead())
		GR_THROW(Gr::ERR_FILE_CANT_READ);
}



void GrDataFile::checkWriteableDataFile(GrDataFile *dataFile) {
	
	if (!dataFile)
		GR_THROW(Gr::ERR_FILE_NO_DATA_FILE);
		
	if (!dataFile->canWrite())
		GR_THROW(Gr::ERR_FILE_CANT_WRITE);
}



GrDataFile *GrDataFile::createReadableFile(const char *filePath) {
	
	if (!filePath)
		GR_THROW(Gr::ERR_FILE_NO_PATH);
	
	GrDataFile *dataFile = new GrDataFile(filePath);
	if (!dataFile)
		GR_THROW(Gr::ERR_MEM_CANT_ALLOCATE);
	
	dataFile->openForReading();
	return dataFile;
}



GrDataFile *GrDataFile::createWriteableFile(const char *filePath, bool canOverwrite) {

	if (!filePath)
		GR_THROW(Gr::ERR_FILE_NO_PATH);
		
	GrDataFile *dataFile = new GrDataFile(filePath, canOverwrite);
	if (!dataFile)
		GR_THROW(Gr::ERR_MEM_CANT_ALLOCATE);
			
	dataFile->openForWriting();
	return dataFile;
}



void GrDataFile::writeProperties(const char *key, GrDataFilePropertyTable *propertyTable) noexcept {

	if (!key || !propertyTable)
		return;

	writeKey(key);
	
	for (int32_t i = 0; i < propertyTable->ivLength; i++) {
		if (i > 0)
			writeComma();
		writeStr(propertyTable->ivTable[i].ivName);
	}

	writeNewLine();
}
