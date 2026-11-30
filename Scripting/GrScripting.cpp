//
//  GrScripting.mm
//  GrLib
//
//  Created by Roald Christesen on 03.10.17.
//
//

#include "Gr.h"
#include "GrApp.h"
#include "GrMessage.h"
#include "GrScripting.h"
#include "GrMusicSegment.h"
#include "GrModularSynth.h"
#include "GrSynthModule.h"
#include "GrAudio.h"
#include "GrSignal.h"
#include "GrFix.h"
#include "GrNumberSeries.h"

#include <stdio.h>
#include <iostream>
#include <streambuf>
#include <stdlib.h>
#include <string>
#include <sstream>
#include <fstream>


void *GrScripting::_gContextPtr[MAX_SCRIPTS] = { nullptr };
i32_t GrScripting::_gContextUID[MAX_SCRIPTS] = { -1 };



GrScripting::GrScripting() noexcept {

    mPtr = nullptr;
    for (i32_t i = 0; i < MAX_SCRIPTS; i++) {
        if (_gContextPtr[i] == nullptr) {
            mPtr = _gContextPtr[i] = this;
            mUid = _gContextUID[i] = i;
            break;
        }
    }
    
    mMessageList = new GrMessageList();
    
    for (i32_t i = 0; i < MUSIC_NOTE_COUNT; i++) {
        mMusicNotes[i].reset();
    }
}



GrScripting::~GrScripting() noexcept {
    
    delete mMessageList;
    
    if (isContextUID(mUid)) {
        _gContextPtr[mUid] = nullptr;
        _gContextUID[mUid] = -1;
    }
}



gr_err_t GrScripting::luaRun(const GrString &dirPath, const GrString &fileName) noexcept {
	
	gr_err_t result = Gr::SUCCESS;

	try {
        GrString filePath = dirPath;
        filePath += "/";
        filePath += fileName;
		result = luaRun(filePath);
	}
	catch (gr_err_t excValue) {
		
		result = excValue;
	}
	
	return result;
}




gr_err_t GrScripting::luaRun(const GrString &filePath) noexcept {
	
	gr_err_t result = Gr::SUCCESS;
    
    clearMessages();
    
    
    try {

        Gr::exc(mUid < 0 || mUid >= MAX_SCRIPTS, ERR_UID_OUT_OF_RANGE);
		
		if (mMustInit) {

            mLuaVM = luaL_newstate();
            luaL_openlibs(mLuaVM);
            

            lua_register(mLuaVM, "grainVersion", _grLua_grainVersion);

            lua_register(mLuaVM, "print", _grLua_print);

            // Math, random
            lua_register(mLuaVM, "random", _grLua_random);
            lua_register(mLuaVM, "randomInt", _grLua_randomInt);
            lua_register(mLuaVM, "randomDist", _grLua_randomDist);
            lua_register(mLuaVM, "shuffle", _grLua_shuffle);
            lua_register(mLuaVM, "chance", _grLua_chance);
            lua_register(mLuaVM, "perNoergaardNumber", _grLua_perNoergaardInfinitNumber);

            // Music
            lua_register(mLuaVM, "musicNoteLength", _grLua_musicNoteLength);
            lua_register(mLuaVM, "musicConnectNotes", _grLua_musicConnectNotes);
            lua_register(mLuaVM, "musicInScale", _grLua_musicInScale);
            lua_register(mLuaVM, "musicAddNote", _grLua_musicAddNote);
            lua_register(mLuaVM, "musicSetNote", _grLua_musicSetNote);
            lua_register(mLuaVM, "musicClearSegment", _grLua_musicClearSegment);
            lua_register(mLuaVM, "musicDeselectAllNotes", _grLua_musicDeselectAllNotes);

            lua_register(mLuaVM, "createSynth", _grLua_createSynth);
            lua_register(mLuaVM, "setSynth", _grLua_setSynth);
            lua_register(mLuaVM, "addSynthModule", _grLua_addSynthModule);
            lua_register(mLuaVM, "addSynthWire", _grLua_addSynthWire);
            lua_register(mLuaVM, "musicRenderNote", _grLua_musicRenderNote);


            // Signal
            lua_register(mLuaVM, "createSignal", _grLua_createSignal);
            lua_register(mLuaVM, "setSignal", _grLua_setSignal);
            lua_register(mLuaVM, "saveSignal", _grLua_saveSignal);
            lua_register(mLuaVM, "setSignalSample", _grLua_setSignalSample);

            
            mMustInit = false;
		}
		
        _lua_setGlobal(mLuaVM, "__grainContextUID", _gContextUID[mUid]);    // Tode: Check!

        
        if (int err = luaL_dofile(mLuaVM, filePath.utf8()) != LUA_OK) {

            const char *errorMessage = lua_tostring(mLuaVM, -1);
            if (errorMessage) {
                // Print or handle the error message
                std::cerr << "Lua error: " << errorMessage << std::endl;
            }

            lua_pop(mLuaVM, 1); // Pop the error message from the stack
        }

        printMessages();
        
        lua_close(mLuaVM);
        
        mLuaVM = nullptr;
        
	}
	catch (gr_err_t excValue) {
        printf("Exception: %d, mUid = %d\n", excValue, mUid);
		result = excValue;
	}
	
	return result;
}



