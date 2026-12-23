#include "equip.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"

#include "thing/sight.h"

extern int dword_8009F604;

/*---------------------------------------------------------------------------*/

#define BODY_FLAG       ( DG_FLAG_TEXT | DG_FLAG_TRANS | DG_FLAG_GBOUND | DG_FLAG_SHADE | DG_FLAG_ONEPIECE )

#define CB_BOX_SIGHT    0xe2a9  // GV_StrCode("cb_box")

#define CB_BOX_MODEL    GV_StrCode("cb_box")
#define CB_BOX_MSG      GV_StrCode("段ボール")

typedef struct _Work
{
    GV_ACT         actor;
    OBJECT_NO_ROTS object;
    CONTROL       *control;
    OBJECT        *parent;
    int            invisible;
    const char   **names;
    int            unused;
} Work;

/*---------------------------------------------------------------------------*/

#ifndef PAL
STATIC int box_1p_view_flag = FALSE;
#endif

STATIC const char *box_texture_names[8] = {
    "cb_box11", "cb_box12",
    "cb_box41", "cb_box42", // cb_box3 (Canyon) was cut
    "cb_box21", "cb_box22",
    "cb_box41", "cb_box42"
};

static int CheckMessage(Work *work)
{
    CONTROL *control = work->control;
    GV_MSG  *msg;
    int      n_msgs;
    u_short  code;

    control->n_msg = GV_ReceiveMessage(control->name, &control->msg);
    msg = control->msg;

    for (n_msgs = control->n_msg; n_msgs > 0; n_msgs--)
    {
        if (CB_BOX_MSG == msg->message[0])
        {
            code = msg->message[1];

            if (code == 1)
            {
                work->invisible = TRUE;
                return 1;
            }
        }

        msg++;
    }

    return 0;
}

static void Act(Work *work)
{
    GM_CurrentMap =  work->control->map->index;

    DG_GroupObjsEx(work->object.objs);

    CheckMessage(work);
    if ( work->invisible )
    {
        DG_InvisibleObjs(work->object.objs);
    }
    else if ( GM_Camera.first_person && (work->parent->objs->flag & DG_FLAG_INVISIBLE) )
    {
        DG_InvisibleObjs(work->object.objs);

        if ( dword_8009F604 != CB_BOX_SIGHT )
        {
#ifdef PAL
            NewSight(CB_BOX_SIGHT, CB_BOX_SIGHT, &GM_Camera.first_person, IT_Scope, NULL);
#else
            box_1p_view_flag = TRUE;
            NewSight(CB_BOX_SIGHT, CB_BOX_SIGHT, (short*)&box_1p_view_flag, IT_Scope, NULL);
#endif
        }
    }
    else
    {
#ifndef PAL
        box_1p_view_flag = FALSE;
#endif
        DG_VisibleObjs(work->object.objs);
    }
}

static void Die(Work *work)
{
    const char **name;
    int          i;

    GM_FreeObject((OBJECT *)&work->object);

    name = work->names;
    for (i = 0; i < 2; i++)
    {
        EQ_ChangeTexture(name[i], box_texture_names[i]);
    }

#ifndef PAL
    box_1p_view_flag = FALSE;
#endif
}

static int GetResources(Work *work, OBJECT *parent)
{
    OBJECT_NO_ROTS *object = &work->object;
    const char    **name;
    int             i;

    GM_InitObjectNoRots(object, CB_BOX_MODEL, BODY_FLAG, 0);

    if (!work->object.objs)
    {
        return -1;
    }

    work->object.objs->objs[0].raise = 250;
    GM_ConfigObjectRoot((OBJECT *)object, parent, 0);

    name = &box_texture_names[(GM_Item - IT_Box1) * 2];
    work->names = name;

    for (i = 0; i < 2; i++)
    {
        EQ_ChangeTexture(box_texture_names[i], name[i]);
    }

    return 0;
}

/*---------------------------------------------------------------------------*/

void *NewBox(CONTROL *control, OBJECT *parent, int num_parent)
{
    Work *work = GV_NewActor(GV_ACTOR_AFTER, sizeof(Work));
    if (work)
    {
        GV_SetNamedActor(&work->actor, Act, Die, "box.c");

        if (GetResources(work, parent) < 0)
        {
            GV_DestroyActor(&work->actor);
            return NULL;
        }

        work->control = control;
        work->parent = parent;
    }

    return (void *)work;
}
