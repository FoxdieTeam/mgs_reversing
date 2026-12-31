#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"
#include "strcode.h"
#include "vibrate.h"

#include "takabe/fadeio.h"
#include "overlays/s19b/takabe/jeep.h"
#include "takabe/object.h"
#include "takabe/thing.h"

/*---------------------------------------------------------------------------*/

typedef struct _JeepSegDef {
    short   field_0;
    short   n_lines;
    short   n_faces;
    short   field_6;
    void   *lines;
    void   *faces;
    int     field_10;
    u_char *flags;
} JeepSegDef;

typedef struct _JeepScrollSeg {
    SVECTOR     pos;
    SVECTOR     dir;
    short       shear_x;
    short       shear_y;
    short       field_14;
    char        pad1[2];
    DG_OBJS    *objs;
    DG_LITS    *lits;
    JeepSegDef *def;
    int         flags;
    int         event;
} JeepScrollSeg;

typedef struct _JeepModel {
    DG_DEF     *def;
    DG_LITS    *lit;
    int        *hzd;
    JeepSegDef *segdef;
    DG_OBJS    *objs;
    char        pad1[8];
} JeepModel;

typedef struct _JeepRoadCmd {
    short model;
    short count;
    short x, y;
    short speed_x;
    short speed_y;
    short event_delay;
    short event;
} JeepRoadCmd;

typedef struct _Work {
    GV_ACT        actor;
    int           map;
    int           name;
    MATRIX        mtx_28;
    JeepModel     models[13];
    JeepScrollSeg segs[16];
    DG_OBJS      *field_474[16];
    HZD_HDL      *hzd;
    HZD_FLR      *face_cursor;
    HZD_FLR       faces[24];
    HZD_SEG      *seg_cursor;
    HZD_SEG       hzd_segs[48];
    int           max_lights;
    DG_LITS      *lits;
    int           curve_x;
    int           curve_y;
    int           cmd_count;
    int           event_delay;
    JeepRoadCmd  *cmd;
    char          pad1[4];
    int           field_C60;
    int           field_C64;
    int           reshaded;
    int           head;
    int           proc_gate1;
    int           proc_gate2;
    int           proc_end;
    char          pad2[4];
    int           fade_time;
} Work;

/*---------------------------------------------------------------------------*/

extern void *NewJeepGate( int, SVECTOR *, int );
extern void *NewJeepGlass( int, SVECTOR *, int );
extern void *NewJeepLamp( SVECTOR *, int, int );
extern void *NewJeep( int, int );
extern void *NewJeep2( int, int );
extern void s19b_jeep_800D2170( SVECTOR *, SVECTOR *, SVECTOR *, MATRIX * );
extern void s19b_jeep_800D21DC( int, MATRIX *, SVECTOR * );
extern void s19b_jlamp_800D0CE0( void );
extern void s19b_jlamp_800D0D40( void );

int s19b_jeep_gls_800CEDFC( int arg0, int arg1 );

static void s19b_jeep_gls_800CE628( SVECTOR *pos, SVECTOR *src, HZD_FLR *face, int flag );
static void s19b_jeep_gls_800CEFE4( Work *work, int disable, JeepScrollSeg *seg );
static void s19b_jeep_gls_800CE83C( SVECTOR *src, SVECTOR *dst );
static void s19b_jeep_gls_800CE8B8( HZD_VEC *src, SVECTOR *dst );
static void s19b_jeep_gls_800CE5F8( DG_OBJS *objs );
static void s19b_jeep_gls_800CE400( Work *work );
static DG_OBJS *s19b_jeep_gls_800CE52C( int idx, Work *work );
static void s19b_jeep_gls_800CF088( void );
static void s19b_jeep_gls_800CE8DC( Work *work, JeepScrollSeg *seg, int flag );
static void s19b_jeep_gls_800CEE7C( Work *work, int arg1, SVECTOR *pos );

