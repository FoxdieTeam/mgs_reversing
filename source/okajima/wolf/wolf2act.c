#include "wolf2.h"

/*---------------------------------------------------------------------------*/

static void UpdatePhysics(Work *work)
{
    CONTROL *control;

    work->f65C->class = TARGET_SEEK | TARGET_POWER | TARGET_AVAIL;
    work->f660->class = TARGET_SEEK | TARGET_POWER | TARGET_AVAIL;

    control = &work->control;
    control->height = work->body.height;

    if (work->f6BC < 0 && control->grounded != 0)
    {
        work->f6BC = 0;
    }

    work->f6BC -= 16;
    control->step.vy = work->f6BC;
}

/*---------------------------------------------------------------------------*/

void WOLF_Init(Work *work)
{
    WOLF_Reset(work);
}

void WOLF_Act(Work *work)
{
    WOLF_Think(work);
    UpdatePhysics(work);
}
