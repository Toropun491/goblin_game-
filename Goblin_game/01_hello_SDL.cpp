/*This source code copyrighted by Lazy Foo' Productions 2004-2024
and may not be redistributed without written permission.*/

//Using SDL and standard IO
#include <SDL.h>
#include <stdio.h> 
#include <iostream>
#include <SDL_image.h>

//Screen dimension constants
const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;
//The window we'll be rendering to
SDL_Window* window = NULL;

//The surface contained by the window
SDL_Surface* screenSurface = NULL;
SDL_Surface* currentSurface = NULL;


enum KeyPressSurfaces {
	KEY_PRESS_SURFACE_DEFAULT,
	KEY_PRESS_SURFACE_UP,
	KEY_PRESS_SURFACE_DOWN,
	KEY_PRESS_SURFACE_LEFT,
	KEY_PRESS_SURFACE_RIGHT,
	KEY_PRESS_SURFACE_TOTAL
};
SDL_Surface* surfaces[KEY_PRESS_SURFACE_TOTAL];




bool init() {
	if (SDL_Init(SDL_INIT_VIDEO) < 0) {
		printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
		return false;
	}
	int imgFlags = IMG_INIT_PNG;
	if (!(IMG_Init(imgFlags) & imgFlags)) {
		printf("SDL_image could not initialize! SDL_image Error: %s\n",
			IMG_GetError());
		return false;
	}
	window = SDL_CreateWindow("SDL Tutorial", SDL_WINDOWPOS_UNDEFINED,
		SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH,
		SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
	if (window == NULL) {
		printf("Window could not be created! SDL_Error: %s\n", SDL_GetError());
		return false;
	}
	screenSurface = SDL_GetWindowSurface(window);
	return true;
}




SDL_Surface* load_surface(std::string path) {
	SDL_Surface* loadedSurface = IMG_Load(path.c_str());
	SDL_Surface* optimizedSurface = NULL;

	if (loadedSurface == NULL) {
		printf("Unable to load image %s! SDL_image Error: %s\n",
			path.c_str(), IMG_GetError());
	}
	else
	{
		optimizedSurface = SDL_ConvertSurface(loadedSurface, screenSurface->format, 0);
		if (optimizedSurface == NULL) {
			printf("Unable to optimize image %s! SDL Error: %s\n",
				path.c_str(), SDL_GetError());
		}

		SDL_FreeSurface(loadedSurface);
	}

	return optimizedSurface;
}




bool load_surfaces() {
	bool success = true;

	surfaces[KEY_PRESS_SURFACE_DEFAULT] = load_surface("foxford.png");
	if (surfaces[KEY_PRESS_SURFACE_DEFAULT] == NULL) {
		std::cout << "Failed to load default picture!!!\n";
		success = false;
	}
	surfaces[KEY_PRESS_SURFACE_UP] = load_surface("up.bmp");
	if (surfaces[KEY_PRESS_SURFACE_UP] == NULL) {
		std::cout << "Failed to load default picture!!!\n";
		success = false;
	}
	surfaces[KEY_PRESS_SURFACE_DOWN] = load_surface("down.bmp");
	if (surfaces[KEY_PRESS_SURFACE_DOWN] == NULL) {
		std::cout << "Failed to load default picture!!!\n";
		success = false;
	}
	surfaces[KEY_PRESS_SURFACE_LEFT] = load_surface("left.jpg");
	if (surfaces[KEY_PRESS_SURFACE_LEFT] == NULL) {
		std::cout << "Failed to load default picture!!!\n";
		success = false;
	}
	surfaces[KEY_PRESS_SURFACE_RIGHT] = load_surface("right.bmp");
	if (surfaces[KEY_PRESS_SURFACE_RIGHT] == NULL) {
		std::cout << "Failed to load default picture!!!\n";
		success = false;
	}


	return success;
}

//()(* *)()
//	   0

void deinit() {
	//Destroy image
	SDL_FreeSurface(currentSurface);
	currentSurface = NULL;
	//Destroy window
	SDL_DestroyWindow(window);
	window = NULL;
	//Quit SDL subsystems
	SDL_Quit();
}




int main(int argc, char* args[]) {
	if (init() == false) {
		std::cout << "Error, can't init SDL!" << "\n";
		return -1;
	}

	load_surfaces();

	screenSurface = SDL_GetWindowSurface(window);
	currentSurface = surfaces[KEY_PRESS_SURFACE_DEFAULT];
	bool quit = false;
	SDL_Event e;
	while (!quit) {
		while (SDL_PollEvent(&e) != 0)
		{
			//User requests quit
			if (e.type == SDL_QUIT)
			{
				quit = true;
			}
			//User presses a key
			else if (e.type == SDL_KEYDOWN)
			{
				//Select surfaces based on key press
				switch (e.key.keysym.sym)
				{
				case SDLK_UP:
					currentSurface = surfaces[KEY_PRESS_SURFACE_UP];
					break;

				case SDLK_DOWN:
					currentSurface = surfaces[KEY_PRESS_SURFACE_DOWN];
					break;

				case SDLK_LEFT:
					currentSurface = surfaces[KEY_PRESS_SURFACE_LEFT];
					break;

				case SDLK_RIGHT:
					currentSurface = surfaces[KEY_PRESS_SURFACE_RIGHT];
					break;

				default:
					currentSurface = surfaces[KEY_PRESS_SURFACE_DEFAULT];
					break;
				}
			}
		}
		SDL_Rect stretchRect;
		stretchRect.x = 0;
		stretchRect.y = 0;
		stretchRect.w = SCREEN_WIDTH;
		stretchRect.h = SCREEN_HEIGHT;
		SDL_BlitScaled(currentSurface, NULL, screenSurface, &stretchRect);
		SDL_UpdateWindowSurface(window);
	}
	return 0;
}
