//
//  GrScripting.h
//  GrLib
//
//  Created by Roald Christesen on 03.10.17.
//
//

#ifndef __GrScripting_h__
#define __GrScripting_h__

#include "Gr.h"
#include "GrKeyData.h"
#include "GrRefList.h"
#include "GrMusicNote.h"
#include "GrMusicSegment.h"
#include "GrModularSynth.h"

#include <lua.hpp>
#include <lua.h>
#include <lualib.h>
#include <lauxlib.h>



class GrScripting;
class GrScriptingContext;
class GrSignal;



typedef i32_t (GrScripting::*GrLuaFunc)(lua_State *l);



class GrScripting {

public:
	enum {
		ERR_NO_CONTEXT = Gr::ERR_SPECIFIC,
		ERR_RUN_EXCEPTION,
		ERR_MISSING_ARGS,
		ERR_UNKNOWN_COMMAND,
        ERR_UID_OUT_OF_RANGE,

        ERR_MUSIC_NOT_A_NOTE_NUMBER,
        ERR_RESOURCE_NOT_FOUND,
        ERR_NO_CURRENT_SIGNAL,
        ERR_NO_CURRENT_SYNTH,
        
        ERR_SIGNAL_NOT_CREATED,
        ERR_SYNTH_MODULE_NOT_CREATED,
        ERR_SYNTH_WIRE_NOT_CREATED,
        ERR_NOT_A_SYNTH_MODULE_NAME,

        ERR_LUA_ARGUMENT_ERROR
	};
    
    enum class MusicFunctionType {
        ClearSegment = 0,
        DeselectAllNotes
    };

    enum {
        MAX_SCRIPTS = 64,
        MUSIC_NOTE_COUNT = 20
    };


protected:

    GrMessageList *mMessageList = nullptr;
    static void *_gContextPtr[MAX_SCRIPTS];
    static i32_t _gContextUID[MAX_SCRIPTS];


    // Lua
    
    lua_State *mLuaVM = nullptr;
    bool mMustInit = true;
    void *mPtr = nullptr;           // Pointer to itself or nullptr
    i32_t mUid = -1;

    
    // Music

    GrMusicSegment *mMusicSegment = nullptr;

    GrMusicNote mMusicNotes[MUSIC_NOTE_COUNT];
    bool mConnectNotesFlag = false;
    GrMusicNote *mLastNote = nullptr;

    // Signal
    
    GrRefObList mSignals;
    i32_t mCurrSignalIndex = -1;
    GrSignal *mCurrSignal = nullptr;
    
    
    GrRefObList mSynths;
    i32_t mCurrSynthIndex = -1;
    GrModularSynth *mCurrSynth = nullptr;

    
public:
    GrScripting() noexcept;
	~GrScripting() noexcept;

    
    static bool isContextUID(i32_t uid) { return uid >= 0 && uid < MAX_SCRIPTS; }
    static GrScripting *getContext(lua_State *l) { return getContext(_lua_getGlobal(l, "__grainContextUID")); }
    static GrScripting *getContext(i32_t uid) { return isContextUID(uid) ? (GrScripting *)_gContextPtr[uid] : nullptr; }
    
    // Messages
    
    void clearMessages() noexcept { mMessageList->clear(); }
    void printMessages() noexcept {
        for (i32_t i = 0; i < mMessageList->getMessageCount(); i++) {
            if (GrMessage *message = mMessageList->getMessage(i)) {
                printf("%04d: %s\n", i, message->utf8()); // Todo: Output message!
            }
        }
    }

    void addInfoMessage(const char *message) noexcept { mMessageList->addMessage(GrMessage::Type::Info, 0, message); }
    void addErrorMessage(const char *message) noexcept { mMessageList->addMessage(GrMessage::Type::Error, 0, message); }

    
    // Lua

    gr_err_t luaRun(const GrString &dirPath, const GrString &fileName) noexcept;
	gr_err_t luaRun(const GrString &filePath) noexcept;
    

    // Grain functions in Lua
    
    static int _grLua_musicAddNote(lua_State *l) { return _grLua_call(l, &GrScripting::musicAddNote); }
    static int _grLua_musicSetNote(lua_State *l) { return _grLua_call(l, &GrScripting::musicSetNote); }

    static int _grLua_createSignal(lua_State *l) { return _grLua_call(l, &GrScripting::createSignal); }
    static int _grLua_setSignal(lua_State *l) { return _grLua_call(l, &GrScripting::setSignal); }
    static int _grLua_saveSignal(lua_State *l) { return _grLua_call(l, &GrScripting::saveSignal); }
    static int _grLua_setSignalSample(lua_State *l) { return _grLua_call(l, &GrScripting::setSignalSample); }


    static int _grLua_grainVersion(lua_State *l) { return _lua_pushInt32(l, GrApp::version()); }