/* FIXME: label hashes */
static u_short s19b_dword_800C3530[] = {
    0xCB82, 0x1B3F, 0x1B40, 0x1F3F, 0x1F40, 0x1F41, 0x233F, 0x2340,
    0x2341, 0x273F, 0x2740, 0x2741, 0xF6B4,
};

static JeepRoadCmd s19b_dword_800C354C[] = {
    {0, 10, 0, 1000, 0, 200, 0, 0},
    {0, 10, 1000, 1000, 100, 200, 0, 0},
    {0, 4, -1000, 1000, 100, 0, 0, 0},
    {0, 10, 0, 0, 100, 100, 2, 1},
    {1, 1, 0, 0, 0, 0, 1, 9},
    {2, 1, 0, 0, 0, 0, 1, 2},
    {0, 10, 0, 1000, 0, 100, 0, 0},
    {0, 10, 0, 0, 0, 100, 1, 3},
    {1, 1, 0, 0, 0, 0, 1, 9},
    {2, 1, 0, 0, 0, 0, 1, 4},
    {0, 20, 0, 1000, 0, 50, 15, 5},
    {0, -8, 0, 1000, 0, 0, 5, 6},
    {3, 1, 0, 1000, 0, 0, 1, 10},
    {4, -8, 0, 1000, 0, 0, 0, 15},
    {5, 1, 0, 1000, 0, 0, 1, 12},
    {0, -8, 0, 1000, 0, 0, 5, 7},
    {6, 1, 0, 1000, 0, 0, 1, 11},
    {7, -8, 0, 1000, 0, 0, 0, 0},
    {8, 1, 0, 1000, 0, 0, 1, 13},
    {0, -16, 0, 1000, 0, 0, 11, 8},
    {9, 1, 0, 1000, 0, 0, 0, 0},
    {10, 1, 0, 1000, 0, 0, 0, 0},
    {11, 1, 0, 1000, 0, 0, 0, 0},
    {11, 8, 0, 1000, 0, 0, 0, 14},
    {-1, 0, 0, 1000, 100, 200, 0, 0}
};

static MATRIX s19b_dword_800C36DC = {
    {{2048, 0, 0},{0, 2049, 0},{0, 0, 2048}},
    {0, 0, 0}
};

static u_char s19b_dword_800C36FC[] = {
    0x7F, 0x09, 0x00, 0x04, 0x7F, 0x09, 0x00, 0x04,
    0x7F, 0x06, 0x00, 0x04, 0x7F, 0x04, 0x00, 0x06,
    0x7F, 0x03, 0x00, 0x00
};

static u_char s19b_dword_800C3710[] = {
    0xFF, 0x09, 0xF3, 0x02, 0xE7, 0x02, 0xFF, 0x06,
    0xF5, 0x01, 0xE0, 0x02, 0xF3, 0x08, 0xE5, 0x08,
    0x0B, 0x02, 0xC8, 0x07, 0x0B, 0x03, 0xA4, 0x06,
    0x65, 0x1F, 0x3F, 0x2F, 0x00, 0x00
};


static Work *SECTION(".bss") s19b_dword_800DE5B0;
int          SECTION(".bss") s19b_dword_800DE5B4;

/*---------------------------------------------------------------------------*/

static void s19b_jeep_srl_800CD638(Work *work, int *out)
{
    JeepRoadCmd *p = work->cmd;

    work->curve_x = GV_NearSpeed(work->curve_x, p->x, p->speed_x);
    work->curve_y = GV_NearSpeed(work->curve_y, p->y, p->speed_y);
    out[0] = p->model;
    out[1] = work->curve_x;
    out[2] = work->curve_y;
    out[3] = p->event;

    if (work->cmd_count > 0)
    {
        if (--work->event_delay == 0)
        {
            Takabe_JeepSystem.seg_event = p->event;
        }
        else
        {
            Takabe_JeepSystem.seg_event = 0;
        }
        if (--work->cmd_count == 0)
        {
            work->cmd++;
            p = work->cmd;
            if (p->model == -1)
            {
                p = s19b_dword_800C354C;
                work->cmd = p;
            }
            work->cmd_count = p->count;
            work->event_delay = p->event_delay;
        }
    }
    else
    {
        Takabe_JeepSystem.seg_event = 0;
        if (Takabe_JeepSystem.field_44 != 0)
        {
            Takabe_JeepSystem.field_44--;
            work->cmd_count = -work->cmd_count;
        }
    }
}

