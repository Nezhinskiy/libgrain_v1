//
//  GrainFTPClient.cpp
//  Grain UI Demo
//
//  Created by Roald Christesen on 04.07.15.
//  Copyright (c) 2015 Grain. All rights reserved.
//

//	TODO: Check for memory leaks
//		ftpURL, CFRelease(ftpURL)



#include "GrainFTP_URL.h"
#include "GrainFTPClient.h"
#include "GrainFTPClientEventData.h"
#include "GrainFileInfo.h"
#include "GrainLog.h"
//#include "GrainProgressBar.h"



GrainFTPClient::GrainFTPClient()
{
	mode = MODE_UNDEFINED;

	bufferSize = DEFAULT_BUFFER_SIZE;
	buffer = (uint8_t *)malloc(bufferSize);
	if (!buffer)
		bufferSize = 0;

	url = new GrainFTP_URL();

	readStream = NULL;
	writeStream = NULL;

	localReadStream = NULL;
	localWriteStream = NULL;

	busy = false;

	localFileURL = new GrainPolyString(2);

	eventHandlerTarget = nil;
	eventHandlerSelector = nil;
	
//	progressBar = nil;
}



GrainFTPClient::~GrainFTPClient()
{
	free(buffer);

	delete url;
	delete localFileURL;
}



bool GrainFTPClient::addDirToPath(const char *dirName)
{
	if (!dirName)
		return false;
	
	
	if (!strcmp(dirName, ".."))	// One directory up
		return removeLastDirFromPath();

	if (!strcmp(dirName, "."))	// Same directory, doe nothing
		return false;

	
	char newPath[2048];
	int32_t n = snprintf(newPath, 2048, "%s%s/", url->getStringPtr(GrainFTP_URL::PATH_STRING_INDEX), dirName);
	
	bool success = n > 0 && n < 2048;
	if (success)
	{
		url->setPath(newPath);
	}
	
	return success;
}



bool GrainFTPClient::removeLastDirFromPath()
{
	char *currPath = url->getStringPtr(GrainFTP_URL::PATH_STRING_INDEX);
	if (!currPath)
		return false;
	
	size_t currPathLen = strlen(currPath);
	if (currPathLen < 1)
		return false;

	if (currPath[currPathLen - 1] != '/')	// Last character must be a slash
		return false;

	currPath[currPathLen - 1] = 0;	// Remove last slash

	// Find previous slash

	char *slashPtr = strrchr(currPath, '/');
	if (slashPtr == NULL)
	{
		currPath[0] = 0;	// Empty path
		return true;
	}

	// Replace chars with slash and EOS to form the new path

	slashPtr[0] = '/';
	slashPtr[1] = 0;

	return true;
}



bool GrainFTPClient::setLocalPath(const char *path) {

	return localFileURL->setString(LOCAL_PATH_STRING_INDEX, path);
}



bool GrainFTPClient::setLocalFileName(const char *fileName) {

	return localFileURL->setString(LOCAL_FILE_NAME_STRING_INDEX, fileName);
}



char *GrainFTPClient::getLocalPathPtr()
{
	return localFileURL->getStringPtr(LOCAL_PATH_STRING_INDEX);
}


bool GrainFTPClient::getLocalFileURL(int32_t bufferSize, char *outBuffer)
{
	if (!outBuffer)
		return false;

	int32_t guessSize = localFileURL->getTotalLength();
	if (guessSize + 2 > bufferSize)		// Two extra bytes because of '/' and EOS
		return false;
	
	sprintf(outBuffer, "%s/%s",
			localFileURL->getStringPtr(LOCAL_PATH_STRING_INDEX),
			localFileURL->getStringPtr(LOCAL_FILE_NAME_STRING_INDEX));
	return true;
}



grain_err_t GrainFTPClient::setEventHandler(id target, SEL selector)
{
	eventHandlerTarget = target;
	eventHandlerSelector = selector;

	return Grain::SUCCESS;
}



