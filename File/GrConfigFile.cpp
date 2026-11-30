//
//  GrConfigFile.cpp
//  GrLib
//
//  Created by Roald Christesen on 08.12.23.
//

#include "GrConfigFile.h"



GrConfigFile::GrConfigFile(const GrString &filePath) noexcept : GrFile(filePath) {
}



GrConfigFile::~GrConfigFile() noexcept {
	
}



void GrConfigFile::print(FILE *stream) const {
    
    fprintf(stream, "%s\n", className());
    
    fprintf(stream, "  lineIndex: %d\n", mLineIndex);
    fprintf(stream, "  line: %s\n", mLine.utf8());
    fprintf(stream, "  groupName: %s\n", groupName().utf8());
    fprintf(stream, "  paramName: %s\n", mParamName.utf8());
    fprintf(stream, "  paramValue: %s\n", mParamValue.utf8());
    fprintf(stream, "  groupDepth: %d\n", mGroupDepth);
    fprintf(stream, "  errorText: %s\n", mErrorText.utf8());
    
    fprintf(stream, "  globalParams: %d\n", (i32_t)mGlobalParams.size());
    i32_t index = 0;
    for (auto &param : mGlobalParams) {
        fprintf(stream, "    %d: %s: %s\n", index, param.mName.utf8(), param.mValue.utf8());
        index++;
    }
    
    fprintf(stream, "  variables: %d\n", (i32_t)mVars.size());
    index = 0;
    for (auto &var : mVars) {
        fprintf(stream, "    %d: %s: %s\n", index, var.mName.utf8(), var.mValue.utf8());
        index++;
    }
}



GrString GrConfigFile::globalParamString(const char *paramName) noexcept {

    mLastGlobalParamExistFlag = false;

    for (auto &param : mGlobalParams) {
        if (param.mName == paramName) {
            mLastGlobalParamExistFlag = true;
            return param.mValue;
        }
    }

    return GrString::emptyString();
}



i64_t GrConfigFile::globalParamInt64(const char *paramName) noexcept {
    
    mLastGlobalParamExistFlag = false;

    for (auto &param : mGlobalParams) {
        if (param.mName == paramName) {
            mLastGlobalParamExistFlag = true;
            return param.mValue.int64();
        }
    }

    return 0;
}



r64_t GrConfigFile::globalParamReal64(const char *paramName) noexcept {
    
    mLastGlobalParamExistFlag = false;

    for (auto &param : mGlobalParams) {
        if (param.mName == paramName) {
            mLastGlobalParamExistFlag = true;
            return param.mValue.real64();
        }
    }

    return 0;
}



GrFix GrConfigFile::globalParamFix(const char *paramName) noexcept {
    
    mLastGlobalParamExistFlag = false;

    for (auto &param : mGlobalParams) {
        if (param.mName == paramName) {
             mLastGlobalParamExistFlag = true;
            return param.mValue.fix();
        }
    }

    return GrFix();
}



/**
 *  @brief Get the current group name.
 *
 *  If no group is current, the return name will be an empty string.
 */
const GrString& GrConfigFile::groupName() const noexcept {

    if (mGroupNames.empty() == false) {
        return mGroupNames.back();
    }
    else {
        return GrString::emptyString();
    }
}



bool GrConfigFile::isGroupName(const char *name) const {
    
    if (name != nullptr) {
        return groupName() == name;
    }
    else {
        return false;
    }
}



bool GrConfigFile::isParamName(const char *name) const {
    
    if (name != nullptr) {
        return mParamName == name;
    }
    else {
        return false;
    }
}



