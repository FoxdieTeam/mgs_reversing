#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include "game.h"
#include "libfs.h"
#include "mts.h"

typedef struct
{
    const char *name;
    int         offset;
    int         size;
} BrfResource;

typedef struct
{
    short type; /* 0: vram files only, 1: vram and main memory files */
    short file;
} BrfLoad;

typedef struct
{
    u_char arg1;
    u_char arg2;
    u_char arg3;
    u_char arg5;
    short  arg6;
    short  arg7;
} BrfCountParam;

/* run-length compressed TIM image (brf_800C56C0, brf_800C5A68) */
typedef struct
{
    unsigned char  field_0;
    unsigned char  field_1;
    unsigned short field_2;
    unsigned short field_4;
    unsigned short field_6;
    unsigned short field_8;
    unsigned short field_A;
    unsigned short field_C;
    unsigned short field_E;
    unsigned short field_10;
    unsigned short field_12;
    unsigned short field_14[1];
} BrfTim;

typedef struct _Work
{
    GV_ACT     actor;           /* 0x000 */
    DG_PRIM   *prim;            /* 0x020: polys */
    DG_PRIM   *prim2;           /* 0x024: polys2 */
    GV_PAD    *pad;             /* 0x028 */
    char       flags[44];       /* 0x02C: per-poly visibility of polys */
    char       flags2[9];       /* 0x058: per-poly visibility of polys2 */
    char       pad_61[0x3];     /* 0x061 */
    int        field_64;        /* 0x064 */
    int        field_68;        /* 0x068 */
    int        field_6C;        /* 0x06C */
    int        state;           /* 0x070 */
    int        prev_state;      /* 0x074 */
    int        field_78;        /* 0x078 */
    int        field_7C;        /* 0x07C */
    int        viewed[16];      /* 0x080: 1 once the briefing item has been played */
    char       pad_C0[0xC];     /* 0x0C0 */
    int        index;           /* 0x0CC: selected briefing index */
    int        time;            /* 0x0D0: frames since the last state change */
    int        field_D4;        /* 0x0D4 */
    void      *graph;           /* 0x0D8: NewBriefingGraph() actor */
    void      *count;           /* 0x0DC: NewBriefingCount() actor */
    int        map;             /* 0x0E0 */
    char      *buf;             /* 0x0E4: loaded file (PACK_ADDR0) */
    char       name[0x40];      /* 0x0E8: name of the texture being set up */
    DG_TEX     textures[64];    /* 0x128 */
    int        tex_ids[64];     /* 0x428 */
    int        n_textures;      /* 0x528 */
    DG_IMAGE  *images[64];      /* 0x52C */
    int        image_ids[64];   /* 0x62C */
    int        n_images;        /* 0x72C */
    int        vox[19];         /* 0x730: voice stream per briefing index */
    int        field_77C;       /* 0x77C: brf_800C33E4[index] */
    POLY_FT4   polys[44];       /* 0x780 */
    POLY_FT4   polys2[9];       /* 0xE60 */
    int        field_FC8;       /* 0xFC8 */
    int        field_FCC;       /* 0xFCC */
    int        field_FD0;       /* 0xFD0 */
    int        field_FD4;       /* 0xFD4 */
    int        field_FD8;       /* 0xFD8: state before the transition */
    int        field_FDC;       /* 0xFDC */
    int        field_FE0;       /* 0xFE0 */
    int        field_FE4;       /* 0xFE4 */
} Work;

void *NewBriefingGraph(int map, int n_textures, int *tex_ids, DG_TEX *textures, int index, int arg5, int n_images,
                       int *image_ids, DG_IMAGE **images);
void *NewBriefingCount(int map, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7);

/* TIM image buffer of brf_800C56C0, wraps around below MEM_BOTTOM */
#define BRF_TIM_BUFFER ((char *)MEM_BOTTOM - 0x13000)

char *brf_800C3218 = BRF_TIM_BUFFER;

/* "sNNv.dbl": textures loaded into VRAM (brf_800C5350) */
BrfResource brf_vram_files[19] = {
    {"s00v.dbl", 0x4B, 0x33215},
    {"s01v.dbl", 0xB2, 0x165E5},
    {"s02v.dbl", 0xDF, 0x1F785},
    {"s03v.dbl", 0x11E, 0x217FD},
    {"s04v.dbl", 0x161, 0x1D801},
    {"s05v.dbl", 0x19D, 0x2D185},
    {"s06v.dbl", 0x1F8, 0x2D505},
    {"s07v.dbl", 0x253, 0x16725},
    {"s08v.dbl", 0x294, 0x3BF55},
    {"s09v.dbl", 0x30C, 0x2B4A5},
    {"s10v.dbl", 0x37F, 0x424A9},
    {"s11v.dbl", 0x418, 0x3BF55},
    {"s12v.dbl", 0x490, 0x455C9},
    {"s13v.dbl", 0x529, 0x334F5},
    {"s14v.dbl", 0x590, 0x3CAFD},
    {"s15v.dbl", 0x65E, 0x3BB61},
    {"s16v.dbl", 0x743, 0x2D715},
    {"s17v.dbl", 0x7C0, 0x398D5},
    {"s18v.dbl", 0x834, 0x14C5},
};

/* "sNNc.dbl": textures kept in main memory (brf_800C53E4) */
BrfResource brf_main_files[19] = {
    {"s00c.dbl", 0x0, 0x254D9},
    {"tmp.dbl", 0x0, 0x0},
    {"tmp.dbl", 0x0, 0x0},
    {"tmp.dbl", 0x0, 0x0},
    {"tmp.dbl", 0x0, 0x0},
    {"tmp.dbl", 0x0, 0x0},
    {"tmp.dbl", 0x0, 0x0},
    {"tmp.dbl", 0x0, 0x0},
    {"s08c.dbl", 0x280, 0x9811},
    {"tmp.dbl", 0x0, 0x0},
    {"s10c.dbl", 0x363, 0xDFC9},
    {"s11c.dbl", 0x404, 0x9811},
    {"tmp.dbl", 0x0, 0x0},
    {"s13c.dbl", 0x51B, 0x6CB5},
    {"tmp.dbl", 0x0, 0x0},
    {"s15c.dbl", 0x60A, 0x29D59},
    {"s16c.dbl", 0x6D6, 0x3632D},
    {"s17c.dbl", 0x79E, 0x10AB1},
    {"tmp.dbl", 0x0, 0x0},
};

/* per briefing index, passed to NewBriefingGraph/NewBriefingCount */
int brf_800C33E4[19] = {
    0xA16, 0x2C7, 0x933, 0x59C, 0x505, 0x9F1, 0x913, 0x4E1, 0x819, 0xBF3, 0x975, 0x3C0, 0xB60, 0x93E, 0x7D5, 0xC6E, 0x12FF, 0xD5A, 0x267,
};

/* files to load for the menu states 9.. (brf_800C600C) */
BrfLoad brf_load_table[16] = {
    {1, 0x0},
    {0, 0x1},
    {0, 0x2},
    {0, 0x3},
    {0, 0x4},
    {0, 0x5},
    {0, 0x6},
    {0, 0x7},
    {1, 0x8},
    {0, 0x9},
    {1, 0xA},
    {1, 0xB},
    {0, 0xC},
    {1, 0xD},
    {0, 0xE},
    {1, 0xF},
};

/* NewBriefingCount() parameters per briefing index */
BrfCountParam brf_count_params[19] = {
    {0x0, 0x2, 0x31, 0x1, 0, 0},
    {0x0, 0x9, 0x11, 0x1, 0, 0},
    {0x0, 0x9, 0x29, 0x1, 1, 0},
    {0x0, 0xB, 0x1, 0x1, 1, 0},
    {0x0, 0x14, 0x16, 0x1, 0, 0},
    {0x0, 0x15, 0x5, 0x1, 0, 0},
    {0x0, 0x16, 0x20, 0x1, 0, 0},
    {0x0, 0x4, 0x12, 0x1, 0, 0},
    {0x0, 0x4, 0x3B, 0x1, 1, 1},
    {0x0, 0x6, 0x9, 0x1, 0, 0},
    {0x0, 0x7, 0x36, 0x1, 0, 0},
    {0x0, 0xB, 0x31, 0x1, 1, 1},
    {0x0, 0xC, 0x15, 0x1, 0, 0},
    {0x0, 0xE, 0x1, 0x1, 0, 0},
    {0x0, 0xF, 0x16, 0x1, 0, 0},
    {0x0, 0x10, 0x22, 0x1, 0, 0},
    {0x0, 0x0, 0x0, 0x1, 0, 0},
    {0x0, 0x12, 0x18, 0x1, 0, 0},
    {0x0, 0x17, 0x27, 0x0, 0, 0},
};

void brf_800C5230(Work *work)
{
    BrfCountParam stage;
    int           idx;
    int           f0, f1, f2, f3, f4, f6;

    idx = work->index;
    stage = brf_count_params[idx];
    f0 = stage.arg1;
    f1 = stage.arg2;
    f2 = stage.arg3;
    f3 = stage.arg5;
    f4 = stage.arg6;
    f6 = stage.arg7;
    work->field_77C = brf_800C33E4[idx];
    work->graph = NewBriefingGraph(work->map, work->n_textures, work->tex_ids, work->textures, idx, work->field_77C,
                                   work->n_images, work->image_ids, work->images);
    work->count = NewBriefingCount(work->map, f0, f1, f2, work->field_77C - 100, f3, f4, f6);
}

void brf_800C5350(Work *work, int idx)
{
    BrfResource *table = brf_vram_files;
    BrfResource *e = &table[idx];

    printf("Briefing Texture Load_Start %s\n", e->name);
    work->buf = PACK_ADDR0;
    FS_LoadFileRequest(FS_FILE_BRF, e->offset, e->size, PACK_ADDR0);
    while (FS_LoadFileSync() > 0)
    {
        mts_wait_vbl(1);
    }
}

void brf_800C53E4(Work *work, int idx)
{
    BrfResource *table = brf_main_files;
    BrfResource *e = &table[idx];

    printf("Briefing Texture Load_Start %s\n", e->name);
    work->buf = PACK_ADDR0;
    FS_LoadFileRequest(FS_FILE_BRF, e->offset, e->size, PACK_ADDR0);
    while (FS_LoadFileSync() > 0)
    {
        mts_wait_vbl(1);
    }
}
void brf_800C5478(Work *work, int id, int tp, int abr, RECT *img, RECT *pal, int col)
{
    DG_TEX *tex;
    int     n;
    int     x, y, w, h;
    int     cx, cy;
    int     tpage;

    work->tex_ids[work->n_textures] = id;
    n = work->n_textures;
    work->n_textures = n + 1;
    tex = &work->textures[n];

    tex->id = id;
    tex->col = col;

    x = img->x;
    y = img->y;

    cx = pal->x;
    cy = pal->y;

    w = x;
    tpage = ((x / 64) + ((y / 256) << 4)) | ((tp << 7) | (abr << 5));

    tex->tpage = tpage;
    tex->clut = cy << 6 | cx >> 4;

    x %= 64;

    w = img->w;
    h = img->h;

    if (tp == 0)
    {
        x *= 4;
        w *= 4;
    }
    else
    {
        x *= 2;
        w *= 2;
    }

    tex->off_x = x;
    tex->off_y = y % 256;
    tex->w = w - 1;
    tex->h = h - 1;
}