// Functions in Lua


int GrScripting::_grLua_print(lua_State* l) {

    int nargs = lua_gettop(l);
    fputs("Lua out: ", stdout);
    for (int i = 1; i <= nargs; i++) {
        if (lua_isstring(l, i)) {
            const char *str = lua_tostring(l, i);
            if (i > 1)
                fputs(", ", stdout);
            fputs(str, stdout);
        }
        else {
            // Do something with non-strings here...
        }
    }
    fputs("\n", stdout);

    return 0;
}


int GrScripting::_grLua_call(lua_State *l, GrLuaFunc func) {

    i32_t result = 0;
    
    if (func) {
        if (GrScripting *context = getContext(l)) {
            result = (context->*(func))(l) == Gr::SUCCESS;
        }
    }

    return _lua_pushInt32(l, result);
}



int GrScripting::_grLua_musicSegmentFunction(lua_State *l, MusicFunctionType type) {

    int result = Gr::SUCCESS;

    try {
        GrScripting *context = getContext(l);
        Gr::exc(!context, Gr::ERR_SPECIFIC);
            
        GrMusicSegment *musicSegment = context->mMusicSegment;
        Gr::exc(!musicSegment, Gr::ERR_SPECIFIC);


        switch (type) {
            case MusicFunctionType::ClearSegment: musicSegment->clearAll(); break;
            case MusicFunctionType::DeselectAllNotes: musicSegment->deselectAllNotes(); break;
        }
    }
    catch (gr_err_t excValue) {
        result = excValue;
    }
    
    return result;
}



int GrScripting::_grLua_musicConnectNotes(lua_State *l) {

    i32_t result = 0;
    if (GrScripting *context = getContext(l)) {
        context->mConnectNotesFlag = _lua_toBool(l, 1);
        result = 1;
    }
    
    return _lua_pushInt32(l, result);
}






int GrScripting::_grLua_musicNoteLength(lua_State *l) {

    i64_t result = GR_NOTE_LENGTH_WHOLE;
    
    i32_t argN = lua_gettop(l);
    switch (argN) {

        case 1:
            result *= _lua_toReal64(l, 1);
            break;

        case 2:
            {
                r64_t a = _lua_toReal64(l, 1);
                r64_t b = _lua_toReal64(l, 2);
                result = a * GR_NOTE_LENGTH_WHOLE / b;
            }
            break;
    }

    return _lua_pushInt64(l, result);
}



int GrScripting::_grLua_musicInScale(lua_State *l) {

    r64_t result = 60.0;    // Middle C

    if (lua_isnumber(l, 1) && lua_istable(l, 2)) {

        r64_t inputPitch = _lua_toReal64(l, 1);
        i32_t scaleLength = (i32_t)lua_rawlen(l, 2);

        r64_t minDelta = FLT_MAX;
        for (i32_t i = 1; i <= scaleLength; i++) {
            lua_rawgeti(l, 2, i);
            r64_t scalePitch = _lua_toReal64(l, -1);
            i64_t scaleIntPitch = (i64_t)scalePitch;
            r64_t delta = scalePitch - scaleIntPitch;
            i64_t offs = scaleIntPitch % 12;
            
            r64_t p = offs + delta;
            for (i32_t j = 0; j < 127; j += 12) {
                p += 12.0;
                r64_t delta = std::fabs(inputPitch - p);
                if (delta < minDelta) {
                    minDelta = delta;
                    result = p;
                }
            }
        }
    }

    return _lua_pushReal64(l, result);
}

    
    
