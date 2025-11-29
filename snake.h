#ifndef SNAKE_H_INCLUDED
#define SNAKE_H_INCLUDED

#include <SDL2/SDL.h>
#include "map.h"
#include <stdbool.h>

typedef enum Direction {North, South, East, West} Direction;

typedef struct SnakeBody {
	Point pos;
	struct SnakeBody* next;
	struct SnakeBody* prev;
} SnakeBody;

SnakeBody* snakebody_make(Point pos);

void snakebody_free(SnakeBody* sb);

typedef struct Snake {
	SnakeBody* head;
	SnakeBody* tail;
	Point v;
	Direction dir;
	int score;
	bool live;


	Map* map;
} Snake;

Snake* snake_make(Map* m, Point p); //

void snake_free(Snake* s); //

void snake_step(Snake* s); //

void snake_eat(Snake* s); //

void snake_die(Snake* s); //

void snake_control(Snake* s, SDL_Keysym ks); //

void snake_set_v(Snake* snake, Direction dir); //

#endif // SNAKE_H_INCLUDED