static void s19b_jeep_srl_800CD790(Work *work)
{
    JeepRoadCmd *p = s19b_dword_800C354C;
    work->cmd = p;
    work->cmd_count = p->count;
    work->event_delay = p->event_delay;
}

static void s19b_jeep_srl_800CD7B4(Work *work, JeepScrollSeg *unused, DG_LIT *out)
{
    JeepScrollSeg *seg;
    DG_LIT        *vtx;
    DG_OBJS       *objs;
    SVECTOR        pos;
    long           flag;
    int            i;
    int            k;
    int            n;
    int            map;

    for (i = 0; i < 16; i++)
    {
        k = (i - work->head) & 0xF;
        seg = &work->segs[i];
        if ((unsigned)(k - 4) < 8)
        {
            DG_SetPos2(&seg->pos, &DG_ZeroVector);
            DG_PutObjs(seg->objs);
            s19b_dword_800C36DC.m[0][2] = seg->shear_x;
            s19b_dword_800C36DC.m[1][2] = seg->shear_y;
            MulMatrix0(&seg->objs->world, &s19b_dword_800C36DC, &seg->objs->world);
            SetRotMatrix(&seg->objs->world);
            objs = seg->objs;
            map = GM_CurrentMap;
            objs->group_id = map;
            work->field_474[i]->root = &seg->objs->world;
            if (seg->objs->def == work->models[0].def && abs(seg->pos.vz) >= 0x1771)
            {
                DG_VisibleObjs(work->field_474[i]);
                DG_InvisibleObjs(seg->objs);
            }
            else
            {
                DG_VisibleObjs(seg->objs);
                DG_InvisibleObjs(work->field_474[i]);
            }
            n = seg->lits->n_lights;
            vtx = seg->lits->lights;
            while (n > 0)
            {
                RotTransSV(&vtx->point, &pos, &flag);
                out->point = pos;
                out->r_range = vtx->r_range >> 1;
                out->e_range = vtx->e_range >> 1;
                out->color = vtx->color;
                work->lits->n_lights++;
                vtx++;
                out++;
                n--;
            }
            if ((unsigned)(k - 5) < 5)
            {
                s19b_jeep_gls_800CE8DC(work, seg, 1);
            }
            else
            {
                s19b_jeep_gls_800CE8DC(work, seg, 0);
            }
            seg->flags &= ~2;
        }
        else
        {
            seg->objs->flag |= 0x80;
            work->field_474[i]->flag |= 0x80;
        }
        seg->flags &= ~1;
    }
}