void brf_800C5584(Work *work, int id, int tp, int abr, RECT *img, RECT *pal, int col, DG_IMAGE *image)
{
    DG_TEX *tex;
    int     n;
    int     x, y, w, h;
    int     cx, cy;
    int     tpage;

    work->image_ids[work->n_images] = id;
    work->images[work->n_images] = image;
    work->n_images++;
    work->tex_ids[work->n_textures] = id;
    n = work->n_textures;
    work->n_textures = n + 1;
    tex = &work->textures[n];

    tex->id = id;
    tex->col = col;

    x = img->x;
    y = img->y;

    cx = pal->x;
    cy = pal->y;

    w = x;
    tpage = ((x / 64) + ((y / 256) << 4)) | ((tp << 7) | (abr << 5));

    tex->tpage = tpage;
    tex->clut = cy << 6 | cx >> 4;

    x %= 64;

    w = img->w;
    h = img->h;

    if (tp == 0)
    {
        x *= 4;
        w *= 4;
    }
    else
    {
        x *= 2;
        w *= 2;
    }

    tex->off_x = x;
    tex->off_y = y % 256;
    tex->w = w - 1;
    tex->h = h - 1;
}
int brf_800C56C0(Work *work, BrfTim *tim, int id)
{
    int width;
    unsigned int height;
    unsigned int flags;
    int size;
    unsigned char *buffer;
    RECT *palette;
    RECT *image;
    unsigned short *src;
    unsigned short *dst;
    unsigned char *pixels;
    unsigned short run_bits;
    unsigned short color_bits;
    unsigned short count;
    unsigned short run_words;
    unsigned int quotient;
    unsigned int runs_per_word;
    unsigned int colors_per_word;
    unsigned int *runs;
    unsigned int *colors;
    unsigned int run_word;
    unsigned int color_word;
    unsigned int run_mask;
    unsigned int color_mask;
    unsigned int length;
    unsigned int color;
    int run_index;
    int color_index;
    int half;
    unsigned char packed;
    int i;
    unsigned int j;

    flags = tim->field_8;
    width = tim->field_4;
    height = tim->field_6;
    if (!(flags & 1))
    {
        width /= 2;
    }
    size = (width * height) + 0x210;
    size = ((size / 4) + 1) * 4;
    if (brf_800C3218 + size >= (char *)MEM_BOTTOM)
    {
        brf_800C3218 = BRF_TIM_BUFFER;
    }
    buffer = (unsigned char *)brf_800C3218;
    brf_800C3218 += size;
    src = tim->field_14;
    palette = (RECT *) buffer;
    palette->x = tim->field_E;
    palette->y = tim->field_10;
    palette->w = tim->field_2;
    palette->h = 1;
    image = (RECT *) (buffer + 0x208);
    image->x = tim->field_A;
    image->y = tim->field_C;
    image->w = width / 2;
    image->h = height;
    dst = (unsigned short *) (palette + 1);
    for (i = 0; i < palette->w; i++)
    {
        *(dst++) = *(src++);
    }

    if (tim->field_2 & 1)
    {
        src++;
    }
    run_bits = tim->field_1 & 15;
    color_bits = tim->field_1 >> 4;
    runs_per_word = 32 / ((unsigned char) run_bits);
    count = tim->field_12;
    quotient = count / runs_per_word;
    if ((count % runs_per_word) == 0)
    {
        run_words = quotient;
    }
    else
    {
        run_words = quotient + 1;
    }
    colors_per_word = 32 / color_bits;
    runs = (unsigned int *) src;
    colors = runs + ((unsigned short) run_words);
    run_index = runs_per_word;
    color_index = colors_per_word;
    pixels = (unsigned char *) (image + 1);
    half = 0;
    packed = 0;
    run_word = 0;
    color_word = 0;
    for (i = 0; i < count; i++)
    {
        run_mask = 0xFFFFFFFFU >> (32 - run_bits);
        color_mask = 0xFFFFFFFFU >> (32 - color_bits);
        if (run_index == runs_per_word)
        {
            run_word = *(runs++);
            run_index = 0;
        }
        length = (run_word >> (run_bits * run_index)) & run_mask;
        run_index++;
        if (color_index == colors_per_word)
        {
            color_word = *(colors++);
            color_index = 0;
        }
        color = (color_word >> (color_bits * color_index)) & color_mask;
        color_index++;
        if (tim->field_0)
        {
            for (j = 0; j < (length + 1); j++)
            {
                *(pixels++) = color;
            }
        }
        else
        {
            for (j = 0; j < (length + 1); j++)
            {
                if (half == 0)
                {
                    packed = color;
                    half = 1;
                }
                else
                {
                    packed += color << 4;
                    *(pixels++) = packed;
                    half = 0;
                }
            }
        }
    }

    LoadImage(palette, (unsigned long *) (palette + 1));
    LoadImage(image, (unsigned long *) (image + 1));
    if (id)
    {
        brf_800C5478(work, (unsigned short) id, flags & 1, (flags & 0x30) >> 4, image, palette, palette->w);
    }
    return 1;
}
int brf_800C5A68(Work *work, BrfTim *tim, int id)
{
    unsigned int width;
    unsigned int height;
    unsigned int flags;
    unsigned int size;
    unsigned char *buffer;
    RECT *palette;
    RECT *image;
    unsigned short *src;
    unsigned short *dst;
    unsigned char *pixels;
    unsigned short run_bits;
    unsigned short color_bits;
    unsigned short count;
    unsigned short run_words;
    unsigned int quotient;
    unsigned int runs_per_word;
    unsigned int colors_per_word;
    unsigned int *runs;
    unsigned int *colors;
    unsigned int color_word;
    unsigned int run_mask;
    unsigned int color_mask;
    unsigned int length;
    unsigned int color;
    int run_index;
    int color_index;
    int half;
    unsigned char packed;
    int i;
    unsigned int j;

    flags = tim->field_8;
    width = tim->field_4;
    height = tim->field_6;
    if (!(flags & 1))
    {
        width /= 2;
    }
    size = (width * height) + 0x210;
    buffer = GV_Malloc(size);
    if (!buffer)
    {
        printf("Cannot Alloc Expansion Memory! size = %d\n", size);
        return 0;
    }
    src = tim->field_14;
    palette = (RECT *) buffer;
    palette->x = tim->field_E;
    palette->y = tim->field_10;
    palette->w = tim->field_2;
    palette->h = 1;
    image = (RECT *) (buffer + 0x208);
    image->x = tim->field_A;
    image->y = tim->field_C;
    image->w = width / 2;
    image->h = height;
    dst = (unsigned short *) (palette + 1);
    for (i = 0; i < palette->w; i++)
    {
        *(dst++) = *(src++);
    }

    if (tim->field_2 & 1)
    {
        src++;
    }
    run_bits = tim->field_1 & 15;
    color_bits = tim->field_1 >> 4;
    runs_per_word = 32 / ((unsigned char) run_bits);
    count = tim->field_12;
    quotient = count / runs_per_word;
    if (count % runs_per_word)
    {
        run_words = quotient + 1;
    }
    else
    {
        run_words = quotient;
    }
    colors_per_word = 32 / color_bits;
    runs = (unsigned int *) src;
    colors = runs + ((unsigned short) run_words);
    run_index = runs_per_word;
    color_index = colors_per_word;
    pixels = (unsigned char *) (image + 1);
    half = 0;
    packed = 0;
    size = 0;
    color_word = 0;
    for (i = 0; i < count; i++)
    {
        run_mask = 0xFFFFFFFFU >> (32 - run_bits);
        color_mask = 0xFFFFFFFFU >> (32 - color_bits);
        if (run_index == runs_per_word)
        {
            size = *(runs++);
            run_index = 0;
        }
        length = (size >> (run_bits * run_index)) & run_mask;
        run_index++;
        if (color_index == colors_per_word)
        {
            color_word = *(colors++);
            color_index = 0;
        }
        color = (color_word >> (color_bits * color_index)) & color_mask;
        color_index++;
        if (tim->field_0)
        {
            for (j = 0; j < (length + 1); j++)
            {
                *(pixels++) = color;
            }
        }
        else
        {
            for (j = 0; j < (length + 1); j++)
            {
                if (half == 0)
                {
                    packed = color;
                    half = 1;
                }
                else
                {
                    packed += color << 4;
                    *(pixels++) = packed;
                    half = 0;
                }
            }
        }
    }

    if (id)
    {
        brf_800C5584(work, (unsigned short) id, flags & 1, (flags & 0x30) >> 4, image, palette, palette->w, (DG_IMAGE *)buffer);
    }
    return 1;
}

void brf_800C5DE4(Work *work)
{
    char *p = work->buf;
    int count = *(int *)p;
    char *dst;
    char c;
    int n;

    p += 4;
    do
    {
        c = *p++;
        work->name[0] = c;
        dst = &work->name[1];
        if (c != 0)
        {
            do
            {
                c = *p++;
                *dst++ = c;
            } while (c != 0);
        }
        p += (4 - ((int)p & 3)) & 3;
        n = *(int *)p;
        p += 4;
        brf_800C56C0(work, (BrfTim *)p, GV_CacheID3(work->name));
        count--;
        n++;
        p += n;
    } while (count > 0);
    printf("Briefing Texture VRAM Set_Finish!\n");
}

void brf_800C5EAC(Work *work)
{
    char *p = work->buf;
    int count = *(int *)p;
    char *dst;
    char c;
    int n;

    p += 4;
    do
    {
        c = *p++;
        work->name[0] = c;
        dst = &work->name[1];
        if (c != 0)
        {
            do
            {
                c = *p++;
                *dst++ = c;
            } while (c != 0);
        }
        p += (4 - ((int)p & 3)) & 3;
        n = *(int *)p;
        p += 4;
        brf_800C5A68(work, (BrfTim *)p, GV_CacheID3(work->name));
        count--;
        n++;
        p += n;
    } while (count > 0);
    printf("Briefing Texture MainMemory Load_Finish!\n");
}
void brf_800C5F74(Work *work)
{
    int i;

    work->n_textures = 0;
    for (i = 0x3F; i >= 0; i--)
    {
        work->tex_ids[i] = 0;
    }

    work->n_images = 0;
    for (i = 0x3F; i >= 0; i--)
    {
        work->image_ids[i] = 0;
    }
}
void brf_800C5350(Work *work, int idx);
void brf_800C5DE4(Work *work);

void brf_800C5FB4(Work *work, int arg)
{
    brf_800C5350(work, arg);
    brf_800C5DE4(work);
}

void brf_800C53E4(Work *work, int idx);
void brf_800C5EAC(Work *work);

void brf_800C5FE0(Work *work, int arg)
{
    brf_800C53E4(work, arg);
    brf_800C5EAC(work);
}

void brf_800C600C(Work *work)
{
    int idx = work->state - 9;
    BrfLoad e = brf_load_table[idx];
    int arg = e.file;

    if (e.type == 0)
    {
        brf_800C5FB4(work, arg);
    }
    else if (e.type == 1)
    {
        brf_800C5FB4(work, arg);
        brf_800C5FE0(work, arg);
    }
}
void brf_800C609C(Work *work, int sel, int arg)
{
    if (sel == 0)
    {
        brf_800C5FB4(work, arg);
    }
    else if (sel == 1)
    {
        brf_800C5FB4(work, arg);
        brf_800C5FE0(work, arg);
    }
}
void brf_800C60FC(Work *work)
{
    int i;
    int found;

    GV_PauseLevel |= GV_PAUSE_STOP;
    DG_StopMainChanlSystem();
    GV_ResetPacketMemory();
    brf_800C5F74(work);

    switch (work->state)
    {
    case 0:
    case 4:
        brf_800C609C(work, 1, 0x10);
        break;
    case 8:
        if (work->field_D4 == 0)
        {
            brf_800C609C(work, 1, 0x11);
        }
        else
        {
            found = 0;
            for (i = 0; i < 16; i++)
            {
                if (work->viewed[i] == 0)
                {
                    found = 1;
                }
            }
            if (!found)
            {
                brf_800C609C(work, 0, 0x12);
            }
        }
        break;
    default:
        brf_800C600C(work);
        break;
    }

    GV_ResetPacketMemory();
    GV_PauseLevel &= ~GV_PAUSE_STOP;
    DG_RestartMainChanlSystem();
}

