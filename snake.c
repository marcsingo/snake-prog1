
#include "snake.h"
#include "map.h"
#include "point.h"
#include <stdlib.h>

SnakeBody* snakebody_make(Point pos) {
	SnakeBody* sb = (SnakeBody*)malloc(sizeof(SnakeBody));
	sb->next = sb->prev = NULL;
	sb->pos = pos;
	return sb;
}

void snakebody_free(SnakeBody* sb) {
	if(sb == NULL) return;
	snakebody_free(sb->next);
	free(sb);
}

Snake* snake_make(Map* map, Point p) {
	Snake* snake = (Snake*)malloc(sizeof(Snake));
	snake_set_v(snake, North);
	snake->dir = North;
	snake->score = 0;
	snake->live = true;
	snake->map = map;
	snake->head = snake->tail = snakebody_make(p);

	map_set_field(map, p, SnakeField);

	return snake;
}

void snake_free(Snake* snake) {
	snakebody_free(snake->head);
	free(snake);
}

void move_body(Snake* s, Point ujhely) {
	map_set_field(s->map, s->tail->pos, VoidField);
	map_set_field(s->map, ujhely, SnakeField);

	SnakeBody* mozgo = s->tail;
	while(mozgo->prev != NULL) {
		mozgo->pos = mozgo->prev->pos;
		mozgo = mozgo->prev;
	}
	mozgo->pos = ujhely;
}

void snake_step(Snake* s) {
	Point ujhely = point_add(s->head->pos, s->v);
	map_snake_step(s->map, s, ujhely);
	move_body(s, ujhely);
}

void snake_eat(Snake* s) {
	s->score++;
	SnakeBody* uj = snakebody_make(s->tail->pos);
	uj->prev = s->tail;
	s->tail->next = uj;
	s->tail = uj;
}

void snake_die(Snake* s) {
	s->live = false;
}

void snake_set_v(Snake* snake, Direction dir) {
	Point t;
	switch(dir) {
		case North: if(snake->dir != South) t = (Point){0, -1}; else return;  break;
		case South: if(snake->dir != North) t = (Point){0, 1}; else return;   break;
		case East: if(snake->dir != West) t = (Point){1, 0}; else return;   break;
		case West: if(snake->dir != East) t = (Point){-1, 0}; else return;   break;
	}
	snake->v = t;
	snake->dir = dir;
}

void snake_control(Snake* s, SDL_Keysym ks) {
	switch(ks.sym) {
		case SDLK_w: snake_set_v(s, North); break;
		case SDLK_s: snake_set_v(s, South); break;
		case SDLK_a: snake_set_v(s, West);  break;
		case SDLK_d: snake_set_v(s, East);  break;
	}
}