int GrScripting::_grLua_random(lua_State *l) {

    r32_t result = 0.0f;
    r32_t min = 0.0f, max = FLT_MAX;

    i32_t argN = lua_gettop(l);
    switch (argN) {

        case 0:
            result = Gr::random();
            break;

        case 1:
            max = _lua_toReal64(l, 1);
            result = Gr::random(max);
            break;
            
        case 2:
            min = _lua_toReal64(l, 1);
            max = _lua_toReal64(l, 2);
            result = Gr::random(min, max);
            break;
    }

    return _lua_pushReal64(l, result);
}



int GrScripting::_grLua_randomInt(lua_State *l) {

    i32_t result = 0;
    i32_t min = 0, max = GR_MAX_I32;

    i32_t argN = lua_gettop(l);
    switch (argN) {

        case 0:
            result = Gr::randomInt32();
            break;

        case 1:
            max = _lua_toInt32(l, 1);
            result = Gr::randomInt32(max);
            break;
            
        case 2:
            min = _lua_toInt32(l, 1);
            max = _lua_toInt32(l, 2);
            result = Gr::randomInt32(min, max);
            break;
    }

    return _lua_pushInt32(l, result);
}



int GrScripting::_grLua_randomDist(lua_State *l) {

    r32_t center = 0.0f, width = 1.0f;

    i32_t argN = lua_gettop(l);
    switch (argN) {

        case 1:
            width = _lua_toReal64(l, 1);
            break;

        case 2:
            center = _lua_toReal64(l, 1);
            width = _lua_toReal64(l, 2);
            break;
    }

    return _lua_pushReal64(l, center + Gr::random(-width, width));
}



int GrScripting::_grLua_shuffle(lua_State *l) {

    r64_t result = 0.0;

    if (lua_istable(l, 1)) {
        i32_t len = (i32_t)lua_rawlen(l, 1);
        i32_t index = Gr::randomInt32(1, len);
        lua_rawgeti(l, 1, index);
        result = _lua_toReal64(l, -1);
    }

    return _lua_pushReal64(l, result);
}



int GrScripting::_grLua_chance(lua_State *l) {

    bool result = false;

    i32_t argN = lua_gettop(l);
    switch (argN) {

        case 0:
            result = Gr::chance();
            break;

        case 1:
            result = Gr::chance(_lua_toReal64(l, 1));
            break;
    }

    return _lua_pushBool(l, result);
}



int GrScripting::_grLua_perNoergaardInfinitNumber(lua_State *l) {
    
    i32_t result = false;

    i32_t argN = lua_gettop(l);
    switch (argN) {

        case 0:
            lua_pushstring(l, "perNoergaardInfinitNumber: Missing argument index.");
            return lua_error(l);    // Return Lua's error code
            break;

        case 1:
            result = GrNumberSeries::perNoergaardInfinitNumber(_lua_toInt32(l, 1));
            break;
    }

    return _lua_pushInt32(l, result);
}



void GrScripting::musicResetNote(i32_t index) noexcept {
    
    if (musicIsNoteIndex(index))
        mMusicNotes[index].reset();
}



i32_t GrScripting::musicAddNote(lua_State *l) noexcept {
    
    i32_t errCode = Gr::SUCCESS;

    try {
        Gr::exc(!mMusicSegment, Gr::ERR_SPECIFIC);

        i32_t argN = lua_gettop(l);

        i32_t noteIndex = 0;
        if (argN >= 1)
            noteIndex = _lua_toInt32(l, 1);

        GrMusicNote *note = musicGetNote(noteIndex);
        Gr::exc(!note, Gr::ERR_SPECIFIC);

        musicSetLastSegmentNote(mMusicSegment->addNote(note));
    }
    catch (gr_err_t excValue) {
        errCode = excValue;
    }

    return errCode;
}