void brf_800C6228(Work *work, int a1, int a2)
{
    GM_SeSet2(0, 0x3F, 0xB7);
    brf_800C60FC(work);
    GM_VoxStream(work->vox[a1], 0x40000000);
    work->prev_state = work->state;
    work->state = a2;
    work->time = 0;
    work->index = a1;
    GM_SetSound(SNG_FOUTS_S, 0);
}
void brf_800C62B0(Work *work, int x, int y, int w, int h, int color, int mode)
{
    POLY_FT4 *polys;
    int       i;

    polys = work->polys2;
    for (i = 0; i < 9; i++)
    {
        work->flags2[i] = 2;
        setRGB0(&polys[i], color, color, color);
    }

    if (mode == 0)
    {
        setXY4(&polys[0], x - 8, y - 8, x, y - 8, x - 8, y, x, y);
        setXY4(&polys[1], x + w, y - 8, x + w + 8, y - 8, x + w, y, x + w + 8, y);
        setXY4(&polys[2], x - 8, y + h, x, y + h, x - 8, y + h + 8, x, y + h + 8);
        setXY4(&polys[3], x + w, y + h, x + w + 8, y + h, x + w, y + h + 8, x + w + 8, y + h + 8);
        setXY4(&polys[4], x, y - 8, x + w, y - 8, x, y, x + w, y);
        setXY4(&polys[5], x, y + h, x + w, y + h, x, y + h + 8, x + w, y + h + 8);
        setXY4(&polys[6], x - 8, y, x, y, x - 8, y + h, x, y + h);
        setXY4(&polys[7], x + w, y, x + w + 8, y, x + w, y + h, x + w + 8, y + h);
        setXY4(&polys[8], x, y, x + w, y, x, y + h, x + w, y + h);
        return;
    }

    if (mode == 1)
    {
        setXY4(&polys[0], x - 6, y - 6, x + 2, y - 6, x - 6, y + 2, x + 2, y + 2);
        setXY4(&polys[1], x + w - 2, y - 6, x + w + 6, y - 6, x + w - 2, y + 2, x + w + 6, y + 2);
        setXY4(&polys[2], x - 6, y + h - 2, x + 2, y + h - 2, x - 6, y + h + 6, x + 2, y + h + 6);
        setXY4(&polys[3], x + w - 2, y + h - 2, x + w + 6, y + h - 2, x + w - 2, y + h + 6, x + w + 6, y + h + 6);
        setXY4(&polys[4], x + 2, y - 6, x + w - 2, y - 6, x + 2, y + 2, x + w - 2, y + 2);
        setXY4(&polys[5], x + 2, y + h - 2, x + w - 2, y + h - 2, x + 2, y + h + 6, x + w - 2, y + h + 6);
        setXY4(&polys[6], x - 6, y + 2, x + 2, y + 2, x - 6, y + h - 2, x + 2, y + h - 2);
        setXY4(&polys[7], x + w - 2, y + 2, x + w + 6, y + 2, x + w - 2, y + h - 2, x + w + 6, y + h - 2);
        setXY4(&polys[8], x + 2, y + 2, x + w - 2, y + 2, x + 2, y + h - 2, x + w - 2, y + h - 2);
    }
    else if (mode == 2)
    {
        setXY4(&polys[0], x - 4, y - 4, x + 4, y - 4, x - 4, y + 4, x + 4, y + 4);
        setXY4(&polys[1], x + w - 4, y - 4, x + w + 4, y - 4, x + w - 4, y + 4, x + w + 4, y + 4);
        setXY4(&polys[2], x - 4, y + h - 4, x + 4, y + h - 4, x - 4, y + h + 4, x + 4, y + h + 4);
        setXY4(&polys[3], x + w - 4, y + h - 4, x + w + 4, y + h - 4, x + w - 4, y + h + 4, x + w + 4, y + h + 4);
        setXY4(&polys[4], x + 4, y - 4, x + w - 4, y - 4, x + 4, y + 4, x + w - 4, y + 4);
        setXY4(&polys[5], x + 4, y + h - 4, x + w - 4, y + h - 4, x + 4, y + h + 4, x + w - 4, y + h + 4);
        setXY4(&polys[6], x - 4, y + 4, x + 4, y + 4, x - 4, y + h - 4, x + 4, y + h - 4);
        setXY4(&polys[7], x + w - 4, y + 4, x + w + 4, y + 4, x + w - 4, y + h - 4, x + w + 4, y + h - 4);
        setXY4(&polys[8], x + 4, y + 4, x + w - 4, y + 4, x + 4, y + h - 4, x + w - 4, y + h - 4);
    }
}
void brf_800C65C8(Work *work)
{
    int i = 8;
    char *p = (char *)work + i; /* &work->flags2[i] - 0x58, the indexed loop doesn't match */

    for (; i >= 0; i--, p--)
    {
        p[0x58] = 0;
    }
}
void brf_800C65E8(Work *work)
{
    int i = 0x2B;
    char *p = (char *)work + i; /* &work->flags[i] - 0x2C, the indexed loop doesn't match */

    for (; i >= 0; i--, p--)
    {
        p[0x2C] = 0;
    }
    brf_800C65C8(work);
}
void brf_800C6620(Work *work)
{
    work->field_FD4 = 0;
    work->field_FD8 = 0;
    work->field_FDC = 0;
    work->field_FE0 = 0;
}
void brf_800C6634(Work *work)
{
    POLY_FT4 *poly = work->polys;
    int i;

    for (i = 0; i < 16; i++)
    {
        if (work->viewed[i] == 1)
        {
            poly[i + 9].r0 = 0x46;
            poly[i + 9].g0 = 0x50;
            poly[i + 9].b0 = 0x4B;
        }
    }

    if (work->viewed[1] == 1)
    {
        poly[27].r0 = 0x46; poly[27].g0 = 0x50; poly[27].b0 = 0x4B;
        poly[28].r0 = 0x46; poly[28].g0 = 0x50; poly[28].b0 = 0x4B;
    }
    if (work->viewed[3] == 1)
    {
        poly[29].r0 = 0x46; poly[29].g0 = 0x50; poly[29].b0 = 0x4B;
        poly[30].r0 = 0x46; poly[30].g0 = 0x50; poly[30].b0 = 0x4B;
    }
    if (work->viewed[5] == 1)
    {
        poly[31].r0 = 0x46; poly[31].g0 = 0x50; poly[31].b0 = 0x4B;
        poly[32].r0 = 0x46; poly[32].g0 = 0x50; poly[32].b0 = 0x4B;
    }
    if (work->viewed[10] == 1)
    {
        poly[33].r0 = 0x46; poly[33].g0 = 0x50; poly[33].b0 = 0x4B;
        poly[34].r0 = 0x46; poly[34].g0 = 0x50; poly[34].b0 = 0x4B;
    }
    if (work->viewed[13] == 1)
    {
        poly[35].r0 = 0x46; poly[35].g0 = 0x50; poly[35].b0 = 0x4B;
        poly[36].r0 = 0x46; poly[36].g0 = 0x50; poly[36].b0 = 0x4B;
    }
    if (work->viewed[15] == 1)
    {
        poly[37].r0 = 0x46; poly[37].g0 = 0x50; poly[37].b0 = 0x4B;
        poly[38].r0 = 0x46; poly[38].g0 = 0x50; poly[38].b0 = 0x4B;
    }
    if (work->viewed[0] == 1 && work->viewed[1] == 1)
    {
        poly[5].r0 = 0x46;
        poly[5].g0 = 0x50;
        poly[5].b0 = 0x4B;
    }
    if (work->viewed[2] == 1 && work->viewed[3] == 1 && work->viewed[4] == 1 &&
        work->viewed[5] == 1 && work->viewed[6] == 1)
    {
        poly[6].r0 = 0x46;
        poly[6].g0 = 0x50;
        poly[6].b0 = 0x4B;
    }
    if (work->viewed[7] == 1 && work->viewed[8] == 1 && work->viewed[9] == 1 &&
        work->viewed[10] == 1 && work->viewed[11] == 1 && work->viewed[12] == 1 &&
        work->viewed[13] == 1 && work->viewed[14] == 1 && work->viewed[15] == 1)
    {
        poly[7].r0 = 0x46;
        poly[7].g0 = 0x50;
        poly[7].b0 = 0x4B;
    }
}
void brf_800C68EC(Work *work, int a1, int a2, int a3)
{
    work->field_FD8 = work->state;
    work->field_FD4 = a1;
    work->field_FDC = a2;
    work->state = a2;
    work->time = 0;
    work->field_FE0 = a3;
    GM_SeSet2(0, 0x3F, 0x1F);
}
void brf_800C6930(Work *work, int idx1, int idx2, int base_y)
{
    POLY_FT4 *p = work->polys;
    int x0, x3;

    x0 = p[idx1].x0;
    x3 = p[idx1].x3;
    p[idx1].y0 = base_y + 0xA;
    p[idx1].y1 = base_y + 0xA;
    p[idx1].y2 = base_y + 0xB;
    p[idx1].y3 = base_y + 0xB;
    p[idx1].x0 = x0;
    p[idx1].x1 = x3;
    p[idx1].x2 = x0;
    p[idx1].x3 = x3;

    x0 = p[idx2].x0;
    x3 = p[idx2].x3;
    p[idx2].y0 = base_y - 4;
    p[idx2].y1 = base_y - 4;
    p[idx2].y2 = base_y + 0xA;
    p[idx2].y3 = base_y + 0xA;
    p[idx2].x0 = x0;
    p[idx2].x1 = x3;
    p[idx2].x2 = x0;
    p[idx2].x3 = x3;
}
int brf_800C69B4(Work *work, int idx, int y, int h)
{
    POLY_FT4 *p = work->polys;
    int x0 = p[idx].x0;
    int x3 = p[idx].x3;

    p[idx].y0 = y;
    p[idx].y1 = y;
    p[idx].y2 = y + 0xD;
    p[idx].y3 = y + 0xD;
    p[idx].x0 = x0;
    p[idx].x1 = x3;
    p[idx].x2 = x0;
    p[idx].x3 = x3;
    return y + h;
}
void brf_800C69FC(Work *work, int lo, int hi)
{
    POLY_FT4 *p = work->polys;
    int d = work->time;
    int color;

    if (d < lo) return;
    if (hi < d) return;

    work->flags[0] = 3;
    work->flags[1] = 3;
    work->flags[43] = 3;

    color = (d - lo) * 8;

    p[0].x0 = -0xA0; p[0].y0 = -0x70;
    p[0].x1 = 0;     p[0].y1 = -0x70;
    p[0].x2 = -0xA0; p[0].y2 = 0x70;
    p[0].x3 = 0;     p[0].y3 = 0x70;
    p[0].r0 = color; p[0].g0 = color; p[0].b0 = color;

    p[1].x0 = 0;     p[1].y0 = -0x70;
    p[1].x1 = 0xA0;  p[1].y1 = -0x70;
    p[1].x2 = 0;     p[1].y2 = 0;
    p[1].x3 = 0xA0;  p[1].y3 = 0;
    p[1].r0 = color; p[1].g0 = color; p[1].b0 = color;

    p[43].x0 = 0;    p[43].y0 = 0;
    p[43].x1 = 0xA0; p[43].y1 = 0;
    p[43].x2 = 0;    p[43].y2 = 0x70;
    p[43].x3 = 0xA0; p[43].y3 = 0x70;
    p[43].r0 = color; p[43].g0 = color; p[43].b0 = color;
}
void brf_800C6AD0(Work *work, int a1, int a2)
{
    POLY_FT4 *p = work->polys;
    int d = work->time;
    int xl;

    if (d < a1)
    {
        return;
    }
    if (a2 < d)
    {
        return;
    }
    xl = -70 - (d - a1) * 24;
    p[2].x0 = xl;
    p[2].y0 = -12;
    p[2].x1 = xl + 140;
    p[2].y1 = -12;
    p[2].x2 = xl;
    p[2].y2 = 0;
    p[2].x3 = xl + 140;
    p[2].y3 = 0;
    p[3].x0 = xl;
    p[3].y0 = -12;
    p[3].x1 = xl + 140;
    p[3].y1 = -12;
    p[3].x2 = xl;
    p[3].y2 = 0;
    p[3].x3 = xl + 140;
    p[3].y3 = 0;
}
void brf_800C6B54(Work *work, int a1, int a2)
{
    POLY_FT4 *p = work->polys;
    int d = work->time;
    int q;

    if (d < a1)
    {
        return;
    }
    if (a2 < d)
    {
        return;
    }
    q = -12 - (d - a1) * 83 / 3;
    p[2].x0 = -142;
    p[2].y0 = q;
    p[2].x1 = -2;
    p[2].y1 = q;
    p[2].x2 = -142;
    p[2].y2 = q + 12;
    p[2].x3 = -2;
    p[2].y3 = q + 12;
    p[3].x0 = -142;
    p[3].y0 = q;
    p[3].x1 = -2;
    p[3].y1 = q;
    p[3].x2 = -142;
    p[3].y2 = q + 12;
    p[3].x3 = -2;
    p[3].y3 = q + 12;
}
void brf_800C6C00(Work *work, int a1, int a2)
{
    POLY_FT4 *p = work->polys;
    int d = work->time;
    int diff;

    if (d < a1)
    {
        return;
    }
    if (a2 < d)
    {
        return;
    }
    work->flags[4] = 1;
    diff = d - a1;
    p[4].x0 = -142;
    p[4].y0 = diff * 13 - 95;
    p[4].x1 = -22;
    p[4].y1 = diff * 13 - 95;
    p[4].x2 = -142;
    p[4].y2 = diff * 13 - 78;
    p[4].x3 = -22;
    p[4].y3 = diff * 13 - 78;
}
void brf_800C6C74(Work *work, int a1, int a2)
{
    POLY_FT4 *p = work->polys;
    int d = work->time;
    int q;

    if (d < a1)
    {
        return;
    }
    if (a2 < d)
    {
        return;
    }
    work->flags[5] = 1;
    q = (d - a1) * 46 / 3;
    p[5].x0 = -142;
    p[5].y0 = q - 95;
    p[5].x1 = -46;
    p[5].y1 = q - 95;
    p[5].x2 = -142;
    p[5].y2 = q - 78;
    p[5].x3 = -46;
    p[5].y3 = q - 78;
}
void brf_800C6D04(Work *work, int a1, int a2)
{
    POLY_FT4 *p = work->polys;
    int d = work->time;
    int q;

    if (d < a1)
    {
        return;
    }
    if (a2 < d)
    {
        return;
    }
    work->flags[6] = 1;
    q = (d - a1) * 66 / 4;
    p[6].x0 = -142;
    p[6].y0 = q - 95;
    p[6].x1 = -22;
    p[6].y1 = q - 95;
    p[6].x2 = -142;
    p[6].y2 = q - 78;
    p[6].x3 = -22;
    p[6].y3 = q - 78;
}
void brf_800C6D7C(Work *work, int a1, int a2)
{
    POLY_FT4 *p = work->polys;
    int d = work->time;
    int q;

    if (d < a1)
    {
        return;
    }
    if (a2 < d)
    {
        return;
    }
    work->flags[7] = 1;
    q = (d - a1) * 86 / 5;
    p[7].x0 = -142;
    p[7].y0 = q - 95;
    p[7].x1 = -46;
    p[7].y1 = q - 95;
    p[7].x2 = -142;
    p[7].y2 = q - 78;
    p[7].x3 = -46;
    p[7].y3 = q - 78;
}
void brf_800C6E14(Work *work, int a1, int a2)
{
    POLY_FT4 *p = work->polys;
    int d = work->time;
    int q;

    if (d < a1)
    {
        return;
    }
    if (a2 < d)
    {
        return;
    }
    work->flags[8] = 1;
    q = (d - a1) * 23;
    p[8].x0 = -142;
    p[8].y0 = q - 95;
    p[8].x1 = -86;
    p[8].y1 = q - 95;
    p[8].x2 = -142;
    p[8].y2 = q - 83;
    p[8].x3 = -86;
    p[8].y3 = q - 83;
}
void brf_800C6E88(Work *work, int tick)
{
    POLY_FT4 *p = work->polys;
    int n;
    int y;
    int column_right;
    short last_right;

    if (work->time != tick)
    {
        return;
    }

    n = 1;
    if (work->viewed[0] == 1)
    {
        n++;
    }
    n = n * 20 - 7;
    column_right = 20;
    y = -41 - n / 2;
    setXY4(&p[25], -46, -41, column_right, -41, -46, -40, column_right, -40);
    setXY4(&p[26], 19, y - 2, 23, y - 2, 19, -41 + n / 2 + 3, 23, -41 + n / 2 + 3);
    y = brf_800C69B4(work, 9, y, 20);
    last_right = 20;
    if (work->viewed[0] == 1)
    {
        brf_800C6930(work, 27, 28, y);
        brf_800C69B4(work, 10, y, 20);
    }

    n = 3;
    if (work->viewed[2] == 1)
    {
        n++;
    }
    if (work->viewed[4] == 1)
    {
        n++;
    }
    n = n * 20 - 7;
    y = -21 - n / 2;
    setXY4(&p[39], -24, -21, column_right, -21, -24, -20, column_right, -20);
    setXY4(&p[40], 19, y - 2, 23, y - 2, 19, -21 + n / 2 + 3, 23, -21 + n / 2 + 3);
    y = brf_800C69B4(work, 11, y, 20);
    if (work->viewed[2] == 1)
    {
        brf_800C6930(work, 29, 30, y);
        y = brf_800C69B4(work, 12, y, 20);
    }
    y = brf_800C69B4(work, 13, y, 20);
    if (work->viewed[4] == 1)
    {
        brf_800C6930(work, 31, 32, y);
        y = brf_800C69B4(work, 14, y, 20);
    }
    brf_800C69B4(work, 15, y, 20);

    n = 6;
    if (work->viewed[9] == 1)
    {
        n++;
    }
    if (work->viewed[12] == 1)
    {
        n++;
    }
    if (work->viewed[14] == 1)
    {
        n++;
    }
    n = n * 17 - 4;
    y = -1 - n / 2;
    setXY4(&p[41], -46, -1, last_right, -1, -46, 0, last_right, 0);
    setXY4(&p[42], 19, y - 2, 23, y - 2, 19, -1 + n / 2 + 3, 23, -1 + n / 2 + 3);
    y = brf_800C69B4(work, 16, y, 17);
    y = brf_800C69B4(work, 17, y, 17);
    y = brf_800C69B4(work, 20, y, 17);
    y = brf_800C69B4(work, 18, y, 17);
    if (work->viewed[9] == 1)
    {
        brf_800C6930(work, 33, 34, y);
        y = brf_800C69B4(work, 19, y, 17);
    }
    y = brf_800C69B4(work, 21, y, 17);
    if (work->viewed[12] == 1)
    {
        brf_800C6930(work, 35, 36, y);
        y = brf_800C69B4(work, 22, y, 17);
    }
    y = brf_800C69B4(work, 23, y, 17);
    if (work->viewed[14] == 1)
    {
        brf_800C6930(work, 37, 38, y);
        brf_800C69B4(work, 24, y, 17);
    }
    if (work->prev_state == 4 || work->prev_state == 8)
    {
        work->time = 63;
    }
}

