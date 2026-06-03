#include "AppConfig.h"
#include <luaconf.h>
#include <lauxlib.h>
#include <stdlib.h>
lua_State* Cfg_State;
AppConfig* Main_Cfg;
luaL_Reg AppCfg_Lib[] = { "create_cfg",Lua_NewAppConfig,NULL,NULL };  //This library is redundant as I can just store and retrieve each option from a global table 
//Why the hell did I design the config system like this, when I already a better to do this
int Lua_NewAppConfig(lua_State* L) {
	//Main_Cfg = lua_newuserdata(L, sizeof(AppConfig));
	Main_Cfg->CfgPath = "res\\config.lua";
	Main_Cfg->TexturePath = luaL_checkstring(L, 1);
	Main_Cfg->PlayerWidth = luaL_checknumber(L, 2);
	Main_Cfg->PlayerHeight = luaL_checknumber(L, 3);
	Main_Cfg->PlayerRenderWidth = luaL_checknumber(L, 4);
	Main_Cfg->PlayerRenderHeight = luaL_checknumber(L, 5);
	Main_Cfg->PlayerFallSpeedModifier = luaL_optnumber(L, 6,0.05);
	Main_Cfg->PlayerStartX = luaL_optnumber(L, 7, 0.0);
	Main_Cfg->PlayerStartY = luaL_optnumber(L, 8, 0.0);
	Main_Cfg->PlayerXSpeedModifier = luaL_optnumber(L, 9, 0.05);
	Main_Cfg->PlayerYSpeedModifier = luaL_optnumber(L, 10, 0.05);

	//lua_pushlightuserdata(L, Main_Cfg);
	//Main_Cfg->TexturePath = luaL_checkstring(L, 1);
	return 0;
}



extern void luaL_openlibs(lua_State* L);
void Config_InitLuaLib() {
	luaL_register(Cfg_State, "AppCfg", AppCfg_Lib);
	luaL_openlibs(Cfg_State);
}
void Config_Init(const char* cfg_path) {
	Main_Cfg = malloc(sizeof(AppConfig));
	if (Main_Cfg == NULL) {
		exit(-3);
	}
	Cfg_State = luaL_newstate();
	if (Cfg_State == NULL) {
		exit(-1);
	}
	Config_InitLuaLib();
	if (luaL_dofile(Cfg_State, cfg_path) == 1) {
		printf("%s\n", lua_tostring(Cfg_State, -1));
		exit(-2);
	}

}
