/******************************************************************************
 * System   : METALGEAR^3 for PlayStation
 * Computer : PlayStation
 * OS       : PlayStation
 * Compiler : psyq
 * Module   : 
 */

/******************************************************************************
 * included
 */

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "common.h"
#include "hind.h"
#include "unknown.h"

/*---------------------------------------------------------------------------*/

extern int MENU_RadarScale;
extern int amissile_alive_8009F490;

extern void AN_Smoke_800CE240( SVECTOR *pos );

void s11g_hind_800D5820( LPHINDACT lpAct );
void s11g_hind_800DAAC8( LPHINDACT lpAct );
void HindBullet( LPHINDACT lpAct );

static TILE SECTION(".bss") RadarTile[2];
static char SECTION(".bss") LifebarName[16];

/*---------------------------------------------------------------------------*/

static void MakeCameraMatrix( SVECTOR *from, SVECTOR *to )
{
    DG_MakeCameraMatrix( DG_Chanl( 0 ), from, to, 320 );
    GM_Camera.mode = 0;
    GM_RenderCamera.position = *from;
    GM_RenderCamera.target = *to;
}

static void DrawRadarDot( LPHINDACT lpAct )
{
    u_long *ot;
    TILE *tile;
    int scale, px, pz, x, z, off_screen;

    if ( GM_GameStatus & ( STATE_RADAR_OFF | STATE_CHAFF ) ) return;
    if ( GM_Configuration & GM_CONFIG_RADAR_OFF ) return;
    if ( GM_Item == IT_Camera ) return;

    ot = DG_Chanl( 1 )->ot[ GV_Clock ];
    tile = &RadarTile[ GV_Clock ];
    SetTile( tile );

    scale = MENU_RadarScale;
    px = GM_PlayerPosition.vx;
    pz = GM_PlayerPosition.vz;
    x = ( lpAct->field_4BC.vx - px ) * scale / 4096;
    z = ( lpAct->field_4BC.vz - pz ) * scale / 4096;

    off_screen = 0;

    if ( x < -34 )
    {
        z = -34 * z / x;
        x = -34;
        off_screen = 1;
    }

    if ( x > 32 )
    {
        z = 32 * z / x;
        x = 32;
        off_screen = 1;
    }

    if ( z < -26 )
    {
        x = -26 * x / z;
        z = -26;
        off_screen = 1;
    }

    if ( z > 24 )
    {
        x = 24 * x / z;
        z = 24;
        off_screen = 1;
    }

    setXY0( tile, x + 270, z + 42 );
    setWH( tile, 2, 2 );

    if ( off_screen == 0 )
    {
        setRGB0( tile, 255, 0, 0 );
    }
    else
    {
        setRGB0( tile, 255, 0, 255 );
    }

    addPrim( ot, tile );
}