static void Act(Work *work)
{
    DG_LIT        *vtx;
    DG_LITS       *lits;
    JeepScrollSeg *seg;
    JeepScrollSeg *next;
    int            out[4];
    int            i;
    int            j;
    int            k;
    int            z;
    int            n;
    int            v;

    GM_CurrentMap = work->map;
    if (work->reshaded == 0)
    {
        for (j = 0; j < 13; j++)
        {
            Takabe_ReshadeModel(work->models[j].objs, work->models[j].lit);
        }
        work->reshaded = 1;
    }
    Takabe_JeepSystem.pos = Takabe_JeepSystem.offset;
    lits = work->lits;
    lits->n_lights = 0;
    vtx = lits->lights;
    work->face_cursor = work->faces;
    work->seg_cursor = work->hzd_segs;
    work->hzd->n_d_segs = 0;
    work->hzd->n_d_flrs = 0;
    for (i = 0; i < 16; i++)
    {
        seg = &work->segs[i];
        z = seg->pos.vz + Takabe_JeepSystem.pos.vz;
        if (z >= 32000)
        {
            s19b_jeep_srl_800CD638(work, out);
            v = out[1];
            seg->dir.vx = v / 2;
            seg->shear_x = (-v << 11) / 4000;
            v = out[2];
            seg->dir.vy = v / 2;
            seg->shear_y = (-v << 11) / 4000;
            seg->flags = 3;
            seg->event = out[3];
            z -= 64000;
            k = (i + 1) & 0xF;
            next = &work->segs[k];
            seg->pos.vx = next->pos.vx + next->dir.vx;
            seg->pos.vy = next->pos.vy + next->dir.vy;
            seg->pos.vx += seg->dir.vx;
            seg->pos.vy += seg->dir.vy;
            if (k < i)
            {
                seg->pos.vx -= Takabe_JeepSystem.pos.vx;
                seg->pos.vy -= Takabe_JeepSystem.pos.vy;
            }
            work->head = i;
            s19b_jeep_gls_800CE5F8(seg->objs);
            seg->objs = s19b_jeep_gls_800CE52C(out[0], work);
            seg->lits = work->models[out[0]].lit;
            seg->def = work->models[out[0]].segdef;
            seg->pos.vz = z;
            seg->pos.vx += Takabe_JeepSystem.pos.vx;
            seg->pos.vy += Takabe_JeepSystem.pos.vy;
            s19b_jeep_gls_800CEE7C(work, out[3], &seg->pos);
            s19b_jeep_gls_800CEFE4(work, out[0], seg);
        }
        else
        {
            seg->pos.vz = z;
            seg->pos.vx += Takabe_JeepSystem.pos.vx;
            seg->pos.vy += Takabe_JeepSystem.pos.vy;
        }
    }
    SetSpadStack(SPAD_STACK_ADDR);
    s19b_jeep_srl_800CD7B4(work, seg, vtx);
    ResetSpadStack();
    if ((u_int)work->lits->n_lights > (u_int)work->max_lights)
    {
        printf("<<<<< light over !!!!!!!(jeep.srl.c) >>>>>\n");
    }
    s19b_jlamp_800D0D40();
    GM_Camera.flag |= 2;
    GM_Camera.zoom = 0xF0;
    if (work->fade_time != 0)
    {
        n = work->fade_time + 1;
        work->fade_time = n;
        if (n >= 0x47)
        {
            if (work->proc_end != 0 && GM_GameOverTimer == 0)
            {
                GCL_ExecProc(work->proc_end, NULL);
            }
        }
        else if (n >= 0x1F)
        {
            if (n == 0x1F)
            {
                NewPadVibration(s19b_dword_800C36FC, 1);
                NewPadVibration(s19b_dword_800C3710, 2);
            }
        }
    }
    else
    {
        if (s19b_jeep_gls_800CEDFC(Takabe_JeepSystem.control->mov.vz, 9600) == 14)
        {
            NewFadeInOut(2, 0x14);
            work->fade_time = 1;
        }
    }
    Takabe_JeepSystem.world.t[0] += Takabe_JeepSystem.pos.vx;
    Takabe_JeepSystem.world.t[1] += Takabe_JeepSystem.pos.vy;
    Takabe_JeepSystem.world.t[2] += Takabe_JeepSystem.pos.vz;
}

static void Die(Work *work)
{
    int *n_lights;
    int  i;

    for (i = 0; i < 16; i++)
    {
        s19b_jeep_gls_800CE5F8(work->field_474[i]);
    }
    for (i = 0; i < 16; i++)
    {
        s19b_jeep_gls_800CE5F8(work->segs[i].objs);
    }
    for (i = 0; i < 13; i++)
    {
        DG_OBJS *objs = work->models[i].objs;
        DG_FreePreshade(objs);
        DG_FreeObjs(objs);
    }
    Takabe_JeepSystem.field_78 = 0;
    GM_StreamPlayStop();
    n_lights = &work->lits->n_lights;
    *n_lights = work->max_lights;
    GM_GameStatus &= ~0x20000000;
}

