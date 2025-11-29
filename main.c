#include <SDL2/SDL.h>
#include <SDL2/SDL2_gfxPrimitives.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>
#include "snake.h"
#include "map.h"

void sdl_init(char const *felirat, int szeles, int magas, SDL_Window **pwindow, SDL_Renderer **prenderer) {
    if (SDL_Init(SDL_INIT_EVERYTHING) < 0) {
        SDL_Log("Nem indithato az SDL: %s", SDL_GetError());
        exit(1);
    }
    SDL_Window *window = SDL_CreateWindow(felirat, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, szeles, magas, 0);
    if (window == NULL) {
        SDL_Log("Nem hozhato letre az ablak: %s", SDL_GetError());
        exit(1);
    }
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);
    if (renderer == NULL) {
        SDL_Log("Nem hozhato letre a megjelenito: %s", SDL_GetError());
        exit(1);
    }
    SDL_RenderClear(renderer);

    *pwindow = window;
    *prenderer = renderer;
}


Uint32 idozit(Uint32 ms, void *param) {
    SDL_Event ev;
    ev.type = SDL_USEREVENT;
    SDL_PushEvent(&ev);
    return ms;   /* ujabb varakozas */
}



int main(int argc, char *argv[]) {

	int width = 900;
	int height = 900;

	srand(time(NULL));
    /* ablak letrehozasa */
    SDL_Window *window;
    SDL_Renderer *renderer;
    sdl_init("Snake game 1.0", width, height, &window, &renderer);


    SDL_TimerID id = SDL_AddTimer(100, idozit, NULL);

    Map* map = map_make(30, width, height);
	Snake* snake = snake_make(map, (Point){15, 15});
	map_gen_apple(map);

	SDL_Event event;

	while(snake->live) {
		SDL_RenderClear(renderer);



		if(SDL_WaitEvent(&event)) {
			if(event.type == SDL_KEYDOWN) {
				snake_control(snake, event.key.keysym);
			}
			if(event.type == SDL_USEREVENT) {
				snake_step(snake);
			}
			if(event.type == SDL_QUIT) {
				snake_die(snake);
				break;
			}
		}

		map_draw(map, renderer);
		SDL_RenderPresent(renderer);
	}

	printf("Score: %d", snake->score);

	snake_free(snake);
	map_free(map);

	SDL_RemoveTimer(id);
    SDL_Quit();

    return 0;
}
