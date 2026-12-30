#include "jeep_emy.h"

/*---------------------------------------------------------------------------*/

static void CheckPlayer( Work *work )
{
    SVECTOR dir;

    GV_SubVec3( &GM_PlayerPosition, &work->control.mov, &dir );
    dir.vy = 0;

    work->sn_dir = GV_VecDir2( &dir );
    work->sn_dis = GV_VecLen3( &dir );
}

/*---------------------------------------------------------------------------*/

void JeepEnemyActionMain( Work *work )
{
    CheckPlayer( work );
    JeepEnemyThink( work );
    JEEP_EMY_Action( work );
}