static int GetResources(Work *work, int name, int where)
{
    JeepScrollSeg *seg;
    DG_OBJS       *objs;
    DG_OBJS      **gate;
    MAP           *map;
    int            i;
    int            z;
    int            n;

    s19b_jeep_gls_800CF088();
    GM_CurrentMap = where;
    work->map = where;
    work->name = name;
    work->field_C64 = 0;
    work->mtx_28 = DG_ZeroMatrix;
    s19b_jeep_gls_800CE400(work);
    map = GM_GetMap(GM_CurrentMap);
    work->lits = map->lit;
    work->max_lights = work->lits->n_lights;
    printf("max light:%d\n", work->max_lights);
    Takabe_JeepSystem.otacon = THING_Gcl_GetInt('c');
    work->field_C60 = 0;
    work->reshaded = 0;
    work->head = 0;
    Takabe_JeepSystem.offset = DG_ZeroVector;
    Takabe_JeepSystem.pos = Takabe_JeepSystem.offset;
    Takabe_JeepSystem.world_pos.vz = 0;
    Takabe_JeepSystem.world_pos.vy = 0;
    Takabe_JeepSystem.world_pos.vx = 0;
    seg = work->segs;
    for (i = 0, z = -31500; i < 16; seg++, i++, z += 4000)
    {
        seg->objs = s19b_jeep_gls_800CE52C(0, work);
        seg->lits = work->models[0].lit;
        seg->def = work->models[0].segdef;
        seg->dir.vz = -2000;
        seg->shear_x = 0;
        seg->field_14 = 0;
        seg->dir.vx = 0;
        seg->dir.vy = 0;
        seg->pos.vx = 0;
        seg->pos.vy = 0;
        seg->pos.vz = z;
        seg->flags = 1;
        seg->event = 0;
        Takabe_JeepSystem.field_38 = seg->pos;
        if (Takabe_JeepSystem.field_38.vz < 16000)
        {
            s19b_jeep_gls_800CEFE4(work, 0, seg);
        }
    }
    gate = work->field_474;
    for (n = 16; n > 0; n--)
    {
        objs = s19b_jeep_gls_800CE52C(12, work);
        *gate++ = objs;
        objs->flag |= 0x80;
    }
    work->hzd = GM_GetMap(work->map)->hzd;
    s19b_dword_800DE5B0 = work;
    if (GCL_GetOption('e'))
    {
        work->proc_gate1 = GCL_StrToInt(GCL_NextStr());
        work->proc_gate2 = GCL_StrToInt(GCL_NextStr());
        work->proc_end = GCL_StrToInt(GCL_NextStr());
    }
    Takabe_JeepSystem.field_78 = 0x800;
    Takabe_JeepSystem.world = DG_ZeroMatrix;
    NewJeep(GV_StrCode("j_snake"), where);
    s19b_jlamp_800D0CE0();
    s19b_jeep_srl_800CD790(work);
    work->cmd = s19b_dword_800C354C;
    GM_GameStatus |= STATE_NOSLOW;
    return 0;
}

/*---------------------------------------------------------------------------*/

void *NewJeepScroll( int name, int where )
{
    Work *work;

    work = GV_NewActor( GV_ACTOR_PREV, sizeof(Work) );
    if ( work != NULL )
    {
        GV_SetNamedActor( work, Act, Die, "jeep_srl.c" );
        if ( GetResources( work, name, where ) < 0 )
        {
            GV_DestroyActor( work );
            return NULL;
        }
    }
    return (void *)work;
}

/*---------------------------------------------------------------------------*/

