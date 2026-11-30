//
//  GrDataFile.h
//  GrLib
//
//  Created by Roald Christesen on 22.03.13.
//

#ifndef __GrDataFile_h__
#define __GrDataFile_h__

#include "Gr.h"
#include "GrFile.h"
#include "GrFix.h"
#include "GrVec2.h"
#include "GrVec3.h"
#include "GrRangeRect.h"
#include "GrString.h"
#include "GrCSVString.h"
#include "GrMessage.h"



class GrMD5;
class GrRGB;
class GrFont;
class GrDataFile;



class GrDataFileClassInfo {
    
public:
    GrString mName;
    i32_t mDepth = -1;
    bool mHasSubClass = false;
    i32_t mLineCount = 0;
    
    void init() {
        mDepth = -1;
        mHasSubClass = false;
        mLineCount = 0;
    }
    
    bool mustBreak() { return mHasSubClass || mLineCount > 0; }
};



class GrDataFile : public GrFile {
	
public:

    enum {
        MAX_CLASS_DEPTH = 64
    };
    
    enum class ReadMode {
        Undefined = 0,
        GlobalName,
        GlobalValue,
        Class,
        ClassName,
        Property,
        PropertyValue
    };
    	
    enum class ReadResultType {
        Empty = 0,
        GlobalValue,
        Class,
        Property,
        NamedProperty,
        ClassEnd
    };
    
	enum class WriteCommand {
		None = 0,
		Comment,
		ClassBegin,
		ClassEnd,
        Key,
		Value,
		ArrayBegin,
		ArrayValue,
		ArrayEnd
	};

private:
    
    GrString mValue;
    GrString mKey;     // For key/value pairs
    ReadMode mReadMode = ReadMode::Undefined;
    bool mWriteListMode = false;
    i32_t mListIndex = 0;
    
    bool mStringMode = false;
    bool mStringEscapeMode = false;
    WriteCommand mLastWriteCommand = WriteCommand::None;
    
    GrMessageList *mMessageList = nullptr;  // TODO: Needed?
    
    i32_t mClassDepth = -1;
    GrDataFileClassInfo mClassInfo[MAX_CLASS_DEPTH];

public:
    GrDataFile(const GrString &filePath, Mode mode, bool canOverwrite = false);
	~GrDataFile() noexcept;

    virtual const char *className() const noexcept override { return "GrDataFile"; }

    
    ReadResultType readNext();

    GrString *valueStringPtr() noexcept { return &mValue; }
    const char *valueUTF8() noexcept { return mValue.utf8(); }

    GrString *keyStringPtr() noexcept { return &mKey; }
    const char *keyUTF8() noexcept { return mKey.utf8(); }

    i32_t compareValueUTF8(const char *str) noexcept { return strcmp(mValue.utf8(), str); }
    
    r32_t valueAsReal32() noexcept { return (r32_t)strtod(mValue.utf8(), nullptr); }
    r64_t valueAsReal64() noexcept { return strtod(mValue.utf8(), nullptr); }
    i32_t valueAsInt32() noexcept { return (i32_t)strtol(mValue.utf8(), nullptr, 10); }
    i64_t valueAsInt64() noexcept { return strtol(mValue.utf8(), nullptr, 10); }

    i32_t classDepth() noexcept { return mClassDepth; }

/*
 TODO:!!!!
	bool checkFileType(const char *typeName) noexcept {
		if (typeName) {
			if (readNext()) {
				if (getReadType() == ReadType::Value)
					return strcmp(mName.getUTF8(), "#GrainFile") == 0 && strcmp(mValue.getUTF8(), typeName) == 0;
			}
		}
		return false;
	}
*/

    /*
     TODO:!!!!
	bool getCompact() noexcept { return mCompactWriteMode; }
	bool setCompact(bool mode) noexcept {
		bool result = mCompactWriteMode;
		if (mCompactWriteMode != mode) {
			mCompactWriteMode = mode;
			mLastWriteCommand = WriteCommand::None;
		}
		return result;
	}
	bool compact() noexcept { return setCompact(true); }
	bool loose() noexcept { return setCompact(false); }
*/
	virtual void writeNewLine() override {
		GrFile::writeNewLine();
        if (mClassDepth >= 0) {
            mClassInfo[mClassDepth].mLineCount++;
        }
	}

    void writeComment(const char *comment);
	void writeClass(const GrString &className);
	void writeClassEnd();
/*

	void writeArray(const char *name);
	void writeArrayValue(const char *value, char delimiter = 0);
	void writeArrayInt32(i32_t value);
	void writeArrayEnd();
*/
	static GrDataFile *openReadableFile(const GrString &filePath) noexcept;
	static GrDataFile *createWriteableFile(const GrString &filePath, bool canOverwrite = false) noexcept;
};


#endif  /* __GrDataFile_h__ */
