#include "jeep_emy.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"
#include "strcode.h"

#include "overlays/s19b/takabe/jeep.h"
#include "takabe/thing.h"
#include "takabe/util.h"

/*---------------------------------------------------------------------------*/

#define BODY_FLAG   (DG_FLAG_TEXT|DG_FLAG_TRANS|DG_FLAG_SHADE|DG_FLAG_GBOUND)
#define WEAPON_FLAG (DG_FLAG_TEXT|DG_FLAG_TRANS|DG_FLAG_SHADE|DG_FLAG_GBOUND\
                    |DG_FLAG_ONEPIECE)

/*---------------------------------------------------------------------------*/

static void Act(Work *work)
{
    VECTOR   scale = {2048, 2048, 2048};
    VECTOR   player_dist;
    CONTROL *control;
    SVECTOR *vec;
    int      i;
    int      update;
    int      dist;
    DG_DEF  *def;
    DG_MDL  *mdl;
    DG_OBJ  *obj;
    int      n_models;

    control = &work->control;
    GV_AddVec3(&control->mov, &Takabe_JeepSystem.pos, &control->mov);
    GV_AddVec3(&work->pos, &Takabe_JeepSystem.pos, &work->pos);
    GV_AddVec3(&work->next, &Takabe_JeepSystem.pos, &work->next);

    vec = work->nodes;
    for (i = work->n_nodes; i > 0; i--, vec++)
    {
        GV_AddVec3(vec, &Takabe_JeepSystem.pos, vec);
    }

    if (control->mov.vz > 16000)
    {
        GV_DestroyActor(work);
    }

    GM_ActMotion(&work->body);

    if (work->pushed != 0)
    {
        control->step.vx = work->push.vx;
        control->step.vz = work->push.vz;
    }

    update = 0;

    control->height = work->body.height / 2;
    control->step.vx /= 2;
    control->step.vy /= 2;
    control->step.vz /= 2;

    GM_ActControl(control);
    GM_ActObject(&work->body);

    ScaleMatrix(&work->body.objs->world, &scale);
    DG_GetLightMatrix(&control->mov, work->light);

    GM_MoveTarget(work->target1, &work->control.mov);
    GM_MoveTarget(work->target2, &work->control.mov);

    JeepEnemyActionMain(work);
    Takabe_TransRelativityVector(&DG_Chanl(0)->eye, &control->mov, &player_dist);

    if (player_dist.vz > 0)
    {
        dist = (GM_Camera.zoom * 1000) / player_dist.vz;
    }
    else
    {
        dist = 32000;
    }

    if (dist < 64)
    {
        if (work->lod == 0)
        {
            work->lod = 1;
            update = 1;
        }
    }
    else
    {
        if (work->lod == 1)
        {
            work->lod = 0;
            update = 1;
        }
    }

    if (update)
    {
        DG_FreeObjsPacket(work->body.objs, 0);
        DG_FreeObjsPacket(work->body.objs, 1);

        def = work->models[work->lod];
        work->body.objs->def = def;

        mdl = def->models;
        obj = work->body.objs->objs;
        for (n_models = def->n_x_models; n_models > 0; n_models--)
        {
            obj->n_packs = mdl->n_faces;
            obj->model = mdl;
            mdl++;
            obj++;
        }
    }
}

static void GetMidpoint( SVECTOR *vec )
{
    vec->vx /= 2;
    vec->vy /= 2;
    vec->vz /= 2;
    GV_AddVec3( vec, &Takabe_JeepSystem.field_38, vec );
}

static int GetResources(Work *work, int name, int where)
{
    CONTROL *control;
    char    *pos;
    char    *dir;
    SVECTOR *vec;
    int      i;
    OBJECT  *body;
    OBJECT  *weapon;

    control = &work->control;
    if (GM_InitControl(control, name, where) < 0)
    {
        return -1;
    }

    pos = GCL_GetOption('p');
    dir = GCL_GetOption('d');
    GM_ConfigControlString(control, pos, dir);
    GM_ConfigControlAttribute(control, RADAR_SIGHT | RADAR_VISIBLE);
    GM_ConfigControlInterp(control, 4);

    work->n_nodes = THING_Gcl_GetInt('n');
    if ((work->n_nodes > 0) && GCL_GetOption('a'))
    {
        vec = work->nodes;
        for (i = work->n_nodes; i > 0; i--, vec++)
        {
            GCL_StrToSV(GCL_NextStr(), (short *)vec);
            GetMidpoint(vec);
        }
    }

    GetMidpoint(&control->mov);

    body = &work->body;
    weapon = &work->weapon;

    GM_InitObject(body, KMD_IPPANHEI, BODY_FLAG, OAR_ENEMY);
    GM_ConfigObjectJoint(body);
    GM_ConfigMotionControl(body, &work->m_ctrl, OAR_ENEMY, work->m_segs1, work->m_segs2, control, work->rots);
    GM_ConfigObjectLight(body, work->light);

    work->models[0] = body->objs->def;
    work->models[1] = GV_GetCache(GV_CacheID(KMD_LOW_109P, 'k'));

    GM_InitObject(weapon, KMD_FAMAS, WEAPON_FLAG, 0);
    GM_ConfigObjectLight(weapon, work->light);
    GM_ConfigObjectRoot(weapon, body, 4);

    work->target1 = GM_AllocTarget();
    work->target2 = GM_AllocTarget();

    work->hom = GM_SetHomingTarget(&body->objs->world, &work->control);
    if (work->hom)
    {
        work->hom->flag = 1;
    }

    control->r_sphere = -1;

    work->think1 = 0;
    work->think2 = 0;
    work->think3 = 0;

    work->pos = control->mov;
    work->next = work->nodes[0];

    return 0;
}

static void Die( Work *work )
{
    GM_FreeTarget( work->target1 );
    GM_FreeTarget( work->target2 );
    GM_ResetHomingTarget( work->hom );
    GM_FreeObject( &work->weapon );
    GM_FreeControl( &work->control );
    GM_FreeObject( &work->body );
}

/*---------------------------------------------------------------------------*/

void *NewJeepEnemy( int name, int where )
{
    Work *work;

    work = GV_NewActor( GV_ACTOR_USER, sizeof(Work) );
    if ( work != NULL )
    {
        GV_SetNamedActor( work, Act, Die, "jeep_emy.c" );

        if ( GetResources( work, name, where ) < 0 )
        {
            GV_DestroyActor( work );
            return 0;
        }
    }
    return (void *)work;
}
