//
//  GrDataFile.cpp
//  GrLib
//
//  Created by Roald Christesen on 22.03.13.
//

#include "GrDataFile.h"
#include "GrSHA256.h"
#include "GrColor.h"
#include "GrFont.h"
#include "GrString.h"
#include "GrApp.h"



GrDataFile::GrDataFile(const GrString &filePath, Mode mode, bool canOverwrite)
: GrFile(filePath, mode, canOverwrite) {

    mMessageList = new GrMessageList();
}



GrDataFile::~GrDataFile() noexcept {

    delete mMessageList;
}



GrDataFile::ReadResultType GrDataFile::readNext() {
    
    /*
     
     */

	i32_t symbolLength = 0;
    i32_t index = 0;
    bool run = true;
    

    bool skipWhiteSpace = true;
    

    do {
        symbolLength = readUTF8Symbol();
        if (index == 0) {
            mValue.clear();
        }
  
        printf("GrDataFile::readNext index = %d, %c, mStringMode = %d, mStringEscapeMode = %d, symbolLength = %d\n", index, _mUTF8Buffer[0], mStringMode, mStringEscapeMode, symbolLength);

        
        bool appendFlag = symbolLength > 1;

        if (symbolLength == 1) {

            switch (_mUTF8Buffer[0]) {
                case '#':
                    mReadMode = ReadMode::GlobalName;
                    mValue.clear();
                    break;

                case '=':
                    if (mReadMode == ReadMode::GlobalName) {
                        mKey = mValue;
                        mReadMode = ReadMode::GlobalValue;
                        mValue.clear();
                    }
                    else if (mReadMode == ReadMode::Property) {
                        mKey = mValue;
                        mReadMode = ReadMode::PropertyValue;
                        mValue.clear();
                    }
                    break;
                    
                case '{':
                    mClassDepth++;
                    mReadMode = ReadMode::Class;
                    mValue.clear();
                    break;

                case '}':
                    mClassDepth--;
                    printf("GrDataFile::readNext return ClassEnd\n");
                    return ReadResultType::ClassEnd;
                    // run = false;
                    break;

                case '"':
                    if (!mStringMode)
                        mStringMode = true;
                    else {
                        if (mStringEscapeMode) {
                            appendFlag = true;
                            mStringEscapeMode = false;
                        }
                        else
                            mStringMode = false;
                    }
                    break;

                case '\\':
                    if (mStringMode)
                        mStringEscapeMode = true;
                    break;

                case ' ':	// Space
                case '\t':	// Tab
                case '\n':	// Newline
                case '\r':	// Return
                    if (mStringMode) {
                        appendFlag = true;
                        break;
                    }
                    if (index == 0) {
                        appendFlag = false;
                        skipWhiteSpace = true;
                        break;
                    }
                    if (mReadMode == ReadMode::ClassName || mReadMode == ReadMode::Property || mReadMode == ReadMode::PropertyValue)
                        run = false;
                    break;

                case ',':
                    run = false;
                    break;

                case ':':
                    run = false;
                    break;

                case '[':
                    run = false;
                    break;

                case ']':
                    run = false;
                    break;

                default:
                    if (mReadMode == ReadMode::Class)
                        mReadMode = ReadMode::ClassName;
                    appendFlag = true;
                    break;
            }
        }
        
        if (appendFlag) {
            // printf("append %s - length = %zu, %d, %d\n", _mUTF8Buffer, strlen(_mUTF8Buffer), (u8_t)_mUTF8Buffer[0], (u8_t)_mUTF8Buffer[1]);
            mValue.append(_mUTF8Buffer);
        }

        index++;

    } while (run);


    if (mReadMode == ReadMode::GlobalValue) {
        printf("GrDataFile::readNext return GlobalValue\n");
        return ReadResultType::GlobalValue;
    }

    if (mReadMode == ReadMode::ClassName) {
        mReadMode = ReadMode::Property;
        printf("GrDataFile::readNext return ClassName\n");
        return ReadResultType::Class;
    }

    if (mReadMode == ReadMode::Property) {
        if (mValue.length() > 0) {
            printf("GrDataFile::readNext return Property\n");
            return ReadResultType::Property;
        }
    }
    else if (mReadMode == ReadMode::PropertyValue) {
        mReadMode = ReadMode::Property;
        if (mValue.length() > 0) {
            printf("GrDataFile::readNext return PropertyValue\n");
            return ReadResultType::NamedProperty;
        }
    }
    
	return ReadResultType::Empty;
}







