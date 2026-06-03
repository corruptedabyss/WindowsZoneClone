#include "Entity.h"
typedef enum OBJ_TYPE {
	NONE,
	LEFT_WALL,
	RIGHT_WALL,
	FLOOR
}OBJ_TYPE;
EntityData* Enemy_Init();
void Enemy_Draw(EntityData* data);
void Enemy_Update(EntityData* data);