void GrainFTPClient::fireEvent(int32_t eventType)
{
	if (eventHandlerTarget)
	{
		GrainFTPClientEventData *eventData = [GrainFTPClientEventData alloc];
		eventData->ftpClient = this;
		eventData->clientMode = this->mode;
		eventData->eventType = eventType;

		if ([eventHandlerTarget respondsToSelector:eventHandlerSelector])
			[eventHandlerTarget performSelector:eventHandlerSelector withObject:eventData];
	}

	switch (eventType)
	{
		case EVENT_TYPE_END_ENCOUNTERED:
		case EVENT_TYPE_ERROR_OCCURRED:
			close();
			break;
	}
}



void GrainFTPClient::setProgressBar(GrainProgressBar *progressBar) {

	ivProgressBar = progressBar;
}



bool GrainFTPClient::getURLStr(int32_t bufferSize, char *outBuffer)
{
	if (!url || !outBuffer || bufferSize < 1)
		return false;

	return url->getPathStr(bufferSize, outBuffer);
}



void GrainFTPClient::_asyncReadStreamCallBack(CFReadStreamRef stream, CFStreamEventType eventType, void *clientCallBackInfo)
{
	GrainFTPClient *ftpClient = (GrainFTPClient *)clientCallBackInfo;
	if (!ftpClient)
		return;


	// Check streams
	
	if (ftpClient->readStream == NULL)
		return;	// TODO: handle error

	if (ftpClient->mode == GrainFTPClient::MODE_DOWNLOAD_FILE &&
		ftpClient->localWriteStream == NULL)
		return; // TODO: handle error
	
	
	switch (eventType)
	{
		case kCFStreamEventHasBytesAvailable:
			if (ftpClient->mode == GrainFTPClient::MODE_DOWNLOAD_FILE)
			{
				CFIndex writeCount = 0;
				CFIndex readCount = CFReadStreamRead(ftpClient->readStream, ftpClient->buffer, ftpClient->bufferSize);
				if (readCount > 0)
				{
					CFIndex result = 0;
					while (writeCount < readCount)
					{
						uint8_t *desPtr = &ftpClient->buffer[writeCount];
						result = CFWriteStreamWrite(ftpClient->localWriteStream, desPtr, readCount - writeCount);
						writeCount += result;
					}
				}
				ftpClient->totalBytesWritten += writeCount;
				ftpClient->updateProgressBar();
				ftpClient->fireEvent(EVENT_TYPE_DOWNLOAD_PROGRESS);
			}
			else if (ftpClient->mode == GrainFTPClient::MODE_READ_DIR_LISTING)
			{
				if (ftpClient->bufferOffs >= ftpClient->bufferSize || ftpClient->bufferOffs < 0)
				{
					ftpClient->readBufferOverflow = true;
					return;
				}

				uint8_t *desPtr = &ftpClient->buffer[ftpClient->bufferOffs];
				size_t desSize = ftpClient->bufferSize - ftpClient->bufferOffs;

				CFIndex readCount = CFReadStreamRead(ftpClient->readStream, desPtr, desSize);
				
				if (readCount < 0)
				{
					ftpClient->readReadingErrorOccurred = true;
					printf("an error occurred!\n");	// TODO: ....
				}
				else
					ftpClient->readTotalBytesCount += readCount;
			}

			ftpClient->readCycleCount++;
			break;
			
		case kCFStreamEventErrorOccurred:
			ftpClient->readErrorEventOccurred = true;
			ftpClient->fireEvent(EVENT_TYPE_ERROR_OCCURRED);
			break;
			
		case kCFStreamEventEndEncountered:
			ftpClient->readEndReached = true;
			ftpClient->fireEvent(EVENT_TYPE_END_ENCOUNTERED);
			break;
			
		default:
			break;
	}
}



