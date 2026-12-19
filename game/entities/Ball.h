#ifndef BALL_HEADER_
#define BALL_HEADER_

#include <SDL3/SDL.h>
#include <stdint.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

/*
  CONSTANTS
*/
#define BALL_SIZE 10 //10 pixel ball

struct Ball
{
    int8_t iYVelocidad; //la velocidad - no mas de 2
    int8_t iXVelocidad; //la velocidad - no mas de 2
    struct SDL_FRect sPosicion; //las posiciones en la pantella - 0xXXXXYYYY
};

int Ball_Init( uint32_t iCenterScreen, struct Ball *pBall );
void Ball_Step( int iScreenWidth, int iScreenHeight, struct Ball *pBall );

#endif