void brf_800C731C(Work *work, int a1, int a2)
{
    POLY_FT4 *p = work->polys;
    int d = work->time;
    int q;
    int y0, y3;

    if (d < a1)
    {
        return;
    }
    if (a2 < d)
    {
        return;
    }
    switch (work->prev_state)
    {
    case 5:
    case 9:
    case 10:
        work->flags[25] = 1;
        y0 = p[25].y0;
        y3 = p[25].y3;
        q = (d - a1) * 11;
        p[25].x0 = -46;
        p[25].x1 = q - 46;
        p[25].x2 = -46;
        p[25].x3 = q - 46;
        p[25].y0 = y0;
        p[25].y1 = y0;
        p[25].y2 = y3;
        p[25].y3 = y3;
        break;
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        work->flags[39] = 1;
        y0 = p[39].y0;
        y3 = p[39].y3;
        q = (d - a1) * 44 / 6;
        p[39].x0 = -24;
        p[39].x2 = -24;
        p[39].y0 = y0;
        p[39].y1 = y0;
        p[39].y2 = y3;
        p[39].y3 = y3;
        p[39].x1 = q - 24;
        p[39].x3 = q - 24;
        break;
    default:
        work->flags[41] = 1;
        y0 = p[41].y0;
        y3 = p[41].y3;
        q = (d - a1) * 11;
        p[41].x0 = -46;
        p[41].x1 = q - 46;
        p[41].x2 = -46;
        p[41].x3 = q - 46;
        p[41].y0 = y0;
        p[41].y1 = y0;
        p[41].y2 = y3;
        p[41].y3 = y3;
        break;
    }
}
void brf_800C7488(Work *work, int a1, int a2)
{
    POLY_FT4 *p = work->polys;
    int d = work->time;
    int q;
    int y0, y3;

    if (d < a1)
    {
        return;
    }
    if (a2 < d)
    {
        return;
    }
    switch (work->prev_state)
    {
    case 5:
    case 9:
    case 10:
        work->flags[26] = 1;
        y0 = p[26].y0;
        y3 = p[26].y3;
        p[26].x0 = (d - a1) * 11 - 47;
        p[26].x1 = (d - a1) * 11 - 43;
        p[26].x2 = (d - a1) * 11 - 47;
        p[26].x3 = (d - a1) * 11 - 43;
        p[26].y0 = y0;
        p[26].y1 = y0;
        p[26].y2 = y3;
        p[26].y3 = y3;
        break;
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        work->flags[40] = 1;
        y0 = p[40].y0;
        y3 = p[40].y3;
        p[40].y0 = y0;
        p[40].y1 = y0;
        p[40].y2 = y3;
        p[40].y3 = y3;
        q = (d - a1) * 44 / 6;
        p[40].x0 = q - 25;
        p[40].x1 = q - 21;
        p[40].x2 = q - 25;
        p[40].x3 = q - 21;
        break;
    default:
        work->flags[42] = 1;
        y0 = p[42].y0;
        y3 = p[42].y3;
        p[42].x0 = (d - a1) * 11 - 47;
        p[42].x1 = (d - a1) * 11 - 43;
        p[42].x2 = (d - a1) * 11 - 47;
        p[42].x3 = (d - a1) * 11 - 43;
        p[42].y0 = y0;
        p[42].y1 = y0;
        p[42].y2 = y3;
        p[42].y3 = y3;
        break;
    }
}
void brf_800C75F0(Work *work, int first, int last)
{
    POLY_FT4 *p = work->polys;
    int tick = work->time;
    int w;
    int y0, y3;

    if (tick < first || last < tick)
    {
        return;
    }

    switch (work->prev_state)
    {
    case 5:
    case 9:
    case 10:
        work->flags[9] = 1;
        w = (tick - first) * 52 / 6;
        y0 = p[9].y0;
        y3 = p[9].y3;
        setXY4(&p[9], 26, y0, w + 26, y0, 26, y3, w + 26, y3);
        if (work->viewed[0] == 1)
        {
            w = (tick - first) * 14;
            work->flags[10] = 1;
            work->flags[27] = 1;
            work->flags[28] = 1;
            y0 = p[10].y0;
            y3 = p[10].y3;
            setXY4(&p[10], 46, y0, w + 46, y0, 46, y3, w + 46, y3);
        }
        break;
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        work->flags[11] = 1;
        w = (tick - first) * 10;
        y0 = p[11].y0;
        y3 = p[11].y3;
        setXY4(&p[11], 26, y0, w + 26, y0, 26, y3, w + 26, y3);
        w = (tick - first) * 88 / 6;
        work->flags[13] = 1;
        y0 = p[13].y0;
        y3 = p[13].y3;
        setXY4(&p[13], 26, y0, w + 26, y0, 26, y3, w + 26, y3);
        work->flags[15] = 1;
        w = (tick - first) * 10;
        y0 = p[15].y0;
        y3 = p[15].y3;
        setXY4(&p[15], 26, y0, w + 26, y0, 26, y3, w + 26, y3);
        if (work->viewed[2] == 1)
        {
            work->flags[12] = 1;
            work->flags[29] = 1;
            work->flags[30] = 1;
            w = (tick - first) * 12;
            y0 = p[12].y0;
            y3 = p[12].y3;
            setXY4(&p[12], 46, y0, w + 46, y0, 46, y3, w + 46, y3);
        }
        if (work->viewed[4] == 1)
        {
            work->flags[14] = 1;
            work->flags[31] = 1;
            work->flags[32] = 1;
            w = (tick - first) * 6;
            y0 = p[14].y0;
            y3 = p[14].y3;
            setXY4(&p[14], 46, y0, w + 46, y0, 46, y3, w + 46, y3);
        }
        break;
    default:
        work->flags[16] = 1;
        w = (tick - first) * 28 / 6;
        y0 = p[16].y0;
        y3 = p[16].y3;
        setXY4(&p[16], 26, y0, w + 26, y0, 26, y3, w + 26, y3);
        work->flags[17] = 1;
        w = (tick - first) * 6;
        y0 = p[17].y0;
        y3 = p[17].y3;
        setXY4(&p[17], 26, y0, w + 26, y0, 26, y3, w + 26, y3);
        work->flags[18] = 1;
        w = (tick - first) * 16;
        y0 = p[18].y0;
        y3 = p[18].y3;
        setXY4(&p[18], 26, y0, w + 26, y0, 26, y3, w + 26, y3);
        if (work->viewed[9] == 1)
        {
            work->flags[19] = 1;
            work->flags[33] = 1;
            work->flags[34] = 1;
            w = (tick - first) * 64 / 6;
            y0 = p[19].y0;
            y3 = p[19].y3;
            setXY4(&p[19], 46, y0, w + 46, y0, 46, y3, w + 46, y3);
        }
        work->flags[20] = 1;
        w = (tick - first) * 16;
        y0 = p[20].y0;
        y3 = p[20].y3;
        setXY4(&p[20], 26, y0, w + 26, y0, 26, y3, w + 26, y3);
        work->flags[21] = 1;
        w = (tick - first) * 88 / 6;
        y0 = p[21].y0;
        y3 = p[21].y3;
        setXY4(&p[21], 26, y0, w + 26, y0, 26, y3, w + 26, y3);
        if (work->viewed[12] == 1)
        {
            work->flags[22] = 1;
            work->flags[35] = 1;
            work->flags[36] = 1;
            w = (tick - first) * 88 / 6;
            y0 = p[22].y0;
            y3 = p[22].y3;
            setXY4(&p[22], 46, y0, w + 46, y0, 46, y3, w + 46, y3);
        }
        work->flags[23] = 1;
        w = (tick - first) * 104 / 6;
        y0 = p[23].y0;
        y3 = p[23].y3;
        setXY4(&p[23], 26, y0, w + 26, y0, 26, y3, w + 26, y3);
        if (work->viewed[14] == 1)
        {
            work->flags[24] = 1;
            work->flags[37] = 1;
            work->flags[38] = 1;
            w = (tick - first) * 100 / 6;
            y0 = p[24].y0;
            y3 = p[24].y3;
            setXY4(&p[24], 46, y0, w + 46, y0, 46, y3, w + 46, y3);
        }
        break;
    }
}
void brf_800C62B0(Work *work, int x, int y, int w, int h, int a5, int a6);

