//
//  GrainFTP_URL.mm
//  Grain
//
//  Created by Roald Christesen on 04.07.15.
//  Copyright (c) 2015 Grain. All rights reserved.
//



#include "GrainFTP_URL.h"



GrainFTP_URL::GrainFTP_URL() : GrainPolyString(STRING_COUNT)
{
	port = 21;	// Default FTP port
}



GrainFTP_URL::~GrainFTP_URL()
{
}



bool GrainFTP_URL::setHost(const char *host) { return setString(HOST_STRING_INDEX, host); }
bool GrainFTP_URL::setUserName(const char *userName) { return setString(USER_NAME_STRING_INDEX, userName); }
bool GrainFTP_URL::setPassWord(const char *passWord) { return setString(PASSWORD_STRING_INDEX, passWord); }
bool GrainFTP_URL::setPath(const char *path) { return setString(PATH_STRING_INDEX, path); }
bool GrainFTP_URL::setPort(int32_t port) { this->port = port; return true; }



bool GrainFTP_URL::getPathStr(int32_t bufferSize, char *outBuffer)
{
	if (!outBuffer || bufferSize < 1)
		return false;
	
	int32_t guessSize = getTotalLength();
	if (guessSize < 1)
		return false;
	
	char tempBuffer[guessSize + 256];	// 256 are some extra bytes
	tempBuffer[0] = 0;	// EOS
	
	int32_t offs = 0;
	sprintf(&tempBuffer[offs], "ftp://");
	offs = (int32_t)strlen(tempBuffer);
	
	int32_t n = (int32_t)strlen(getStringPtr(USER_NAME_STRING_INDEX));
	if (n > 0)
	{
		sprintf(&tempBuffer[offs], "%s", getStringPtr(USER_NAME_STRING_INDEX));
		offs = (int32_t)strlen(tempBuffer);
		
		n = (int32_t)strlen(getStringPtr(PASSWORD_STRING_INDEX));
		if (n > 0)
		{
			sprintf(&tempBuffer[offs], ":%s", getStringPtr(PASSWORD_STRING_INDEX));
			offs = (int32_t)strlen(tempBuffer);
		}
		
		sprintf(&tempBuffer[offs], "@");
		offs = (int32_t)strlen(tempBuffer);
	}
	
	n = (int32_t)strlen(getStringPtr(HOST_STRING_INDEX));
	if (n > 0)
	{
		sprintf(&tempBuffer[offs], "%s", getStringPtr(HOST_STRING_INDEX));
		offs = (int32_t)strlen(tempBuffer);
	}
	
	if (port >= 0)
	{
		sprintf(&tempBuffer[offs], ":%d", port);
		offs = (int32_t)strlen(tempBuffer);
	}
	
	n = (int32_t)strlen(getStringPtr(PATH_STRING_INDEX));
	if (n > 0)
	{
		sprintf(&tempBuffer[offs], "/%s", getStringPtr(PATH_STRING_INDEX));
		offs = (int32_t)strlen(tempBuffer);
	}

	
	if (strlen(tempBuffer) + 1 > bufferSize)
		return false;
	
	strcpy(outBuffer, tempBuffer);
	return true;
}



#pragma mark -
#pragma mark log

void GrainFTP_URL::writeLog(const char *name, int16_t indent, FILE *stream) const noexcept {
	GrainPolyString::writeLog(name ? name : "GrainFTP_URL", indent, stream);
}