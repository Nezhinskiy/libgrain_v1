//
//  GrainLua.mm
//  GrainLib
//
//  Created by Roald Christesen on 02.07.16.
//
//

#include "GrainLua.h"
#include "Grain.h"
#include "stdlib.h"
#include "lua.hpp"
#include "GrainMusicSegment.h"
#include "GrainMusicNote.h"
#include "GrainAudio.h"



GrainLua::GrainLua() noexcept {
	
	ivL = luaL_newstate();
	luaL_openlibs(ivL);
}



GrainLua::~GrainLua() noexcept {

	if (ivL)
		lua_close(ivL);
}



grain_err_t GrainLua::loadFile(const char *filePath) noexcept {

	if (filePath) {
		int err = luaL_loadfile(ivL, filePath);
		if (err != LUA_OK) {
			fprintf(stderr, "LUA error: %s\n", lua_tostring(ivL, -1));	// TODO:!!!!! Alert!
			return Grain::ERR_SPECIFIC + err;
		}
		else {
			lua_pcall(ivL, 0, LUA_MULTRET, 0);
		}
	}
	
	return Grain::SUCCESS;
}



void GrainLua::pushInt32(int32_t v) const noexcept { lua_pushnumber(ivL, v); }
void GrainLua::pushUInt32(uint32_t v) const noexcept { lua_pushnumber(ivL, v); }
void GrainLua::pushReal32(real32_t v) const noexcept { lua_pushnumber(ivL, v); }
void GrainLua::pushReal64(real64_t v) const noexcept { lua_pushnumber(ivL, v); }
void GrainLua::pushPtr(void *ptr) const noexcept { lua_pushlightuserdata(ivL, ptr); }


void GrainLua::runWithMusicSegment(void *ptr) const noexcept {

	lua_register(ivL, "musicSegmentClearAll", l_musicSegment_clearAll);
	lua_register(ivL, "musicSegmentAddNote", l_musicSegment_addNote);

	lua_getglobal(ivL, "main");

	pushPtr(ptr);
	if (lua_pcall(ivL, 1, 0, 0) != 0) {
		printf("LUA - Error running function: %s", lua_tostring(ivL, -1));	// TODO:!!!!! Alert!
	}

//	real64_t a = lua_tonumber(ivL, -1);	TODO:!!!
}



int GrainLua::l_musicSegment_clearAll(lua_State *luaState) {
	
	int n = lua_gettop(luaState);
	if (n == 1) {
	
		void *ptr = lua_touserdata(luaState, 1);
		if (ptr) {

			GrainMusicSegment *segment = (GrainMusicSegment *)ptr;
			segment->clearAll();
		}
	}
	
	return 0;
}



int GrainLua::l_musicSegment_addNote(lua_State *luaState) {
	
	int n = lua_gettop(luaState);
	if (n == 7) {
		
		void *ptr = lua_touserdata(luaState, 1);
		if (ptr) {

			GrainMusicSegment *segment = (GrainMusicSegment *)ptr;
			
			GrainMusicNote note;
			note.ivPos = luaL_checknumber(luaState, 2) * GRAIN_NOTE_LENGTH_WHOLE;
			if (note.ivPos >= 0 && note.ivPos < (int64_t)GRAIN_NOTE_LENGTH_WHOLE * 10000L) {
				note.ivLength = luaL_checknumber(luaState, 3) * GRAIN_NOTE_LENGTH_WHOLE;
				note.ivFreq = GrainAudio::freqFromPitch(luaL_checknumber(luaState, 4));
				note.ivVelocity = luaL_checknumber(luaState, 5);
				note.ivSpatialPos.ivX = luaL_checknumber(luaState, 6);
				note.ivSpatialPos.ivY = luaL_checknumber(luaState, 7);
				segment->addNote(&note);
			}
		}
	}
	
	return 0;
}


