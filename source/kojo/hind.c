#include "hind.h"
#include "unknown.h"

/*---------------------------------------------------------------------------*/

extern void HindAct(LPHINDACT lpAct);
extern void HindDie(LPHINDACT lpAct);

static SVECTOR TargetSize = {5000, 3000, 5000};
static SVECTOR TargetForce = {100, 0, 0};

/*---------------------------------------------------------------------------*/

static void GetInts( char *opt, int *out )
{
    char *str;

    while ( ( str = GCL_NextStr() ) != NULL )
    {
        *out++ = GCL_StrToInt( str );
    }
}

/*---------------------------------------------------------------------------*/

void *NewHindBoss( int name, int where )
{
    SVECTOR   svec;
    VECTOR    vec1, vec2, vec3;
    LPHINDACT lpAct;
    HZD_SEG  *walls;
    HZD_FLR  *floors;
    int       i;
    char     *str;

    lpAct = GV_NewActor(GV_ACTOR_USER, sizeof(HINDACT));
    if (lpAct == NULL)
    {
        return NULL;
    }

    GV_SetNamedActor(lpAct, HindAct, HindDie, "hind.c");

    if (GM_InitControl(&lpAct->control, name, where) < 0)
    {
        GV_DestroyActor(&lpAct->actor);
        return NULL;
    }

    lpAct->name = name;

    lpAct->body_light[0].t[0] = 16;
    lpAct->body_light[0].t[1] = 16;
    lpAct->body_light[0].t[2] = 16;

    if (GCL_GetOption('a'))
    {
        str = GCL_NextStr();
        if (str)
        {
            lpAct->body_light[0].t[0] = GCL_StrToInt(str);
        }

        str = GCL_NextStr();
        if (str)
        {
            lpAct->body_light[0].t[1] = GCL_StrToInt(str);
        }

        str = GCL_NextStr();
        if (str)
        {
            lpAct->body_light[0].t[2] = GCL_StrToInt(str);
        }
    }

    lpAct->field_41C = 233;
    lpAct->field_420 = 205;

    if (GCL_GetOption('r'))
    {
        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_41C = GCL_StrToInt(str);
        }

        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_420 = GCL_StrToInt(str);
        }
    }

    if (GCL_GetOption('e'))
    {
        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_424 = GCL_StrToInt(str) * 1000000 / 108000 * 16;
        }
        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_428 = GCL_StrToInt(str) * 16 / 30;
        }
        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_42C = GCL_StrToInt(str) * 4096 / 360;
        }
    }

    lpAct->field_444 = 1;

    if (GCL_GetOption('d'))
    {
        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_430 = lpAct->field_434 = GCL_StrToInt(str);
        }

        lpAct->damage = 1024 / lpAct->field_430 + 1;

        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_438 = (GCL_StrToInt(str) + 1);
        }
        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_43C = GCL_StrToInt(str) * 1000000 / 108000 * 16;
        }
        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_440 = GCL_StrToInt(str) * 16 / 30;
        }
        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_444 = GCL_StrToInt(str);
        }

        if (lpAct->field_444 <= 0)
        {
            lpAct->field_444 = 1;
        }
    }

    if (GCL_GetOption('g'))
    {
        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_448 = GCL_StrToInt(str) + 1;
        }
        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_44C = GCL_StrToInt(str) * 4096 / 360;
        }
        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_450 = GCL_StrToInt(str) * 4096 / 360;
        }
        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_454 = GCL_StrToInt(str) * 4096 / 360;
        }
        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_458 = GCL_StrToInt(str) * 4096 / 360;
        }
        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_45C = GCL_StrToInt(str);
        }
        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_460 = GCL_StrToInt(str);
        }
        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_464 = GCL_StrToInt(str) * 1000;
        }
        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_468 = GCL_StrToInt(str) * 1000000 / 108000;
        }
    }

    if (GCL_GetOption('m'))
    {
        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_46C = GCL_StrToInt(str);
        }
        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_470 = GCL_StrToInt(str);
        }
        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_474 = GCL_StrToInt(str) + 1;
        }
        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_478 = GCL_StrToInt(str) * 4096 / 360;
        }
        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_47C = GCL_StrToInt(str) * 4096 / 360;
        }
        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_480 = GCL_StrToInt(str);
        }
        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_484 = GCL_StrToInt(str);
        }
        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_488 = GCL_StrToInt(str) * 1000;
        }
        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_48C = GCL_StrToInt(str) * 1000000 / 108000;
        }
        str = GCL_NextStr();
        if (str)
        {
            if (GCL_StrToInt(str) == 1)
            {
                lpAct->field_490 = &GM_PlayerPosition;
            }
        }
    }

    if (GCL_GetOption('p'))
    {
        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_4BC.vx = GCL_StrToInt(str) * 1000;
        }

        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_4BC.vy = GCL_StrToInt(str) * 1000;
        }

        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_4BC.vz = (GCL_StrToInt(str) * 1000);
        }

        lpAct->field_5FC = lpAct->field_4BC;
        lpAct->field_60C = lpAct->field_4BC;

        str = GCL_NextStr();
        if (str)
        {
            lpAct->control.turn.vx = GCL_StrToInt(str) * 4096 / 360;
        }

        str = GCL_NextStr();
        if (str)
        {
            lpAct->control.turn.vy = GCL_StrToInt(str) * 4096 / 360;
        }

        str = GCL_NextStr();
        if (str)
        {
            lpAct->control.turn.vz = GCL_StrToInt(str) * 4096 / 360;
        }

        str = GCL_NextStr();
        if (str)
        {
            svec.vx = 0;
            svec.vy = 0;
            svec.vz = 0;
            DG_SetPos2(&svec, &lpAct->control.turn);
            svec.vz = GCL_StrToInt(str) * 1000000 / 108000 * 16;
            DG_PutVector(&svec, &svec, 1);
            lpAct->field_4DC = svec.vx;
            lpAct->field_4E0 = svec.vy;
            lpAct->field_4E4 = svec.vz;
        }
        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_4A0 = GCL_StrToInt(str);
        }
        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_494 = GCL_StrToInt(str) * 1000;
        }
        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_498 = GCL_StrToInt(str) * 1000;
        }
        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_49C = GCL_StrToInt(str) * 1000;
        }
        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_4AA = GCL_StrToInt(str);
        }
        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_4A4 = GCL_StrToInt(str) * 4096 / 360;
        }
        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_4A6 = GCL_StrToInt(str) * 4096 / 360;
        }
        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_4A8 = GCL_StrToInt(str) * 4096 / 360;
        }
    }

    if (GCL_GetOption('b'))
    {
        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_4AC = GCL_StrToInt(str);
        }
    }

    if (GCL_GetOption('w'))
    {
        str = GCL_NextStr();
        if (str)
        {
            lpAct->field_4B0 = (GCL_StrToInt(str) * 1000);
        }
    }

    lpAct->end_proc = -1;

    if (GCL_GetOption('z'))
    {
        str = GCL_NextStr();
        if (str)
        {
            lpAct->end_proc = GCL_StrToInt(str);
        }
    }

    lpAct->control.r_sphere = -2;
    lpAct->control.interp = 0;

    GM_ConfigControlAttribute(&lpAct->control, 4);

    GM_InitObject(&lpAct->body, GV_StrCode("hind"), 0x12D, 0);
    GM_ConfigObjectJoint(&lpAct->body);
    GM_ConfigObjectLight(&lpAct->body, lpAct->body_light);

    GM_InitObject(&lpAct->missile1, GV_StrCode("hindmsil"), 0x12D, 0);
    GM_ConfigObjectLight(&lpAct->missile1, lpAct->missile1_light);
    GM_ConfigObjectJoint(&lpAct->missile1);

    GM_InitObject(&lpAct->missile2, GV_StrCode("hindmsil"), 0x12D, 0);
    GM_ConfigObjectLight(&lpAct->missile2, lpAct->missile2_light);
    GM_ConfigObjectJoint(&lpAct->missile2);

    lpAct->field_414 = 1;

    lpAct->control.rot.vx = lpAct->control.turn.vx;
    lpAct->control.rot.vy = lpAct->control.turn.vy;
    lpAct->control.rot.vz = lpAct->control.turn.vz;

    lpAct->field_504 = lpAct->field_448 / 2;
    lpAct->field_508 = (lpAct->field_474 / 2);

    lpAct->target1 = GM_AllocTarget();
    lpAct->target2 = GM_AllocTarget();
    lpAct->target3 = GM_AllocTarget();

    lpAct->target1->damaged &= ~TARGET_POWER;
    lpAct->target2->damaged &= ~TARGET_POWER;
    lpAct->target3->damaged &= ~TARGET_POWER;

    svec.vx = lpAct->body.objs->objs[0].model->ux / 2;
    svec.vy = -lpAct->body.objs->objs[0].model->ly / 4;
    svec.vz = lpAct->body.objs->objs[0].model->uz / 2;

    if (lpAct->field_4AC != 2)
    {
        switch (GM_GameLevel)
        {
        default:
        case -1:
        case 0:
            GM_SetTarget(lpAct->target1, 20, 2, &svec);
            GM_SetTarget(lpAct->target2, 20, 2, &svec);
            GM_SetTarget(lpAct->target3, 20, 2, &svec);
            break;
        case 1:
        case 2:
            svec.vx = svec.vx / 2;
            svec.vy = svec.vy / 2;
            svec.vz = svec.vz / 2;
            GM_SetTarget(lpAct->target1, 20, 2, &svec);
            GM_SetTarget(lpAct->target2, 20, 2, &svec);
            GM_SetTarget(lpAct->target3, 20, 2, &svec);
            break;
        case 3:
            svec.vx = svec.vx / 2;
            svec.vy = svec.vy / 2;
            svec.vz = svec.vz / 2;
            GM_SetTarget(lpAct->target1, 20, 2, &svec);
            GM_SetTarget(lpAct->target2, 20, 2, &DG_ZeroVector);
            GM_SetTarget(lpAct->target3, 20, 2, &DG_ZeroVector);

            lpAct->target2->class &= ~0x14;
            lpAct->target2->class |= 1;
            lpAct->target3->class &= ~0x14;
            lpAct->target3->class |= 1;
            break;
        }
    }
    else
    {
        GM_SetTarget(lpAct->target1, 0, 2, &svec);
        GM_SetTarget(lpAct->target2, 0, 2, &svec);
        GM_SetTarget(lpAct->target3, 0, 2, &svec);

        lpAct->target1->damaged |= TARGET_POWER;
        lpAct->target2->damaged |= TARGET_POWER;
        lpAct->target3->damaged |= TARGET_POWER;
    }

    lpAct->life = 1024;
    lpAct->life_total = 1024;

    lpAct->field_4B4 = lpAct->field_41C * 4096 / 1800;
    lpAct->field_4B8 = lpAct->field_420 * 4096 / 1800;

    lpAct->nCullDis = MAX(lpAct->body.objs->def->ux - lpAct->body.objs->def->lx,
                          lpAct->body.objs->def->uy - lpAct->body.objs->def->ly);
    lpAct->nCullDis = MAX(lpAct->nCullDis, lpAct->body.objs->def->uz - lpAct->body.objs->def->lz);

    lpAct->nCullDis = 33200 - lpAct->nCullDis / 3;

    vec1.vx = -lpAct->nCullDis;
    vec1.vy = 0;
    vec1.vz = 0;
    vec2.vx = -lpAct->nCullDis;
    vec2.vy = 1;
    vec2.vz = 0;
    vec3.vx = -lpAct->nCullDis;
    vec3.vy = 0;
    vec3.vz = 1;
    CreateCullPlane(&lpAct->cullPlaneLeft, &vec1, &vec2, &vec3);

    vec1.vx = lpAct->nCullDis;
    vec1.vy = 0;
    vec1.vz = 0;
    vec2.vx = lpAct->nCullDis;
    vec2.vy = 1;
    vec2.vz = 0;
    vec3.vx = lpAct->nCullDis;
    vec3.vy = 0;
    vec3.vz = 1;
    CreateCullPlane(&lpAct->cullPlaneRight, &vec1, &vec2, &vec3);

    vec1.vx = 0;
    vec1.vy = 0;
    vec1.vz = -lpAct->nCullDis;
    vec2.vx = 0;
    vec2.vy = 1;
    vec2.vz = -lpAct->nCullDis;
    vec3.vx = 1;
    vec3.vy = 0;
    vec3.vz = -lpAct->nCullDis;
    CreateCullPlane(&lpAct->cullPlaneTop, &vec1, &vec2, &vec3);

    vec1.vx = 0;
    vec1.vy = 0;
    vec1.vz = lpAct->nCullDis;
    vec2.vx = 0;
    vec2.vy = 1;
    vec2.vz = lpAct->nCullDis;
    vec3.vx = 1;
    vec3.vy = 0;
    vec3.vz = lpAct->nCullDis;
    CreateCullPlane(&lpAct->cullPlaneBottom, &vec1, &vec2, &vec3);

    lpAct->field_558 = 26200;
    lpAct->field_55C = 26200;
    lpAct->field_560 = 26200;
    lpAct->field_568 = -26200;
    lpAct->field_56C = -26200;
    lpAct->field_570 = -26200;

    walls = lpAct->control.map->hzd->grp->walls;
    for (i = 0; i < lpAct->control.map->hzd->grp->n_walls; i++, walls++)
    {
        lpAct->field_558 = MIN(lpAct->field_558, walls->p1.x);
        lpAct->field_55C = MIN(lpAct->field_55C, walls->p1.y);
        lpAct->field_560 = MIN(lpAct->field_560, walls->p1.z);

        lpAct->field_558 = MIN(lpAct->field_558, walls->p2.x);
        lpAct->field_55C = MIN(lpAct->field_55C, walls->p2.y);
        lpAct->field_560 = MIN(lpAct->field_560, walls->p2.z);

        lpAct->field_568 = MAX(lpAct->field_568, walls->p1.x);
        lpAct->field_56C = MAX(lpAct->field_56C, walls->p1.y);
        lpAct->field_570 = MAX(lpAct->field_570, walls->p1.z + walls->p1.h);

        lpAct->field_568 = MAX(lpAct->field_568, walls->p2.x);
        lpAct->field_56C = MAX(lpAct->field_56C, walls->p2.y);
        lpAct->field_570 = MAX(lpAct->field_570, walls->p2.z + walls->p2.h);
    }

    floors = lpAct->control.map->hzd->grp->floors;
    for (i = 0; i < lpAct->control.map->hzd->grp->n_floors; i++, floors++)
    {
        lpAct->field_558 = MIN(lpAct->field_558, floors->b1.x);
        lpAct->field_55C = MIN(lpAct->field_55C, floors->b1.y);
        lpAct->field_560 = MIN(lpAct->field_560, floors->b1.z);

        lpAct->field_558 = MIN(lpAct->field_558, floors->b2.x);
        lpAct->field_55C = MIN(lpAct->field_55C, floors->b2.y);
        lpAct->field_560 = MIN(lpAct->field_560, floors->b2.z);

        lpAct->field_568 = MAX(lpAct->field_568, floors->b1.x);
        lpAct->field_56C = MAX(lpAct->field_56C, floors->b1.y);
        lpAct->field_570 = MAX(lpAct->field_570, floors->b1.z);

        lpAct->field_568 = MAX(lpAct->field_568, floors->b2.x);
        lpAct->field_56C = MAX(lpAct->field_56C, floors->b2.y);
        lpAct->field_570 = MAX(lpAct->field_570, floors->b2.z);
    }

    for (i = 0; i < 11; i++)
    {
        lpAct->body.objs->objs[i].world = DG_ZeroMatrix;
    }

    str = GCL_GetOption('v');
    if (str)
    {
        GetInts(str, lpAct->vox_ids);
    }

    str = GCL_GetOption('c');
    if (str)
    {
        lpAct->field_8EC = GCL_StrToInt(str);
    }
    else
    {
        lpAct->field_8EC = -1;
    }

    str = GCL_GetOption('s');
    if (str)
    {
        lpAct->nSnowProc = GCL_StrToInt(str);
    }
    else
    {
        lpAct->nSnowProc = -1;
    }

    lpAct->field_5F4 = 1536;
    lpAct->field_8C0 = 0;
    lpAct->field_8C4 = 0;
    lpAct->field_5C4 = 0;
    lpAct->field_5C8 = 0;
    lpAct->field_5E0 = 0;
    lpAct->field_5E4 = 0;
    lpAct->field_5E8 = 0;
    lpAct->field_5EC = 0;
    lpAct->field_5F0 = 0;
    lpAct->field_5F8 = 0;
    lpAct->field_5D4 = 0;
    lpAct->field_5D8 = 0;
    lpAct->field_5DC = 0;
    lpAct->fight_start_flag = 0;
    lpAct->field_658 = 0;
    lpAct->field_644 = DG_ZeroVector;
    lpAct->field_8FC = 5400;
    lpAct->field_50C = 0;
    lpAct->nMissileDemoMode = 0;
    lpAct->nMissileDemoMode2 = 0;
    lpAct->field_8E0 = 0;
    lpAct->field_8CC = 0;
    lpAct->field_8D0 = 0;
    lpAct->field_8D4 = 0;
    lpAct->field_900 = 0;

    if (lpAct->field_4AC == 2)
    {
        lpAct->field_930 = 1;
    }
    else
    {
        lpAct->field_930 = 0;
    }

    lpAct->last_time = 0;
    lpAct->last_time2 = 0;
    lpAct->field_938 = 0;
    lpAct->field_8E4 = NULL;
    lpAct->field_93C = 0;
    lpAct->field_940 = -1;
    lpAct->field_94C = 0;
    lpAct->field_950 = 0;
    lpAct->field_954 = GV_RandU(8) + 8;
    lpAct->field_958 = 0;
    lpAct->field_95C = 0;
    lpAct->field_960 = 0;

    GM_InitObject(&lpAct->move_missile_body, GV_StrCode("hindmsil"), 0x25D, 0);
    GM_ConfigObjectJoint(&lpAct->move_missile_body);
    GM_ConfigObjectLight(&lpAct->move_missile_body, lpAct->move_missile_light);
    GM_SetTarget(&lpAct->field_57C, TARGET_POWER, ENEMY_SIDE, &TargetSize);

    switch (GM_GameLevel)
    {
    default:
    case -1:
    case 0:
        GM_SetPowerTarget(&lpAct->field_57C, POWER_CONST | POWER_EXPLODE, 2, 0x100, 0, &TargetForce);
        break;
    case 1:
        GM_SetPowerTarget(&lpAct->field_57C, POWER_CONST | POWER_EXPLODE, 2, 0x200, 0, &TargetForce);
        break;
    case 2:
        GM_SetPowerTarget(&lpAct->field_57C, POWER_CONST | POWER_EXPLODE, 2, 0x400, 0, &TargetForce);
        break;
    case 3:
        GM_SetPowerTarget(&lpAct->field_57C, POWER_CONST | POWER_EXPLODE, 2, 0x800, 0, &TargetForce);
        break;
    }

    GM_VoxStream(lpAct->vox_ids[0], 0x40000000);

    for (i = 0; i < 32; i++)
    {
        lpAct->field_970[i] = DG_ZeroVector;
    }

    lpAct->field_A74 = 0;

    return (void *)lpAct;
}