void GrainFTPClient::_asyncWriteStreamCallBack(CFWriteStreamRef stream, CFStreamEventType eventType, void *clientCallBackInfo)
{
	GrainFTPClient *ftpClient = (GrainFTPClient *)clientCallBackInfo;
	if (!ftpClient)
		return;
	

	// Check streams
	
	if (ftpClient->mode == GrainFTPClient::MODE_UPLOAD_FILE && ftpClient->localReadStream == NULL)
		return; // TODO: handle error
	
	if (ftpClient->writeStream == NULL)
		return; // TODO: handle error

	
	switch (eventType)
	{
		case kCFStreamEventCanAcceptBytes:
		{
			CFIndex readCount = 0;
			CFIndex writeCount = 0;
			do
			{
				// Check for leftover data

				if (ftpClient->leftOverByteCount > 0)
				{
					readCount = ftpClient->leftOverByteCount;
				}
				else
				{
					// Make sure there is no error reading from the file
				
					readCount = CFReadStreamRead(ftpClient->localReadStream, ftpClient->buffer, ftpClient->bufferSize);
					if (readCount < 0)
					{
						printf("CFReadStreamRead returned %ld\n", readCount);	// TODO: ...
					}
					ftpClient->totalBytesRead += readCount;
				}
				
			    // Write the data to the write stream
				writeCount = CFWriteStreamWrite(ftpClient->writeStream, ftpClient->buffer, readCount);
				if (writeCount > 0)
				{
					ftpClient->totalBytesWritten += writeCount;
		
					// Store leftover data until kCFStreamEventCanAcceptBytes event occurres again
					if (writeCount < readCount)
					{
						ftpClient->leftOverByteCount = readCount - writeCount;
						memmove(ftpClient->buffer, &ftpClient->buffer[writeCount], ftpClient->leftOverByteCount);
					}
					else
					{
						ftpClient->leftOverByteCount = 0;
					}
				}
				else
				{
					if (writeCount < 0)
						fprintf(stderr, "CFWriteStreamWrite returned %ld\n", writeCount);	// TODO: ...
				}
				
			} while (CFWriteStreamCanAcceptBytes(ftpClient->writeStream));
		}
			break;
			
		case kCFStreamEventErrorOccurred:
			ftpClient->readErrorEventOccurred = true;
			ftpClient->fireEvent(EVENT_TYPE_ERROR_OCCURRED);
			break;
			
		case kCFStreamEventEndEncountered:
			ftpClient->readEndReached = true;
			ftpClient->fireEvent(EVENT_TYPE_END_ENCOUNTERED);
			break;
			
		default:
			break;
	}
}




bool GrainFTPClient::isBusy() {

	return busy;
}



real32_t GrainFTPClient::getProgress() {
	if (mode == MODE_DOWNLOAD_FILE) {
		if (fileSize > 0)
			return Grain::clampedReal32((real32_t)totalBytesWritten / fileSize);
	}
	
	return 0.0f;
}



void GrainFTPClient::updateProgressBar()
{
//	if (progressBar != nil)
//		[progressBar setPos:getProgress()];
}



void GrainFTPClient::startProgressBar()
{
//	if (progressBar != nil)
//		[progressBar start];
}



void GrainFTPClient::stopProgressBar()
{
//	if (progressBar != nil)
//		[progressBar stop];
}






grain_err_t GrainFTPClient::openForReading(const char *fileName)
{
	if (!fileName)
		return Grain::ERR_NULL_DATA;
		
	if (readStream != NULL)
		return ERR_STREAM_IS_ALLREADY_OPEN;
	
	bool streamCreated = false;
	bool streamOpened = false;

	this->supportsAsyncNotification = false;
	

	// Build the 'urlStr'

	size_t fileNameLength = strlen(fileName);
	char urlStr[2056 + fileNameLength + 1];
	if (!getURLStr(2056, urlStr))
		return ERR_URL_LIMIT_REACHED;
	
	size_t urlStrLength = strlen(urlStr);
	strcpy(&urlStr[urlStrLength], fileName);


	NSString *nsURLStr = [NSString stringWithUTF8String:urlStr];
	CFURLRef ftpURL = (CFURLRef)[[NSURL URLWithString:nsURLStr] retain];

	readStream = CFReadStreamCreateWithFTPURL(kCFAllocatorDefault, ftpURL);
	if (readStream != NULL)
	{
		streamCreated = true;
		
		streamOpened = CFReadStreamOpen(readStream);
		if (streamOpened)
		{
			CFOptionFlags streamEvents = kCFStreamEventHasBytesAvailable | kCFStreamEventErrorOccurred | kCFStreamEventEndEncountered;
			CFStreamClientContext context = { 0, this, NULL, NULL, NULL };

			this->supportsAsyncNotification = CFReadStreamSetClient(readStream, streamEvents, _asyncReadStreamCallBack, &context);
		}
		else
			printf("stream NOT NOT NOT opened\n");		// TODO: ...
	}
	
	
	// Clean up local resources
	
	
	
	if (readStream == NULL)
		return ERR_UNABLE_TO_OPEN_READ_STREAM;

	return Grain::SUCCESS;
}



