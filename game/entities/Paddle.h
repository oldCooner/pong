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

enum PADDLE_DIRECCION 
{
    PADDLE_MUEVE_ARRIBA,
    PADDLE_MUEVE_ABAJO
};

int Paddle_Init( int iScreenHeight, struct sPaddle *pPaddle );
void Paddle_Move( enum PADDLE_DIRECCION eDireccion, int iWindowHeight , struct sPaddle *pPaddle );

#endif