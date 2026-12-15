#include "Game.h"

SDL_Renderer *pGameRenderer = NULL;
SDL_Window *pGameWindow = NULL;
int iWindowWidth, iWindowHeight;
struct Ball gameBall;

int Game_Init()
{
    if( SDL_CreateWindowAndRenderer( "c_sdl_template", 0, 0, SDL_WINDOW_FULLSCREEN, &pGameWindow, &pGameRenderer ) )
    {
        if( TTF_Init() )
        {

            //if( SDL_SetRenderVSync( pGameRenderer, 1 ) )
            //{
                SDL_SetRenderDrawColor( pGameRenderer, 0, 0, 0, 255 );

                SDL_SyncWindow( pGameWindow );
                SDL_GetWindowSize( pGameWindow, &iWindowWidth, &iWindowHeight );
                printf("La pantalla es X->%i y Y->%i", iWindowWidth, iWindowHeight);

                /*
                    LOAD ALL TEXTURES HERE
                */
                Ball_Init( ( ( iWindowWidth << 16 ) + iWindowHeight ) , &gameBall );
            /*
            } else
            {
                fprintf(stderr, "Failed to Initialize VSync! SDL ERROR: %s\n", SDL_GetError());
                return 0;
            }
                */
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
    int bGameRunning;

    SDL_SetRenderDrawColor( pGameRenderer, 0, 0, 0, 225 );
    SDL_RenderClear( pGameRenderer );
    Game_Render();
    SDL_RenderPresent( pGameRenderer );

    bGameRunning = 1;
    while(bGameRunning)
    {
        //get the end time of this loop for Frame Rating
        uint64_t iEndLoopAtYTicks = SDL_GetTicksNS() + NANOSECONDS_PER_FRAME;

        SDL_PollEvent(&sdlEvents);
        if( sdlEvents.type == SDL_EVENT_QUIT )
        {
            bGameRunning = 0;
            break;
        } else
        {
            Game_EventHandling();
        }

        if(!bGameRunning)
            break;

        // Main Game Loop
        Ball_Step( &gameBall );

        SDL_SetRenderDrawColor( pGameRenderer, 0, 0, 0, 255 );
        SDL_RenderClear(pGameRenderer);
        Game_Render();
        SDL_RenderPresent(pGameRenderer);

        if( SDL_GetTicksNS() < iEndLoopAtYTicks )
        { //sleep until this frame should end
            SDL_DelayNS( iEndLoopAtYTicks - SDL_GetTicksNS() );
        }
    }
}

void Game_Render()
{
    //draw white parts
    SDL_SetRenderDrawColor( pGameRenderer, 0xFF, 0xFF, 0xFF, 0xFF);
    SDL_RenderFillRect( pGameRenderer, &gameBall.sPosicion);
}

void Game_EventHandling()
{
    /*
        HANDLE SDL EVENTS HERE
    */
}