grain_err_t GrainFTPClient::openForWriting(const char *destinationName)
{
	if (!destinationName)
		return Grain::ERR_NULL_DATA;
		
	if (writeStream != NULL)
		return ERR_STREAM_IS_ALLREADY_OPEN;

	bool streamCreated = false;
	bool streamOpened = false;
	

	// Build the 'urlStr'
	
	size_t destinationNameLength = strlen(destinationName);
	char urlStr[2056 + destinationNameLength + 1];
	if (!getURLStr(2056, urlStr))
		return ERR_URL_LIMIT_REACHED;
	
	size_t urlStrLength = strlen(urlStr);
	strcpy(&urlStr[urlStrLength], destinationName);

	
	NSString *nsURLStr = [NSString stringWithUTF8String:urlStr];
	CFURLRef ftpURL = (CFURLRef)[[NSURL URLWithString:nsURLStr] retain];

	
	this->supportsAsyncNotification = false;
	
	writeStream = CFWriteStreamCreateWithFTPURL(kCFAllocatorDefault, ftpURL);
	if (writeStream != NULL)
	{
		streamCreated = true;
		
		streamOpened = CFWriteStreamOpen(writeStream);
		if (streamOpened)
		{
			CFOptionFlags streamEvents = kCFStreamEventCanAcceptBytes | kCFStreamEventErrorOccurred | kCFStreamEventEndEncountered;
			CFStreamClientContext context = { 0, this, NULL, NULL, NULL };
			
			this->supportsAsyncNotification = CFWriteStreamSetClient(writeStream, streamEvents, _asyncWriteStreamCallBack, &context);
		}
		else
			close();
	}
	
	
	// Clean up local resources	
	
	
	if (writeStream == NULL)
		return ERR_UNABLE_TO_OPEN_WRITE_STREAM;
	
	return Grain::SUCCESS;
}



grain_err_t GrainFTPClient::openLocalFileForReading(const char *fileName)
{
	if (!fileName)
		return Grain::ERR_NULL_DATA;

	if (localReadStream != NULL)
		return ERR_STREAM_IS_ALLREADY_OPEN;
	

	char filePath[2056];
	sprintf(filePath, "%s/%s", getLocalPathPtr(), fileName);
	
	
	NSString *nsFilePath = [NSString stringWithUTF8String:filePath];
	CFURLRef fileURL = (CFURLRef)[[NSURL fileURLWithPath:nsFilePath] retain];
	
	
	localReadStream = CFReadStreamCreateWithFile(kCFAllocatorDefault, fileURL);
	if (localReadStream == NULL)
		return ERR_UNABLE_TO_CREATE_WRITE_STREAM;
	
	
	return Grain::SUCCESS;
}



