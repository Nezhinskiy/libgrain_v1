//
//  GrParamSetupData.h
//  GrLib
//
//  Created by Roald Christesen on 11.03.20.
//

/**
 *  @brief Parameter Setup Data.
 *
 *  GrParamSetupData manages data for individual parameters, representing precise values within a specific range.
 *  Each parameter is identified by an ID and can optionally have a name for identification.
 *  This class facilitates the management of parameters with defined ranges and specific steps.
 */


#ifndef __GrParamSetupData_h__
#define __GrParamSetupData_h__

#include "Gr.h"
#include "GrFix.h"
#include "GrVec2.h"
#include "GrFile.h"


class GrFile;


class GrParamSetupData {

public:
	i32_t mUid = -1;				//!< Unique parameter id, must be >= 0
	const char *mName = nullptr;	//!< Unique name, used to identify a parameter, used as parameter name in files
    GrFix mDefault = 0;             //!< Default value
	GrFix mMin = 0;					//!< Minimum value
	GrFix mMax = 1;					//!< Maximum value
	GrFix mOffset = 0;				//!< Center value, used for graphical representations, user inteface etc.
	i32_t mPrecision = 0;			//!< Number of fractional digits
	GrFix mStep = 1;
	GrFix mBigStep = 10;

public:
	bool isValidUid() noexcept { return mUid >= 0; }

	static GrParamSetupData *paramSetupDataByName(GrParamSetupData *table, const char *name) {
		for (i32_t i = 0; table[i].mUid >= 0; i++) {
			if (strcmp(table[i].mName, name) == 0) {
				return &table[i];
			}
		}
		return nullptr;
	}
    
    static GrParamSetupData *paramSetupByUid(GrParamSetupData *table, i32_t id) {
        for (i32_t i = 0; table[i].mUid >= 0; i++) {
            if (table[i].mUid == id) {
                return &table[i];
            }
        }
        return nullptr;
    }

    void writeLineToDataFile(GrFile *file, const GrFix &value) {
        if (file) {
            if (value != mDefault) {
                file->writeLineFix(mName, value);
            }
        }
    }

};



class GrParamGroup {
    
protected:
    i32_t mParamCount = 0;
    GrParamSetupData *_mParamSetupData = nullptr;
    GrFix *mParamValues = nullptr;

public:
    GrParamGroup(GrParamSetupData *data) noexcept {
        mParamCount = 0;
        _mParamSetupData = data;
        if (data) {
            while (data[mParamCount].mUid >= 0) {
                mParamCount++;
            }
            mParamValues = (GrFix *)malloc(sizeof(GrFix) * mParamCount);
            resetParams();
        }
    }
    
    ~GrParamGroup() noexcept {
        free(mParamValues);
    }
    
    i32_t length() const noexcept { return mParamCount; }

    GrParamSetupData *paramSetupDataAtIndex(i32_t index) const noexcept {
        if (_mParamSetupData && index >= 0 && index < mParamCount) {
            return &_mParamSetupData[index];
        }
        else {
            return nullptr;
        }
    }

    void resetParams() noexcept {
        for (i32_t i = 0; i < mParamCount; i++) {
            mParamValues[i] = _mParamSetupData[i].mDefault;
        }
    }
    
    bool isParamAtIndexDefault(i32_t index) const noexcept {

        if (auto param = paramSetupDataAtIndex(index)) {
            return mParamValues[index] == param->mDefault;
        }

        // TODO: Coming here is an error. Save errors for debugging!

        return false;
    }

    
    i32_t countNonDefault() const noexcept {
        i32_t n = 0;
        for (i32_t i = 0; i < mParamCount; i++) {
            if (mParamValues[i] != _mParamSetupData[i].mDefault)
                n++;
        }
        return n;
    }
    
    
    bool setParamByName(const char *name, const char *value) noexcept {
        if (auto p = GrParamSetupData::paramSetupDataByName(_mParamSetupData, name)) {
            GrFix newValue(value);
            if (newValue != mParamValues[p->mUid]) {
                mParamValues[p->mUid] = newValue;
                return true;
            }
        }
        return false;
    }
    