gr_err_t GrConfigFile::execute() noexcept {
    
    gr_err_t result = Gr::SUCCESS;

    try {
        startReadAscii();
        
        mLineIndex = 0;

        while (true) {
            readTrimmedLine(mLine);
            i32_t lineLength = mLine.length();
            i32_t lastCharIndex = lineLength - 1;
            
            if (mLine.find("//") == 0) {
                // Line starts with at least two slashes, it is a comment and will be ignored.
            }
            else if (mLine.find("$") == 0) {
                // Line starts with a $, it is a variable declaration.
                
                i32_t equalSignPos = mLine.find("=");
                if (equalSignPos < 0) {
                    error("Missing = sign in parameter declaration.", Gr::ERR_CONFIG_SYNTAX_ERROR);
                }
                
                GrString name, value;
                mLine.trimmedSubString(1, equalSignPos - 1, name);
                mLine.trimmedSubString(equalSignPos + 1, 10000, value);
                mVars.push_back(GrConfigValue(name, value));
            }
            else {
                i32_t curledOpenBracketPos = mLine.find("{");
                i32_t curledCloseBracketPos = mLine.find("}");
                i32_t colonPos = mLine.find(":");

                if (curledOpenBracketPos == lastCharIndex) {

                    // Line ends with curled opening bracket, a group begins.
                    
                    mGroupDepth++;

                    if (mLineAction != nullptr) {
                        GrString groupName;
                        mLine.trimmedSubString(0, curledOpenBracketPos - 1, groupName);
                        mGroupNames.push_back(groupName);
                        mCurrActionType = ActionType::OpenGroup;
                        mLineAction(this, mLineActionInfoPtr);
                    }
                    else {
                        error("Missing action to open group.", Gr::ERR_MISSING_ACTION_METHOD);
                    }
                }
                else if (curledCloseBracketPos == 0 && lineLength == 1) {
                    
                    // Line only contains a curled closing bracket, a group ends.
                    
                    if (mGroupDepth < 1) {
                        error("Missing action to set parameter.", Gr::ERR_CONFIG_GROUP_LEVEL_ERROR);
                    }

                    mGroupDepth--;

                    if (mLineAction != nullptr) {
                        mCurrActionType = ActionType::CloseGroup;
                        mLineAction(this, mLineActionInfoPtr);
                    }
                    else {
                        error("Missing action to close group.", Gr::ERR_MISSING_ACTION_METHOD);
                    }
                }
                else if (colonPos >= 0) {

                    // Line has a colon, it seems to be a parameter value.
                    
                    mLine.trimmedSubString(0, colonPos - 1, mParamName);
                    mLine.trimmedSubString(colonPos + 1, mParamValue);

                    i32_t offset = 0;
                    while (offset >= 0) {
                        offset = mParamValue.find("{$", offset);
                        if (offset >= 0) {
                            i32_t closeBracketPos = mParamValue.find("}", offset + 2);
                            if (closeBracketPos < 0) {
                                break;
                            }
                            GrString searchString;
                            mParamValue.subString(offset, closeBracketPos, searchString);
                            if (searchString.length() < 1) {
                                error("Variable name inside {&...} is missing.", Gr::ERR_CONFIG_SYNTAX_ERROR);
                            }
                            printf("searchString: %s\n", searchString.utf8());
                            for (auto &var : mVars) {
                                if (var.mName == mParamName) {
                                    mParamValue.replace(searchString, var.mValue);
                                    offset += 1;
                                    break;
                                }
                            }
                        }
                    }
                    
                    if (mGroupDepth == 0 && mGlobalParameterHandling == false) {
                        
                        // Global parameter.
                        
                        mGlobalParams.push_back(GrConfigValue(mParamName, mParamValue));
                    }
                    else if (mLineAction != nullptr) {
                        
                        // Group parameter or global parameter, if mGlobalParameterHandling is set to true.

                        mCurrActionType = ActionType::SetParam;
                        mLineAction(this, mLineActionInfoPtr);
                    }
                    else {
                        error("Missing action to set parameter.", Gr::ERR_MISSING_ACTION_METHOD);
                    }
                }
                else {
                    if (lineLength > 0) {
                        error("Unknown syntax.", Gr::ERR_CONFIG_SYNTAX_ERROR);
                    }
                }
            }

            mLineIndex++;
        }
    }
    catch (gr_err_t excValue) {
        result = excValue;
    }
    catch (const std::exception &e) {
        // Todo: Message to app
        result = Gr::ERR_FATAL;
    }

    return result;
}



void GrConfigFile::error(const char *errorText, gr_err_t errCode) {

    mErrorText.clear();

    if (errCode == Gr::ERR_PARAM_SYNTAX_ERROR) {
        mErrorText = "Syntax error in line ";
    }
    else {
        mErrorText = "Error in line ";
    }

    mErrorText.appendInt64(mLineIndex);
    mErrorText += ": ";
    mErrorText += errorText;

    Gr::exc(errCode);
}
