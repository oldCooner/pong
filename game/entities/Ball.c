#include "Ball.h"

/*
    NOTAS PARA EL DESAROLLAR
    - velocidad necesita permitir numeros negativos 
*/

/*
    uint32_t packedEvent;
    F = From
    T = To
    E = Event

    packedEvent = 0xFFTTEEEE

    uint8_t eventFrom = ( packedEvent >> 24 ) & 0x000000FF;
    uint8_t eventTo = ( packedEvent >> 16 ) & 0x000000FF;
    uint16_t int eventIs = packedEvent & 0x0000FFFF;
*/

int Ball_Init( uint32_t iCenterScreen, struct Ball *pBall )
{
    // place ball in middle screen, minus offset
    pBall->sPosicion.x = ( ( iCenterScreen >> 16 ) & 0x0000FFFF ) * 0.5f;
    pBall->sPosicion.y = ( iCenterScreen & 0x0000FFFF ) * 0.5f;
    pBall->sPosicion.h = pBall->sPosicion.w = BALL_SIZE;

    //generate random velocity
    srand( (unsigned int)time(NULL) );
    pBall->iXVelocidad = ( rand() % 5 ) - 2; // un numero entre de (0 - 1) menos dos
    pBall->iYVelocidad = ( rand() % 5 ) - 2; // un numero entre de (0 - 1) menos dos

    return 1;
}


void Ball_Step( struct Ball *pBall )
{
    pBall->sPosicion.x = pBall->sPosicion.x + pBall->iXVelocidad;
    pBall->sPosicion.y = pBall->sPosicion.y + pBall->iYVelocidad;
}