    void writeAllParams(GrFile *file) {
        if (file && file->canWrite()) {
            for (i32_t i = 0; i < mParamCount; i++) {
                if (mParamValues[i] != _mParamSetupData[i].mDefault)
                    file->writeLineFix(_mParamSetupData[i].mName, mParamValues[i]);
            }
        }
    }
    
    bool boolValue(i32_t index) const noexcept {
        return (mParamValues != nullptr && index >= 0 && index < mParamCount) ? (bool)mParamValues[index].int32() : false;
    }
    
    i32_t intValue(i32_t index) const noexcept {
        return (mParamValues != nullptr && index >= 0 && index < mParamCount) ? mParamValues[index].int32() : 0;
    }
    
    r64_t realValue(i32_t index) const noexcept {
        return (mParamValues != nullptr && index >= 0 && index < mParamCount) ? mParamValues[index].real64() : 0;
    }
    
    GrFix fixValue(i32_t index) const noexcept {
        return (mParamValues != nullptr && index >= 0 && index < mParamCount) ? mParamValues[index] : GrFix(0);
    }
    
    bool setParamBool(i32_t index, bool value) noexcept {
        return setParamInt(index, (i32_t)value);
    }
    
    bool setParamInt(i32_t index, i32_t value) noexcept {
        if (mParamValues != nullptr && index >= 0 && index < mParamCount) {
            GrParamSetupData *sud = &_mParamSetupData[index];
            i32_t min = sud->mMin.int32();
            i32_t max = sud->mMax.int32();
            if (mParamValues[index].setInt32(value < min ? min : (value > max ? max : value))) {
                return true;
            }
        }
        return false;
    }
    
    bool setParamReal(i32_t index, r64_t value) noexcept {
        if (mParamValues != nullptr && index >= 0 && index < mParamCount) {
            GrParamSetupData *sud = &_mParamSetupData[index];
            r64_t min = sud->mMin.real64();
            r64_t max = sud->mMax.real64();
            if (mParamValues[index].setReal64(value < min ? min : (value > max ? max : value))) {
                return true;
            }
        }
        return false;
    }
    
    bool setParamFix(i32_t index, const GrFix &value) noexcept {
        if (mParamValues != nullptr && index >= 0 && index < mParamCount) {
            GrParamSetupData *sud = &_mParamSetupData[index];
            GrFix min = sud->mMin;
            GrFix max = sud->mMax;
            if (mParamValues[index].set(value < min ? min : (value > max ? max : value))) {
                return true;
            }
        }
        return false;
    }
    
    
    static i32_t countNonDefault(GrParamGroup *pg) noexcept {
        return pg ? pg->countNonDefault() : 0;
    }

    static void writeAllParams(GrParamGroup *pg, GrFile *file) {
        if (pg) { pg->writeAllParams(file); }
    }

    static bool boolValue(GrParamGroup *pg, i32_t index) noexcept {
        return pg ? pg->boolValue(index) : false;
    }
    
    static i32_t intValue(GrParamGroup *pg, i32_t index) noexcept {
        return pg ? pg->intValue(index) : 0;
    }
    
    static r64_t realValue(GrParamGroup *pg, i32_t index) noexcept {
        return pg ? pg->realValue(index) : 0;
    }
    
    static GrFix fixValue(GrParamGroup *pg, i32_t index) noexcept {
        return pg ? pg->fixValue(index) : 0;
    }
    
    
    static bool setParamBool(GrParamGroup *pg, i32_t index, bool value) noexcept {
        return setParamInt(pg, index, (i32_t)value);
    }

    static bool setParamInt(GrParamGroup *pg, i32_t index, i32_t value) noexcept {
        return pg ? pg->setParamInt(index, value) : false;
    }

    static bool setParamReal(GrParamGroup *pg, i32_t index, r64_t value) noexcept {
        return pg ? pg->setParamReal(index, value) : false;
    }

    static bool setParamFix(GrParamGroup *pg, i32_t index, const GrFix &value) noexcept {
        return pg ? pg->setParamFix(index, value) : false;
    }
    
    static bool setParamByName(GrParamGroup *pg, const char *name, const char *value) noexcept {
        return pg ? pg->setParamByName(name, value) : false;
    }
};


#endif  /* __GrParamSetupData_h__ */
