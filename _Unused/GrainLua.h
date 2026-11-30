//
//  GrainLua.h
//  GrainLib
//
//  Created by Roald Christesen on 02.07.16.
//
//

#ifndef __GrainLua_h__
#define __GrainLua_h__



#include "GrainTypes.h"



class lua_State;



class GrainLua {
	
protected:
	lua_State *ivL = nullptr;
	

public:
	GrainLua() noexcept;
	~GrainLua() noexcept;

	grain_err_t loadFile(const char *filePath) noexcept;

	void pushInt32(int32_t v) const noexcept;
	void pushUInt32(uint32_t v) const noexcept;
	void pushReal32(real32_t v) const noexcept;
	void pushReal64(real64_t v) const noexcept;
	void pushPtr(void *ptr) const noexcept;

	void runWithMusicSegment(void *ptr) const noexcept;


	static int l_sin(lua_State *luaState);

	static int l_musicSegment_clearAll(lua_State *luaState);
	static int l_musicSegment_addNote(lua_State *luaState);
};



#endif
