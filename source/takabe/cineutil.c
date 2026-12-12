#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#include "mgstype.h"
#include "takabe/cinema.h"      // for NewCinemaScreen, NewCinemaScreenClose

static int   cinema_screen_alive = FALSE;
static int   cinema_screen_time = 0;
static void *cinema_screen_actor = NULL;

void OpenCinemaScreen(int type, int time)
{
    void *screen;

    if (!cinema_screen_alive)
    {
        cinema_screen_alive = TRUE;
        cinema_screen_time = time;
        screen = NewCinemaScreen(time, type);
        cinema_screen_actor = screen;
    }
}

void CloseCinemaScreen(void)
{
    if (cinema_screen_time != 0 && cinema_screen_alive && cinema_screen_actor)
    {
        NewCinemaScreenClose(cinema_screen_actor);
        cinema_screen_actor = NULL;
        cinema_screen_alive = FALSE;
    }
}

void CheckCinemaTimeout(void)
{
    if (cinema_screen_time != 0 && --cinema_screen_time == 0)
    {
        cinema_screen_actor = NULL;
        cinema_screen_alive = FALSE;
    }
}
