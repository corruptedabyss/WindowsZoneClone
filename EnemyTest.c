#include "EnemyTest.h"
#include "Entity.h"
#include <stdio.h>
#include <string.h>
#include <errno.h>
//EntityData* EnemyTest;
SDL_Surface* Enemy_SWTex;
extern SDL_FRect PlayerBleeding_Rect;
SDL_FRect Main_Viewport;
SDL_FRect MainF_Viewport;
EntityData* EnemyHat;
extern SDL_Renderer* Main_Renderer;
extern SDL_DisplayMode* Main_VidMode;
extern SDL_Color Window_Color;
EntityData* Enemy_Init() {
	//EnemyTest = Entity_Create("Test","res\\TestSprite02_Enemy01.png",NULL,);
	EntityData* EnemyTest = calloc(1, sizeof(EntityData));
	if (EnemyTest == NULL) {
		printf("Failed to allocate TestEnemy! %s\n", strerror(errno));
		exit(-5);
	}
	EnemyTest->tex_path = "res\\TestSprite02_Enemy01.png";
	Entity_CreateTexture(EnemyTest, EnemyTest->tex_path);
	//Enemy_SWTex = 
	EnemyTest->entitySprRect.w = 64;
	EnemyTest->entitySprRect.h = 64;
	EnemyTest->entityRenderRect.w = 256;
	EnemyTest->entityRenderRect.h = 256;
	EnemyTest->entityRenderRect.x = 1669.0;
	EnemyHat = calloc(1, sizeof(EntityData));
	if (EnemyHat == NULL) {
		printf("Failed to allocate EnemyHat! %s\n", strerror(errno));
		exit(-6);
	}
	EnemyHat->tex_path = "res\\TestSprite02_Enemy01_Hat.png";
	Entity_CreateTexture(EnemyHat, EnemyHat->tex_path);

	EnemyHat->entitySprRect.w = 20;
	EnemyHat->entitySprRect.h = 16;
	EnemyHat->entityRenderRect.w = EnemyHat->entitySprRect.w * 4;
	EnemyHat->entityRenderRect.h = EnemyHat->entitySprRect.h * 4;

	SDL_SetTextureColorMod(EnemyTest->entityTex, SDL_rand(255), SDL_rand(255), SDL_rand(255));
	SDL_SetTextureScaleMode(EnemyTest->entityTex, SDL_SCALEMODE_PIXELART);
	SDL_SetTextureScaleMode(EnemyHat->entityTex, SDL_SCALEMODE_PIXELART);
	//SDL_GetRenderViewport(Main_Renderer, &Main_Viewport);
	MainF_Viewport.h = Main_VidMode->h;
	MainF_Viewport.w = 64;
	MainF_Viewport.x = -420;
	Main_Viewport.h = MainF_Viewport.h;
	Main_Viewport.w = 64;
	Main_Viewport.x = 69;
	return EnemyTest;
}
void Enemy_Draw(EntityData* data) {
	SDL_RenderTexture(Main_Renderer, data->entityTex, &data->entitySprRect, &data->entityRenderRect);
	SDL_RenderTexture(Main_Renderer, EnemyHat->entityTex, &EnemyHat->entitySprRect, &EnemyHat->entityRenderRect);
}
OBJ_TYPE Enemy_IsSoild(EntityData* data) {
	if (SDL_HasRectIntersectionFloat(&data->entityRenderRect, &PlayerBleeding_Rect) != false) {
	//	data->entityRenderRect.y += 0.5f;
		return FLOOR;
	}

	if (SDL_HasRectIntersectionFloat(&MainF_Viewport,&data->entityRenderRect) != false) {
		//data->entityRenderRect.x -=  0.05f;
		return RIGHT_WALL;
	}
	
	if (SDL_HasRectIntersectionFloat(&Main_Viewport, &data->entityRenderRect) != false){
		//data->entityRenderRect.x += 1.5f;
		return LEFT_WALL;
	}
}
void Enemy_Update(EntityData* data) {
	Enemy_Draw(data);

	OBJ_TYPE obj_type = Enemy_IsSoild(data);
	if (obj_type == NONE) {
		data->entityRenderRect.y += 0.5f;
	}
	if (obj_type == LEFT_WALL) {
		data->entityRenderRect.x -= 0.5f;
	}
	if (obj_type == RIGHT_WALL) {
		data->entityRenderRect.x += 1.5f;
		//EnemyTest->entityRenderRect.x += 0.005f;
	}
	EnemyHat->entityRenderRect.y = data->entityRenderRect.y;
	EnemyHat->entityRenderRect.x = data->entityRenderRect.x + 80;

	SDL_SetRenderDrawColor(Main_Renderer, 255, 255, 0, 255);
	SDL_RenderFillRect(Main_Renderer,&MainF_Viewport);
	SDL_SetRenderDrawColor(Main_Renderer, Window_Color.r, Window_Color.g, Window_Color.b, Window_Color.a);

	SDL_SetRenderDrawColor(Main_Renderer, 255, 0, 0, 255);
	SDL_RenderFillRect(Main_Renderer, &Main_Viewport);
	SDL_SetRenderDrawColor(Main_Renderer, Window_Color.r, Window_Color.g, Window_Color.b, Window_Color.a);
}