static void s19b_jeep_gls_800CE400(Work *work)
{
    JeepModel *light;
    DG_DEF    *def;
    DG_LITS   *lit;
    int       *hzd;
    DG_OBJS   *objs;
    int        i;

    light = work->models;

    for (i = 0; i < 13; light++, i++)
    {
        light->def = def = GV_GetCache(GV_CacheID(s19b_dword_800C3530[i], 'k'));
        light->lit = lit = GV_GetCache(GV_CacheID(s19b_dword_800C3530[i], 'l'));
        if (lit == NULL)
        {
            light->lit = lit = work->models[0].lit;
        }

        light->hzd     = hzd = GV_GetCache(GV_CacheID(s19b_dword_800C3530[i], 'h'));
        light->segdef = (JeepSegDef *)hzd[4];
        light->objs    = objs = DG_MakeObjs(def, DG_FLAG_TEXT | DG_FLAG_PAINT | DG_FLAG_TRANS | DG_FLAG_BOUND | DG_FLAG_ONEPIECE, 0);

        if (lit != NULL)
        {
            DG_MakePreshade(objs, lit->lights, lit->n_lights);
        }
        else
        {
            DG_MakePreshade(objs, NULL, NULL);
        }

        DG_InvisibleObjs(light->objs);
    }
}

static DG_OBJS *s19b_jeep_gls_800CE52C(int idx, Work *work)
{
    JeepModel *lights = work->models;
    DG_OBJS   *objs;
    DG_OBJ    *src;
    DG_OBJ    *dst;
    DG_OBJ    *next_src;
    DG_OBJ    *next_dst;
    int        i;
    int        map;

    objs = DG_MakeObjs(lights[idx].def, DG_FLAG_TEXT | DG_FLAG_PAINT | DG_FLAG_TRANS | DG_FLAG_BOUND | DG_FLAG_ONEPIECE, 0);
    next_dst = objs->objs;
    next_src = lights[idx].objs->objs;
    for (i = objs->n_models; i > 0; i--)
    {
        src = next_src;
        next_src = src + 1;
        dst = next_dst;
        next_dst = dst + 1;
        while (dst != NULL)
        {
            dst->rgbs = src->rgbs;
            dst = dst->extend;
            src = src->extend;
        }
    }
    DG_SetPos(&DG_ZeroMatrix);
    DG_PutObjs(objs);
    DG_QueueObjs(objs);
    map = GM_CurrentMap;
    objs->group_id = map;
    return objs;
}

static void s19b_jeep_gls_800CE5F8(DG_OBJS *objs)
{
    DG_DequeueObjs(objs);
    objs->objs[0].rgbs = NULL;
    DG_FreeObjs(objs);
}

static void s19b_jeep_gls_800CE628(SVECTOR *pos, SVECTOR *src, HZD_FLR *face, int flag)
{
    VECTOR   d2;
    VECTOR   d1;
    VECTOR   cross;
    SVECTOR  nrm;
    SVECTOR *p = src;

    face->p1.x = p->vx;
    face->p1.y = p->vy;
    face->p1.z = p->vz;
    p++;
    face->p2.x = p->vx;
    face->p2.y = p->vy;
    face->p2.z = p->vz;
    p++;
    face->p3.x = p->vx;
    face->p3.y = p->vy;
    face->p3.z = p->vz;
    p++;
    face->p4.x = p->vx;
    face->p4.y = p->vy;
    face->p4.z = p->vz;
    if (face->p4.z < face->p1.z)
    {
        face->p1.z = face->p2.z = face->p3.z = face->p4.z = pos->vz;
    }
    if (flag)
    {
        d1.vx = src[1].vx - src[0].vx;
        d1.vy = src[1].vy - src[0].vy;
        d1.vz = src[1].vz - src[0].vz;
        d2.vx = src[2].vx - src[1].vx;
        d2.vy = src[2].vy - src[1].vy;
        d2.vz = src[2].vz - src[1].vz;
        OuterProduct12(&d2, &d1, &cross);
        VectorNormalS(&cross, &nrm);
        face->p1.h = nrm.vx >> 4;
        face->p2.h = nrm.vz >> 4;
        face->p3.h = nrm.vy >> 4;
    }
    face->b1.z = pos->vz - 2000;
    face->b2.z = pos->vz + 2000;
    face->b1.x = pos->vx - 8000;
    face->b2.x = pos->vx + 8000;
    face->b1.y = pos->vy - 8000;
    face->b2.y = pos->vy + 8000;
    face->b1.h = 0;
}