i32_t GrScripting::musicSetNote(lua_State *l) noexcept {
    
    i32_t errCode = Gr::SUCCESS;

    try {
        Gr::exc(!mMusicSegment, Gr::ERR_SPECIFIC);

        i32_t argN = lua_gettop(l);
        Gr::exc(argN < 3, ERR_LUA_ARGUMENT_ERROR);
        
        i32_t li = 1;

        i32_t noteIndex = _lua_toInt32(l, li++);

        Gr::exc(!musicIsNoteIndex(noteIndex), ERR_MUSIC_NOT_A_NOTE_NUMBER);

        GrMusicNote *note = musicGetNote(noteIndex);
        Gr::exc(!note, Gr::ERR_SPECIFIC);

        i32_t rest = argN - 1;
        const char *name;
        const char *value;
        while (rest >= 2) {
            name = _lua_toStr(l, li);
            value = _lua_toStr(l, li + 1);
            GrFix a(value);

            if (!strcmp(name, "layer")) {
                note->setLayer(atoi(value));
            }
            else if (!strcmp(name, "pos")) {
                note->setPos(atol(value));
            }
            else if (!strcmp(name, "pos+")) {
                note->stepPos(atol(value));
            }
            else if (!strcmp(name, "len")) {
                note->setLength(atol(value));
            }
            else if (!strcmp(name, "len+")) {
                note->setLength(note->length() + atol(value));
            }
            else if (!strcmp(name, "len*")) {
                note->setLength(note->length() * atol(value));
            }
            else if (!strcmp(name, "pitch")) {
                note->setPitch(atof(value));
            }
            else if (!strcmp(name, "pitch+")) {
                note->setPitch(note->pitch() + atof(value));
            }
            else if (!strcmp(name, "freq")) {
                note->setFreq(atof(value));
            }
            else if (!strcmp(name, "freq+")) {
                note->setFreq(note->freq() + atof(value));
            }
            else if (!strcmp(name, "vel")) {
                note->setVelocity(atof(value));
            }
            else if (!strcmp(name, "vel+")) {
                note->setVelocity(note->velocity() + atof(value));
            }
            else if (!strcmp(name, "vel*")) {
                note->setVelocity(note->velocity() * atof(value));
            }
            else if (!strcmp(name, "rvel+")) {
                note->setReleaseVelocity(note->releaseVelocity() + atof(value));
            }
            else if (!strcmp(name, "rvel*")) {
                note->setReleaseVelocity(note->releaseVelocity() * atof(value));
            }
            else if (!strcmp(name, "spat")) {   // TODO:!!!!
//                r32_t angle = atof(value);
//                r32_t distance = arguments.nextReal64();
//                r32_t elevation = arguments.nextReal64();
//                note->setLocation(angle, distance, elevation);
            }
            else if (!strcmp(name, "angle")) {
                note->setAngle(atof(value));
            }
            else if (!strcmp(name, "angle+")) {
                note->rotateAngle(atof(value));
            }
            else if (!strcmp(name, "dist")) {
                note->setDistance(atof(value));
            }
            else if (!strcmp(name, "elev")) {
                note->setElevation(atof(value));
            }
            else if (!strcmp(name, "a")) {
                note->setVariable(GrMusicNote::VARIABLE_A, atof(value));
            }
            else if (!strcmp(name, "b")) {
                note->setVariable(GrMusicNote::VARIABLE_B, atof(value));
            }
            else if (!strcmp(name, "c")) {
                note->setVariable(GrMusicNote::VARIABLE_C, atof(value));
            }
            else if (!strcmp(name, "d")) {
                note->setVariable(GrMusicNote::VARIABLE_D, atof(value));
            }
            else if (!strcmp(name, "randVel")) {
                note->setVariable(GrMusicNote::VARIABLE_RANDOM_VELOCITY, atof(value));
            }
            else if (!strcmp(name, "randPitch")) {
                note->setVariable(GrMusicNote::VARIABLE_RANDOM_PITCH, atof(value));
            }
            else if (!strcmp(name, "randOcc")) {
                note->setVariable(GrMusicNote::VARIABLE_RANDOM_OCCURRENCE, atof(value));
            }
            else
                Gr::exc(Gr::ERR_SPECIFIC);

            li += 2;
            rest -= 2;
        }
    }
    catch (gr_err_t excValue) {
        errCode = excValue;
        printf("errCode = %d\n", errCode);
    }

    return errCode;
}