grain_err_t GrainFTPClient::openLocalFileForWriting(const char *fileName)
{
	if (!fileName)
		return Grain::ERR_NULL_DATA;
	
	if (localWriteStream != NULL)
		return ERR_STREAM_IS_ALLREADY_OPEN;

	
	// TODO: more secure version of filePath composing?
	char filePath[2056];
	sprintf(filePath, "%s/%s", getLocalPathPtr(), fileName);

	NSString *nsFilePath = [NSString stringWithUTF8String:filePath];
	CFURLRef fileURL = (CFURLRef)[[NSURL fileURLWithPath:nsFilePath] retain];
	
	
	localWriteStream = CFWriteStreamCreateWithFile(kCFAllocatorDefault, fileURL);
	if (localWriteStream == NULL)
		return ERR_UNABLE_TO_CREATE_WRITE_STREAM;

	
	return Grain::SUCCESS;
}



grain_err_t GrainFTPClient::readDirListing(const char *subPath)
{
	if (bufferSize < 1 || !buffer)
		return ERR_NO_BUFFER;
	

	openForReading(subPath);
	
	if (readStream == NULL)
		return ERR_MISSING_READ_STREAM;
	
	if (this->supportsAsyncNotification)
	{
		this->mode = MODE_READ_DIR_LISTING;
		this->busy = true;

		this->bufferOffs = 0;	// Start reading to the beginning of buffer
		this->readBufferOverflow = false;
		this->readReadingErrorOccurred = false;
		this->readErrorEventOccurred = false;
		this->readEndReached = false;
		this->readTotalBytesCount = 0;
		this->readCycleCount = 0;
		
		
		CFReadStreamScheduleWithRunLoop(readStream, CFRunLoopGetCurrent(), kCFRunLoopCommonModes);
		CFReadStreamOpen(readStream);
	}
	
	return false;
}



grain_err_t GrainFTPClient::downloadFile(const char *fileName, const char *localFileName, uint64_t fileSize)
{
	if (isBusy())
		return ERR_CLIENT_IS_IS_BUSY;
	
	if (!fileName || !localFileName)
		return Grain::ERR_NULL_DATA;
	
	if (bufferSize < 1 || !buffer)
		return ERR_NO_BUFFER;
	
	
	grain_err_t errCode = openLocalFileForWriting(localFileName);
	if (errCode)
		return errCode;

	errCode = openForReading(fileName);
	if (errCode)
		return errCode;

	
	if (readStream == NULL)
		return ERR_MISSING_READ_STREAM;

	if (localWriteStream == NULL)
		return ERR_MISSING_WRITE_STREAM;


	if (this->supportsAsyncNotification)
	{
		if (!CFWriteStreamOpen(localWriteStream))
			return ERR_UNABLE_TO_OPEN_WRITE_STREAM;

		CFStreamStatus streamStatus = CFWriteStreamGetStatus(localWriteStream);
		if (streamStatus != kCFStreamStatusOpen && streamStatus != kCFStreamStatusOpening)
			return ERR_UNABLE_TO_OPEN_WRITE_STREAM;


		startProgressBar();
		
		this->mode = MODE_DOWNLOAD_FILE;
		this->busy = true;
		
		this->bufferOffs = 0;	// Start reading to the beginning of buffer
		this->readBufferOverflow = false;
		this->readReadingErrorOccurred = false;
		this->readErrorEventOccurred = false;
		this->readEndReached = false;
		this->readTotalBytesCount = 0;
		this->readCycleCount = 0;
		
		this->fileSize = fileSize;
		this->totalBytesWritten = 0;
		this->leftOverByteCount = 0;

		
		CFReadStreamScheduleWithRunLoop(readStream, CFRunLoopGetCurrent(), kCFRunLoopCommonModes);
		CFReadStreamOpen(readStream);
	}


	return Grain::SUCCESS;
}



