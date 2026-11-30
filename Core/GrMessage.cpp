//
//  GrMessage.cpp
//  GrLib
//
//  Created by Roald Christesen on 12.02.16.
//

#include "GrMessage.h"



/*
 *  GrMessage
 *
 ********************************************************************************/


GrMessage::GrMessage(GrMessage::Type type, i32_t code, const GrString &text) noexcept {

	mType = type;
    mText = text;
	mCode = code;
	mTimeStamp = Gr::timeStamp();
}



GrMessage::~GrMessage() noexcept {
    
}



const char *GrMessage::typeName() const noexcept {
	
	static const char *names[] = { "Info", "Warning", "Error", "Fatal Error" };
	return (mType < Type::Info || mType > Type::FatalError) ? "Message" : names[(i32_t)mType];
}



/*
 *	GrMessageList
 *
 ********************************************************************************/


GrMessageList::GrMessageList() noexcept {
}


GrMessageList::~GrMessageList() noexcept {

	clear();
}



void GrMessageList::clear() noexcept {

	for (auto &m : mMessages) {
		delete m;
	}
	
	mMessages.clear();
	
	mInfoCount = 0;
	mWarningCount = 0;
	mErrorCount = 0;
	mFatalErrorCount = 0;
}



GrMessage *GrMessageList::getMessage(i32_t index) const noexcept {

	return index < 0 || index >= (i32_t)mMessages.size() ? nullptr : mMessages[index];
}



void GrMessageList::addMessage(GrMessage::Type type, gr_err_t code, const char *text) noexcept {

	GrMessage *message = new GrMessage(type, code, text);
	mMessages.push_back(message);
}
