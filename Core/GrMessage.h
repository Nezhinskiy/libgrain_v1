//
//  GrMessage.h
//  GrLib
//
//  Created by Roald Christesen on 12.02.16.
//

#ifndef __GrMessage_h__
#define __GrMessage_h__

#include "Gr.h"
#include "GrString.h"



class GrMessage {
	
public:
	enum class Type {
		Info = 0,
		Warning,
		Error,
		FatalError
	};

protected:
	Type mType = Type::Info;
    gr_time_t mTimeStamp = 0;
	GrString mText;
	i32_t mCode = 0;
	
public:
	GrMessage(GrMessage::Type type, i32_t code, const GrString &text) noexcept;
	~GrMessage() noexcept;

    Type type() const noexcept { return mType; }
    const char *typeName() const noexcept;
    gr_time_t timeStamp() const noexcept { return mTimeStamp; }
    GrString text() const noexcept { return mText; }
    const char *utf8() const noexcept { return mText.utf8(); }
    GrString code() const noexcept { return mCode; }
};



class GrMessageList {
	
protected:
	std::vector<GrMessage *> mMessages;

	i32_t mInfoCount = 0;
	i32_t mWarningCount = 0;
	i32_t mErrorCount = 0;
	i32_t mFatalErrorCount = 0;
	
public:
	GrMessageList() noexcept;
	~GrMessageList() noexcept;
	
	void clear() noexcept;
	
	i32_t getMessageCount() const noexcept { return (i32_t)mMessages.size(); }
	i32_t getInfoCount() const noexcept{ return mInfoCount; }
	i32_t getWarningCount() const noexcept{ return mWarningCount; }
	i32_t getErrorCount() const noexcept{ return mErrorCount + mFatalErrorCount; }
	i32_t getFatalErrorCount() const noexcept{ return mFatalErrorCount; }

	
	GrMessage *getMessage(i32_t index) const noexcept;

	void addMessage(GrMessage::Type type, i32_t code, const char *text = nullptr) noexcept;
    void addInfo(i32_t code, const char *text) noexcept { addMessage(GrMessage::Type::Info, code, text); }
    void addWarning(i32_t code, const char *text) noexcept { addMessage(GrMessage::Type::Warning, code, text); }
    void addError(i32_t code, const char *text) noexcept { addMessage(GrMessage::Type::Error, code, text); }
    void addFatalError(i32_t code, const char *text) noexcept { addMessage(GrMessage::Type::FatalError, code, text); }
};



#endif  /* __GrMessage_h__ */
