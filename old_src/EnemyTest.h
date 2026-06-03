#pragma once
#include "Entity.h"
EntityData* Enemy_Init(float start_x,float start_y);
void Enemy_Draw(EntityData* entity);
void Enemy_Update(EntityData* entity);