GrMusicNote *GrScripting::musicGetNote(i32_t index) noexcept {

    return musicIsNoteIndex(index) ? &mMusicNotes[index] : nullptr;
}



void GrScripting::musicSetLastSegmentNote(GrMusicNote *note) noexcept {
    
    if (note) {
        if (mLastNote && mConnectNotesFlag) {
            if (mLastNote->layer() == note->layer()) {
                if (!mLastNote->mFollowing) {
                    if (note->mFollowing != mLastNote) {
                        mLastNote->mFollowing = note;
                        note->mConnectionCount++;
                    }
                }
            }
        }

        mLastNote = note;
    }
}



i32_t GrScripting::musicRenderNote(lua_State *l) noexcept {
    
    i32_t errCode = Gr::SUCCESS;
    
    try {
        Gr::exc(!mCurrSynth, ERR_NO_CURRENT_SYNTH);
/*        GrMusicRenderNote renderNote; TODO:!!!!
        i32_t outSampleCount;
        mCurrSynth->render(&renderNote, outSampleCount);
        printf("outSampleCount = %d\n",  outSampleCount);*/
    }
    catch (gr_err_t excValue) {
        errCode = excValue;
    }
    
    return errCode;
}



i32_t GrScripting::createSignal(lua_State *l) noexcept {
    
    i32_t errCode = Gr::SUCCESS;

    try {
        i32_t argN = lua_gettop(l);

        i32_t channelCount = 0;
        i32_t sampleRate = 44100;
        GrDataType dataType = GrDataType::Real32;
        i32_t sampleCount = -1;
        bool weightsMode = false;
        
        
        if (argN >= 1)
            channelCount = _lua_toInt32(l, 1);

        if (argN >= 2)
            sampleRate = _lua_toInt32(l, 2);

        if (argN >= 3)
            dataType = Gr::dataTypeByName(_lua_toStr(l, 3));

        if (argN >= 4)
            sampleCount = _lua_toInt32(l, 4);
        else
            sampleCount = sampleRate;   // One second

        if (argN >= 5)
            weightsMode = _lua_toBool(l, 5);

        i32_t signalIndex = createSignal(channelCount, sampleRate, dataType, sampleCount, weightsMode);
        Gr::exc(signalIndex < 0, ERR_SIGNAL_NOT_CREATED);
    }
    catch (gr_err_t excValue) {
        errCode = excValue;
    }

    return errCode;
}



i32_t GrScripting::createSignal(i32_t channelCount, i32_t sampleRate, GrDataType dataType, i32_t sampleCount, bool weightsMode) noexcept {
    
    i32_t result = -1;
    GrSignal *signal = nullptr;
    
    try {
        signal = new GrSignal(channelCount, sampleRate, dataType, sampleCount, weightsMode);
        Gr::exc(!signal, Gr::ERR_MEM_CANT_ALLOCATE);

        Gr::exc(mSignals.addRef(signal) != Gr::SUCCESS, Gr::ERR_MEM_CANT_ALLOCATE);

        result = (i32_t)mSignals.lastIndex();
    }
    catch (gr_err_t excValue) {
        delete signal;
    }
    
    return result;
}



GrSignal *GrScripting::signalAtIndex(i32_t index) const noexcept {

    return (GrSignal *)mSignals.refAtIndex(index);
}



i32_t GrScripting::setSignal(lua_State *l) noexcept {

    i32_t errCode = Gr::SUCCESS;

    try {
        i32_t argN = lua_gettop(l);
        Gr::exc(argN != 1, ERR_LUA_ARGUMENT_ERROR);

        i32_t index = _lua_toInt32(l, 1);
        auto signal = signalAtIndex(index);
        Gr::exc(!signal, ERR_RESOURCE_NOT_FOUND);

        mCurrSignalIndex = index;
        mCurrSignal = signal;
    }
    catch (gr_err_t excValue) {
        errCode = excValue;
    }

    return errCode;
}



