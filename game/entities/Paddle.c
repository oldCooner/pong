#include "Paddle.h"

int Paddle_Init( int iScreenHeight, struct sPaddle *pPaddle )
{
    pPaddle->sPosicion.y = ( iScreenHeight * 0.5f ) - ( PADDLE_HEIGHT * 0.5f );
    pPaddle->sPosicion.x = 0;

    pPaddle->sPosicion.h = PADDLE_HEIGHT;
    pPaddle->sPosicion.w = PADDLE_WIDTH;

    return 1;
}