void brf_800C7B28(Work *work, int arg)
{
    POLY_FT4 *p = work->polys;
    int idx = work->prev_state;
    int x0, x3, y0, y3;

    if (work->time < arg)
    {
        return;
    }
    x0 = p[idx].x0;
    x3 = p[idx].x3;
    y0 = p[idx].y0;
    y3 = p[idx].y3;
    brf_800C62B0(work, x0, y0, x3 - x0, y3 - y0, 0x80, 1);
}
void brf_800C7B94(Work *work)
{
    POLY_FT4 *from, *to;
    int x0, y0, w0, h0;
    int x1, y1, w1, h1;
    int dx, dy, dw, dh;
    int x, y, w, h;

    from = &work->polys[work->field_FD8];
    to = &work->polys[work->field_FDC];
    x0 = from->x0;
    x1 = to->x0;
    dx = (x1 - x0) * work->time / work->field_FE0;
    y0 = from->y0;
    y1 = to->y0;
    dy = (y1 - y0) * work->time / work->field_FE0;
    w0 = from->x3 - x0;
    w1 = to->x3 - x1;
    dw = (w1 - w0) * work->time / work->field_FE0;
    h0 = from->y3 - y0;
    h1 = to->y3 - y1;
    dh = (h1 - h0) * work->time / work->field_FE0;
    x = x0 + dx;
    y = y0 + dy;
    w = w0 + dw;
    h = h0 + dh;

    switch (work->field_FD4)
    {
    case 1:
        brf_800C62B0(work, x, y, w, h, 0x80, 1);
        if (work->time >= work->field_FE0)
        {
            work->field_FD4 = 0;
        }
        break;
    case 2:
        brf_800C62B0(work, x, y0, w, h0, 0x80, 1);
        if (work->time >= work->field_FE0)
        {
            work->field_FD4 = 3;
            work->time = 0;
            work->field_FE0 = 3;
        }
        break;
    case 3:
        brf_800C62B0(work, x1, y, w1, h, 0x80, 1);
        if (work->time >= work->field_FE0)
        {
            work->field_FD4 = 0;
        }
        break;
    case 4:
        brf_800C62B0(work, x0, y, w0, h, 0x80, 1);
        if (work->time >= work->field_FE0)
        {
            work->field_FD4 = 5;
            work->time = 0;
            work->field_FE0 = 3;
        }
        break;
    case 5:
        brf_800C62B0(work, x, y1, w, h1, 0x80, 1);
        if (work->time >= work->field_FE0)
        {
            work->field_FD4 = 0;
        }
        break;
    case 6:
        brf_800C62B0(work, x0, y, w0, h, 0x80, 1);
        if (work->time >= work->field_FE0)
        {
            work->field_FD4 = 7;
            work->time = 0;
            work->field_FE0 = 1;
        }
        break;
    case 7:
        brf_800C62B0(work, x, y1, w, h1, 0x80, 1);
        if (work->time >= work->field_FE0)
        {
            work->field_FD4 = 0;
        }
        break;
    case 8:
        brf_800C62B0(work, x, y0, w, h0, 0x80, 1);
        if (work->time >= work->field_FE0)
        {
            work->field_FD4 = 9;
            work->time = 0;
            work->field_FE0 = 2;
        }
        break;
    case 9:
        brf_800C62B0(work, x1, y, w1, h, 0x80, 1);
        if (work->time >= work->field_FE0)
        {
            work->field_FD4 = 0;
        }
        break;
    }
}
void brf_800C7F20(Work *work)
{
    work->flags[9] = 0;
    work->flags[10] = 0;
    work->flags[25] = 0;
    work->flags[26] = 0;
    work->flags[27] = 0;
    work->flags[28] = 0;
}
void brf_800C7F3C(Work *work)
{
    work->flags[9] = 1;
    if (work->viewed[0] == 1)
    {
        work->flags[10] = 1;
        work->flags[27] = 1;
        work->flags[28] = 1;
    }
    work->flags[25] = 1;
    work->flags[26] = 1;
}
void brf_800C7F6C(Work *work)
{
    work->flags[11] = 0;
    work->flags[12] = 0;
    work->flags[13] = 0;
    work->flags[14] = 0;
    work->flags[15] = 0;
    work->flags[29] = 0;
    work->flags[30] = 0;
    work->flags[31] = 0;
    work->flags[32] = 0;
    work->flags[39] = 0;
    work->flags[40] = 0;
}
void brf_800C7F9C(Work *work)
{
    work->flags[11] = 1;
    work->flags[13] = 1;
    work->flags[15] = 1;
    if (work->viewed[2] == 1)
    {
        work->flags[12] = 1;
        work->flags[29] = 1;
        work->flags[30] = 1;
    }
    if (work->viewed[4] == 1)
    {
        work->flags[14] = 1;
        work->flags[31] = 1;
        work->flags[32] = 1;
    }
    work->flags[39] = 1;
    work->flags[40] = 1;
}
void brf_800C7FF0(Work *work)
{
    work->flags[16] = 0;
    work->flags[17] = 0;
    work->flags[18] = 0;
    work->flags[19] = 0;
    work->flags[20] = 0;
    work->flags[21] = 0;
    work->flags[22] = 0;
    work->flags[23] = 0;
    work->flags[24] = 0;
    work->flags[33] = 0;
    work->flags[34] = 0;
    work->flags[35] = 0;
    work->flags[36] = 0;
    work->flags[37] = 0;
    work->flags[38] = 0;
    work->flags[41] = 0;
    work->flags[42] = 0;
}
void brf_800C8038(Work *work)
{
    work->flags[16] = 1;
    work->flags[17] = 1;
    work->flags[18] = 1;
    if (work->viewed[9] == 1)
    {
        work->flags[19] = 1;
        work->flags[33] = 1;
        work->flags[34] = 1;
    }
    work->flags[20] = 1;
    work->flags[21] = 1;
    if (work->viewed[12] == 1)
    {
        work->flags[22] = 1;
        work->flags[35] = 1;
        work->flags[36] = 1;
    }
    work->flags[23] = 1;
    if (work->viewed[14] == 1)
    {
        work->flags[24] = 1;
        work->flags[37] = 1;
        work->flags[38] = 1;
    }
    work->flags[41] = 1;
    work->flags[42] = 1;
}
void brf_800C80A8(Work *work)
{
    brf_800C7F20(work);
}
void brf_800C80C8(Work *work)
{
    brf_800C7F3C(work);
}
void brf_800C80E8(Work *work)
{
    brf_800C7FF0(work);
}
void brf_800C8108(Work *work)
{
    brf_800C8038(work);
}
void brf_800C8128(Work *work)
{
    brf_800C7F20(work);
    brf_800C7F9C(work);
}
void brf_800C8154(Work *work)
{
    brf_800C7F6C(work);
    brf_800C7F3C(work);
}
void brf_800C8180(Work *work)
{
    brf_800C7F6C(work);
    brf_800C8038(work);
}
void brf_800C81AC(Work *work)
{
    brf_800C7FF0(work);
    brf_800C7F9C(work);
}
void brf_800C81D8(Work *work)
{
    int i;
    int found;

    work->state = 8;

    if (work->field_D4 == 0)
    {
        brf_800C6228(work, 0x11, 0x1F);
        return;
    }

    if (work->field_7C == 0)
    {
        found = 0;
        for (i = 0; i < 16; i++)
        {
            if (work->viewed[i] == 0)
            {
                found = 1;
            }
        }
        if (!found)
        {
            brf_800C6228(work, 0x12, 0x22);
            return;
        }
    }

    work->state = 0x1D;
    GM_SeSet2(0, 0x3F, 0x21);
    brf_800C65C8(work);
    work->time = 0;
}