i32_t GrScripting::saveSignal(lua_State *l) noexcept {

    i32_t errCode = Gr::SUCCESS;

    try {
        Gr::exc(mCurrSignal == nullptr, ERR_NO_CURRENT_SIGNAL);

        i32_t argN = lua_gettop(l);
        Gr::exc(argN != 1, ERR_LUA_ARGUMENT_ERROR);

        GrString filePath = _lua_toStr(l, 1);
        Gr::excOnError(mCurrSignal->saveFile(filePath, true));
    }
    catch (gr_err_t excValue) {
        errCode = excValue;
    }

    return errCode;
}



i32_t GrScripting::setSignalSample(lua_State *l) noexcept {

    i32_t errCode = Gr::SUCCESS;

    try {

        Gr::exc(mCurrSignal == nullptr, ERR_NO_CURRENT_SIGNAL);

        i32_t channel = -1;
        i32_t index = -1;
        r32_t value = 0.0f;

        i32_t argN = lua_gettop(l);
        if (argN == 3) {
            channel = _lua_toInt32(l, 1);
            index = _lua_toInt32(l, 2);
            value = _lua_toReal32(l, 3);
        }

        mCurrSignal->setSampleReal32(channel, index, value);
    }
    catch (gr_err_t excValue) {
        errCode = excValue;
    }

    return errCode;
}



i32_t GrScripting::createSynth(lua_State *l) noexcept {
        
    i32_t result = -1;
    GrModularSynth *synth = nullptr;
    
    try {
        i32_t argN = lua_gettop(l);
        
        i32_t sampleRate = 44100;
        
        if (argN >= 1)
            sampleRate = _lua_toInt32(l, 1);

        synth = new GrModularSynth(sampleRate);
        Gr::exc(!synth, Gr::ERR_MEM_CANT_ALLOCATE);

        Gr::exc(mSynths.addRef(synth) != Gr::SUCCESS, Gr::ERR_MEM_CANT_ALLOCATE);

        result = (i32_t)mSynths.lastIndex();
    }
    catch (gr_err_t excValue) {
        delete synth;
    }
    
    return result;
}



i32_t GrScripting::setSynth(lua_State *l) noexcept {

    i32_t errCode = Gr::SUCCESS;

    try {
        i32_t argN = lua_gettop(l);
        Gr::exc(argN != 1, ERR_LUA_ARGUMENT_ERROR);

        i32_t index = _lua_toInt32(l, 1);
        auto synth = synthAtIndex(index);
        Gr::exc(!synth, ERR_RESOURCE_NOT_FOUND);

        mCurrSynthIndex = index;
        mCurrSynth = synth;
    }
    catch (gr_err_t excValue) {
        errCode = excValue;
    }

    return errCode;
}



i32_t GrScripting::addSynthModule(lua_State *l) noexcept {

    i32_t errCode = Gr::SUCCESS;

    try {
        Gr::exc(!mCurrSynth, ERR_NO_CURRENT_SYNTH);
        
        i32_t argN = lua_gettop(l);
        Gr::exc(argN < 1, ERR_LUA_ARGUMENT_ERROR);

        const char *moduleName = _lua_toStr(l, 1);

        GrModularSynth::ModuleType moduleType = GrModularSynth::moduleTypeByName(moduleName);
        Gr::exc(moduleType == GrModularSynth::ModuleType::Unknown, ERR_NOT_A_SYNTH_MODULE_NAME);
        
        auto synthModule = mCurrSynth->addModule(moduleName);
        Gr::exc(!synthModule, ERR_SYNTH_MODULE_NOT_CREATED);
        
        if (argN >= 2)
            synthModule->setName(_lua_toStr(l, 2));
    }
    catch (gr_err_t excValue) {
        errCode = excValue;
    }

    return errCode;
}



i32_t GrScripting::addSynthWire(lua_State *l) noexcept {

    i32_t errCode = Gr::SUCCESS;

    try {
        Gr::exc(!mCurrSynth, ERR_NO_CURRENT_SYNTH);
        
        i32_t argN = lua_gettop(l);
        Gr::exc(argN != 4, ERR_LUA_ARGUMENT_ERROR);

        auto wire = mCurrSynth->addWire(_lua_toStr(l, 1), _lua_toStr(l, 2), _lua_toStr(l, 3), _lua_toStr(l, 4));
        Gr::exc(!wire, ERR_SYNTH_WIRE_NOT_CREATED);
    }
    catch (gr_err_t excValue) {
        errCode = excValue;
    }

    return errCode;
}
