#include "Paddle.h"

int Paddle_Init( int iScreenHeight, struct sPaddle *pPaddle )
{
    pPaddle->sPosicion.y = ( iScreenHeight * 0.5f ) - ( PADDLE_HEIGHT * 0.5f );
    pPaddle->sPosicion.x = 0;

    pPaddle->sPosicion.h = PADDLE_HEIGHT;
    pPaddle->sPosicion.w = PADDLE_WIDTH;

    return 1;
}

void Paddle_Move( enum PADDLE_DIRECCION eDireccion, int iWindowHeight , struct sPaddle *pPaddle )
{
    if( eDireccion == PADDLE_MUEVE_ARRIBA )
    {
        if( pPaddle->sPosicion.y > 0 )
        { // tenemos espacio para mover
            pPaddle->sPosicion.y = pPaddle->sPosicion.y - PADDLE_JUMP_BY_X;
            if( pPaddle->sPosicion.y < 0 )
            { // no quiero salir la pantalla
                pPaddle->sPosicion.y = 0;
            }
        }

    } else
    {
        if( ( pPaddle->sPosicion.y + pPaddle->sPosicion.h ) < iWindowHeight ) 
        { //tenemos espacio para mover
            pPaddle->sPosicion.y = pPaddle->sPosicion.y + PADDLE_JUMP_BY_X;

            if( ( pPaddle->sPosicion.y + pPaddle->sPosicion.h ) > iWindowHeight )
            { // no quiero salir la pantalla
                pPaddle->sPosicion.y = (iWindowHeight - PADDLE_HEIGHT);
            }
        }
    }
}