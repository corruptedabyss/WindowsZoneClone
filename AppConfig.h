#pragma once
#include <lua.h>
typedef struct AppConfig {
	const char* CfgPath;

	const char* TexturePath;
	int PlayerWidth;
	int PlayerHeight;
	int PlayerRenderWidth;
	int PlayerRenderHeight;
	float PlayerFallSpeedModifier; //If this is set to 0 the player will stop falling altogether 
							// as this is the value subtracted from the player's current Y position
	float PlayerStartX;
	float PlayerStartY;
	float PlayerXSpeedModifier;
	float PlayerYSpeedModifier;

}AppConfig;
int Lua_NewFloat(lua_State* L);
void Config_Init(const char* cfg_path);
void Config_WriteToFile(AppConfig* app_cfg);
void Config_InitLuaLib();
int Lua_NewAppConfig(lua_State* L);
/*
AppConfig* Config_Init(const char* cfg_path);
void Config_SaveDefaults(AppConfig* app_config);
void Config_Write();
*/