static void s19b_jeep_gls_800CE83C(SVECTOR *src, SVECTOR *dst)
{
    dst[0].vx  = src->vx;
    dst[0].vz  = src->vy;
    dst[0].vy  = src->vz;
    dst[0].pad = src->pad;
    src++;
    dst[1].vx  = src->vx;
    dst[1].vz  = src->vy;
    dst[1].vy  = src->vz;
    dst[1].pad = src->pad;
    HZD_SetDynamicSegment((HZD_SEG *)dst, (HZD_SEG *)dst);
}

static void s19b_jeep_gls_800CE8B8(HZD_VEC *src, SVECTOR *dst)
{
    dst->vx = src->x;
    dst->vy = src->y;
    dst->vz = src->z;
}

static void s19b_jeep_gls_800CE8DC(Work *work, JeepScrollSeg *road, int do_segs)
{
    HZD_SEG     *line;
    JeepSegDef  *def;
    JeepSegDef  *def2;
    u_char      *flags1;
    u_char      *flags2;
    SVECTOR     *vec;
    HZD_FLR     *face;
    short       *cnt;
    short       *cnt2;
    int          i;
    SVECTOR      verts[4];

    SetRotMatrix(&road->objs->world);
    def = road->def;
    cnt = &work->hzd->n_d_segs;
    face = def->faces;

    for (i = def->n_faces; i > 0; i--)
    {
        if (*cnt < 24)
        {
            vec = verts;
            s19b_jeep_gls_800CE8B8(&face->p1, vec++);
            s19b_jeep_gls_800CE8B8(&face->p2, vec++);
            s19b_jeep_gls_800CE8B8(&face->p3, vec++);
            s19b_jeep_gls_800CE8B8(&face->p4, vec++);
            DG_PutVector(verts, verts, 4);

            if (Takabe_JeepSystem.pos.vz != 0)
            {
                s19b_jeep_gls_800CE628(&road->pos, verts, work->face_cursor, road->flags & 2);
            }

            face++;
            HZD_QueueDynamicFloor(work->hzd, work->face_cursor++);
        }
    }

    if (do_segs)
    {
        def2 = road->def;
        cnt2 = &work->hzd->n_d_segs;
        flags1 = def2->flags;
        line = def2->lines;
        flags2 = flags1 + def2->n_lines;

        for (i = def2->n_lines; i > 0; i--)
        {
            if (*cnt2 < 48)
            {
                vec = verts;
                s19b_jeep_gls_800CE8B8(&line->p1, vec);
                s19b_jeep_gls_800CE8B8(&line->p2, &verts[1]);
                DG_PutVector(vec, vec, 2);

                verts[0].pad = line->p1.h / 2;
                verts[1].pad = line->p2.h / 2;

                if (Takabe_JeepSystem.pos.vz != 0)
                {
                    s19b_jeep_gls_800CE83C(vec, (SVECTOR *)work->seg_cursor);
                }

                line++;
                HZD_QueueDynamicSegment2(work->hzd, work->seg_cursor++, *flags1 | (*flags2 << 8));
                flags1++;
                flags2++;
            }
        }
    }
}

static void s19b_jeep_gls_800CEB2C(int arg0, SVECTOR *rot)
{
    Work   *work = s19b_dword_800DE5B0;
    int     idx = work->head;
    int     base;
    SVECTOR dir;

    base = work->segs[idx].pos.vz - 0x7D0;
    base = (arg0 - base) / 4000;
    idx += base;
    idx &= 0xF;
    dir = work->segs[idx].dir;
    rot->vy = GV_VecDir2(&dir);
    rot->vx = ratan2(-dir.vy, SquareRoot0(dir.vx * dir.vx + dir.vz * dir.vz));
    rot->vz = 0;
}

/*---------------------------------------------------------------------------*/

