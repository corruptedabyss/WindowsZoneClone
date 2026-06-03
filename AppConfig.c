#include "AppConfig.h"
#include <luaconf.h>
#include <lauxlib.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
FILE* Cfg_File;
//#include <SDL3/SDL.h>
lua_State* Cfg_State;
AppConfig* Main_Cfg;
luaL_Reg AppCfg_Lib[] = { "create_cfg",Lua_NewAppConfig,NULL,NULL };  //This library is redundant as I can just store and retrieve each option from a global table 
//Why the hell did I design the config system like this, when I already a better to do 
float* lua_float_ptr;
luaL_Reg FloatHack_Lib[] = { "CreateFloat",Lua_NewFloat,NULL,NULL };
int Lua_NewFloat(lua_State* L) {
	float lua_float = lua_tonumber(L, 1);
	lua_pushlightuserdata(L, &lua_float);
	return 1;
}

int Lua_ConvertToFloat(lua_State* L) {
	//float* lua_float = lua_touserdata(L, 1);
	lua_float_ptr = lua_touserdata(L, 1);
	return 0;
}

int Lua_NewAppConfig(lua_State* L) {
	//Main_Cfg = lua_newuserdata(L, sizeof(AppConfig));
#if 0 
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
#endif
	//lua_pushlightuserdata(L, Main_Cfg);
	//Main_Cfg->TexturePath = luaL_checkstring(L, 1);
	return 0;
}



extern void luaL_openlibs(lua_State* L);
void Config_InitLuaLib() {
	//luaL_register(Cfg_State, "AppCfg", AppCfg_Lib);
	luaL_register(Cfg_State, "", FloatHack_Lib);
	luaL_openlibs(Cfg_State);
}
void Config_PopulateAppCfgFromLua() {
	lua_getglobal(Cfg_State, "Config");
	lua_getfield(Cfg_State, -1, "PlayerTexPath");
	Main_Cfg->TexturePath = lua_tostring(Cfg_State, -1);

	lua_getglobal(Cfg_State, "Config");
	lua_getfield(Cfg_State, -1, "PlayerWidth");
	Main_Cfg->PlayerWidth = lua_tonumber(Cfg_State, -1);

	lua_getglobal(Cfg_State, "Config");
	lua_getfield(Cfg_State, -1, "PlayerHeight");
	Main_Cfg->PlayerHeight = lua_tonumber(Cfg_State, -1);

	lua_getglobal(Cfg_State, "Config");
	lua_getfield(Cfg_State, -1, "PlayerRenderWidth");
	Main_Cfg->PlayerRenderWidth = lua_tonumber(Cfg_State, -1);

	lua_getglobal(Cfg_State, "Config");
	lua_getfield(Cfg_State, -1, "PlayerRenderHeight");
	Main_Cfg->PlayerRenderHeight = lua_tonumber(Cfg_State, -1);

	lua_getglobal(Cfg_State, "Config");
	lua_getfield(Cfg_State, -1, "PlayerFallModifier");
	Main_Cfg->PlayerFallSpeedModifier = lua_tonumber(Cfg_State, -1);
	printf("Main_Cfg->PlayerFallSpeedModifier=%f\n", Main_Cfg->PlayerFallSpeedModifier);

	lua_getglobal(Cfg_State, "Config");
	lua_getfield(Cfg_State, -1, "PlayerStartX");
	Main_Cfg->PlayerStartX = luaL_optnumber(Cfg_State, -1, 0.0f);

	lua_getglobal(Cfg_State, "Config");
	lua_getfield(Cfg_State, -1, "PlayerStartY");
	Main_Cfg->PlayerStartY = luaL_optnumber(Cfg_State, -1, 0.0f);

	lua_getglobal(Cfg_State, "Config");
	lua_getfield(Cfg_State, -1, "PlayerXSpeedModifier");
	Main_Cfg->PlayerXSpeedModifier = luaL_optnumber(Cfg_State, -1, 0.75);

	lua_getglobal(Cfg_State, "Config");
	lua_getfield(Cfg_State, -1, "PlayerYSpeedModifier");
	Main_Cfg->PlayerYSpeedModifier = luaL_optnumber(Cfg_State, -1, 0.75);
	printf("Main_Cfg->PlayerYSpeedModifier=%f\n", Main_Cfg->PlayerYSpeedModifier);
	
	//printf("%s\n", );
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
	Config_PopulateAppCfgFromLua();


}
void Config_WriteToFile(AppConfig* app_cfg) {
	Cfg_File = fopen("res\\config.lua","w");
	if (Cfg_File == NULL) {
		printf("Failed to open res/config.lua %s\n", strerror(errno));
		exit(-4);
	}
	else {
		//Of course today is one of those days
		fputs("Config = {}\n", Cfg_File);
		fprintf(Cfg_File, "Config.PlayerTexPath = \x22%s\x22\n",app_cfg->TexturePath);
		fprintf(Cfg_File, "Config.PlayerWidth = %i\n", app_cfg->PlayerWidth);
		fprintf(Cfg_File, "Config.PlayerHeight = %i\n", app_cfg->PlayerHeight);
		fprintf(Cfg_File, "Config.PlayerRenderWidth = %i\n", app_cfg->PlayerRenderWidth);
		fprintf(Cfg_File, "Config.PlayerRenderHeight = %i\n", app_cfg->PlayerRenderHeight);
		fprintf(Cfg_File, "Config.PlayerFallModifier = %f\n", app_cfg->PlayerFallSpeedModifier);
		fprintf(Cfg_File, "Config.PlayerStartX = %f\n", app_cfg->PlayerStartX);
		fprintf(Cfg_File, "Config.PlayerStartY = %f\n", app_cfg->PlayerStartY);
		//There's more options to be but for now let's not worry about those as there only for changing the player's movement speed
		//fprintf(Cfg_File,"Config = {}")
		fclose(Cfg_File);
	}
} //welcome to hell remember 5