    static int _grLua_random(lua_State *l);
    static int _grLua_randomInt(lua_State *l);
    static int _grLua_randomDist(lua_State *l);
    static int _grLua_shuffle(lua_State *l);
    static int _grLua_chance(lua_State *l);

    static int _grLua_perNoergaardInfinitNumber(lua_State *l);

    
    static int _grLua_musicSegmentFunction(lua_State *l, MusicFunctionType type);
    static int _grLua_musicClearSegment(lua_State *l) { return _grLua_musicSegmentFunction(l, MusicFunctionType::ClearSegment); }
    static int _grLua_musicDeselectAllNotes(lua_State *l) { return _grLua_musicSegmentFunction(l, MusicFunctionType::DeselectAllNotes); }
    static int _grLua_musicConnectNotes(lua_State *l);
    static int _grLua_musicRenderNote(lua_State *l) { return _grLua_call(l, &GrScripting::musicRenderNote); }

    static int _grLua_createSynth(lua_State *l) { return _grLua_call(l, &GrScripting::createSynth); }
    static int _grLua_setSynth(lua_State *l) { return _grLua_call(l, &GrScripting::setSynth); }
    static int _grLua_addSynthModule(lua_State *l) { return _grLua_call(l, &GrScripting::addSynthModule); }
    static int _grLua_addSynthWire(lua_State *l) { return _grLua_call(l, &GrScripting::addSynthWire); }

    static int _grLua_musicNoteLength(lua_State *l);
    static int _grLua_musicInScale(lua_State *l);
    
 
    // Lua helper functions

    static int _grLua_print(lua_State *l);

    static int _grLua_call(lua_State *l, GrLuaFunc func);

    
    static bool _lua_toBool(lua_State *l, i32_t index) { return (bool)lua_toboolean(l, index); }
    static i32_t _lua_toInt32(lua_State *l, i32_t index) { return (i32_t)lua_tointeger(l, index); }
    static r32_t _lua_toReal32(lua_State *l, i32_t index) { return (r32_t)lua_tonumber(l, index); }
    static r64_t _lua_toReal64(lua_State *l, i32_t index) { return (r64_t)lua_tonumber(l, index); }
    static const char *_lua_toStr(lua_State *l, i32_t index) {
        static const char *emptyString = "";
        return lua_isstring(l, index) ? lua_tostring(l, index) : emptyString;
    }

    
    static int _lua_pushBool(lua_State *l, bool value) {
        lua_pushboolean(l, value);    // Push the return value(s)
        return 1;                     // Return the count of return values, 1 in this case
    }

    static int _lua_pushInt32(lua_State *l, i32_t value) {
        lua_pushinteger(l, value);    // Push the return value(s)
        return 1;                     // Return the count of return values, 1 in this case
    }

    static int _lua_pushInt64(lua_State *l, i64_t value) {
        lua_pushinteger(l, value);    // Push the return value(s)
        return 1;                     // Return the count of return values, 1 in this case
    }

    static int _lua_pushReal64(lua_State *l, r64_t value) {
        lua_pushnumber(l, value);     // Push the return value(s)
        return 1;                     // Return the count of return values, 1 in this case
    }

    static void _lua_setGlobal(lua_State *l, const char *name, i32_t value) {
        lua_pushinteger(l, value);
        lua_setglobal(l, name);
    }
    
    static i32_t _lua_getGlobal(lua_State *l, const char *name) {
        lua_getglobal(l, name);
        i32_t result = lua_tonumber(l, -1);
        lua_pop(l, 1);
        return result;
    }



    void musicSetSegment(GrMusicSegment *segment) noexcept { mMusicSegment = segment; }
    bool musicIsNoteIndex(i32_t index) const noexcept { return index >= 0 && index < MUSIC_NOTE_COUNT; }

    void musicResetNote(i32_t index) noexcept;
    i32_t musicAddNote(lua_State *l) noexcept;
    i32_t musicSetNote(lua_State *l) noexcept;

    GrMusicNote *musicGetNote(i32_t index) noexcept;
    void musicSetLastSegmentNote(GrMusicNote *note) noexcept;

    i32_t musicRenderNote(lua_State *l) noexcept;

    i32_t createSignal(lua_State *l) noexcept;
    i32_t createSignal(i32_t channelCount, i32_t sampleRate, GrDataType dataType, i32_t sampleCount, bool weightsMode) noexcept;
    GrSignal *signalAtIndex(i32_t index) const noexcept;

    i32_t setSignal(lua_State *l) noexcept;
    i32_t saveSignal(lua_State *l) noexcept;
    i32_t setSignalSample(lua_State *l) noexcept;

    i32_t createSynth(lua_State *l) noexcept;
    GrModularSynth *synthAtIndex(i32_t index) const noexcept { return (GrModularSynth *)mSynths.refAtIndex(index); }
    i32_t setSynth(lua_State *l) noexcept;
    i32_t addSynthModule(lua_State *l) noexcept;
    i32_t addSynthWire(lua_State *l) noexcept;
};



#endif
