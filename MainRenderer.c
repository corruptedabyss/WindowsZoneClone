#include "MainRenderer.h"
#include <Windows.h>
#include "Player.h"
#include <SDL3/SDL.h>
#include "GuiRenderer.h"
#include "Entity.h"
#include "EnemyTest.h"

extern EntityData* EnemyTest;
extern SDL_Window* Main_Window;
extern SDL_Renderer* Main_Renderer;
extern SDL_FRect Player_Rect;
extern SDL_Event Main_Event;
EntityData* test;
//const char* test = "TestSprite02_BleedingFromEye01";
//char WinIconName[46];
//int Player_WinFrame = 0;
//int frame_no = 0;
#if 0
SDL_Surface* PlayerBleeding_SWTex;
SDL_Texture* PlayerBleeding_Tex;
SDL_FRect PlayerBleeding_Rect = {128,0,128,128};
SDL_FRect PlayerBleeding_AnimRect = {0,0,128,128 };
#endif
SDL_FRect PlayerBleeding_Rect = { 0,1032,1917,45 };
SDL_Color Window_Color = { 0,0,0,255 };
void MainRenderer_Init() {
//	FindWindowW(L"", NULL);
#if 0
	PlayerBleeding_SWTex = SDL_LoadPNG("res\\TestSprite02_BleedingFromEye01-sheet.png");
	if (PlayerBleeding_SWTex != NULL) {
		PlayerBleeding_Tex = SDL_CreateTextureFromSurface(Main_Renderer, PlayerBleeding_SWTex);
	}
	else {
		SDL_Log("%s\n", SDL_GetError());
	}
#endif
 test = Enemy_Init();
		SDL_GetRenderDrawColor(Main_Renderer,&Window_Color.r,&Window_Color.g,&Window_Color.b,&Window_Color.a);
		Nuklear_Init();
	Player_Init();
}
void MainRenderer_Draw() {
#if 0
	SDL_SetRenderDrawColor(Main_Renderer, 233, 45, 0, 255);
	SDL_RenderFillRect(Main_Renderer, &PlayerBleeding_Rect);
		SDL_SetRenderDrawColor(Main_Renderer, Window_Color.r, Window_Color.g, Window_Color.b, Window_Color.a);
#endif
		//if (Test != NULL) {
			Enemy_Draw(test);
		//}
		//SDL_RenderDebugTextFormat(Main_Renderer, Player_Rect.x - 4, Player_Rect.y - 4, "X:%d Y:%d\n", Player_Rect.x, Player_Rect.y);
		Nuklear_Draw();
	Player_Draw();
}

void MainRenderer_Update() {
	
	//if (EnemyTest != NULL) {
		Enemy_Update(test);
	//}
	SDL_SetRenderDrawColor(Main_Renderer, 233, 45, 0, 255);
	SDL_RenderDebugTextFormat(Main_Renderer, Player_Rect.x - 16, Player_Rect.y - 16, "X:%f Y:%f\n", Player_Rect.x, Player_Rect.y);
	//SDL_RenderFillRect(Main_Renderer, &PlayerBleeding_Rect);
	SDL_SetRenderDrawColor(Main_Renderer, Window_Color.r, Window_Color.g, Window_Color.b, Window_Color.a);
#if 0
	if (Main_Event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
		if (Main_Event.button.button == SDL_BUTTON_RIGHT) {
			if (EnemyTest == NULL) {
				Enemy_Init();
			}
		}
	}
#endif
	Nuklear_Update();
	
	Player_Update();

}