grain_err_t GrainFTPClient::uploadFile(const char *localFileName, const char *fileName, uint64_t fileSize)
{
	if (isBusy())
		return ERR_CLIENT_IS_IS_BUSY;
	
	if (!fileName || !localFileName)
		return Grain::ERR_NULL_DATA;

	if (bufferSize < 1 || !buffer)	// TODO, check if client is valid
		return ERR_NO_BUFFER;
	
	grain_err_t errCode = openLocalFileForReading(localFileName);
	if (errCode)
		return errCode;
	
	errCode = openForWriting(fileName);
	if (errCode)
		return errCode;
	
	if (writeStream == NULL)
		return ERR_MISSING_WRITE_STREAM;
	
	if (localReadStream == NULL)
		return ERR_MISSING_READ_STREAM;
	
	
	if (this->supportsAsyncNotification)
	{
		if (!CFReadStreamOpen(localReadStream))
			return ERR_UNABLE_TO_OPEN_READ_STREAM;
		
		CFStreamStatus streamStatus = CFReadStreamGetStatus(localReadStream);
		if (streamStatus != kCFStreamStatusOpen && streamStatus != kCFStreamStatusOpening)
			return ERR_UNABLE_TO_OPEN_READ_STREAM;

		if (streamStatus == kCFStreamStatusError)
			return ERR_UNABLE_TO_OPEN_READ_STREAM;
		

		startProgressBar();

		this->mode = MODE_UPLOAD_FILE;
		this->busy = true;
		
		this->bufferOffs = 0;	// Start reading to the beginning of buffer
		this->readBufferOverflow = false;
		this->readReadingErrorOccurred = false;
		this->readErrorEventOccurred = false;
		this->readEndReached = false;
		this->readTotalBytesCount = 0;
		this->readCycleCount = 0;
		
		this->fileSize = fileSize;
		this->totalBytesWritten = 0;
		this->totalBytesRead = 0;
		this->leftOverByteCount = 0;
		
		
		CFWriteStreamScheduleWithRunLoop(writeStream, CFRunLoopGetCurrent(), kCFRunLoopCommonModes);
		CFWriteStreamOpen(writeStream);
	}
	
	
	return Grain::SUCCESS;
}




grain_err_t GrainFTPClient::createDir(const char *dirName)
{
	if (isBusy())
		return ERR_CLIENT_IS_IS_BUSY;

	if (!dirName)
		return Grain::ERR_NULL_DATA;
	
	if (bufferSize < 1 || !buffer)
		return ERR_NO_BUFFER;
	
	
	// Build 'destinationName' for call to 'openForWriting'

	size_t dirNameLength = strlen(dirName);
	char destinationName[dirNameLength + 2];
	strcpy(destinationName, dirName);
	destinationName[dirNameLength] = '/';
	destinationName[dirNameLength + 1] = 0;
	

	openForWriting(destinationName);
	if (writeStream == NULL)
		return ERR_MISSING_WRITE_STREAM;

	
	if (this->supportsAsyncNotification)
	{
		this->mode = MODE_CREATE_DIR;
		this->busy = true;
		
		this->bufferOffs = 0;	// Start reading to the beginning of buffer
		this->readBufferOverflow = false;
		this->readReadingErrorOccurred = false;
		this->readErrorEventOccurred = false;
		this->readEndReached = false;
		this->readTotalBytesCount = 0;
		this->readCycleCount = 0;
		
		this->fileSize = 0;
		this->totalBytesWritten = 0;
		this->totalBytesRead = 0;
		this->leftOverByteCount = 0;
		
		CFWriteStreamScheduleWithRunLoop(writeStream, CFRunLoopGetCurrent(), kCFRunLoopCommonModes);
		CFWriteStreamOpen(writeStream);
	}
	
	
	return Grain::SUCCESS;
}




grain_err_t GrainFTPClient::close()
{
	// Close all open streams

	if (readStream != NULL)			{ CFReadStreamClose(readStream);		readStream = NULL; }
	if (writeStream != NULL)		{ CFWriteStreamClose(writeStream);		writeStream = NULL; }
	if (localReadStream != NULL)	{ CFReadStreamClose(localReadStream);	localReadStream = NULL; }
	if (localWriteStream != NULL)	{ CFWriteStreamClose(localWriteStream); localWriteStream = NULL; }
	
	busy = false;
	mode = MODE_UNDEFINED;
	
	stopProgressBar();

	return Grain::SUCCESS;
}




#pragma mark -
#pragma mark log