void s19b_jeep_gls_800CEC24(int arg0, SVECTOR *out)
{
    Work          *work = s19b_dword_800DE5B0;
    int            idx = work->head;
    int            base;
    JeepScrollSeg *seg;
    JeepScrollSeg *prev;
    SVECTOR        zero;
    SVECTOR        dir;
    SVECTOR        sum;
    MATRIX         mtx;

    base = work->segs[idx].pos.vz - 0x7D0;
    base = (arg0 - base) / 4000;
    idx += base;
    seg = &work->segs[idx & 0xF];
    if (arg0 < seg->pos.vz)
    {
        prev = &work->segs[(idx + 15) & 0xF];
    }
    else
    {
        prev = seg;
        seg = &work->segs[(idx + 1) & 0xF];
    }
    zero = DG_ZeroVector;
    dir = seg->dir;
    sum.vx = dir.vx + prev->dir.vx;
    sum.vy = dir.vy + prev->dir.vy;
    sum.vz = -4000;
    s19b_jeep_800D2170(&zero, &dir, &sum, &mtx);
    s19b_jeep_800D21DC(((seg->pos.vz - arg0) << 12) / 4000, &mtx, out);
    GV_AddVec3(out, &seg->pos, out);
}

int s19b_jeep_gls_800CEDFC(int arg0, int arg1)
{
    Work          *work = s19b_dword_800DE5B0;
    int            idx = work->head;
    int            base;
    JeepScrollSeg *seg;

    base = work->segs[idx].pos.vz - 0x7D0;
    idx += (arg0 - base - arg1) / 4000;
    idx &= 0xF;
    seg = &work->segs[idx];
    return seg->event;
}

/*---------------------------------------------------------------------------*/

static void s19b_jeep_gls_800CEE7C(Work *work, int arg1, SVECTOR *pos)
{
    GCL_ARGS args;
    SVECTOR  diff;
    int      state;
    int      proc_id;

    Takabe_JeepSystem.field_38 = *pos;
    state = Takabe_JeepSystem.seg_event;

    GV_SubVec3(pos, &Takabe_JeepSystem.pos, &diff);

    if (state == 2)
    {
        Takabe_JeepSystem.field_7C = 0;

        NewJeepGate(1, &diff, 0);
        NewJeepGate(1, &diff, 1);
        NewJeepGlass(2, &diff, 0);
        NewJeepGlass(2, &diff, 1);

        proc_id = work->proc_gate1;
        if (proc_id)
        {
            args.argc = 0;
            args.argv = NULL;
            GCL_ExecProc(proc_id, &args);
        }
    }
    else if (state == 4)
    {
        Takabe_JeepSystem.field_7C = 0;

        NewJeepGate(1, &diff, 0);
        NewJeepGate(1, &diff, 1);
        NewJeepGlass(2, &diff, 0);
        NewJeepGlass(2, &diff, 1);

        proc_id = work->proc_gate2;
        if (proc_id)
        {
            args.argc = 0;
            args.argv = NULL;
            GCL_ExecProc(proc_id, &args);
        }
    }
    else if (state == 5)
    {
        NewJeep2(GV_StrCode("j_liquid"), GM_CurrentMap);
    }
}

static void s19b_jeep_gls_800CEFE4(Work *work, int disable, JeepScrollSeg *seg)
{
    SVECTOR diff;
    SVECTOR pos;

    GV_SubVec3(&Takabe_JeepSystem.field_38, &Takabe_JeepSystem.pos, &diff);

    if (disable == 0)
    {
        pos.vx = diff.vx + 1562;
        pos.vy = diff.vy + 1815;
        pos.vz = diff.vz - 500;
        NewJeepLamp(&pos, PCX_JEEP_BONBORI_ADD, 0);

        pos.vx = diff.vx - 1562;
        pos.vy = diff.vy + 1815;
        pos.vz = diff.vz - 500;
        NewJeepLamp(&pos, PCX_JEEP_BONBORI_ADD, 0);
    }
}

static void s19b_jeep_gls_800CF088(void)
{
    GV_ZeroMemory(&Takabe_JeepSystem, sizeof(Takabe_JeepSystem));
}
