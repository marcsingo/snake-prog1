
#include "map.h"
#include "point.h"
#include "snake.h"
#include <stdbool.h>
#include <SDL2/SDL2_gfxPrimitives.h>

Map* map_make(int size, int width, int height) {
	Map* map = (Map*)malloc(sizeof(Map));
	map->size = size;
	map->width = width;
	map->height = height;

	map->field = (FieldType**)malloc(sizeof(FieldType*)*size);
	for(int i = 0; i < size; i++) {
		map->field[i] = (FieldType*)malloc(sizeof(FieldType)*size);
	}

	for(int i = 0; i < size; i++) {
		for(int j = 0; j < size; j++) {
			map->field[i][j] = VoidField;
		}
	}

	return map;
}

void map_free(Map* map) {
	for(int i = 0; i < map->size; i++) {
		free(map->field[i]);
	}
	free(map->field);
	free(map);
}

void map_set_field(Map* map, Point p, FieldType ft) {
	if(!map_valid_point(map, p)) return;
	map->field[p.x][p.y] = ft;
}

FieldType get_field(Map* map, Point p) {
	return map->field[p.x][p.y];
}

void map_snake_step(Map* map, Snake* snake, Point p) {


	if(map_valid_point(map, p)) {
		if(get_field(map, p) == WallField || get_field(map, p) == SnakeField) {
			snake_die(snake);
		} else {
			if(get_field(map, p) == AppleField) {
				for(int i = 0; i < 2; i++) snake_eat(snake);
				map_set_field(map, p, VoidField);
				map_gen_apple(map);
			}
		}
	} else {
		snake_die(snake);
	}
}

void map_gen_apple(Map* map) {
	Point p;
	do {
		p = (Point){rand() % map->size, rand() % map->size};
	} while(get_field(map, p) == SnakeField);
	map_set_field(map, p, AppleField);
}

bool map_valid_point(Map* map, Point p) {
	if(p.x < 0 || p.y < 0) return false;
	if(p.x >= map->size || p.y >= map->size) return false;
	return true;
}

void map_draw(Map* map, SDL_Renderer* renderer) {
	int w = map->width / map->size;
	int h = map->height / map->size;

	for(int i = 0; i < map->size; i++) {
		for(int j = 0; j < map->size; j++) {
			int r, g, b;
			switch(map->field[i][j]) {
				case VoidField: r = g = b = 0; break;
				case AppleField: r = 255; g = b = 0; break;
				case SnakeField: g = 200; r = b = 0; break;
				case WallField: r = g = b = 200;   break;
			}
			boxRGBA(renderer,
							i*w, j*h,
							(i+1)*w, (j+1)*h,
							r, g, b, 255);
		}
	}
}