grain_err_t GrainFTPClient::buildFileDirectoryFromBuffer(GrainFileDirectory *_ftpFileDirectory)
{
	if (!_ftpFileDirectory)
		return Grain::ERR_BAD_ARGS;

	
	// Start with a cleared state

	_ftpFileDirectory->clear();


	if (readTotalBytesCount < 1)
		return ERR_NO_DATA_FROM_SERVER;

	if (!buffer)
		return ERR_NO_BUFFER;


//	for (int32_t i = 0; i < readTotalBytesCount; i++)	// For debugging
//		putchar(buffer[i]);


	int32_t offs = 0;
	CFIndex parsedCount = 0;
	do
	{
		CFDictionaryRef parsedDict;
		parsedCount = CFFTPCreateParsedResourceListing(kCFAllocatorDefault, (const UInt8 *)&buffer[offs], readTotalBytesCount - offs, &parsedDict);
		if (parsedCount > 0 && parsedDict != NULL)
		{
			GrainFileInfo *fileInfo = _ftpFileDirectory->createFileInfo();
			if (!fileInfo)
				return Grain::ERR_MEM_CANT_ALLOCATE;

			NSString *name = (NSString *)CFDictionaryGetValue(parsedDict, kCFFTPResourceName);
			if (name != NULL)
				fileInfo->setName([name UTF8String]);

			NSString *owner = (NSString *)CFDictionaryGetValue(parsedDict, kCFFTPResourceOwner);
			if (owner != NULL)
				fileInfo->setOwner([owner UTF8String]);

			NSString *group = (NSString *)CFDictionaryGetValue(parsedDict, kCFFTPResourceGroup);
			if (group != NULL)
				fileInfo->setGroup([group UTF8String]);

			NSString *link = (NSString *)CFDictionaryGetValue(parsedDict, kCFFTPResourceLink);
			if (link != NULL)
				fileInfo->setLink([link UTF8String]);

			NSNumber *size = (NSNumber *)CFDictionaryGetValue(parsedDict, kCFFTPResourceSize);
			if (size != NULL)
				fileInfo->setSize([size intValue]);

			NSNumber *type = (NSNumber *)CFDictionaryGetValue(parsedDict, kCFFTPResourceType);
			if (type != NULL)
				fileInfo->setType([type intValue]);

			NSNumber *mode = (NSNumber *)CFDictionaryGetValue(parsedDict, kCFFTPResourceMode);
			if (mode != NULL)
				fileInfo->setMode([mode intValue]);
			
			// TODO: !!!!
/*				{
				char modeStr[12];
				strmode([mode intValue], modeStr);
				printf("mode: %s .. %o\n",  modeStr, [mode intValue]);
			}
*/
			/* TODO: !!!!
			NSDate *date = (NSDate *)CFDictionaryGetValue(parsedDict, kCFFTPResourceModDate);
			if (date != NULL)
			{
				NSDateFormatter *formatter = [[NSDateFormatter alloc] init];
				[formatter setDateFormat:@"yyyy-MM-dd HH:mm:ss"];
				
				NSString *dateStr = [formatter stringFromDate:date];
				printf("date: %s\n",  [dateStr UTF8String]);
				
				//unless ARC is active
				[formatter release];
			}
			 */
			
//				fileInfo->writeLog();	// TODO:!!!!
			
			offs += parsedCount;
			
			CFRelease(parsedDict);
		}
		else if (parsedCount == 0)
		{
			return Grain::SUCCESS;
		}
		else if (parsedCount < 0)
		{
			return Grain::ERR_UNKOWN;
		}
	} while (parsedCount > 0);
	

	return Grain::SUCCESS;
}



void GrainFTPClient::writeLog(const char *name, int16_t indent, FILE *stream) const noexcept {

	GrainLog log(stream, indent);

	log.startLabelRight(name, "GrainFTPClient");

	
	
	
	
	if (url) {
		char buffer[1024];
		url->getPathStr(1024, buffer);
		log.str("url", buffer);
	}
	else
		log.str("url: NULL");

	log.booleanYesNo("has buffer", buffer);
	log.size("bufferSize", bufferSize);
}