static void UpdateMissile( LPHINDACT lpAct )
{
    RAY ray;
    VECTOR vect1, vect2;
    VECTOR *plane;
    int scale, len;

    vect1.vx = GM_PlayerPosition.vx;
    vect1.vy = GM_PlayerPosition.vy;
    vect1.vz = GM_PlayerPosition.vz;
    vect2 = lpAct->move_missile_pos_v;
    CreateRay( &ray, &vect1, &vect2 );

    plane = NULL;

    if ( vect2.vx < -lpAct->nCullDis )
    {
        plane = &lpAct->cullPlaneLeft;
        PlaneTest( &vect2, &ray, plane );
    }
    else if ( vect2.vx > lpAct->nCullDis )
    {
        plane = &lpAct->cullPlaneRight;
        PlaneTest( &vect2, &ray, plane );
    }

    if ( vect2.vz < -lpAct->nCullDis )
    {
        plane = &lpAct->cullPlaneTop;
        PlaneTest( &vect2, &ray, plane );
    }
    else if ( vect2.vz > lpAct->nCullDis )
    {
        plane = &lpAct->cullPlaneBottom;
        PlaneTest( &vect2, &ray, plane );
    }

    if ( plane == NULL )
    {
        vect1.vx = 4096;
        vect1.vy = 4096;
        vect1.vz = 4096;
        ScaleMatrix( &lpAct->move_missile_body.objs->world, &vect1 );
        lpAct->nMissileScale = 4096;
        lpAct->move_missile_pos.vx = lpAct->move_missile_pos_v.vx;
        lpAct->move_missile_pos.vy = lpAct->move_missile_pos_v.vy;
        lpAct->move_missile_pos.vz = lpAct->move_missile_pos_v.vz;
        return;
    }

    vect1.vx = ( lpAct->move_missile_pos_v.vx - GM_RenderCamera.position.vx ) >> 2;
    vect1.vy = ( lpAct->move_missile_pos_v.vy - GM_RenderCamera.position.vy ) >> 2;
    vect1.vz = ( lpAct->move_missile_pos_v.vz - GM_RenderCamera.position.vz ) >> 2;
    scale = SquareRoot0( vect1.vx * vect1.vx + vect1.vy * vect1.vy + vect1.vz * vect1.vz ) * 4;

    PlaneTest( &vect2, &ray, plane );

    lpAct->move_missile_pos.vx = vect2.vx;
    lpAct->move_missile_pos.vy = vect2.vy;
    lpAct->move_missile_pos.vz = vect2.vz;

    vect1.vx = vect2.vx - GM_RenderCamera.position.vx;
    vect1.vy = vect2.vy - GM_RenderCamera.position.vy;
    vect1.vz = vect2.vz - GM_RenderCamera.position.vz;

    len = SquareRoot0( vect1.vx * vect1.vx + vect1.vy * vect1.vy + vect1.vz * vect1.vz );
    if ( scale == 0 )
    {
        scale = len * 4096;
    }
    else
    {
        scale = len * 4096 / scale;
    }

    vect1.vx = scale;
    vect1.vy = scale;
    vect1.vz = scale;
    ScaleMatrix( &lpAct->move_missile_body.objs->world, &vect1 );
    lpAct->nMissileScale = scale;
}

static void DrawLifeBar( LPHINDACT lpAct )
{
    int life, rest, total;

    if ( GM_GameStatus & STATE_LIFE_OFF ) return;

    life = lpAct->life;
    if ( life < 0 ) life = 0;

    rest = lpAct->life_total;
    total = lpAct->life_total;
    if ( lpAct->life_total < life )
    {
        rest = life;
        total = life;
    }

    MENU_DrawBar( 16, 28, rest, life, &lpAct->life_conf );

    if ( life < total )
    {
        lpAct->life_total -= 8;
        if ( lpAct->life_total < life ) lpAct->life_total = life;
    }
}

static void InitLifeBar( LPHINDACT lpAct )
{
    MENU_BAR_CONF *conf;

    strcpy( LifebarName, "HIND" );

    conf = &lpAct->life_conf;
    conf->name = LifebarName;
    conf->left[0] = 16;
    conf->left[1] = 111;
    conf->left[2] = 159;
    conf->right[0] = 31;
    conf->right[1] = 223;
    conf->right[2] = 127;
}

static int CheckMessages( u_short name, int nhashes, u_short *hashes )
{
    GV_MSG *msg;
    int     nmsgs;
    int     found;
    int     hash;
    int     i;

    nmsgs = GV_ReceiveMessage(name, &msg);
    found = -1;

    for (; nmsgs > 0; nmsgs--, msg++)
    {
        hash = msg->message[0];

        for (i = 0; i < nhashes; i++)
        {
            if (hash == hashes[i])
            {
                found = i;
            }
        }
    }

    return found;
}

static void SetSnow( LPHINDACT lpAct, BOOL enable )
{
    GCL_ARGS args;
    long data[1];

    data[ 0 ] = enable;

    args.argc = 1;
    args.argv = data;
    GCL_ExecProc( lpAct->nSnowProc, &args );
}

/*---------------------------------------------------------------------------*/