void brf_800C6E88(Work *work, int tick);
void brf_800C75F0(Work *work, int first, int last);

void brf_800C829C(Work *work)
{
    GCL_ARGS args0, args1, args2;
    long values0[2], values1[8], values2[8];
    int frame, press, i, x, shade;
    int red, green, blue;
    POLY_FT4 *poly;

    frame = work->time;
    args0.argc = 2;
    args0.argv = values0;
    args1.argc = 8;
    args1.argv = values1;
    args2.argc = 8;
    args2.argv = values2;
    press = work->pad->press;
    poly = work->polys;
    switch (work->state)
    {
    case 0:
        brf_800C6228(work, 16, 1);
        brf_800C65E8(work);
        work->prev_state = 5;
        break;
    case 1:
        if (work->time >= 30)
        {
            work->time = 0;
            work->state = 2;
            brf_800C5230(work);
        }
        break;
    case 2:
        if (work->time < work->field_77C)
        {
            if ((press & 0x40) && work->time >= 50)
            {
                work->state = 30;
                work->time = 0;
                work->field_78 = 1;
                GM_StreamPlayStop();
            }
        }
        else
        {
            work->state = 25;
            work->field_78 = 1;
            work->time = 0;
            GM_SetSound(0x01000001, 0);
            brf_800C6634(work);
            GM_StreamPlayStop();
            GV_DestroyActor(work->graph);
            GV_DestroyActor(work->count);
        }
        break;
    case 3:
        if (work->time >= 50)
        {
            values0[0] = work->field_78;
            values0[1] = work->field_7C;
            for (i = 0; i < 8; i++)
            {
                values1[i] = work->viewed[i];
            }
            for (i = 0; i < 8; i++)
            {
                values2[i] = work->viewed[i + 8];
            }
            GV_DestroyActor(work->graph);
            GV_DestroyActor(work->count);
            GCL_ExecProc(work->field_FCC, &args1);
            GCL_ExecProc(work->field_FD0, &args2);
            GCL_ExecProc(work->field_FC8, &args0);
            GV_DestroyActor(&work->actor);
        }
        break;
    case 25:
        if (!work->field_FE4)
        {
            if (frame < 9)
            {
                i = 170 - frame * 30;
                work->flags[2] = 1;
                work->flags[3] = 1;
                setXY4(&poly[2], i, -12, i + 140, -12, i, 0, i + 140, 0);
                setRGB0(&poly[2], 70, 80, 75);
                i = frame * 30 - 310;
                setXY4(&poly[3], i, -12, i + 140, -12, i, 0, i + 140, 0);
                setRGB0(&poly[3], 70, 80, 75);
                if (frame == 1)
                {
                    GM_SeSet2(0, 63, 125);
                }
            }
            else if (frame < 13)
            {
                break;
            }
            else if (frame < 17)
            {
                shade = (frame - 12) * 32;
                brf_800C62B0(work, -70, -12, 140, 12, shade, 0);
            }
            else if (frame < 25)
            {
                shade = 128;
                brf_800C62B0(work, -70, -12, 140, 12, shade, 0);
            }
            else if (frame < 29)
            {
                shade = 128 - (frame - 24) * 32;
                brf_800C62B0(work, -70, -12, 140, 12, shade, 0);
            }
            else if (frame < 64)
            {
                brf_800C69FC(work, 28, 44);
                brf_800C6AD0(work, 28, 31);
                brf_800C6B54(work, 31, 34);
                brf_800C6C00(work, 35, 37);
                brf_800C6C74(work, 36, 39);
                brf_800C6D04(work, 37, 41);
                brf_800C6D7C(work, 38, 43);
                brf_800C6E14(work, 39, 46);
                brf_800C6E88(work, 48);
                brf_800C731C(work, 49, 55);
                brf_800C7488(work, 49, 55);
                brf_800C75F0(work, 56, 62);
                brf_800C7B28(work, 63);
            }
            else
            {
                work->field_FE4 = 1;
                work->time = 0;
                work->state = work->prev_state;
                brf_800C6620(work);
            }
        }
        else if (frame < 17)
        {
            work->flags[0] = 3;
            work->flags[1] = 3;
            work->flags[2] = 1;
            work->flags[3] = 1;
            work->flags[4] = 1;
            work->flags[5] = 1;
            work->flags[6] = 1;
            work->flags[7] = 1;
            work->flags[8] = 1;
            work->flags[43] = 3;
            brf_800C6E88(work, 1);
            brf_800C731C(work, 2, 8);
            brf_800C7488(work, 2, 8);
            brf_800C75F0(work, 9, 15);
            brf_800C7B28(work, 16);
        }
        else
        {
            work->time = 0;
            work->state = work->prev_state;
            brf_800C6620(work);
        }
        break;
    case 4:
        if (!work->field_FD4)
        {
            if (press & 0x4000)
            {
                brf_800C68EC(work, 1, 5, 1);
                brf_800C80C8(work);
            }
            else if (press & 0x20)
            {
                brf_800C6228(work, 16, 26);
            }
            else if (press & 0x40)
            {
                brf_800C81D8(work);
            }
        }
        else
        {
            brf_800C7B94(work);
        }
        break;
    case 5:
        if (!work->field_FD4)
        {
            if (press & 0x2000)
            {
                brf_800C68EC(work, 2, work->field_64, 3);
            }
            else if (press & 0x1000)
            {
                brf_800C68EC(work, 1, 4, 1);
                brf_800C80A8(work);
            }
            else if (press & 0x4000)
            {
                brf_800C68EC(work, 1, 6, 1);
                brf_800C8128(work);
            }
            else if (press & 0x40)
            {
                brf_800C81D8(work);
            }
        }
        else
        {
            brf_800C7B94(work);
        }
        break;
    case 6:
        if (!work->field_FD4)
        {
            if (press & 0x2000)
            {
                brf_800C68EC(work, 2, work->field_68, 3);
            }
            else if (press & 0x1000)
            {
                brf_800C68EC(work, 1, 5, 1);
                brf_800C8154(work);
            }
            else if (press & 0x4000)
            {
                brf_800C68EC(work, 1, 7, 1);
                brf_800C8180(work);
            }
            else if (press & 0x40)
            {
                brf_800C81D8(work);
            }
        }
        else
        {
            brf_800C7B94(work);
        }
        break;
    case 7:
        if (!work->field_FD4)
        {
            if (press & 0x2000)
            {
                brf_800C68EC(work, 2, work->field_6C, 3);
            }
            else if (press & 0x1000)
            {
                brf_800C68EC(work, 1, 6, 1);
                brf_800C81AC(work);
            }
            else if (press & 0x4000)
            {
                brf_800C68EC(work, 1, 8, 3);
                brf_800C80E8(work);
            }
            else if (press & 0x40)
            {
                brf_800C81D8(work);
            }
        }
        else
        {
            brf_800C7B94(work);
        }
        break;
    case 8:
        if (!work->field_FD4)
        {
            if (press & 0x1000)
            {
                brf_800C68EC(work, 1, 7, 3);
                brf_800C8108(work);
            }
            else if (press & 0x20)
            {
                brf_800C81D8(work);
            }
            else if (press & 0x40)
            {
                brf_800C81D8(work);
            }
        }
        else
        {
            brf_800C7B94(work);
        }
        break;
    case 9:
        if (!work->field_FD4)
        {
            if (press & 0x8000)
            {
                brf_800C68EC(work, 4, 5, 3);
                work->field_64 = 9;
            }
            else if (press & 0x4000)
            {
                if (work->viewed[0] == 1)
                {
                    brf_800C68EC(work, 6, 10, 2);
                }
            }
            else if (press & 0x20)
            {
                brf_800C6228(work, 0, 26);
            }
            else if (press & 0x40)
            {
                brf_800C81D8(work);
            }
        }
        else
        {
            brf_800C7B94(work);
        }
        break;
    case 10:
        if (!work->field_FD4)
        {
            if (press & 0x8000)
            {
                brf_800C68EC(work, 4, 5, 3);
                work->field_64 = 10;
            }
            else if (press & 0x1000)
            {
                brf_800C68EC(work, 8, 9, 1);
            }
            else if (press & 0x20)
            {
                brf_800C6228(work, 1, 26);
            }
            else if (press & 0x40)
            {
                brf_800C81D8(work);
            }
        }
        else
        {
            brf_800C7B94(work);
        }
        break;
    case 11:
        if (!work->field_FD4)
        {
            if (press & 0x8000)
            {
                brf_800C68EC(work, 4, 6, 3);
                work->field_68 = 11;
            }
            else if (press & 0x4000)
            {
                if (work->viewed[2] == 1)
                {
                    brf_800C68EC(work, 6, 12, 2);
                }
                else
                {
                    brf_800C68EC(work, 1, 13, 2);
                }
            }
            else if (press & 0x20)
            {
                brf_800C6228(work, 2, 26);
            }
            else if (press & 0x40)
            {
                brf_800C81D8(work);
            }
        }
        else
        {
            brf_800C7B94(work);
        }
        break;
    case 12:
        if (!work->field_FD4)
        {
            if (press & 0x8000)
            {
                brf_800C68EC(work, 4, 6, 3);
                work->field_68 = 12;
            }
            else if (press & 0x1000)
            {
                brf_800C68EC(work, 8, 11, 1);
            }
            else if (press & 0x4000)
            {
                brf_800C68EC(work, 8, 13, 1);
            }
            else if (press & 0x20)
            {
                brf_800C6228(work, 3, 26);
            }
            else if (press & 0x40)
            {
                brf_800C81D8(work);
            }
        }
        else
        {
            brf_800C7B94(work);
        }
        break;
    case 13:
        if (!work->field_FD4)
        {
            if (press & 0x8000)
            {
                brf_800C68EC(work, 4, 6, 3);
                work->field_68 = 13;
            }
            else if (press & 0x1000)
            {
                if (work->viewed[2] == 1)
                {
                    brf_800C68EC(work, 6, 12, 2);
                }
                else
                {
                    brf_800C68EC(work, 1, 11, 2);
                }
            }
            else if (press & 0x4000)
            {
                if (work->viewed[4] == 1)
                {
                    brf_800C68EC(work, 6, 14, 2);
                }
                else
                {
                    brf_800C68EC(work, 1, 15, 2);
                }
            }
            else if (press & 0x20)
            {
                brf_800C6228(work, 4, 26);
            }
            else if (press & 0x40)
            {
                brf_800C81D8(work);
            }
        }
        else
        {
            brf_800C7B94(work);
        }
        break;
    case 14:
        if (!work->field_FD4)
        {
            if (press & 0x8000)
            {
                brf_800C68EC(work, 4, 6, 3);
                work->field_68 = 14;
            }
            else if (press & 0x1000)
            {
                brf_800C68EC(work, 8, 13, 1);
            }
            else if (press & 0x4000)
            {
                brf_800C68EC(work, 8, 15, 1);
            }
            else if (press & 0x20)
            {
                brf_800C6228(work, 5, 26);
            }
            else if (press & 0x40)
            {
                brf_800C81D8(work);
            }
        }
        else
        {
            brf_800C7B94(work);
        }
        break;
    case 15:
        if (!work->field_FD4)
        {
            if (press & 0x8000)
            {
                brf_800C68EC(work, 4, 6, 3);
                work->field_68 = 15;
            }
            else if (press & 0x1000)
            {
                if (work->viewed[4] == 1)
                {
                    brf_800C68EC(work, 6, 14, 1);
                }
                else
                {
                    brf_800C68EC(work, 1, 13, 1);
                }
            }
            else if (press & 0x20)
            {
                brf_800C6228(work, 6, 26);
            }
            else if (press & 0x40)
            {
                brf_800C81D8(work);
            }
        }
        else
        {
            brf_800C7B94(work);
        }
        break;
    case 16:
        if (!work->field_FD4)
        {
            if (press & 0x8000)
            {
                brf_800C68EC(work, 4, 7, 3);
                work->field_6C = 16;
            }
            else if (press & 0x4000)
            {
                brf_800C68EC(work, 1, 17, 1);
            }
            else if (press & 0x20)
            {
                brf_800C6228(work, 7, 26);
            }
            else if (press & 0x40)
            {
                brf_800C81D8(work);
            }
        }
        else
        {
            brf_800C7B94(work);
        }
        break;
    case 17:
        if (!work->field_FD4)
        {
            if (press & 0x8000)
            {
                brf_800C68EC(work, 4, 7, 3);
                work->field_6C = 17;
            }
            else if (press & 0x1000)
            {
                brf_800C68EC(work, 1, 16, 1);
            }
            else if (press & 0x4000)
            {
                brf_800C68EC(work, 1, 20, 1);
            }
            else if (press & 0x20)
            {
                brf_800C6228(work, 8, 26);
            }
            else if (press & 0x40)
            {
                brf_800C81D8(work);
            }
        }
        else
        {
            brf_800C7B94(work);
        }
        break;
    case 18:
        if (!work->field_FD4)
        {
            if (press & 0x8000)
            {
                brf_800C68EC(work, 4, 7, 3);
                work->field_6C = 18;
            }
            else if (press & 0x1000)
            {
                brf_800C68EC(work, 1, 20, 2);
            }
            else if (press & 0x4000)
            {
                if (work->viewed[9] == 1)
                {
                    brf_800C68EC(work, 6, 19, 2);
                }
                else
                {
                    brf_800C68EC(work, 1, 21, 2);
                }
            }
            else if (press & 0x20)
            {
                brf_800C6228(work, 9, 26);
            }
            else if (press & 0x40)
            {
                brf_800C81D8(work);
            }
        }
        else
        {
            brf_800C7B94(work);
        }
        break;
    case 19:
        if (!work->field_FD4)
        {
            if (press & 0x8000)
            {
                brf_800C68EC(work, 4, 7, 3);
                work->field_6C = 19;
            }
            else if (press & 0x1000)
            {
                brf_800C68EC(work, 8, 18, 2);
            }
            else if (press & 0x4000)
            {
                brf_800C68EC(work, 8, 21, 2);
            }
            else if (press & 0x20)
            {
                brf_800C6228(work, 10, 26);
            }
            else if (press & 0x40)
            {
                brf_800C81D8(work);
            }
        }
        else
        {
            brf_800C7B94(work);
        }
        break;
    case 20:
        if (!work->field_FD4)
        {
            if (press & 0x8000)
            {
                brf_800C68EC(work, 4, 7, 3);
                work->field_6C = 20;
            }
            else if (press & 0x1000)
            {
                brf_800C68EC(work, 1, 17, 1);
            }
            else if (press & 0x4000)
            {
                brf_800C68EC(work, 1, 18, 1);
            }
            else if (press & 0x20)
            {
                brf_800C6228(work, 11, 26);
            }
            else if (press & 0x40)
            {
                brf_800C81D8(work);
            }
        }
        else
        {
            brf_800C7B94(work);
        }
        break;
    case 21:
        if (!work->field_FD4)
        {
            if (press & 0x8000)
            {
                brf_800C68EC(work, 4, 7, 3);
                work->field_6C = 21;
            }
            else if (press & 0x1000)
            {
                if (work->viewed[9] == 1)
                {
                    brf_800C68EC(work, 8, 19, 2);
                }
                else
                {
                    brf_800C68EC(work, 1, 18, 2);
                }
            }
            else if (press & 0x4000)
            {
                if (work->viewed[12] == 1)
                {
                    brf_800C68EC(work, 6, 22, 2);
                }
                else
                {
                    brf_800C68EC(work, 1, 23, 2);
                }
            }
            else if (press & 0x20)
            {
                brf_800C6228(work, 12, 26);
            }
            else if (press & 0x40)
            {
                brf_800C81D8(work);
            }
        }
        else
        {
            brf_800C7B94(work);
        }
        break;
    case 22:
        if (!work->field_FD4)
        {
            if (press & 0x8000)
            {
                brf_800C68EC(work, 4, 7, 3);
                work->field_6C = 22;
            }
            else if (press & 0x1000)
            {
                brf_800C68EC(work, 8, 21, 1);
            }
            else if (press & 0x4000)
            {
                brf_800C68EC(work, 8, 23, 1);
            }
            else if (press & 0x20)
            {
                brf_800C6228(work, 13, 26);
            }
            else if (press & 0x40)
            {
                brf_800C81D8(work);
            }
        }
        else
        {
            brf_800C7B94(work);
        }
        break;
    case 23:
        if (!work->field_FD4)
        {
            if (press & 0x8000)
            {
                brf_800C68EC(work, 4, 7, 3);
                work->field_6C = 23;
            }
            else if (press & 0x1000)
            {
                if (work->viewed[12] == 1)
                {
                    brf_800C68EC(work, 8, 22, 2);
                }
                else
                {
                    brf_800C68EC(work, 1, 21, 2);
                }
            }
            else if (press & 0x4000)
            {
                if (work->viewed[14] == 1)
                {
                    brf_800C68EC(work, 6, 24, 2);
                }
            }
            else if (press & 0x20)
            {
                brf_800C6228(work, 14, 26);
            }
            else if (press & 0x40)
            {
                brf_800C81D8(work);
            }
        }
        else
        {
            brf_800C7B94(work);
        }
        break;
    case 24:
        if (!work->field_FD4)
        {
            if (press & 0x8000)
            {
                brf_800C68EC(work, 4, 7, 3);
                work->field_6C = 24;
            }
            else if (press & 0x1000)
            {
                brf_800C68EC(work, 8, 23, 1);
            }
            else if (press & 0x20)
            {
                brf_800C6228(work, 15, 26);
            }
            else if (press & 0x40)
            {
                brf_800C81D8(work);
            }
        }
        else
        {
            brf_800C7B94(work);
        }
        break;
    case 26:
        if (work->time >= 30)
        {
            work->time = 0;
            brf_800C65E8(work);
            work->state = 27;
            brf_800C5230(work);
        }
        break;
    case 27:
        if (work->time < work->field_77C)
        {
            if ((press & 0x40) && work->time >= 50 &&
                work->time <= work->field_77C - 100)
            {
                work->state = 30;
                work->time = 0;
                GM_StreamPlayStop();
            }
        }
        else
        {
            work->state = 28;
            work->time = 0;
            if (work->index != 16)
            {
                work->field_D4 = 1;
            }
            GM_StreamPlayStop();
            GV_DestroyActor(work->graph);
            GV_DestroyActor(work->count);
            work->viewed[work->index] = 1;
            work->index = 0;
        }
        break;
    case 28:
        work->time = 0;
        work->state = 25;
        GM_SetSound(0x01000001, 0);
        brf_800C6634(work);
        break;
    case 30:
        if (work->time >= 100)
        {
            work->state = 28;
            GV_DestroyActor(work->graph);
            GV_DestroyActor(work->count);
        }
        break;
    case 31:
        if (work->time >= 30)
        {
            work->time = 0;
            brf_800C65E8(work);
            work->state = 32;
            brf_800C5230(work);
        }
        break;
    case 32:
        if (work->time < work->field_77C)
        {
            if ((press & 0x40) && work->time >= 50 &&
                work->time <= work->field_77C - 100)
            {
                work->state = 37;
                work->time = 0;
                GM_StreamPlayStop();
            }
        }
        else
        {
            work->state = 33;
            work->time = 0;
            work->field_D4 = 1;
            GM_StreamPlayStop();
            GV_DestroyActor(work->graph);
            GV_DestroyActor(work->count);
        }
        break;
    case 37:
        if (work->time >= 100)
        {
            work->state = 33;
            GV_DestroyActor(work->graph);
            GV_DestroyActor(work->count);
        }
        break;
    case 34:
        if (work->time >= 30)
        {
            work->time = 0;
            brf_800C65E8(work);
            work->state = 35;
            brf_800C5230(work);
        }
        break;
    case 35:
        if (work->time < work->field_77C)
        {
            if ((press & 0x40) && work->time >= 50 &&
                work->time <= work->field_77C - 100)
            {
                work->state = 37;
                work->time = 0;
                GM_StreamPlayStop();
            }
        }
        else
        {
            work->state = 36;
            work->time = 0;
            work->field_D4 = 1;
            work->field_7C = 1;
            GM_StreamPlayStop();
            GV_DestroyActor(work->graph);
            GV_DestroyActor(work->count);
        }
        break;
    case 33:
    case 36:
        work->time = 16;
        work->state = 29;
        break;
    case 29:
        if (work->time < 17)
        {
            for (i = 0; i < 44; i++)
            {
                x = 16 - work->time;
                shade = 17 - work->time;
                red = poly[i].r0 * x / shade;
                green = poly[i].g0 * x / shade;
                blue = poly[i].b0 * x / shade;
                poly[i].r0 = red;
                poly[i].g0 = green;
                poly[i].b0 = blue;
            }
        }
        else
        {
            values0[0] = work->field_78;
            values0[1] = work->field_7C;
            for (i = 0; i < 8; i++)
            {
                values1[i] = work->viewed[i];
            }
            for (i = 0; i < 8; i++)
            {
                values2[i] = work->viewed[i + 8];
            }
            GCL_ExecProc(work->field_FCC, &args1);
            GCL_ExecProc(work->field_FD0, &args2);
            GCL_ExecProc(work->field_FC8, &args0);
            GV_DestroyActor(&work->actor);
        }
        break;
    }
}
void brf_800C95B4(Work *work)
{
    POLY_FT4 *src;
    POLY_FT4 *dst;
    int       i;

    src = work->polys;
    dst = work->prim->packs[GV_Clock];
    for (i = 0; i < 44; i++)
    {
        *dst = *src;
        SSTOREL(work->flags[i] << 8, dst);
        src++;
        dst++;
    }

    src = work->polys2;
    dst = work->prim2->packs[GV_Clock];
    for (i = 0; i < 9; i++)
    {
        *dst = *src;
        SSTOREL(work->flags2[i] << 8, dst);
        src++;
        dst++;
    }
}

