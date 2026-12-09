#include "mel10.h"

/*---------------------------------------------------------------------------*/

static void UpdatePhysics( Work *work )
{
    CONTROL *ctrl;

    work->target->class = TARGET_FLAG;

    ctrl = &work->control;
    ctrl->height = work->body.height;
    ctrl->r_sphere = GV_NearExp2( ctrl->r_sphere, 450 );

    if ( work->gravity < 0 && ctrl->grounded )
    {
        work->gravity = 0;
    }

    work->gravity -= 16;
    ctrl->step.vy = work->gravity;
}

/*---------------------------------------------------------------------------*/

void ML10_Init( Work *work )
{
    ML10_Reset( work );
}

void ML10_Act( Work *work )
{
    ML10_Think( work );
    UpdatePhysics( work );
}
