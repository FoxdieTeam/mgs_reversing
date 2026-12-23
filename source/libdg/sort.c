#include "libdg.h"

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

typedef struct _SCRATCHPAD_UNK {
    u_int **buf;
    u_long *ot;
    int     len;
} SCRATCHPAD_UNK;

static inline SCRATCHPAD_UNK * get_scratch(void)
{
    return (SCRATCHPAD_UNK *)0x1f800000;
}

static inline unsigned int ** get_buf(void)
{
    return *(unsigned int ***)0x1f800000;
}

static inline int DG_GetCurrentGroupID(void)
{
    return DG_CurrentGroupID;
}

#ifdef PAL
static inline void DG_SortPrim( u_long *ot, char *prim, int z, unsigned int len )
{
    z -= len;

    if (z < 0)
    {
        z = 0;
    }

    ot += z >> 8;
    addPrim(ot, prim);
}

static inline void DG_SortPrims( char *prim, int prim_count, int prim_size, u_long *ot, unsigned int len )
{
    int z;

    while (--prim_count >= 0)
    {
        z = *((u_short *)prim);

        if (z > 0)
        {
            DG_SortPrim(ot, prim, z, len);
        }

        prim += prim_size;
    }
}
#endif

void DG_SortChanl( DG_CHANL *chanl, int idx )
{
    unsigned int *list;
    unsigned int **buf;

    u_long *ot;
    u_long *ot2;
    u_long *indexed_ot;
    u_long *ot_ptr;

    int i;

    unsigned int index;
    int index2;
    unsigned int len;

    int group_id;
#ifdef PAL
    int raise;
#endif

    int prim_size;
    int prim_count;

    void **pQueue;
    DG_PRIM *pPrim;
    char *prim;

    SCRATCHPAD_UNK *pad = get_scratch();

    pad->buf = (unsigned int **)DG_DivideBuffer;
    pad->ot = chanl->ot[idx] + 1;

    buf = get_buf();
    ot = pad->ot;

    for (i = 256; i > 0; i--)
    {
        list = *buf++;

        while (list != 0)
        {
            index = *list;
            ot_ptr = &ot[index >> 24];
            *list = (*ot_ptr) | 0x0c000000;
            *ot_ptr = (unsigned int)list;
            list = (unsigned int *)(index & 0xffffff);
        }
    }

    pQueue = (void **)&chanl->queue[chanl->prim_index];
    group_id = DG_GetCurrentGroupID();

    for (i = chanl->queue_size - chanl->prim_index; i > 0; i--)
    {
        pPrim = *pQueue++;

        if (pPrim->type & DG_PRIM_INVISIBLE)
        {
            continue;
        }

        if (pPrim->group_id && !(pPrim->group_id & group_id))
        {
            continue;
        }

#ifdef PAL
        raise = pPrim->raise;
        ((SCRATCHPAD_UNK *)0x1f800000)->len = raise;
        len = raise;

        prim_count = pPrim->prim_count;
        prim = (char *)pPrim->packs[idx];
        prim_size = (short)pPrim->psize;

        ot2 = ((SCRATCHPAD_UNK *)0x1f800000)->ot;
#else
        // TODO: clean up
        ((SCRATCHPAD_UNK *)0x1f800000)->len = pPrim->raise;

        prim_count = pPrim->prim_count;
        prim = (char *)pPrim->packs[idx];
        prim_size = (short)pPrim->psize;

        do {} while (0);
        ot2 = *(u_long **)0x1f800004;

        do {} while (0);
        len = *(unsigned int *)0x1f800008;

#endif

#ifdef PAL
        /* the inlined helpers keep the loop big enough for loop.c not to hoist idx * 4 */
        DG_SortPrims(prim, prim_count, prim_size, ot2, len);
#else
        while (--prim_count >= 0)
        {
            index2 = *((u_short *)prim);

            if (index2 > 0)
            {
                index2 -= len;

                if (index2 < 0)
                {
                    index2 = 0;
                }

                index2 >>= 8;

                indexed_ot = &ot2[index2];
                addPrim(indexed_ot, prim);
            }

            prim += prim_size;
        }
#endif
    }
}
