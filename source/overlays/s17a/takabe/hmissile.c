#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "libgv/libgv.h"
#include "libdg/libdg.h"
#include "libhzd/libhzd.h"
#include "game/game.h"
#include "bullet/blast.h"
#include "takabe/prim.h"

extern BLAST_DATA blast_data_8009F4B8[8];

SVECTOR    s17a_800C535C[2] = { { 15000, 32000, 24000 }, { -15000, 4000, -24000 } };
SVECTOR    s17a_800C536C = { 0, 0, 0 };
SVECTOR    s17a_800C5374 = { 1000, 1500, 1000 };
extern int        s17a_800E5E30;

extern void *NewWindCircle(MATRIX *world, int arg1);
extern void s01a_800E2364(MATRIX *mat, SVECTOR *in, VECTOR *out);

#define EXEC_LEVEL GV_ACTOR_USER

typedef struct _HMissileSmoke
{
    short life;
    short frame;
} HMissileSmoke;

typedef struct _HMissileWork
{
    GV_ACT         actor;
    int            map;
    OBJECT_NO_ROTS body;
    MATRIX         light[2];
    MATRIX         world;
    int            speed;
    SVECTOR        target_pos;
    SVECTOR        rot;
    SVECTOR        pos;
    SVECTOR        step;
    int            turn_speed;
    int            phase;
    int            timer;
    int            explode_timer;
    int            se_timer;
    int            side;
    TARGET         target;
    DG_PRIM       *prim;
    DG_TEX        *tex;
    int            smoke_idx;
    SVECTOR        smoke_pos[32];
    SVECTOR        smoke_vel[32];
    HMissileSmoke  smoke[32];
} HMissileWork;

void s17a_800E11E4(POLY_FT4 *packs, DG_TEX *tex, int count);
void s17a_800E129C(HMissileWork *work);
void s17a_800E1358(HMissileWork *work, int emit);

typedef struct {
    VECTOR vec;
    VECTOR sq;
    MATRIX mat;
} HMissileScratch;