void brf_800C829C(Work *work);
void brf_800C95B4(Work *work);

void brf_800C96DC(Work *work) // Act
{
    if (GV_PauseLevel != GV_PAUSE_READERROR)
    {
        brf_800C829C(work);
        brf_800C95B4(work);
        work->time++;
    }
}

void brf_800C972C(Work *work) // Die
{
    GM_FreePrim(work->prim);
    GM_FreePrim(work->prim2);
    GV_InitResidentMemory();
    GV_InitCacheSystem();
    DG_ClearResidentTexture();
    GM_SetArea(GV_StrCode("init"), "init");
    GM_LoadRequest = 1;
}

/* texture names used by brf_800C99C0 */
const char brf_dword_800E127C[12] = "br_back_l";
const char brf_dword_800E1288[12] = "br_back_ru";
const char brf_dword_800E1294[8] = "br_brf";
const char brf_dword_800E129C[8] = "br_f00";
const char brf_dword_800E12A4[8] = "br_f01";
const char brf_dword_800E12AC[8] = "br_f02";
const char brf_dword_800E12B4[8] = "br_f03";
const char brf_dword_800E12BC[8] = "br_exit";
const char brf_dword_800E12C4[8] = "br_s00";
const char brf_dword_800E12CC[8] = "br_s01";
const char brf_dword_800E12D4[8] = "br_s02";
const char brf_dword_800E12DC[8] = "br_s03";
const char brf_dword_800E12E4[8] = "br_s04";
const char brf_dword_800E12EC[8] = "br_s05";
const char brf_dword_800E12F4[8] = "br_s06";
const char brf_dword_800E12FC[8] = "br_s07";
const char brf_dword_800E1304[8] = "br_s08";
const char brf_dword_800E130C[8] = "br_s09";
const char brf_dword_800E1314[8] = "br_s10";
const char brf_dword_800E131C[8] = "br_s11";
const char brf_dword_800E1324[8] = "br_s12";
const char brf_dword_800E132C[8] = "br_s13";
const char brf_dword_800E1334[8] = "br_s14";
const char brf_dword_800E133C[8] = "br_s15";
const char brf_dword_800E1344[12] = "br_line1";
const char brf_dword_800E1350[12] = "br_line2";
const char brf_dword_800E135C[12] = "br_back_rd";
const char brf_dword_800E1368[8] = "cur_lu";
const char brf_dword_800E1370[8] = "cur_ru";
const char brf_dword_800E1378[8] = "cur_ld";
const char brf_dword_800E1380[8] = "cur_rd";
const char brf_dword_800E1388[8] = "cur_u";
const char brf_dword_800E1390[8] = "cur_d";
const char brf_dword_800E1398[8] = "cur_l";
const char brf_dword_800E13A0[8] = "cur_r";
const char brf_dword_800E13A8[8] = "cur_c";

