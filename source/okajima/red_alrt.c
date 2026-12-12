#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

/*---------------------------------------------------------------------------*/

typedef struct _PACK {
    DR_TPAGE tpage[2];
    TILE     tile[2];
} PACK;

typedef struct _Work {
    GV_ACT  actor;
    PACK   *pack;
    int     fade_time;
    int     fade_time2;
    int     cur_fade_time;
    SVECTOR from;
    SVECTOR to;
    int     dir;
    SVECTOR color[2];
    int     map;
    int     name;
    int     state;
    int     total_fade_time;
    int     semitrans;
    int     time;
    int     envlight;
} Work;

/*---------------------------------------------------------------------------*/

static Work *envlight_work = NULL;

/*---------------------------------------------------------------------------*/

static int CheckMessage(u_short name, int n_mes, u_short *mes)
{
    GV_MSG *msg;
    int n_msg, found, cur, i;

    n_msg = GV_ReceiveMessage(name, &msg);
    found = -1;

    for (; n_msg > 0; n_msg--, msg++)
    {
        cur = msg->message[0];

        for (i = 0; i < n_mes; i++)
        {
            if (cur == mes[i]) found = i;
        }
    }

    return found;
}

static void Draw(Work *work)
{
    SVECTOR color;

    if (GV_PauseLevel != 0) return;

    if (++work->cur_fade_time <= work->fade_time2)
    {
        color.vx = work->from.vx + (work->to.vx - work->from.vx) * work->cur_fade_time / work->fade_time2;
        color.vy = work->from.vy + (work->to.vy - work->from.vy) * work->cur_fade_time / work->fade_time2;
        color.vz = work->from.vz + (work->to.vz - work->from.vz) * work->cur_fade_time / work->fade_time2;
    }
    else
    {
        color.vx = work->to.vx;
        color.vy = work->to.vy;
        color.vz = work->to.vz;
    }

    setRGB0(&work->pack->tile[GV_Clock], color.vx, color.vy, color.vz);
}

static void SetTarget(Work *work, int time, short r, short g, short b)
{
    work->fade_time2 = time;
    work->to.vx = r;
    work->to.vy = g;
    work->to.vz = b;
}

static void Act(Work *work)
{
    u_short mes[5];
    u_long *ot;

    GM_CurrentMap = work->map;

    if (work->envlight == 1 && --work->time < 0)
    {
        GV_DestroyActor(&work->actor);
    }

    mes[0] = GV_StrCode("開く");   // close
    mes[1] = GV_StrCode("閉める"); // open
    mes[2] = GV_StrCode("open");
    mes[3] = GV_StrCode("close");
    mes[4] = GV_StrCode("kill");

    switch (CheckMessage(work->name, 5, mes))
    {
    case 0:
    case 2:
        work->state = 1;
        break;
    case 1:
    case 3:
    case 4:
        work->state = 0;
        break;
    }

    if (work->state == -1 || work->state == 0 || work->state == 1)
    {
        ot = DG_ChanlOTag(0);
        addPrim(ot, &work->pack->tile[GV_Clock]);
        addPrim(ot, &work->pack->tpage[GV_Clock]);

        Draw(work);

        if (work->cur_fade_time >= work->fade_time2)
        {
            work->cur_fade_time = 0;
            work->from = work->to;

            switch (work->dir)
            {
            case 0:
                if (work->state == 0)
                {
                    SetTarget(work, work->fade_time, 0, 0, 0);
                }
                else
                {
                    SetTarget(work, work->fade_time, work->color[0].vx, work->color[0].vy, work->color[0].vz);
                }
                break;
            case 1:
                if (work->state == 0)
                {
                    SetTarget(work, work->fade_time, 0, 0, 0);
                }
                else
                {
                    SetTarget(work, work->fade_time, work->color[1].vx, work->color[1].vy, work->color[1].vz);
                }
                break;
            }

            work->dir++;

            if (work->state == -1) work->state = -2;
            if (work->state == 0) work->state = -1;

            if (work->dir > 1) work->dir = 0;
        }
    }

    envlight_work = work;
}

static void Die(Work *work)
{
    if (work->pack)
    {
        GV_DelayedFree(work->pack);
    }

    envlight_work = NULL;
}

static int GetSvecs(char *opt, SVECTOR *data)
{
    int i;
    char *str;

    i = 0;
    while ((str = GCL_NextStr()) != NULL)
    {
        GCL_StrToSV(str, (short *)data);
        data++;
        i++;
    }

    return i;
}