void s17a_800E0980(HMissileWork *work)
{
    SVECTOR  from;
    SVECTOR  to;
    MATRIX   mat;
    MAP     *map;
    int      hit;
    HMissileScratch *scr;
    int      dist;
    int      dy;
    int      dx;
    int      timer;

    hit = 0;
    GM_CurrentMap = work->map;
    map = GM_GetMap(work->map);

    if (work->explode_timer == -1)
    {
        s17a_800E1358(work, 1);

        from = work->pos;
        GV_AddVec3(&from, &work->step, &to);

        if (work->pos.vx < s17a_800C535C[0].vx &&
            work->pos.vy < s17a_800C535C[0].vy &&
            work->pos.vz < s17a_800C535C[0].vz &&
            work->pos.vx > s17a_800C535C[1].vx &&
            work->pos.vy > s17a_800C535C[1].vy &&
            work->pos.vz > s17a_800C535C[1].vz)
        {
            work->pos = to;
        }
        else if (HZD_OnlineHazardCheck(map->hzd, &from, &to, 15, 8))
        {
            HZD_GetOnlinePoint(&work->pos);
            hit = 1;
        }
        else if (GM_OnlineTargetCheck(&from, &to, map->index, &work->pos, work->side))
        {
            hit = 2;
        }
        else
        {
            work->pos = to;
        }

        work->world.t[0] = work->pos.vx;
        work->world.t[1] = work->pos.vy;
        work->world.t[2] = work->pos.vz;
        DG_SetPos(&work->world);
        GM_ActObject2((OBJECT *)&work->body);

        if (hit != 0)
        {
            NewBlast(&work->world, &blast_data_8009F4B8[3]);
            work->target.center = work->pos;
            GM_PushTarget(&work->target);
            work->body.objs->flag |= DG_FLAG_INVISIBLE;
            work->explode_timer = 32;

            if (hit == 1)
            {
                mat = DG_ZeroMatrix;
                mat.t[0] = work->world.t[0];
                mat.t[1] = work->world.t[1];
                mat.t[2] = work->world.t[2];
                NewWindCircle(&mat, 4000);
            }
            return;
        }

        DG_GetLightMatrix2(&work->pos, work->light);

        s17a_800C536C.vz = work->speed + (rsin(work->phase) * 50) / 4096;
        DG_RotVector(&s17a_800C536C, &work->step, 1);

        work->step.vy -= 20;
        work->speed = GV_NearSpeed(work->speed, 500, 10);

        if (!(GM_GameStatus & STATE_CHAFF))
        {
            work->target_pos.vx = GM_PlayerPosition.vx >> 2;
            work->target_pos.vy = GM_PlayerPosition.vy >> 2;
            work->target_pos.vz = GM_PlayerPosition.vz >> 2;
        }

        scr = (HMissileScratch *)SCRPAD_ADDR;

        scr->mat = work->world;
        scr->mat.t[0] >>= 2;
        scr->mat.t[1] >>= 2;
        scr->mat.t[2] >>= 2;

        s01a_800E2364(&scr->mat, &work->target_pos, &scr->vec);
        Square0(&scr->vec, &scr->sq);
        dist = SquareRoot0(scr->sq.vx + scr->sq.vz);

        dy = ratan2(scr->vec.vx, scr->vec.vz) & 0xFFF;
        if (dy >= 2048)
        {
            dy -= 4096;
        }

        dx = ratan2(-scr->vec.vy, dist) & 0xFFF;
        if (dx >= 2048)
        {
            dx -= 4096;
        }

        work->rot.vy = GV_NearSpeed(work->rot.vy, dy, work->turn_speed);
        work->rot.vx = GV_NearSpeed(work->rot.vx, dx, work->turn_speed);
        RotMatrixYXZ_gte(&work->rot, &scr->mat);
        MulMatrix(&work->world, &scr->mat);
        work->rot.vx = 0;
        work->rot.vy = 0;

        timer = work->timer++;
        if (timer >= 10)
        {
            if (timer < 40)
            {
                work->turn_speed = GV_NearSpeed(work->turn_speed, 25, 4);
            }
            else
            {
                work->turn_speed = GV_NearSpeed(work->turn_speed, 0, 1);
            }
        }

        work->se_timer++;
        if (work->se_timer > 0)
        {
            work->se_timer = -90000;
        }
        if (work->se_timer == 0)
        {
            GM_SeSetMode(&work->pos, 0xBB, GM_SEMODE_BOMB);
        }

        work->phase += 50;

        {
            int x1 = GM_PlayerPosition.vx;
            int x2 = work->pos.vx;
            int z1 = GM_PlayerPosition.vz;
            int z2 = work->pos.vz;
            int ddx = x1 - x2;
            int ddz = z1 - z2;
            if (abs(ddx) < 12000 && abs(ddz) < 12000)
            {
                s17a_800E5E30 = 45;
            }
        }
    }
    else
    {
        s17a_800E1358(work, 0);
        if (work->explode_timer == 0)
        {
            GV_DestroyActor(&work->actor);
        }
        else
        {
            work->explode_timer--;
        }
    }
}

void s17a_800E0F54(HMissileWork *work)
{
    DG_PRIM *prim;

    GM_FreeObject((OBJECT *)&work->body);
    prim = work->prim;
    if (prim != NULL)
    {
        DG_DequeuePrim(prim);
        DG_FreePrim(prim);
    }
}

int s17a_800E0F9C(HMissileWork *work, MATRIX *world, SVECTOR *target_pos, int side)
{
    SVECTOR         rot;
    MATRIX          mat;
    OBJECT_NO_ROTS *body;

    body = &work->body;
    GM_InitObjectNoRots(body, GV_StrCode("rex_mis"), 0x36D, 0);
    GM_ConfigObjectLight((OBJECT *)body, work->light);
    body->objs->objs[0].raise = -500;

    rot.vx = GV_RandS(64);
    rot.vy = GV_RandS(64);
    rot.vz = GV_RandS(64);
    RotMatrix_gte(&rot, &mat);
    MulMatrix0(world, &mat, &work->world);

    work->pos.vx = work->world.t[0] = world->t[0];
    work->pos.vy = work->world.t[1] = world->t[1];
    work->pos.vz = work->world.t[2] = world->t[2];

    work->target_pos.vx = target_pos->vx >> 2;
    work->target_pos.vy = target_pos->vy >> 2;
    work->target_pos.vz = target_pos->vz >> 2;

    GM_SetTarget(&work->target, TARGET_PUSH, PLAYER_SIDE, &s17a_800C5374);

    work->map = GM_CurrentMap;
    work->speed = GV_RandU(64) + 40;
    work->rot.vz = 180;
    work->turn_speed = 10;
    work->phase = GV_RandU(1024);
    work->se_timer = -15;
    work->side = side;

    GM_SeSetMode(&work->pos, 0xBA, GM_SEMODE_BOMB);
    s17a_800E129C(work);
    work->explode_timer = -1;
    return 0;
}

