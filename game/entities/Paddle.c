#include "Paddle.h"

int Paddle_Init( int iScreenHeight, struct sPaddle *pPaddle )
{
    pPaddle->sPosicion.y = ( iScreenHeight * 0.5f ) - ( PADDLE_HEIGHT * 0.5f );
    pPaddle->sPosicion.x = 0;

    pPaddle->sPosicion.h = PADDLE_HEIGHT;
    pPaddle->sPosicion.w = PADDLE_WIDTH;

    pPaddle->iYVelocidad = 0;

    return 1;
}

void Paddle_HandleInput( enum PADDLE_ACTION ePaddleAction, struct sPaddle *pPaddle )
{
    switch( ePaddleAction )
    {
        case PADDLE_MUEVE_ARRIBA:
            pPaddle->iYVelocidad = 0 - PADDLE_JUMP_BY_X;
            break;
    
        case PADDLE_MUEVE_ABAJO:
            pPaddle->iYVelocidad = PADDLE_JUMP_BY_X;
            break;

        case PADDLE_MUEVE_NO_MAS:
            pPaddle->iYVelocidad = 0;
            break;
    
        default:
            break;
    }
}


void Paddle_Step( int iWindowHeight, struct sPaddle *pPaddle )
{
    pPaddle->sPosicion.y += pPaddle->iYVelocidad; //mueve

    // la revisa
    if( pPaddle->sPosicion.y < 0 )
    { // demasiado alto
        pPaddle->sPosicion.y = 0;
    }
    else if ( ( pPaddle->sPosicion.y + PADDLE_HEIGHT ) > iWindowHeight  )
    { // demasiado bajo
        pPaddle->sPosicion.y = iWindowHeight - PADDLE_HEIGHT;
    }
}