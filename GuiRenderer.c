#include "GuiRenderer.h"
#include <SDL3/SDL.h>
#include <limits.h>
#include "AppConfig.h"
#include "NuklearConfig.h"
#include "Player.h"

#define NK_IMPLEMENTATION
#include "nuklear.h"
#define NK_SDL3_RENDERER_IMPLEMENTATION
#include "nuklear_sdl3_renderer.h"
struct nk_context* MainUi_Ctx;
extern SDL_Window* Main_Window;
extern SDL_Renderer* Main_Renderer;
extern SDL_Event Main_Event;
extern AppConfig* Main_Cfg;
//char TexPathBuf[512];
#ifndef  USE_SLIDERS_FOR_SCALE
char StrWidth[8];
char StrHeight[8];
char StrRenderWidth[8];
char StrRenderHeight[8];
#endif // ! USE_SLIDERS_FOR_SCALE


bool IsUiVisible = false;
void Nuklear_DebugFontInit() {
	//Based on nuklear/demo/sdl3_renderer/main.c (Don't remove)
	struct nk_font_atlas* atlas;
	struct nk_font_config config = nk_font_config(0);
	struct nk_font* font;
	atlas = nk_sdl_font_stash_begin(MainUi_Ctx);
	font = nk_font_atlas_add_default(atlas, 13, &config);
	nk_sdl_font_stash_end(MainUi_Ctx);
	nk_style_set_font(MainUi_Ctx, &font->handle);
}

