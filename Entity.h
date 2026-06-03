#pragma once
#ifndef ENTITY_H
#define ENTITY_H


#include <SDL3/SDL.h>
typedef struct EntityData {
	//SDL_Surface* Entity_SwTex;
	const char* name;
	const char* tex_path;
	SDL_Texture* entityTex;
	SDL_Color entityDebugColor;
	SDL_FRect entitySprRect;
	SDL_FRect entityRenderRect;
}EntityData;
typedef enum EntityInitFlags {
	INIT_USE_NAME_AS_TEX_NAME,
	INIT_USE_TEX_NAME,
	INIT_NO_TEXTURE
}EntityInitFlags;
EntityData* Entity_Create(const char* name,const char* tex_path, SDL_Color debug_color, SDL_FRect spr_rect, SDL_FRect render_rect);
void Entity_Init(EntityData* entity,EntityInitFlags init_flags);
void Entity_NoPtrDraw(EntityData entity);
void Entity_NoPtrUpdate(EntityData entity);
void Entity_Draw(EntityData* entity);
void Entity_Update(EntityData* entity);

void Entity_CreateTexture(EntityData* entity, const char* tex_name);
#endif