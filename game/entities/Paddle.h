#ifndef PADDLE_HEADER_
#define PADDLE_HEADER_

#define PADDLE_JUMP_BY_X 5 //how far the paddle will move per tick
#define PADDLE_WIDTH 5
#define PADDLE_HEIGHT 100

#include <SDL3/SDL.h>

struct sPaddle
{
    struct SDL_FRect sPosicion; //las posicioned del paddle
};

int Paddle_Init( int iScreenHeight, struct sPaddle *pPaddle );

#endif