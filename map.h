#ifndef MAP_H_INCLUDED
#define MAP_H_INCLUDED

#include "point.h"
#include <stdbool.h>
#include <SDL2/SDL.h>

typedef struct Snake Snake;

typedef enum FieldType { VoidField, SnakeField, AppleField, WallField} FieldType;

typedef struct Map {
	int size;
	FieldType** field;

	int width, height;
} Map;

Map* map_make(int size, int width, int height);

void map_free(Map* map);

void map_set_field(Map* map, Point p, FieldType ft);

void map_snake_step(Map* map, Snake* snake, Point p); //

void map_gen_apple(Map* map); //

void map_draw(Map* map, SDL_Renderer* renderer);

bool map_valid_point(Map* map, Point p);

#endif // MAP_H_INCLUDED