void Nuklear_Init() {
	MainUi_Ctx = nk_sdl_init(Main_Window, Main_Renderer, nk_sdl_allocator());
	Nuklear_DebugFontInit();
	nk_input_begin(MainUi_Ctx);
}
void Nuklear_Draw() {
	nk_input_end(MainUi_Ctx);
	if (IsUiVisible) {
		if (nk_begin(MainUi_Ctx, "Player Config", nk_rect(0, 80, 800, 600), NK_WINDOW_BORDER | NK_WINDOW_MOVABLE | NK_WINDOW_CLOSABLE | NK_WINDOW_MINIMIZABLE | NK_WINDOW_TITLE)) {
			nk_layout_row_dynamic(MainUi_Ctx, 16, 4);
			nk_label(MainUi_Ctx, "Player X Speed", NK_TEXT_ALIGN_TOP);
			nk_slider_float(MainUi_Ctx, 0.05f, &Main_Cfg->PlayerXSpeedModifier, 1000.0f, 0.05f);
			nk_layout_row_dynamic(MainUi_Ctx, 16, 4);
			nk_label(MainUi_Ctx, "Player Y Speed", NK_TEXT_ALIGN_TOP);
			nk_slider_float(MainUi_Ctx, 0.05f, &Main_Cfg->PlayerYSpeedModifier, 1000.0f, 0.05f);
			
#ifdef USE_SLIDERS_FOR_SCALE
			nk_layout_row_dynamic(MainUi_Ctx, 16, 4);
			nk_label(MainUi_Ctx, "Player Width", NK_TEXT_ALIGN_TOP);
			nk_slider_int(MainUi_Ctx, 0, &Main_Cfg->PlayerWidth, 32768, 1);
			nk_layout_row_dynamic(MainUi_Ctx, 16, 4);
			nk_label(MainUi_Ctx, "Player Height", NK_TEXT_ALIGN_TOP);
			nk_slider_int(MainUi_Ctx, 0, &Main_Cfg->PlayerHeight, 32768, 1);
			nk_layout_row_dynamic(MainUi_Ctx, 16, 4);
			nk_label(MainUi_Ctx, "Player Width Dst Scale", NK_TEXT_ALIGN_TOP);
			nk_slider_int(MainUi_Ctx, 0, &Main_Cfg->PlayerRenderWidth, 32768, 1);
			nk_layout_row_dynamic(MainUi_Ctx, 16, 4);
			nk_label(MainUi_Ctx, "Player Height Dst Scale", NK_TEXT_ALIGN_TOP);
			nk_slider_int(MainUi_Ctx, 0, &Main_Cfg->PlayerRenderHeight, 32768, 1);
			//nk_label(MainUi_Ctx, "Player Y Speed", NK_TEXT_ALIGN_TOP);
			//nk_layout_row_dynamic(MainUi_Ctx, 16, 4);
#else
			nk_layout_row_dynamic(MainUi_Ctx, 24, 4);
			nk_label(MainUi_Ctx, "Player Width", NK_TEXT_ALIGN_TOP);
			nk_edit_string_zero_terminated(MainUi_Ctx, NK_EDIT_DEFAULT | NK_EDIT_BOX, StrWidth, 6, NULL);
			nk_layout_row_dynamic(MainUi_Ctx, 24, 4);
			nk_label(MainUi_Ctx, "Player Height", NK_TEXT_ALIGN_TOP);
			nk_edit_string_zero_terminated(MainUi_Ctx, NK_EDIT_DEFAULT | NK_EDIT_BOX, StrHeight,6, NULL);
			nk_layout_row_dynamic(MainUi_Ctx, 24, 4);
			nk_label(MainUi_Ctx, "Player Width Dst Scale", NK_TEXT_ALIGN_TOP);
			nk_edit_string_zero_terminated(MainUi_Ctx, NK_EDIT_DEFAULT | NK_EDIT_BOX, StrRenderWidth, 6, NULL);
			nk_layout_row_dynamic(MainUi_Ctx, 24, 4);
			nk_label(MainUi_Ctx, "Player Height Dst Scale", NK_TEXT_ALIGN_TOP);
			nk_edit_string_zero_terminated(MainUi_Ctx, NK_EDIT_DEFAULT | NK_EDIT_BOX, StrRenderHeight, 6, NULL);
#endif
			nk_layout_row_dynamic(MainUi_Ctx, 16, 2);
			nk_label(MainUi_Ctx, "Player Texture Path", NK_TEXT_ALIGN_LEFT);
			nk_layout_row_dynamic(MainUi_Ctx, 32, 1);
			nk_edit_string_zero_terminated(MainUi_Ctx, NK_EDIT_DEFAULT | NK_EDIT_BOX, Main_Cfg->TexturePath, 512, NULL);
			//nk_layout_row_push(MainUi_Ctx, 50.0);
			nk_layout_row_static(MainUi_Ctx, 0, 64, 2);
			if (nk_button_label(MainUi_Ctx, "Apply") == true){
				//Main_Cfg->TexturePath = TexPathBuf;
#ifndef USE_SLIDERS_FOR_SCALE
				Main_Cfg->PlayerWidth = SDL_atoi(StrWidth);
				Main_Cfg->PlayerHeight = SDL_atoi(StrHeight);
				Main_Cfg->PlayerRenderWidth = SDL_atoi(StrRenderWidth);
				Main_Cfg->PlayerRenderHeight = SDL_atoi(StrRenderHeight);
#endif
				Config_WriteToFile(Main_Cfg);
				Player_Reinit();
		
			}
#if 0
			if (nk_button_label(MainUi_Ctx, "WriteToConfig") == true) {
				//Main_Cfg->TexturePath = TexPathBuf;
				//SDL_IOFromFile("res\\config.lua", "w");
				Config_WriteToFile(Main_Cfg);
				//Player_Reinit();

			}
#endif
			//nk_label()
			//nk_text(MainUi_Ctx, "Player Texture Path",32, NK_TEXT_ALIGN_TOP);
			//nk_widget_text()
			//nk_button_label(MainUi_Ctx, "Test1");
		}

		nk_end(MainUi_Ctx);
	}
	
}
void Nuklear_Update() {
	
	Nuklear_Draw();
	
	//nk_input_end(MainUi_Ctx);
	
	nk_sdl_render(MainUi_Ctx, NK_ANTI_ALIASING_OFF);
	nk_sdl_update_TextInput(MainUi_Ctx);
	nk_input_begin(MainUi_Ctx);
	nk_sdl_handle_event(MainUi_Ctx, &Main_Event);
}