static int GetResourcesS(Work *work, int name, int map)
{
    char *opt;
    PACK *pack;

    work->envlight = 0;
    work->name = name;
    work->map = map;

    GM_CurrentMap = map;

    opt = GCL_GetOption('t');
    if (opt != NULL)
    {
        work->total_fade_time = GCL_StrToInt(opt);
        if (work->total_fade_time <= 1) work->total_fade_time = 1;
    }
    else
    {
        work->total_fade_time = 64;
    }

    opt = GCL_GetOption('c');
    if (opt != NULL)
    {
        GetSvecs(opt, work->color);
    }
    else
    {
        work->color[0].vx = 0;
        work->color[0].vy = 0;
        work->color[0].vz = 0;

        work->color[1].vx = 255;
        work->color[1].vy = 0;
        work->color[1].vz = 0;
    }

    opt = GCL_GetOption('s');
    if (opt != NULL)
    {
        work->semitrans = GCL_StrToInt(opt) % 3;
    }
    else
    {
        work->semitrans = 1;
    }

    if (work->semitrans == 2)
    {
        work->color[0].vx = 255 - work->color[0].vx;
        work->color[0].vy = 255 - work->color[0].vy;
        work->color[0].vz = 255 - work->color[0].vz;

        work->color[1].vx = 255 - work->color[1].vx;
        work->color[1].vy = 255 - work->color[1].vy;
        work->color[1].vz = 255 - work->color[1].vz;
    }

    work->pack = pack = GV_Malloc(sizeof(PACK));
    if (pack == NULL) return -1;

    setDrawTPage(&pack->tpage[0], 0, 1, work->semitrans << 5);
    setDrawTPage(&pack->tpage[1], 0, 1, work->semitrans << 5);

    setTile(&pack->tile[0]);
    setSemiTrans(&pack->tile[0], 1);

    pack->tile[0].x0 = -160;
    pack->tile[0].y0 = -112;
    pack->tile[0].w = FRAME_WIDTH;
    pack->tile[0].h = FRAME_HEIGHT;

    pack->tile[1] = pack->tile[0];

    pack->tile[0].r0 = 0;
    pack->tile[0].g0 = 0;
    pack->tile[0].b0 = 0;

    pack->tile[1].r0 = 0;
    pack->tile[1].g0 = 0;
    pack->tile[1].b0 = 0;

    work->from = DG_ZeroVector;

    work->to.vx = 0;
    work->to.vy = 0;
    work->to.vz = 0;

    work->fade_time2 = 1;
    work->dir = 0;
    work->state = 0;
    work->fade_time = work->total_fade_time;

    return 0;
}

static int GetResourcesP(Work *work, int name, int fade_time, SVECTOR *from, SVECTOR *to, int abr, int time)
{
    PACK *pack;

    work->envlight = 1;
    work->name = name;
    work->total_fade_time = fade_time;
    work->map = GM_CurrentMap;
    work->time = time;
    work->color[0] = *from;
    work->color[1] = *to;
    work->semitrans = abr;

    if (abr == 2)
    {
        work->color[0].vx = 255 - work->color[0].vx;
        work->color[0].vy = 255 - work->color[0].vy;
        work->color[0].vz = 255 - work->color[0].vz;

        work->color[1].vx = 255 - work->color[1].vx;
        work->color[1].vy = 255 - work->color[1].vy;
        work->color[1].vz = 255 - work->color[1].vz;
    }

    pack = GV_Malloc(sizeof(PACK));
    work->pack = pack;
    if (pack == NULL)
    {
        return -1;
    }

    setDrawTPage(&pack->tpage[0], 0, 1, work->semitrans << 5);
    setDrawTPage(&pack->tpage[1], 0, 1, work->semitrans << 5);

    setTile(&pack->tile[0]);
    setSemiTrans(&pack->tile[0], 1);

    pack->tile[0].x0 = -160;
    pack->tile[0].y0 = -112;
    pack->tile[0].w = FRAME_WIDTH;
    pack->tile[0].h = FRAME_HEIGHT;

    pack->tile[1] = pack->tile[0];

    pack->tile[0].r0 = work->color[0].vx;
    pack->tile[0].g0 = work->color[0].vy;
    pack->tile[0].b0 = work->color[0].vz;

    pack->tile[1].r0 = work->color[0].vx;
    pack->tile[1].g0 = work->color[0].vy;
    pack->tile[1].b0 = work->color[0].vz;

    work->from = work->color[0];
    work->to = work->color[1];
    work->cur_fade_time = 0;
    work->fade_time2 = fade_time;
    work->dir = 0;
    work->fade_time = work->total_fade_time;
    work->state = 1;

    return 0;
}

/*---------------------------------------------------------------------------*/

void *NewRedAlert(int name, int where, int argc, char **argv)
{
    Work *work;

    work = GV_NewActor(GV_ACTOR_PREV2, sizeof(Work));
    if (work != NULL)
    {
        GV_SetNamedActor(&work->actor, Act, Die, "red_alrt.c");

        if (GetResourcesS(work, name, where) < 0)
        {
            GV_DestroyActor(&work->actor);
            return NULL;
        }
    }
    return (void *)work;
}

void *NewEnvironmentLight(int name, int fade_time, SVECTOR *from, SVECTOR *to, int abr, int time)
{
    Work *work;

    work = GV_NewActor(GV_ACTOR_PREV2, sizeof(Work));
    if (work != NULL)
    {
        GV_SetNamedActor(&work->actor, Act, Die, "red_alrt.c");

        if (GetResourcesP(work, name, fade_time, from, to, abr, time) < 0)
        {
            GV_DestroyActor(&work->actor);
            return NULL;
        }
    }
    return (void *)work;
}

void NewEnvironmentLight2(void)
{
    if (envlight_work)
    {
        envlight_work->state = 0;
    }
}