void brf_800C97CC(Work *work, POLY_FT4 *poly, int xl, int yt, int xr, int yb, int abe)
{
    setPolyFT4(poly);
    setRGB0(poly, 0x80, 0x80, 0x80);
    setXY4(poly, xl, yt, xr, yt, xl, yb, xr, yb);
    SetSemiTrans(poly, abe);
}
void brf_800C983C(Work *work, int tex_id, POLY_FT4 *poly, int xl, int yt, int xr, int yb, int abe, int orient)
{
    DG_TEX *tex;

    brf_800C97CC(work, poly, xl, yt, xr, yb, abe);
    tex = DG_GetTexture(tex_id);

    if (orient == 0)
    {
        int u = tex->off_x, w = tex->w, v = tex->off_y, h = tex->h;
        poly->u0 = u;
        poly->v0 = v;
        poly->u1 = u + w + 1;
        poly->v1 = v;
        poly->u2 = u;
        poly->v2 = v + h + 1;
        poly->u3 = u + w + 1;
        poly->v3 = v + h + 1;
    }
    else if (orient == 1)
    {
        int u = tex->off_x, w = tex->w, v = tex->off_y, h = tex->h;
        poly->u0 = u;
        poly->v0 = v;
        poly->u1 = u + w + 1;
        poly->v1 = v;
        poly->u2 = u;
        poly->v2 = v + h;
        poly->u3 = u + w + 1;
        poly->v3 = v + h;
    }
    else if (orient == 2)
    {
        int u = tex->off_x, w = tex->w, v = tex->off_y, h = tex->h;
        poly->u0 = u;
        poly->v0 = v;
        poly->u1 = u + w;
        poly->v1 = v;
        poly->u2 = u;
        poly->v2 = v + h + 1;
        poly->u3 = u + w;
        poly->v3 = v + h + 1;
    }
    else if (orient == 3)
    {
        int u = tex->off_x, w = tex->w, v = tex->off_y, h = tex->h;
        poly->u0 = u;
        poly->v0 = v;
        poly->u1 = u + w;
        poly->v1 = v;
        poly->u2 = u;
        poly->v2 = v + h;
        poly->u3 = u + w;
        poly->v3 = v + h;
    }
    else
    {
        return;
    }

    poly->tpage = tex->tpage;
    poly->clut = tex->clut;
}

int brf_800C99C0(Work *work, int where)
{
    int i;
    POLY_FT4 *poly;

    GM_CurrentMap = where;
    work->pad = &GV_PadData[2];
    work->map = where;
    if (GCL_GetOption('v'))
    {
        for (i = 0; i < 19; i++)
        {
            work->vox[i] = GCL_StrToInt(GCL_NextStr());
        }
    }
    if (GCL_GetOption('l'))
    {
        work->field_78 = GCL_StrToInt(GCL_NextStr());
        work->field_D4 = work->field_78;
    }
    if (GCL_GetOption('z'))
    {
        work->field_7C = GCL_StrToInt(GCL_NextStr());
    }
    if (GCL_GetOption('f'))
    {
        for (i = 0; i < 16; i++)
        {
            work->viewed[i] = GCL_StrToInt(GCL_NextStr());
        }
    }
    if (GCL_GetOption('g'))
    {
        work->field_FCC = GCL_StrToInt(GCL_NextStr());
    }
    if (GCL_GetOption('h'))
    {
        work->field_FD0 = GCL_StrToInt(GCL_NextStr());
    }
    if (GCL_GetOption('e'))
    {
        work->field_FC8 = GCL_StrToInt(GCL_NextStr());
    }
    else
    {
        work->field_FC8 = -1;
    }
    work->prim = GM_MakePrim(0x812, 44, 0, 0);
    work->prim2 = GM_MakePrim(0x812, 9, 0, 0);
    poly = work->polys;
    i = 0;
    brf_800C983C(work, GV_StrCode(brf_dword_800E127C), poly, 0, 0, 0, 0, 0, 0);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E1288), poly, 0, 0, 0, 0, 0, 0);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E1294), poly, 0, 0, 0, 0, 1, 0);
    setRGB0(poly, 70, 80, 75);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E1294), poly, 0, 0, 0, 0, 1, 0);
    setRGB0(poly, 70, 80, 75);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E129C), poly, 0, 0, 0, 0, 1, 0);
    setRGB0(poly, 70, 80, 75);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E12A4), poly, 0, 0, 0, 0, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E12AC), poly, 0, 0, 0, 0, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E12B4), poly, 0, 0, 0, 0, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E12BC), poly, 0, 0, 0, 0, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E12C4), poly, 0, 0, 0, 0, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E12CC), poly, 46, 0, 130, 0, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E12D4), poly, 26, -47, 86, -34, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E12DC), poly, 46, 0, 118, 0, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E12E4), poly, 26, -27, 114, -14, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E12EC), poly, 46, 0, 82, 0, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E12F4), poly, 26, -7, 86, 6, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E12FC), poly, 26, -67, 54, -54, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E1304), poly, 26, -47, 62, -34, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E130C), poly, 26, -7, 122, 6, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E1314), poly, 46, 0, 110, 0, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E131C), poly, 26, -27, 122, -14, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E1324), poly, 26, 13, 114, 26, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E132C), poly, 46, 0, 134, 0, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E1334), poly, 26, 33, 130, 46, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E133C), poly, 46, 0, 146, 0, 1, 0);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E1344), poly, 0, 0, 0, 0, 1, 2);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E1350), poly, 0, 0, 0, 0, 1, 1);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E1344), poly, 30, 0, 44, 0, 1, 2);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E1350), poly, 29, 0, 33, 0, 1, 1);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E1344), poly, 30, 0, 44, 0, 1, 2);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E1350), poly, 29, 0, 33, 0, 1, 1);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E1344), poly, 30, 0, 44, 0, 1, 2);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E1350), poly, 29, 0, 33, 0, 1, 1);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E1344), poly, 30, 0, 44, 0, 1, 2);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E1350), poly, 29, 0, 33, 0, 1, 1);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E1344), poly, 30, 0, 44, 0, 1, 2);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E1350), poly, 29, 0, 33, 0, 1, 1);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E1344), poly, 30, 0, 44, 0, 1, 2);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E1350), poly, 29, 0, 33, 0, 1, 1);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E1344), poly, 0, 0, 0, 0, 1, 2);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E1350), poly, 0, 0, 0, 0, 1, 1);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E1344), poly, 0, 0, 0, 0, 1, 2);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E1350), poly, 0, 0, 0, 0, 1, 1);
    setRGB0(poly, 120, 190, 155);
    poly++;
    work->flags[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E135C), poly, 0, 0, 0, 0, 0, 0);
    poly++;
    work->flags[i] = 0;
    i++;
    poly = work->polys2;
    i = 0;
    brf_800C983C(work, GV_StrCode(brf_dword_800E1368), poly, 0, 0, 0, 0, 1, 0);
    poly++;
    work->flags2[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E1370), poly, 0, 0, 0, 0, 1, 0);
    poly++;
    work->flags2[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E1378), poly, 0, 0, 0, 0, 1, 0);
    poly++;
    work->flags2[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E1380), poly, 0, 0, 0, 0, 1, 0);
    poly++;
    work->flags2[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E1388), poly, 0, 0, 0, 0, 1, 2);
    poly++;
    work->flags2[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E1390), poly, 0, 0, 0, 0, 1, 2);
    poly++;
    work->flags2[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E1398), poly, 0, 0, 0, 0, 1, 1);
    poly++;
    work->flags2[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E13A0), poly, 0, 0, 0, 0, 1, 1);
    poly++;
    work->flags2[i] = 0;
    i++;
    brf_800C983C(work, GV_StrCode(brf_dword_800E13A8), poly, 0, 0, 0, 0, 1, 3);
    poly++;
    work->flags2[i] = 0;
    i++;
    work->field_64 = i;
    work->field_68 = 11;
    work->field_6C = 16;
    work->index = 0;
    if (work->field_78)
    {
        work->state = 25;
        brf_800C6634(work);
    }
    else
    {
        work->state = 0;
    }
    work->prev_state = 5;
    work->time = 0;
    work->field_FE4 = 0;
    brf_800C6620(work);
    brf_800C5F74(work);
    GM_SetSound(0xFF000007, 0);
    return 0;
}
int brf_800C99C0(Work *work, int where); // GetResources

void *NewBriefingSelect(int name, int where)
{
    Work *work;

    GM_GameStatus |= (STATE_MENU_DISABLE | STATE_LIFE_OFF | STATE_PAUSE_OFF | STATE_RADIO_OFF);

    work = GV_NewActor(GV_ACTOR_MANAGER, sizeof(Work));
    if (work != NULL)
    {
        GV_SetNamedActor(work, brf_800C96DC, brf_800C972C, "b_select.c");
        if (brf_800C99C0(work, where) < 0)
        {
            GV_DestroyActor(work);
            return NULL;
        }
    }
    return (void *)work;
}
