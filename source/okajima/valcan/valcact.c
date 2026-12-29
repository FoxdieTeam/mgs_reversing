#include "valcan.h"

#include "mts.h"    // for mts_get_tick_count

/*---------------------------------------------------------------------------*/

static char LifebarName[16];

/*---------------------------------------------------------------------------*/

static void UpdateLifebar(Work *work)
{
    int rest;
    int now;

    now = (work->life_total * 1024 / work->life) / 8 * 8;
    if (now < 0)
    {
        now = 0;
        work->target->vital = 0;
        work->life_total = 0;
    }

    rest = work->field_904;
    if (rest < now) rest = now;
    if (rest > now) work->field_904 -= 8;

    if (rest < 8 || now < 8)
    {
        rest = 8;
        now = 8;
    }

    MENU_DrawBar2(28, rest, now, 1024, &work->lifebar);
}

static void InitLifebar(Work *work)
{
    MENU_BAR_CONF *bar;

    work->field_904 = (work->life_total * 1024 / work->life) / 8 * 8;

    strcpy(LifebarName, "RAVEN");
    work->lifebar.name = LifebarName;

    bar = &work->lifebar;
    bar->color_l[0] = 16;
    bar->color_l[1] = 111;
    bar->color_l[2] = 159;
    bar->color_r[0] = 31;
    bar->color_r[1] = 223;
    bar->color_r[2] = 127;
}

static void UpdatePhysics(Work *work)
{
    CONTROL *control;

    control = &work->control;
    control->height = work->body.height;
    control->r_sphere = GV_NearExp2(control->r_sphere, 450);

    if (work->gravity < 0 && control->grounded != 0)
    {
        work->gravity = 0;
    }

    work->gravity -= 16;
    control->step.vy = work->gravity;
}

/*---------------------------------------------------------------------------*/

void Valcan_800D9B3C(Work *work)
{
    Valcan_800DD578(work);
}

void Valcan_800D9B5C(Work *work)
{
    SVECTOR unused;

    Valcan_800DD03C(work);

    switch (work->field_90C)
    {
    case 0:
        work->field_90C = 1;
        break;
    case 1:
        work->field_90C = 2;
        InitLifebar(work);
    case 2:
        UpdateLifebar(work);
        break;
    }

    UpdatePhysics(work);

    unused.vx = 0;
    unused.vy = -730;
    unused.vz = -150;

    work->weapon.objs->root = &work->body.objs->objs[4].world;
    GM_ActObject2(&work->weapon);

    if (GM_Item == IT_ThermG)
    {
        DG_AmbientObjs(work->weapon.objs);
    }
    else
    {
        DG_UnAmbientObjs(work->weapon.objs);
    }

    DG_GetLightMatrix2(&work->control.mov, work->light);

    switch (work->field_91C)
    {
    case 1:
        work->field_6B4 = 0;
        work->field_91C = 2;
        work->field_918 = 0;
        GM_SeSetMode(&work->sound_pos, 180, GM_SEMODE_BOMB);
        /* fallthrough */
    case 2:
        work->field_918++;
        work->field_6B4 += 20;

        if (work->field_918 >= 16)
        {
            work->field_91C = 3;
            work->field_918 = 0;
        }
        break;
    case 3:
        if ((mts_get_tick_count() - work->field_6BC) >= 4)
        {
            work->field_6BC = mts_get_tick_count();
            GM_SeSetMode(&work->sound_pos, 179, GM_SEMODE_BOMB);
        }
        break;
    default:
        work->field_6B4 -= 6;

        if (work->field_6B4 < 0)
        {
            work->field_6B4 = 0;
        }
        else if ((mts_get_tick_count() - work->field_6BC) > (work->field_918 + 4))
        {
            work->field_918 += 6;
            work->field_6BC = mts_get_tick_count();
        }
        break;
    }

    work->weapon.rots[1].vy += work->field_6B4;
}
