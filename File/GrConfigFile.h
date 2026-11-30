//
//  GrConfigFile.hpp
//  GrLib
//
//  Created by Roald Christesen on 08.12.23.
//

#ifndef __GrConfigFile_h__
#define __GrConfigFile_h__

#include "Gr.h"
#include "GrFile.h"
#include "GrDimension.h"



class GrConfigFile;



typedef void (*GrConfigFileLineAction)(GrConfigFile *file, void *infoPtr);



struct GrConfigValue {

    GrString mName;
    GrString mValue;
    
    GrConfigValue(const GrString &name, const GrString &value) {
        mName = name;
        mValue = value;
        mValue.removeStringDoubleQuotes();
    }
};



class GrConfigFile : public GrFile {
    
public:
    enum class ActionType {
        Nothing = 0,
        OpenGroup,
        CloseGroup,
        SetParam
    };

protected:
    i32_t mLineIndex = -1;
    GrString mLine;
    std::vector<GrString> mGroupNames;
    GrString mParamName;
    GrString mParamValue;
    i32_t mGroupDepth = 0;
    bool mGlobalParameterHandling = false;
    
    std::vector<GrConfigValue> mVars;
    std::vector<GrConfigValue> mGlobalParams;

    GrString mErrorText;
    
    GrConfigFileLineAction mLineAction = nullptr;
    void *mLineActionInfoPtr = nullptr;
    ActionType mCurrActionType = ActionType::Nothing;
    bool mLastGlobalParamExistFlag = false;

    
public:
    GrConfigFile(const GrString &filePath) noexcept;
    ~GrConfigFile() noexcept;
    
    virtual const char *className() const noexcept override { return "GrConfigFile"; }

    virtual void print(FILE *stream = stdout) const override;


    void enableGlobalParameterHandling() noexcept { mGlobalParameterHandling = true; }

    i32_t lineNumber() const noexcept { return mLineIndex; }
    GrString line() const noexcept { return mLine; }
    const GrString& groupName() const noexcept;
    bool isGroupName(const char *name) const;
    i32_t groupDepth() const noexcept { return mGroupDepth; }
    const GrString& paramName() const noexcept { return mParamName; }
    bool isParamName(const char *name) const;
    GrString paramValue() const noexcept { return mParamValue; }
    i32_t varCount() const noexcept { return (i32_t)mVars.size(); }
    GrString errorText() const noexcept { return mErrorText; }
    ActionType actionType() const noexcept { return mCurrActionType; }

    GrString globalParamString(const char *paramName) noexcept;
    i32_t globalParamInt32(const char *paramName) noexcept { return (i32_t)globalParamInt64(paramName); }
    i64_t globalParamInt64(const char *paramName) noexcept;
    r64_t globalParamReal64(const char *paramName) noexcept;
    GrFix globalParamFix(const char *paramName) noexcept;
    bool lastGlobalParamExists() { return mLastGlobalParamExistFlag; }
    
    void setLineAction(GrConfigFileLineAction action, void *infoPtr) noexcept {
        mLineAction = action;
        mLineActionInfoPtr = infoPtr;
    }
    
    gr_err_t execute() noexcept;
    
    void error(const char *errorText, gr_err_t errCode);
};



#endif  /* __GrConfigFile_h__ */
