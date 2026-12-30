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

#include "okajima/bullet.h" // for NewBulletEx

/******************************************************************************
 * definitions and typedefs and structures
 */

#define BULLET_FLAG ( BULLET_RECOILHEAVYSPARK | BULLET_FLASHHEAVY )

/******************************************************************************
 * publics
 */

int HindBullet(
    LPHINDACT lpAct)
{
    MATRIX mat;
    VECTOR angle, angle2;
    SVECTOR pos, diff, rot, target;
    int ret, len, damage;

    DG_SetPos(&lpAct->body.objs->objs[0].world);

    pos.vx = lpAct->body.objs->objs[3].model->tx;
    pos.vy = lpAct->body.objs->objs[3].model->ty;
    pos.vz = lpAct->body.objs->objs[3].model->tz;

    DG_MovePos(&pos);
    ReadRotMatrix(&mat);

    memset(&pos, 0x00, sizeof(SVECTOR));
    DG_PutVector(&pos, &pos, 1);

    diff.vx = (pos.vx - lpAct->field_62C.vx) >> 2;
    diff.vy = (pos.vy - lpAct->field_62C.vy) >> 2;
    diff.vz = (pos.vz - lpAct->field_62C.vz) >> 2;
    angle.vy = ratan2(diff.vx, diff.vz);
    SquareRoot0(diff.vx * diff.vx + diff.vy * diff.vy + diff.vz * diff.vz);

    diff.vx = 0;
    diff.vy = 0;
    diff.vz = lpAct->body.objs->objs[4].model->uz - lpAct->body.objs->objs[4].model->lz;
    DG_MovePos(&diff);

    memset(&diff, 0x00, sizeof(SVECTOR));
    DG_PutVector(&diff, &diff, 1);

    diff.vx = pos.vx - diff.vx;
    diff.vz = pos.vz - diff.vz;
    diff.vy = pos.vy - diff.vy;
    angle2.vy = ratan2(diff.vx, diff.vz);

    rot.vx = 0;
    rot.vz = 0;
    rot.vy = angle.vy - angle2.vy;

    if(rot.vy < -2048)
        rot.vy += 4096;

    if(rot.vy > 2048)
        rot.vy -= 4096;

    DG_SetPos(&mat);
    DG_RotatePos(&rot);

    pos.vx = lpAct->body.objs->objs[4].model->tx;
    pos.vy = lpAct->body.objs->objs[4].model->ty;
    pos.vz = lpAct->body.objs->objs[4].model->tz;
    DG_MovePos(&pos);

    memset(&pos, 0x00, sizeof(SVECTOR));
    DG_PutVector(&pos, &pos, 1);

    diff.vx = (pos.vx - lpAct->field_62C.vx) >> 2;
    diff.vy = (pos.vy - lpAct->field_62C.vy) >> 2;
    diff.vz = (pos.vz - lpAct->field_62C.vz) >> 2;
    angle.vx = ratan2(diff.vy, SquareRoot0(diff.vx * diff.vx + diff.vz * diff.vz));

    diff.vx = 0;
    diff.vy = 0;
    diff.vz = lpAct->body.objs->objs[4].model->uz - lpAct->body.objs->objs[4].model->lz;
    DG_MovePos(&diff);

    memset(&diff, 0x00, sizeof(SVECTOR));
    DG_PutVector(&diff, &diff, 1);

    diff.vx = pos.vx - diff.vx;
    diff.vy = pos.vy - diff.vy;
    diff.vz = pos.vz - diff.vz;
    angle2.vx = ratan2(diff.vy, SquareRoot0(diff.vx * diff.vx + diff.vz * diff.vz));

    rot.vx = angle.vx - angle2.vx;

    if((ABS(rot.vx) > lpAct->field_44C + lpAct->field_454)
        || (ABS(rot.vy) > lpAct->field_450 + lpAct->field_458))
    {
        ret = 0;
        rot.vx = 0;
        rot.vy = 0;
    }
    else
    {
        ret = 1;
        rot.vx = __min(rot.vx, lpAct->field_44C);
        rot.vx = __max(rot.vx, -lpAct->field_44C);
        rot.vy = __min(rot.vy, lpAct->field_450);
        rot.vy = __max(rot.vy, -lpAct->field_450);
    }

    len = SquareRoot0((mat.m[0][0] * mat.m[0][0])
                    + (mat.m[1][0] * mat.m[1][0])
                    + (mat.m[2][0] * mat.m[2][0]));
    if(len == 0)
        return 1;

    angle.vz = angle.vy = angle.vx = 0x1000000 / len;
    ScaleMatrix(&mat, &angle);

    lpAct->body.rots[3].vy = GV_NearExp2P(lpAct->body.rots[3].vy, rot.vy);
    lpAct->body.rots[4].vx = GV_NearExp2P(lpAct->body.rots[4].vx, rot.vx);

    DG_SetPos(&mat);

    pos.vx = 0;
    pos.vy = lpAct->body.rots[3].vy;
    pos.vz = 0;
    DG_RotatePos(&pos);

    pos.vx = lpAct->body.objs->objs[4].model->tx;
    pos.vy = lpAct->body.objs->objs[4].model->ty;
    pos.vz = lpAct->body.objs->objs[4].model->tz;
    DG_MovePos(&pos);

    pos.vx = lpAct->body.rots[4].vx;
    pos.vy = 0;
    pos.vz = 0;
    DG_RotatePos(&pos);

    pos.vx = 0;
    pos.vy = 0;
    pos.vz = lpAct->body.objs->objs[4].model->uz - lpAct->body.objs->objs[4].model->lz;
    DG_MovePos(&pos);
    ReadRotMatrix(&mat);

    if((lpAct->field_930 == 0) && ((lpAct->field_4AC == 2) || (lpAct->field_4AC == 3)))
    {
        if((lpAct->field_5D4 == 1) && ((GV_Time % lpAct->field_448) == 0))
        {
            if(lpAct->field_4AC == 2)
            {
                if(--lpAct->field_954 < 0)
                {
                    lpAct->field_954 = GV_RandU(8) + 4;
                    lpAct->field_958 = 1 - lpAct->field_958;
                }

                if(lpAct->field_958 != 0)
                    return 1;
            }

            lpAct->field_504 = lpAct->field_448;

            target.vx = GM_PlayerPosition.vx + (lpAct->field_63C.vx - GM_PlayerPosition.vx) / 4;
            target.vy = GM_PlayerPosition.vy + (lpAct->field_63C.vy - GM_PlayerPosition.vy) / 4;
            target.vz = GM_PlayerPosition.vz + (lpAct->field_63C.vz - GM_PlayerPosition.vz) / 4;

            switch (GM_GameLevel)
            {
            default:
            case GM_LEVEL_VERYEASY:
            case GM_LEVEL_EASY:
                damage = 90;
                break;
            case GM_LEVEL_NORMAL:
            case GM_LEVEL_HARD:
                damage = 135;
                break;
            case GM_LEVEL_EXTREME:
                damage = 180;
                break;
            }

            NewBulletEx(BULLET_FLAG, &mat, ENEMY_SIDE, 1, 0, lpAct->field_45C, damage, lpAct->field_464, lpAct->field_468);
            return ret;
        }

        return 2;
    }

    return ret;
}
