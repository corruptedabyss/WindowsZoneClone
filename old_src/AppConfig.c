#include "AppConfig.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
FILE* ConfigFile;
AppConfig* Config_Init(const char* cfg_path) {
	AppConfig* cfg = malloc(sizeof(AppConfig));
	if (cfg == NULL) {
		return NULL;
	}
	else {
		cfg->CfgPath = cfg_path;
		//ConfigFile = fopen(cfg_path, "r");
		ConfigFile = fopen(cfg_path, "w");
		if (ConfigFile == NULL) {
			//fclose(ConfigFile);
#if 0
			ConfigFile = fopen(cfg_path, "w");
			if (ConfigFile == NULL) {
				return NULL;
			}
#endif
		
		}
		else {
			// fgets(cfg->TexturePath, 512, ConfigFile);
			Config_SaveDefaults(cfg);
			//fread(cfg, sizeof(AppConfig), 1, ConfigFile);
		}
		
		return cfg;
	}
}
void Config_SaveDefaults(AppConfig* app_config) {
	app_config->CfgPath = "TestConfig.bin";
	app_config->TexturePath = "res\\TestSprite02a_Ghost_pal01_hatless.png";
	app_config->PlayerHeight = 16;
	app_config->PlayerWidth = 16;
	app_config->PlayerRenderWidth = 128;
	app_config->PlayerRenderHeight = 128;
	if (ConfigFile == NULL) {
		printf("Failed to open %s %s\n", app_config->CfgPath,strerror(errno));
		exit(-1);
	}
	fputs(app_config->TexturePath, ConfigFile);
	fclose(ConfigFile);
}
void Config_Write() {

}