void *s17a_800E1140(MATRIX *world, SVECTOR *target_pos, int side)
{
    HMissileWork *work;

    work = (HMissileWork *)GV_NewActor(EXEC_LEVEL, sizeof(HMissileWork));
    if (work != NULL)
    {
        GV_SetNamedActor(&work->actor,
                         (GV_ACTFUNC)s17a_800E0980,
                         (GV_ACTFUNC)s17a_800E0F54,
                         "hmissile.c");
        if (s17a_800E0F9C(work, world, target_pos, side) < 0)
        {
            GV_DestroyActor(&work->actor);
            return NULL;
        }
    }
    return (void *)work;
}

void s17a_800E11E4(POLY_FT4 *packs, DG_TEX *tex, int count)
{
    int x, y, w, h;

    while (count--)
    {
        setPolyFT4(packs);
        setSemiTrans(packs, 1);

        x = tex->off_x;
        w = tex->w + 1;
        packs->u0 = packs->u2 = x;
        packs->u1 = packs->u3 = x + w / 4 - 1;

        y = tex->off_y;
        h = tex->h + 1;
        packs->v0 = packs->v1 = y;
        packs->v2 = packs->v3 = y + h / 4 - 1;

        packs->tpage = tex->tpage;
        packs->clut = tex->clut;
        packs->tpage |= 0x60;
        setRGB0(packs, 0, 0, 0);

        packs++;
    }
}

void s17a_800E129C(HMissileWork *work)
{
    DG_TEX  *tex;
    DG_PRIM *prim;

    tex = DG_GetTexture(0x512D);
    work->tex = tex;
    prim = Takabe_MakeIndividualRect3DPrim(32, work->smoke_pos);
    work->prim = prim;

    s17a_800E11E4(prim->packs[0], tex, 32);
    s17a_800E11E4(prim->packs[1], tex, 32);
    prim->world = DG_ZeroMatrix;
}

void s17a_800E1358(HMissileWork *work, int emit)
{
    POLY_FT4      *packs;
    SVECTOR       *pos;
    SVECTOR       *vel;
    HMissileSmoke *smoke;
    int            i;
    int            u_idx, v_idx;
    DG_TEX        *tex;
    int            x, y, w, h;
    int            rgb;
    DG_TEX        *tex2;

    smoke = work->smoke;
    pos = work->smoke_pos;
    vel = work->smoke_vel;
    packs = (POLY_FT4 *)work->prim->packs[GV_Clock];

    for (i = 32; i > 0; i--)
    {
        if (smoke->life != 0)
        {
            pos->pad += 25;
            pos->vx += vel->vx;
            pos->vy += vel->vy;
            pos->vz += vel->vz;

            u_idx = smoke->frame & 7;
            v_idx = smoke->frame / 8;

            tex = work->tex;
            w = tex->w + 1;
            x = tex->off_x;
            packs->u0 = packs->u2 = x + (w * u_idx) / 8;
            packs->u1 = packs->u3 = x + (w * (u_idx + 1)) / 8 - 1;

            tex2 = work->tex;
            h = tex2->h + 1;
            y = tex2->off_y;
            packs->v0 = packs->v1 = y + (h * v_idx) / 4;
            packs->v2 = packs->v3 = y + (h * (v_idx + 1)) / 4 - 1;

            if (++smoke->frame >= 30)
            {
                smoke->frame = 0;
            }

            rgb = smoke->life * 8;
            setRGB0(packs, rgb, rgb, rgb);
            smoke->life--;
        }
        else
        {
            pos->pad = 0;
            setRGB0(packs, 0, 0, 0);
        }

        pos++;
        vel++;
        smoke++;
        packs++;
    }

    if (emit != 0)
    {
        work->smoke[work->smoke_idx].life = 31;
        work->smoke[work->smoke_idx].frame = GV_RandU(16);
        work->smoke_pos[work->smoke_idx] = work->pos;
        work->smoke_pos[work->smoke_idx].pad = 200;
        work->smoke_vel[work->smoke_idx].vx = GV_RandS(16);
        work->smoke_vel[work->smoke_idx].vy = GV_RandS(16);
        work->smoke_vel[work->smoke_idx].vz = GV_RandS(16);
        work->smoke_idx = (work->smoke_idx + 1) & 0x1F;
    }
}
