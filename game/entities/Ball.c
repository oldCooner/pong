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
    pBall->iXVelocidad = ( rand() % 10 ) - 5; // un numero entre de (0 - 1) menos dos
    pBall->iYVelocidad = ( rand() % 10 ) - 5; // un numero entre de (0 - 1) menos dos

    return 1;
}


void Ball_Step( int iScreenWidth, int iScreenHeight, struct Ball *pBall )
{
    // Mueve la bola a nuevo posición
    pBall->sPosicion.x = pBall->sPosicion.x + pBall->iXVelocidad;
    pBall->sPosicion.y = pBall->sPosicion.y + pBall->iYVelocidad;

    /*
        COMPROBAR SI HAY COLISIIONES
        SI SÍ, CALCULAR VELOCIDAD NUEVE Y MUEVA
    */
    if( pBall->sPosicion.y <= 0 )
    { // la bolsa está demasiado alto, bajarlo

        pBall->iYVelocidad = pBall->iYVelocidad * -1;
        pBall->sPosicion.y = 0;

    } else if( ( pBall->sPosicion.y + BALL_SIZE ) >= iScreenHeight ) // la parte inferior de la bolsa
    { // la bolsa está demasiado baja, levantarlo

        pBall->iYVelocidad = pBall->iYVelocidad * -1;
        pBall->sPosicion.y = iScreenHeight - BALL_SIZE;

    } else if( ( pBall->sPosicion.x + BALL_SIZE ) >= iScreenWidth ) // el lado derecha de la bolsa
    { // la bolsa está demasiado derecha, invertirlo

        pBall->iXVelocidad = pBall->iXVelocidad * -1;
        pBall->sPosicion.x = iScreenWidth - BALL_SIZE;
    }

}