void HindAct(LPHINDACT lpAct)
{
    RAY       ray;
    VECTOR    scale;
    VECTOR    local_50;
    SVECTOR   eye;
    SVECTOR   center;
    SVECTOR   local_30[2];
    u_short   hashes[3];
    VECTOR   *vec;
    int       len1;
    int       len2;
    int       iVar6;
    int       iVar7;

    if (lpAct->field_950 < 4)
    {
        lpAct->field_950++;
    }
    else if ((GM_GameOverTimer != 0) && (lpAct->field_94C == 0))
    {
        lpAct->field_94C = 1;
        GM_GameStatus &= ~STATE_PADDEMO;
        GM_StreamPlayStop();
    }

    if ((lpAct->field_94C == 1) && lpAct->field_8E4)
    {
        GV_DestroyOtherActor(lpAct->field_8E4);
        lpAct->field_8E4 = NULL;
    }

    if ((lpAct->field_94C == 0) && (GM_StreamStatus() == 1))
    {
        GM_StreamPlayStop();
    }

    hashes[0] = GV_StrCode("bullet_off");
    hashes[1] = GV_StrCode("bullet_on");
    hashes[2] = GV_StrCode("destroy");

    switch (CheckMessages(lpAct->name, 3, hashes))
    {
    case 0:
        lpAct->field_930 = 1;
        break;
    case 1:
        lpAct->field_930 = 0;
        break;
    case 2:
        lpAct->field_938 = 1;
        return;
    }

    GM_ActMotion(&lpAct->body);
    GM_ActControl(&lpAct->control);
    GM_ActObject(&lpAct->body);

    DG_GetLightMatrix2(&lpAct->control.mov, lpAct->body_light);

    lpAct->missile1.objs->root = &lpAct->body.objs->objs[7].world;
    GM_ActObject2(&lpAct->missile1);
    lpAct->missile1_light[0] = lpAct->body_light[0];
    lpAct->missile1_light[1] = lpAct->body_light[1];

    lpAct->missile2.objs->root = &lpAct->body.objs->objs[8].world;
    GM_ActObject2(&lpAct->missile2);
    lpAct->missile2_light[0] = lpAct->body_light[0];
    lpAct->missile2_light[1] = lpAct->body_light[1];

    switch (lpAct->nMissileDemoMode)
    {
    case 0:
        DG_InvisibleObjs(lpAct->move_missile_body.objs);
        break;
    case 1:
        DG_InvisibleObjs(lpAct->missile1.objs);
        DG_VisibleObjs(lpAct->move_missile_body.objs);

        DG_SetPos2(&lpAct->move_missile_pos,&lpAct->move_missile_rot);
        GM_ActObject2(&lpAct->move_missile_body);

        lpAct->move_missile_body.objs->light->t[0] = 128;
        lpAct->move_missile_body.objs->light->t[1] = 128;
        lpAct->move_missile_body.objs->light->t[2] = 128;

        DG_AmbientObjs(lpAct->move_missile_body.objs);
        UpdateMissile(lpAct);
        break;
    case 2:
        DG_InvisibleObjs(lpAct->missile1.objs);
        DG_InvisibleObjs(lpAct->move_missile_body.objs);
        UpdateMissile(lpAct);
        break;
    case 3:
        DG_InvisibleObjs(lpAct->missile1.objs);
        DG_InvisibleObjs(lpAct->missile2.objs);
        DG_VisibleObjs(lpAct->move_missile_body.objs);

        DG_SetPos2(&lpAct->move_missile_pos,&lpAct->move_missile_rot);
        GM_ActObject2(&lpAct->move_missile_body);

        lpAct->move_missile_body.objs->light->t[0] = 128;
        lpAct->move_missile_body.objs->light->t[1] = 128;
        lpAct->move_missile_body.objs->light->t[2] = 128;

        DG_AmbientObjs(lpAct->move_missile_body.objs);
        UpdateMissile(lpAct);
        break;
    case 4:
        DG_InvisibleObjs(lpAct->missile1.objs);
        DG_InvisibleObjs(lpAct->missile2.objs);
        DG_InvisibleObjs(lpAct->move_missile_body.objs);
        break;
    }

    switch (lpAct->nMissileDemoMode2)
    {
    case 0:
        GM_GameStatus &= ~STATE_PADDEMO;
        break;
    case 11:
        GM_GameStatus |= STATE_PADDEMO;

        UpdateMissile(lpAct);
        DG_InvisibleObjs(lpAct->missile1.objs);
        DG_VisibleObjs(lpAct->move_missile_body.objs);
        DG_SetPos2(&lpAct->move_missile_pos, &lpAct->move_missile_rot);
        GM_ActObject2(&lpAct->move_missile_body);
        DG_GetLightMatrix2(&lpAct->move_missile_pos, lpAct->move_missile_light);

        eye.vx = -14598;
        eye.vy = 17975;
        eye.vz = 300;

        center.vx = -6935;
        center.vy = 19318;
        center.vz = -1365;

        MakeCameraMatrix(&eye, &center);
        break;
    case 12:
        GM_GameStatus |= STATE_PADDEMO;
        UpdateMissile(lpAct);

        DG_InvisibleObjs(lpAct->missile1.objs);
        DG_InvisibleObjs(lpAct->missile2.objs);
        DG_VisibleObjs(lpAct->move_missile_body.objs);

        DG_SetPos2(&lpAct->move_missile_pos, &lpAct->move_missile_rot);
        GM_ActObject2(&lpAct->move_missile_body);
        DG_GetLightMatrix2(&lpAct->move_missile_pos, lpAct->move_missile_light);

        eye.vx = -14598;
        eye.vy = 17975;
        eye.vz = 2311;

        center.vx = -6935;
        center.vy = 19318;
        center.vz = -1365;

        MakeCameraMatrix(&eye, &center);
        break;
    case 13:
        break;
    }

    if (--lpAct->field_504 < 0)
    {
        lpAct->field_504 = 0;
    }

    if (--lpAct->field_508 < 0)
    {
        lpAct->field_508 = 0;
    }

    if ((lpAct->field_50C > 0) && (--lpAct->field_50C == 0))
    {
        lpAct->target1->damaged &= ~TARGET_POWER;
        lpAct->target2->damaged &= ~TARGET_POWER;
        lpAct->target3->damaged &= ~TARGET_POWER;

        if (lpAct->field_434 <= 0)
        {
            if (lpAct->field_658 == 0)
            {
                lpAct->field_658 = 1;
            }

            if (lpAct->field_658 == 1)
            {
                lpAct->field_658 = 2;
            }

            lpAct->field_5C4 = 0;
            lpAct->field_5C8 = 0;
        }
    }

    switch (lpAct->field_4AC)
    {
    case 2:
        s11g_hind_800D5820(lpAct);
        break;
    case 3:
        s11g_hind_800DAAC8(lpAct);
        break;
    }

    if (amissile_alive_8009F490 != 1)
    {
        lpAct->field_A78 = GM_RenderCamera.position;
    }

    scale.vx = lpAct->field_A78.vx;
    scale.vy = lpAct->field_A78.vy;
    scale.vz = lpAct->field_A78.vz;

    local_50 = lpAct->field_4BC;

    CreateRay(&ray, &scale, &local_50);

    vec = NULL;
    if (local_50.vx < -lpAct->nCullDis)
    {
        vec = &lpAct->cullPlaneLeft;
        PlaneTest(&local_50, &ray, vec);
    }
    else if (local_50.vx > lpAct->nCullDis)
    {
        vec = &lpAct->cullPlaneRight;
        PlaneTest(&local_50, &ray, vec);
    }

    if (local_50.vz < -lpAct->nCullDis)
    {
        vec = &lpAct->cullPlaneTop;
        PlaneTest(&local_50, &ray, vec);
    }
    else if (local_50.vz > lpAct->nCullDis)
    {
        vec = &lpAct->cullPlaneBottom;
        PlaneTest(&local_50, &ray, vec);
    }

    scale.vx = (lpAct->field_4BC.vx - lpAct->field_A78.vx) / 8;
    scale.vy = (lpAct->field_4BC.vy - lpAct->field_A78.vy) / 8;
    scale.vz = (lpAct->field_4BC.vz - lpAct->field_A78.vz) / 8;

    len1 = SquareRoot0(scale.vx * scale.vx + scale.vy * scale.vy + scale.vz * scale.vz) << 3;

    if (vec == NULL)
    {
        lpAct->field_5DC = 0;

        scale.vx = 4096;
        scale.vy = 4096;
        scale.vz = 4096;

        ScaleMatrix(&lpAct->body.objs->world, &scale);

        lpAct->field_66C = 4096;
        lpAct->field_63C.vx = lpAct->field_4BC.vx;
        lpAct->field_63C.vy = lpAct->field_4BC.vy;
        lpAct->field_63C.vz = lpAct->field_4BC.vz;
    }
    else
    {
        lpAct->field_5DC = 1;
        PlaneTest(&local_50, &ray, vec);

        lpAct->field_63C.vx = local_50.vx;
        lpAct->field_63C.vy = local_50.vy;
        lpAct->field_63C.vz = local_50.vz;

        scale.vx = local_50.vx - lpAct->field_A78.vx;
        scale.vy = local_50.vy - lpAct->field_A78.vy;
        scale.vz = local_50.vz - lpAct->field_A78.vz;

        len2 = SquareRoot0(scale.vx * scale.vx + scale.vy * scale.vy + scale.vz * scale.vz);
        if (len1 == 0)
        {
            len1 = len2 * 4096;
        }
        else
        {
            len1 = (len2 * 4096) / len1;
        }

        scale.vx = len1;
        scale.vy = len1;
        scale.vz = len1;

        ScaleMatrix(&lpAct->body.objs->world, &scale);
        lpAct->field_66C = len1;
    }

    lpAct->control.mov.vx = local_50.vx;
    lpAct->control.mov.vy = local_50.vy;
    lpAct->control.mov.vz = local_50.vz;

    eye = lpAct->control.mov;
    eye.vy -= -lpAct->body.objs->objs[0].model->ly / 12;

    local_30[0] = DG_ZeroVector;
    local_30[0].vy = (lpAct->field_66C * -2000) / 4096;
    local_30[0].vz = (lpAct->field_66C * 4000) / 4096;

    local_30[1] = DG_ZeroVector;
    local_30[1].vz = (lpAct->field_66C * -8000) / 4096;

    DG_SetPos2(&eye, &lpAct->control.rot);
    DG_PutVector(local_30, local_30, 2);

    center.vx = center.vy = center.vz = (lpAct->field_66C * 5000) / 4096;

    lpAct->target1->size = center;
    lpAct->target2->size = center;
    lpAct->target3->size = center;

    GM_MoveTarget(lpAct->target1, &eye);
    GM_MoveTarget(lpAct->target2, &local_30[0]);
    GM_MoveTarget(lpAct->target3, &local_30[1]);

    if (lpAct->field_500 == 0)
    {
        HindBullet(lpAct);
    }

    iVar7 = len1;
    if (iVar7 > 60000)
    {
        iVar7 = 60000;
    }

    iVar6 = 0;
    if (lpAct->control.mov.vy < 0)
    {
        iVar6 = abs(lpAct->control.mov.vy / 128);
    }

    iVar7 = (128 - (iVar7 * 128) / 180000 - iVar6) / 2;
    if (iVar7 < 0)
    {
        iVar7 = 0;
    }

    lpAct->body.objs->light->t[0] = iVar7;
    lpAct->body.objs->light->t[1] = iVar7;
    lpAct->body.objs->light->t[2] = iVar7 * 2;

    DG_AmbientObjs(lpAct->body.objs);

    lpAct->field_64C = 0;

    if ((lpAct->field_658 == 0) && (lpAct->field_50C == 0))
    {
        if ((lpAct->target1->damaged != TARGET_STALE) ||
            (lpAct->target2->damaged != TARGET_STALE) ||
            (lpAct->target3->damaged != TARGET_STALE))
        {
            if ((lpAct->target1->weapon == WP_Stinger) ||
                (lpAct->target2->weapon == WP_Stinger) ||
                (lpAct->target3->weapon == WP_Stinger))
            {
                if (lpAct->control.mov.vy > 0)
                {
                    lpAct->target1->damaged |= TARGET_POWER;
                    lpAct->target2->damaged |= TARGET_POWER;
                    lpAct->target3->damaged |= TARGET_POWER;

                    lpAct->target1->weapon = WP_Socom;
                    lpAct->target2->weapon = WP_Socom;
                    lpAct->target3->weapon = WP_Socom;

                    lpAct->field_64C = 1;
                    if (len1 < 10000)
                    {
                        lpAct->field_64C = 2;
                    }

                    lpAct->field_434--;
                    lpAct->life -= lpAct->damage;
                    lpAct->field_50C = lpAct->field_438;
                }
                else
                {
                    lpAct->target1->damaged &= ~TARGET_POWER;
                    lpAct->target2->damaged &= ~TARGET_POWER;
                    lpAct->target3->damaged &= ~TARGET_POWER;
                }
            }
            else
            {
                lpAct->target1->damaged &= ~TARGET_POWER;
                lpAct->target2->damaged &= ~TARGET_POWER;
                lpAct->target3->damaged &= ~TARGET_POWER;
            }
        }
    }

    if (lpAct->field_50C > 0)
    {
        if ((GV_Time % 4) == 0)
        {
            AN_Smoke_800CE240(&lpAct->control.mov);
        }

        if ((lpAct->field_50C % 2) == 0)
        {
            lpAct->body.objs->light->t[0] = 190;
            lpAct->body.objs->light->t[1] = 190;
            lpAct->body.objs->light->t[2] = 190;

            DG_AmbientObjs(lpAct->body.objs);
        }
    }

    lpAct->field_414 = 0;

    if ((lpAct->field_4AC == 2) && (lpAct->field_5F0 > 0) && (lpAct->field_94C != 1))
    {
        if (lpAct->nSnowProc != -1)
        {
            if (lpAct->field_5F0 == 90)
            {
                SetSnow(lpAct, TRUE);
            }
            else if (lpAct->field_5F0 == 1)
            {
                SetSnow(lpAct, FALSE);
            }
        }

        GV_DemoPadStatus[0] = 0;
        GV_DemoPadStatus[1] = 0;

        GM_GameStatus |= 0x4A0040;
        GM_GameStatus |= 0x40000000;

        if (--lpAct->field_5F0 == 0)
        {
            GM_GameStatus &= ~0x004A0040;
            GM_GameStatus &= ~0x40000000;

            lpAct->body.objs->def->models[2].verts = lpAct->field_A70;

            if ((lpAct->last_weapon == WP_Rifle) || (lpAct->last_weapon == WP_Stinger))
            {
                GM_Weapon = lpAct->last_weapon;
            }

            if ((lpAct->last_item == IT_Scope) || (lpAct->last_item == IT_Camera) || (lpAct->last_item == IT_NVG) || (lpAct->last_item == IT_ThermG))
            {
                GM_Item = lpAct->last_item;
            }

            lpAct->last_weapon = WP_None;
            lpAct->last_item = IT_None;
        }

        memset(&eye, 0, sizeof(eye));
        memset(&center, 0, sizeof(center));

        eye.vx = lpAct->field_5D8 * 4000;
        eye.vy = -1000;
        eye.vz = -1500;

        DG_SetPos2(&lpAct->control.mov, &lpAct->control.rot);
        DG_PutVector(&eye, &eye, 1);

        center.vx = (GM_PlayerPosition.vx + lpAct->control.mov.vx) / 2;
        center.vy = (GM_PlayerPosition.vy + lpAct->control.mov.vy) / 2 + 1000;
        center.vz = (GM_PlayerPosition.vz + lpAct->control.mov.vz) / 2;

        MakeCameraMatrix(&eye, &center);
    }

    DrawRadarDot(lpAct);

    if (lpAct->field_4AC != 2)
    {
        if (lpAct->fight_start_flag == 0)
        {
            lpAct->fight_start_flag = 1;
        }

        if (lpAct->fight_start_flag == 2)
        {
            DrawLifeBar(lpAct);
        }

        if (lpAct->fight_start_flag == 1)
        {
            lpAct->fight_start_flag = 2;
            InitLifeBar(lpAct);
            DrawLifeBar(lpAct);
        }
    }
}

void HindDie(LPHINDACT lpAct)
{
    GM_GameStatus &= ~STATE_PADDEMO;
    GM_GameStatus &= ~(STATE_RADAR_OFF | STATE_MENU_DISABLE | STATE_LIFE_OFF);

    if (lpAct->end_proc >= 0 && lpAct->field_94C != 1 && lpAct->field_A74 == 1)
    {
        GCL_ForceExecProc(lpAct->end_proc, NULL);
    }

    if (lpAct->field_8E8)
    {
        GV_DestroyOtherActor(lpAct->field_8E8);
        lpAct->field_8E8 = NULL;
    }

    if (lpAct->field_8E4)
    {
        GV_DestroyOtherActor(lpAct->field_8E4);
        lpAct->field_8E4 = NULL;
    }

    GM_FreeControl(&lpAct->control);
    GM_FreeObject(&lpAct->body);
    GM_FreeObject(&lpAct->missile1);
    GM_FreeObject(&lpAct->missile2);
    GM_FreeObject(&lpAct->move_missile_body);
    GM_FreeTarget(lpAct->target1);
    GM_FreeTarget(lpAct->target2);
    GM_FreeTarget(lpAct->target3);
}
