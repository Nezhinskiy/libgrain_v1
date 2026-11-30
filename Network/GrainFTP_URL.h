//
//  GrainFTP_URL.h
//  Grain
//
//  Created by Roald Christesen on 04.07.15.
//  Copyright (c) 2015 Grain. All rights reserved.
//



#ifndef GrainFTP_URL_h
#define GrainFTP_URL_h



#include "Grain.h"
#include "GrainPolyString.h"



class GrainFTP_URL : public GrainPolyString
{
public:
	enum
	{
		HOST_STRING_INDEX = 0,
		USER_NAME_STRING_INDEX = 1,
		PASSWORD_STRING_INDEX = 2,
		PATH_STRING_INDEX = 3,
		
		STRING_COUNT,
		
		DEFAULT_STRING_SIZE = 128
	};
	
	
private:
	int32_t port;
	
public:
	GrainFTP_URL();
	~GrainFTP_URL();
	
	bool setHost(const char *host);
	bool setUserName(const char *userName);
	bool setPassWord(const char *passWord);
	bool setPath(const char *path);
	bool setFileName(const char *fileName);
	bool setPort(int32_t port);
	
	bool getPathStr(int32_t bufferSize, char *outBuffer);
	
	
	virtual void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout) const noexcept;
};



#endif