void GrDataFile::writeComment(const char *comment) {
/*
	if (mCompactWriteMode) {
		switch (mLastWriteCommand) {
			case WriteCommand::Comment:
				writeNewLine();
				writeIndent();
				writeStr("// ");
				break;

			case WriteCommand::Value:
			case WriteCommand::Class:
			case WriteCommand::Array:
				writeStr(" // ");
				break;

			default:
				writeIndent();
				writeStr(" // ");
				break;
		}
	}
	else {
		writeNewLine();
		writeIndent();
		writeStr("// ");
	}

	if (comment)
		writeStr(comment);

	mLastWriteCommand = WriteCommand::Comment;
 */
}



void GrDataFile::writeClass(const GrString &className) {

    if (mClassDepth >= MAX_CLASS_DEPTH - 1)
        GR_THROW(Gr::ERR_FILE_CLASS_DEPTH_OVERFLOW);

    if (!mOpenLineMode)
        writeIndent();
    
    writeString(className);
    
    if (mOpenLineMode) {
        writeStr(" { ");
    }
    else {
        writeStr(" {");
        writeNewLine();
    }
    
    mLastWriteCommand = WriteCommand::ClassBegin;

    mIndent++;
    mClassDepth++;
    if (mClassDepth < 0)
        GR_THROW(Gr::ERR_FILE_CLASS_DEPTH_ERROR);

    mClassInfo[mClassDepth].init();
    mClassInfo[mClassDepth].mName = className;
    mClassInfo[mClassDepth].mDepth = mClassDepth;
}



void GrDataFile::writeClassEnd() {

    if (mClassDepth < 0)
        GR_THROW(Gr::ERR_FILE_CLASS_DEPTH_ERROR);

    mIndent--;
    if (mOpenLineMode) {
        writeStr(" }");
    }
    else {
        writeIndent();
        writeStr("}");
    }

    writeNewLine();

    mLastWriteCommand = WriteCommand::ClassEnd;
    mClassDepth--;
}




/*
void GrDataFile::writeArray(const char *name) {
	writeNewLine();
	writeIndent();

	if (name)
		writeStr(name);
	writeStr(" [");

	indentRight();
	mLastWriteCommand = WriteCommand::Array;
	mOneLineMode = true;
 
}
*/

/*
void GrDataFile::writeArrayValue(const char *value, char delimiter) {
     switch (mLastWriteCommand) {
		case WriteCommand::ArrayValue:
		case WriteCommand::Array:
			writeStr(" ");
			break;

		default:
			// TODO: Error
			break;
	}

	if (delimiter)
		writeChar(delimiter);
	if (value)
		writeStr(value);
	if (delimiter)
		writeChar(delimiter);

	mLastWriteCommand = WriteCommand::ArrayValue;
}
*/

/*
void GrDataFile::writeArrayInt32(i32_t value) {

	char buffer[100];
	sprintf(buffer, "%d", value);
	writeArrayValue(buffer);
}
*/

/*
void GrDataFile::writeArrayEnd() {
	if (mLastWriteCommand != WriteCommand::Array && mLastWriteCommand != WriteCommand::ArrayValue)
		GR_THROW(Gr::ERR_FATAL);	// TODO: Use correct Error code

	indentLeft();

	if (mOneLineMode) {
		if (mLastWriteCommand == WriteCommand::Array)
			writeStr("]");
		else
			writeStr(" ]");
	}
	else {
		writeNewLine();
		writeIndent();
		writeStr("]");
	}
	
	mLastWriteCommand = WriteCommand::ArrayClosed;
	mOneLineMode = false;
}
*/


GrDataFile *GrDataFile::openReadableFile(const GrString &filePath) noexcept {
	
	GrDataFile *file = nullptr;
	try {
		file = new GrDataFile(filePath, GrFile::Mode::ReadBinary);
	}
	catch (...) {
		delete file;
        file = nullptr;
	}

	return file;
}



GrDataFile *GrDataFile::createWriteableFile(const GrString &filePath, bool canOverwrite) noexcept {

	GrDataFile *file = nullptr;
	try {
        file = new GrDataFile(filePath, GrFile::Mode::WriteBinary);
	}
	catch (...) {
		delete file;
        file = nullptr;
	}

	return file;
}
