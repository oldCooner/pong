#ifndef PADDLE_HEADER_
#define PADDLE_HEADER_

#define PADDLE_JUMP_BY_X 5 //how far the paddle will move per tick
#define PADDLE_WIDTH 5
#define PADDLE_HEIGHT 100

#include <SDL3/SDL.h>

struct sPaddle
{
    struct SDL_FRect sPosicion; //las posiciones del paddle

    // velocidad para mover el paddle suave
    int8_t iYVelocidad;
};

enum PADDLE_ACTION
{
    PADDLE_MUEVE_ARRIBA,
    PADDLE_MUEVE_ABAJO,
    PADDLE_MUEVE_NO_MAS
};

int Paddle_Init( int iScreenHeight, struct sPaddle *pPaddle );
void Paddle_HandleInput( enum PADDLE_ACTION ePaddleAction, struct sPaddle *pPaddle );

void Paddle_Step( int iWindowHeight, struct sPaddle *pPaddle );

#endif