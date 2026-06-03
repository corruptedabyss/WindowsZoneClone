#include "Player.h"
#include "Entity.h"
#include "AppConfig.h"
#include <SDL3/SDL.h>
#define MAX_PLAYERS 512
extern SDL_Window* Main_Window;
extern SDL_Renderer* Main_Renderer;
extern SDL_FRect PlayerBleeding_Rect;
extern AppConfig* Main_Cfg;
SDL_Surface* Player_SwTex;
SDL_Texture* Player_Tex;
int Player_Count;
EntityData* player_data;
float MouseX;
float MouseY;
SDL_FRect Player_Rect = {0,0,128,128};
//SDL_FRect* PlayerTest_Rect;
SDL_FRect PlayerIdle_Rect = { 0,0,16,16 };


void Player_Init() {
	Player_SwTex = SDL_LoadPNG(Main_Cfg->TexturePath);
	//Player_SwTex = SDL_LoadPNG("res\\TestSprite02a_Ghost_pal01_hatless.png");
	if (Player_SwTex == NULL) {
		SDL_Log("%s\n", SDL_GetError());
		exit(1);
	}
	Player_Tex = SDL_CreateTextureFromSurface(Main_Renderer, Player_SwTex);
	if (Player_Tex == NULL) {
		SDL_Log("Failed to create Player texture from surface! %s\n", SDL_GetError());
		exit(2);
	}
#if 0
	PlayerTest_Rect = calloc(UINT32_MAX, sizeof(SDL_FRect));
#endif
#if 0
	for (int i = 1; i < 1000000-1; i++) {
		Player_Rect[i].x = i*125;
		Player_Rect[i].y = 0;
		Player_Rect[i].w = 128;
		Player_Rect[i].h = 128;
	}
#endif

	PlayerIdle_Rect.w = Main_Cfg->PlayerWidth;
	PlayerIdle_Rect.h = Main_Cfg->PlayerHeight;
	Player_Rect.x = Main_Cfg->PlayerStartX;
	Player_Rect.y = Main_Cfg->PlayerStartY;
	Player_Rect.w = Main_Cfg->PlayerRenderWidth;
	Player_Rect.h = Main_Cfg->PlayerRenderHeight;
	Player_InitMulti(32);
	SDL_SetTextureScaleMode(Player_Tex, SDL_SCALEMODE_PIXELART);
}
void Player_InitMulti(int player_count) {
	SDL_GetMouseState(&MouseX, &MouseY);
	//if (player_count < MAX_PLAYERS ) {
		Player_Count = player_count ;
		player_data = calloc(player_count , sizeof(EntityData));
		for (int i = 0; i < Player_Count; i++) {
			player_data[i].entitySprRect.w = 64;
			player_data[i].entitySprRect.h = 64;
			player_data[i].entityRenderRect.x = SDL_rand(MouseX) * SDL_GetTicks();
			player_data[i].entityRenderRect.y = SDL_rand(MouseY);
			player_data[i].entityRenderRect.w = 256;
			player_data[i].entityRenderRect.h = 256;
			player_data[i].entityTex = Player_Tex;
	
		}
		
	//}
}
void Player_DrawMulti() {

	//if (Player_Count == 1) {
		//Entity_Draw(&player_data[0]);
		
	//}
	//else {
		for (int i = 0; i < Player_Count; i++) {
			player_data[i].entityRenderRect.x += 0.005f;
			Entity_NoPtrDraw(player_data[i]);
		}
	//}

	

}
void Player_UpdateMulti() {
		for (int i = 0; i < Player_Count; i++) {
			//player_data[i].entityRenderRect.x += 0.0005f;
			Entity_NoPtrUpdate(player_data[i]);
		}
	Player_DrawMulti();
}
void Player_Draw() {
	Player_DrawMulti();
	SDL_RenderTexture(Main_Renderer, Player_Tex, &PlayerIdle_Rect, &Player_Rect);

}
void Player_Update() {
	Player_Draw();
	Player_UpdateMulti();
#if 0
	for (int i = 1; i < 18; i++) {
		SDL_RenderTexture(Main_Renderer, Player_Tex, &PlayerIdle_Rect, &Player_Rect);
	}
#endif

	bool* is_keydown = SDL_GetKeyboardState(NULL);
	if (is_keydown[SDL_SCANCODE_D]) {
		//PlayerIdle_Rect.x = 32;
		Player_Rect.x += Main_Cfg->PlayerXSpeedModifier;
	}
	if (is_keydown[SDL_SCANCODE_A]) {
		//PlayerIdle_Rect.x = 32;
		Player_Rect.x -= Main_Cfg->PlayerXSpeedModifier;
	}
	if (SDL_HasRectIntersectionFloat(&Player_Rect, &PlayerBleeding_Rect) != true) {
	//	Player_Rect.y += 0.05f;
		Player_Rect.y += Main_Cfg->PlayerFallSpeedModifier;
	}

	if (is_keydown[SDL_SCANCODE_SPACE]) {
		Player_Rect.y -= Main_Cfg->PlayerYSpeedModifier;
 		//Player_Rect.y -= Main_Cfg->PlayerYSpeedModifier;
	}

#if 0
	if (is_keydown[SDL_SCANCODE_S]) {
		//PlayerIdle_Rect.x = 32;

		Player_Rect.y += 0.5f;
	}
	if (is_keydown[SDL_SCANCODE_W]) {
		//PlayerIdle_Rect.x = 16;
		Player_Rect.y -= 0.5f;
	}

#endif
#if 0
	if (PlayerIdle_Rect.x == 32) {
		PlayerIdle_Rect.x = 64;
	}
	else {
		PlayerIdle_Rect.x = 32;
	}
#endif
}
void Player_Reinit() {
	SDL_DestroySurface(Player_SwTex);
	SDL_DestroyTexture(Player_Tex);
	Player_Init();
}