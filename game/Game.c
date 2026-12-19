#include "Game.h"

SDL_Renderer *pGameRenderer = NULL;
SDL_Window *pGameWindow = NULL;
int iWindowWidth, iWindowHeight;

struct sPaddle sPlayerPaddle;
struct Ball sGameBall;
uint8_t bGameRunning;

int Game_Init()
{
    if( SDL_CreateWindowAndRenderer( "c_sdl_template", 0, 0, SDL_WINDOW_FULLSCREEN, &pGameWindow, &pGameRenderer ) )
    {
        if( TTF_Init() )
        {
            if( ENABLE_V_SYNC )
            {
                if( ! SDL_SetRenderVSync( pGameRenderer, 1 ) )
                {
                    fprintf(stderr, "Failed to Initialize VSync! SDL ERROR: %s\n", SDL_GetError());
                    return 0;
                }
            }

            bGameRunning = 1;

            SDL_SyncWindow( pGameWindow );
            SDL_GetWindowSize( pGameWindow, &iWindowWidth, &iWindowHeight );

            /*
                LOAD ALL TEXTURES HERE
            */
            Ball_Init( ( ( iWindowWidth << 16 ) + iWindowHeight ) , &sGameBall );
            Paddle_Init( iWindowHeight, &sPlayerPaddle );
        } else
        {
            fprintf(stderr, "Failed to Initialize the TTF Module! SDL ERROR: %s\n", SDL_GetError());
            return 0;
        }
    } else
    {
        fprintf(stderr, "Failed to create window and renderer! SDL ERROR: %s\n", SDL_GetError());
        return 0;
    }

    return 1;
}

void Game_Close()
{
    SDL_DestroyRenderer(pGameRenderer);
    SDL_DestroyWindow(pGameWindow);

    pGameRenderer = NULL;
    pGameWindow = NULL;

    SDL_Quit();
}

void Game_Run()
{
    SDL_Event sdlEvents;

    while(bGameRunning)
    { // Main Game Loop
        uint64_t iEndLoopAtXTicks = SDL_GetTicks() + MILLISECONDS_PER_FRAME; //current time plus MILLISECONDS_PER_FRAME

        Game_Render();
        Game_EventHandling( &sdlEvents );
        Game_Tick();

        if(!bGameRunning)
            break;

        if( ( SDL_GetTicks() < iEndLoopAtXTicks ) && ( ENABLE_V_SYNC == 0 ) )
        { // sleep until this frame is over
          // DIY FRAME LIMITING
          SDL_Delay( iEndLoopAtXTicks - SDL_GetTicks() );
        }
    }
}

void Game_Render()
{
    SDL_SetRenderDrawColor( pGameRenderer, 0, 0, 0, 255 );
    SDL_RenderClear(pGameRenderer);
    /*
        INSERT CUSTOM RENDERING BELOW HERE
    */

    SDL_SetRenderDrawColor( pGameRenderer, 255, 255, 255, 255 );
    SDL_RenderFillRect( pGameRenderer, &sGameBall.sPosicion );
    SDL_RenderFillRect( pGameRenderer, &sPlayerPaddle.sPosicion );

    /*
        INSERT CUSTOM RENDERING ABOVE HERE
    */
    SDL_RenderPresent(pGameRenderer);
}

void Game_EventHandling( SDL_Event *pSDLEvent )
{
    while( SDL_PollEvent( pSDLEvent ) )
    {
        if( pSDLEvent->type == SDL_EVENT_QUIT )
        {
            bGameRunning = 0;
            break;
        }else if( pSDLEvent->type == SDL_EVENT_KEY_DOWN )
        { // el jugador está pulsando un botón
            switch( pSDLEvent->key.key )
            {
                case SDLK_UP:
                case SDLK_W:
                    Paddle_HandleInput( PADDLE_MUEVE_ARRIBA, &sPlayerPaddle );
                    break;
            
                case SDLK_DOWN:
                case SDLK_S:
                    Paddle_HandleInput( PADDLE_MUEVE_ABAJO, &sPlayerPaddle );
                    break;

                default:
                    break;
            }
        }else if ( pSDLEvent->type == SDL_EVENT_KEY_UP )
        {
            switch( pSDLEvent->key.key )
            {
                case SDLK_UP:
                case SDLK_W:
                case SDLK_DOWN:
                case SDLK_S:
                    Paddle_HandleInput( PADDLE_MUEVE_NO_MAS, &sPlayerPaddle );
                    break;

                default:
                    break;
            }

        }

    }

    /*
        HANDLE SDL EVENTS HERE
    */
}

void Game_Tick()
{
    /*
        HANDLE ANYTHING DURING ONE TICK HERE
    */

    Ball_Step( iWindowWidth, iWindowHeight, &sGameBall );
    Paddle_Step( iWindowHeight, &sPlayerPaddle );

    //Check ball for collision
}