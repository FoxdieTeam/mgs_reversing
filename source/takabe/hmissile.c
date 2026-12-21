#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"
#include "strcode.h"

#include "bullet/blast.h"
#include "takabe/prim.h"

/*---------------------------------------------------------------------------*/

typedef struct _Work {
    GV_ACT         actor;
    int            map;
    OBJECT_NO_ROTS body;
    MATRIX         light[2];
    MATRIX         world;
    int            speed;
    SVECTOR        trg;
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
    int            index;
    SVECTOR        vertices[32];
    SVECTOR        speeds[32];
    DVECTOR        smoke[32];
} Work;

typedef struct {
    VECTOR vec;
    VECTOR sqr;
    MATRIX mat;
} ScrPad;

#define SCRPAD  ((ScrPad *)SCRPAD_ADDR)

/*---------------------------------------------------------------------------*/

extern void ApplyInverseMatrix(MATRIX *mat, SVECTOR *in, VECTOR *out);
extern void *NewWindCircle(MATRIX *world, int arg1);

extern BLAST_DATA blast_data_8009F4B8[8];

extern int s17a_800E5E30;

static SVECTOR s17a_800C535C[2] = {
    {15000, 32000, 24000},
    {-15000, 4000, -24000}
};

static SVECTOR s17a_800C536C = {0, 0, 0};
static SVECTOR s17a_800C5374 = {1000, 1500, 1000};

static void InitPrim(Work *work);
static void UpdatePrim(Work *work, int emit);

/*---------------------------------------------------------------------------*/

static void Act(Work *work)
{
    SVECTOR from;
    SVECTOR to;
    MATRIX  mat;
    MAP    *map;
    int     hit;
    ScrPad *scr;
    int     dist;
    int     dy;
    int     dx;
    int     timer;

    hit = 0;
    GM_SetCurrentMap(work->map);
    map = GM_GetMap(work->map);

    if (work->explode_timer == -1)
    {
        UpdatePrim(work, 1);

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
            DG_InvisibleObjs(work->body.objs);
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
            work->trg.vx = GM_PlayerPosition.vx >> 2;
            work->trg.vy = GM_PlayerPosition.vy >> 2;
            work->trg.vz = GM_PlayerPosition.vz >> 2;
        }

        scr = SCRPAD;
        scr->mat = work->world;
        scr->mat.t[0] >>= 2;
        scr->mat.t[1] >>= 2;
        scr->mat.t[2] >>= 2;

        ApplyInverseMatrix(&scr->mat, &work->trg, &scr->vec);
        Square0(&scr->vec, &scr->sqr);
        dist = SquareRoot0(scr->sqr.vx + scr->sqr.vz);

        dy = ratan2(scr->vec.vx, scr->vec.vz) & 4095;
        if (dy >= 2048)
        {
            dy -= 4096;
        }

        dx = ratan2(-scr->vec.vy, dist) & 4095;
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
        UpdatePrim(work, 0);
        if (work->explode_timer == 0)
        {
            GV_DestroyActor(work);
        }
        else
        {
            work->explode_timer--;
        }
    }
}

static void Die(Work *work)
{
    GM_FreeObject((OBJECT *)&work->body);
    GM_FreePrim(work->prim);
}

static int GetResources(Work *work, MATRIX *world, SVECTOR *target, int side)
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

    work->trg.vx = target->vx >> 2;
    work->trg.vy = target->vy >> 2;
    work->trg.vz = target->vz >> 2;

    GM_SetTarget(&work->target, TARGET_PUSH, PLAYER_SIDE, &s17a_800C5374);

    work->map = GM_CurrentMap;
    work->speed = GV_RandU(64) + 40;
    work->rot.vz = 180;
    work->turn_speed = 10;
    work->phase = GV_RandU(1024);
    work->se_timer = -15;
    work->side = side;

    GM_SeSetMode(&work->pos, 0xBA, GM_SEMODE_BOMB);
    InitPrim(work);
    work->explode_timer = -1;
    return 0;
}

/*---------------------------------------------------------------------------*/

void *NewHellfireMissile(MATRIX *world, SVECTOR *target, int side)
{
    Work *work;

    work = GV_NewActor(GV_ACTOR_USER, sizeof(Work));
    if (work != NULL)
    {
        GV_SetNamedActor(work, Act, Die, "hmissile.c");
        if (GetResources(work, world, target, side) < 0)
        {
            GV_DestroyActor(work);
            return NULL;
        }
    }
    return (void *)work;
}

/*---------------------------------------------------------------------------*/

static void InitPacks(POLY_FT4 *packs, DG_TEX *tex, int count)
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

static void InitPrim(Work *work)
{
    DG_TEX  *tex;
    DG_PRIM *prim;

    tex = DG_GetTexture(PCX_SMOKE);
    work->tex = tex;
    prim = Takabe_MakeIndividualRect3DPrim(32, work->vertices);
    work->prim = prim;

    InitPacks(prim->packs[0], tex, 32);
    InitPacks(prim->packs[1], tex, 32);
    prim->world = DG_ZeroMatrix;
}

static void UpdatePrim(Work *work, int emit)
{
    POLY_FT4 *packs;
    SVECTOR  *pos;
    SVECTOR  *vel;
    DVECTOR  *smoke;
    int       i;
    int       u_idx, v_idx;
    DG_TEX   *tex;
    int       x, y, w, h;
    int       rgb;
    DG_TEX   *tex2;

    smoke = work->smoke;
    pos = work->vertices;
    vel = work->speeds;
    packs = (POLY_FT4 *)work->prim->packs[GV_Clock];

    for (i = 32; i > 0; i--)
    {
        if (smoke->vx != 0)
        {
            pos->pad += 25;
            pos->vx += vel->vx;
            pos->vy += vel->vy;
            pos->vz += vel->vz;

            u_idx = smoke->vy & 7;
            v_idx = smoke->vy / 8;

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

            if (++smoke->vy >= 30)
            {
                smoke->vy = 0;
            }

            rgb = smoke->vx * 8;
            setRGB0(packs, rgb, rgb, rgb);
            smoke->vx--;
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
        work->smoke[work->index].vx = 31;
        work->smoke[work->index].vy = GV_RandU(16);
        work->vertices[work->index] = work->pos;
        work->vertices[work->index].pad = 200;
        work->speeds[work->index].vx = GV_RandS(16);
        work->speeds[work->index].vy = GV_RandS(16);
        work->speeds[work->index].vz = GV_RandS(16);
        work->index = (work->index + 1) & 0x1f;
    }
}
