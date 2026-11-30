//
//  GrainFTPClient.h
//  Grain UI Demo
//
//  Created by Roald Christesen on 04.07.15.
//  Copyright (c) 2015 Grain. All rights reserved.
//

#ifndef GrainFTPClient_h
#define GrainFTPClient_h



#include "Grain.h"

#include "GrainPolyString.h"
#include "GrainFTP_URL.h"
#include "GrainFileDirectory.h"
#include "GrainProgressBar.h"



class GrainFTPClient {

public:
	enum {
		DEFAULT_BUFFER_SIZE = 1024 * 1024 * 4,	// 4 MByte
	};
	

	enum {
		LOCAL_PATH_STRING_INDEX = 0,
		LOCAL_FILE_NAME_STRING_INDEX = 1
	};
	
	
	enum
	{
		ERR_UNABLE_TO_OPEN_READ_STREAM = Grain::ERR_SPECIFIC,
		ERR_UNABLE_TO_OPEN_WRITE_STREAM,
		ERR_UNABLE_TO_CREATE_WRITE_STREAM,
		ERR_STREAM_IS_ALLREADY_OPEN,
		ERR_CLIENT_IS_IS_BUSY,
		ERR_NO_BUFFER,
		ERR_MISSING_READ_STREAM,
		ERR_MISSING_WRITE_STREAM,
		ERR_URL_LIMIT_REACHED,
		
		ERR_NO_DATA_FROM_SERVER,
		ERR_BUFFER_OVERRUN,
	};

	
	enum
	{
		MODE_UNDEFINED = 0,
		MODE_READ_DIR_LISTING,
		MODE_CREATE_DIR,
		MODE_DOWNLOAD_FILE,
		MODE_UPLOAD_FILE,
	};

	enum
	{
		EVENT_TYPE_ERROR_OCCURRED = 0,
		EVENT_TYPE_END_ENCOUNTERED,

		EVENT_TYPE_DOWNLOAD_PROGRESS,
	};
	

private:
	int32_t mode;
	
	uint8_t *buffer;		// Used for listings, download data ...
	size_t bufferSize;		// Size of the buffer
	int32_t bufferOffs;		// Current pointer, where read stores data

	GrainFTP_URL *url;

	CFReadStreamRef readStream;
	CFWriteStreamRef writeStream;

	CFReadStreamRef localReadStream;
	CFWriteStreamRef localWriteStream;

	
	bool busy;
	bool supportsAsyncNotification;
	bool readBufferOverflow;
	bool readErrorEventOccurred;
	bool readReadingErrorOccurred;
	bool readEndReached;
	size_t readTotalBytesCount;
	int32_t readCycleCount;

	uint64_t fileSize;		// Used to compute progress
	uint64_t totalBytesRead;
	uint64_t totalBytesWritten;
	uint64_t leftOverByteCount;
	
	
	GrainPolyString *localFileURL;
	

	id eventHandlerTarget;
	SEL eventHandlerSelector;
	
	GrainProgressBar *ivProgressBar = nullptr;

	

public:
	GrainFTPClient();
	~GrainFTPClient();
	
	bool setHost(const char *host) { if (url) return url->setHost(host); return false; }
	bool setUserName(const char *userName) { if (url) return url->setUserName(userName); return false; }
	bool setPassWord(const char *passWord) { if (url) return url->setPassWord(passWord); return false; }
	bool setPath(const char *path) { if (url) return url->setPath(path); return false; }
	bool setPort(int32_t port) { if (url) return url->setPort(port); return false; }
	
	bool addDirToPath(const char *dirName);
	bool removeLastDirFromPath();

	bool setLocalPath(const char *path);
	bool setLocalFileName(const char *fileName);

	char *getLocalPathPtr();
	bool getLocalFileURL(int32_t bufferSize, char *outBuffer);


	grain_err_t setEventHandler(id target, SEL selector);
	void fireEvent(int32_t eventType);
	void setProgressBar(GrainProgressBar *progressBar);
	
	bool getURLStr(int32_t bufferSize, char *outBuffer);

	static void _asyncReadStreamCallBack(CFReadStreamRef stream, CFStreamEventType eventType, void *clientCallBackInfo);
	static void _asyncWriteStreamCallBack(CFWriteStreamRef stream, CFStreamEventType eventType, void *clientCallBackInfo);

	bool isBusy();
	real32_t getProgress();
	void updateProgressBar();
	void startProgressBar();
	void stopProgressBar();
	
	
	grain_err_t openForReading(const char *fileName);
	grain_err_t openForWriting(const char *destinationName);
	
	grain_err_t openLocalFileForReading(const char *fileName);
	grain_err_t openLocalFileForWriting(const char *fileName);

	grain_err_t readDirListing(const char *subPath);
	grain_err_t downloadFile(const char *fileName, const char *localFileName, uint64_t fileSize);
	grain_err_t uploadFile(const char *localFileName, const char *fileName, uint64_t fileSize);
	grain_err_t createDir(const char *dirName);
	
	
	grain_err_t close();
	
	

	size_t getReadBytesCount() { return readTotalBytesCount; }

	grain_err_t buildFileDirectoryFromBuffer(GrainFileDirectory *fileDirectory);
	
	
	virtual void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout) const noexcept;
};




#endif
