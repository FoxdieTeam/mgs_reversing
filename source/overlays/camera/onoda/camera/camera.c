#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libpress.h>

#include "mts.h"
#include "taskid.h"
#include "libfs.h"
#include "game.h"
#include "memcard/memcard.h"
#include "menu/menuman.h"
#include "menu/radio.h"

#define PRIM_TYPE (DG_PRIM_SORTONLY | DG_PRIM_POLY_FT4)

typedef struct _CINFO {
    int x;
    int y;
    int flag;
    int color;
} CINFO;

typedef struct _Work {
    GV_ACT   actor;
    int      end_proc;
    GV_PAD  *pad;
    int      field_28;
    int      field_2C;
    DG_PRIM *prim_image;
    DG_PRIM *prim_cur;
    DG_PRIM *prim;
    POLY_FT4 pol_image[4];
    POLY_FT4 pol_cur[9];
    POLY_FT4 pol[26];
    int      z_image[4];
    int      z_cur[9];
    int      z[26];
    char     pad1[0x10];
    MenuWork menu;
    MenuPrim menu_prim;
    u_char   primbuf[2][0x2000];
    int      ghost_num;
    int      time;
    int      field_493C;
    int      field_4940;
    int      field_4944;
    int      field_4948;
    char     field_494C[16];
    char     field_495C;
    char     pad2[0x3];
    int      field_4960;
    int      field_4964;
    int      r;
    int      g;
    int      b;
    int      field_4974;
    int      field_4978;
    int      field_497C;
    int      field_4980;
    int      field_4984;
    int      field_4988;
    int      field_498C;
    int      field_4990;
    char     field_4994[16];
    char     field_49A4;
    char     pad5[0x3];
    CINFO    caption_info;
    int      state;
    int      option;
    int      field_49C0;
    int      field_49C4;
    int      field_49C8;
    MEMCARD *card;
    int      field_49D0;
    char     field_49D4[9];
    char     field_49DD[3];
    int      field_49E0;
    char    *field_49E4;
} Work;

extern char *MGS_MemoryCardName; /* in main.c */

extern RadioFileModeStru_800ABB7C *camera_dword_800D075C;
extern RECT                        camera_dword_800C389C;
extern char                       *camera_dword_800D0760;
extern DATA_INFO                  *camera_dword_800D072C;
extern int                         camera_dword_800C342C;
extern int                         camera_dword_800C3434;
extern int                         camera_dword_800D0764;
extern SPRT                        camera_sprt_800D0780;
extern int                         camera_dword_800D0728;

extern char camera_dword_800C3438[][160];
extern char camera_dword_800C37F8[];
extern int camera_dword_800D0728;
extern void* camera_dword_800D0730;
extern int camera_dword_800D0738;
extern int camera_dword_800D073C;

extern u_char *camera_dword_800D0700;
extern char *camera_dword_800D0704;
extern char camera_dword_800D0708;
extern char camera_dword_800D0710[];
extern int camera_dword_800C3218[];

extern const char *camera_dword_800C3888[];
extern int camera_dword_800C3884;
extern int camera_dword_800C3430;
extern int        camera_dword_800D0770;
extern int        camera_dword_800D0728;
extern int        camera_dword_800D0774;
extern int        camera_dword_800D0774;
extern Menu_Triangle camera_dword_800C341C;
extern const char *camera_dword_800C3810[];
extern const char *camera_dword_800C3840[];
extern const char *camera_dword_800C3870[];
extern const char *camera_dword_800C3878[];
extern int camera_dword_800C3880;
extern Menu_Triangle camera_dword_800C38A4;
extern Menu_Triangle camera_dword_800C38B4;
extern int camera_dword_800D0734;
extern MEMCARD *camera_dword_800D0748[2];
extern SELECT_INFO *camera_dword_800D0750;
extern SELECT_INFO *camera_dword_800D0754;
extern SELECT_INFO *camera_dword_800D0758;
extern int camera_dword_800D0768;
extern SELECT_INFO *camera_dword_800D076C;

void camera_800C714C(MenuPrim *prim, SELECT_INFO *info);

void DecompressImageData(u_long *runlevel, RECT *rect)
{
    int x, y, w, h;
    u_long *cell;

    DecDCTReset(0);

    x = rect->x;
    y = rect->y;
    w = x + rect->w;
    h = y + rect->h;

    rect->w = 16;
    rect->h = 16;

    cell = PACK_ADDR0;

    DecDCTin(runlevel, 0);

    while (rect->x < w)
    {
        rect->y = y;
        while (rect->y < h)
        {
            DecDCTout(cell, 128);
            DecDCToutSync(0);
            LoadImage(rect, cell);
            rect->y += 16;
        }

        rect->x += 16;
    }

    rect->x = x;
    rect->y = y;
}

void CompressImageData(Work *work, u_short *data)
{
    short  hdr;
    short  n;
    int    count;
    int    rest;
    int    i;
    u_char b;
    int    c;
    u_char run;
    int    level;

    n = 1;
    i = 4;
    hdr = (((u_char *)camera_dword_800D0700)[0] << 8) | ((u_char *)camera_dword_800D0700)[1];
    *data++ = hdr;
    *data++ = 0x3800;
    count = hdr * 4;
    *data++ = (((u_char *)camera_dword_800D0700)[2] << 8) | ((u_char *)camera_dword_800D0700)[3];

    while (i < count)
    {
        b = ((u_char *)camera_dword_800D0700)[i];
        if (!(b & 0x80))
        {
            if (b == 0xF)
            {
                *data++ = 0xFE00;
                i++;
                c = ((u_char *)camera_dword_800D0700)[i];
                if (c == 0xF)
                {
                    n++;
                    break;
                }
                i++;
                n += 2;
                run = c; /* required for the match */
                *data = (run << 8) | ((u_char *)camera_dword_800D0700)[i];
            }
            else
            {
                *data = (((b & 0xF) - 8) & 0x3FF) | ((b >> 4) << 10);
                n++;
            }
        }
        else
        {
            i++;
            run = (b >> 1) & 0x3F;
            rest = b & 1; /* borrowed as a temp; a fresh local breaks the match */
            level = (((u_char *)camera_dword_800D0700)[i] + (rest << 8)) - 0x100;
            *data = (run << 10) | (level & 0x3FF);
            n++;
        }
        i++;
        data++;
    }

    rest = hdr * 2 - n;
    for (i = 0; i < rest; i++)
    {
        *data++ = 0xFE00;
    }

    printf("out = %x\n", (int)data);
}

void InitImagePacks(Work *work)
{
    POLY_FT4 *p;
    int len = 9;
    int code = 0x2C;
    int vmax = 176;
    int umax;
    short y_top = -90;
    short y_bot = 86;

    p = &work->pol_image[0];
    umax = 144;
    setlen(p, len);
    setcode(p, code);
    p->u0 = 0;    p->v0 = 0;
    p->u1 = umax; p->v1 = 0;
    p->u2 = 0;    p->v2 = vmax;
    p->u3 = umax; p->v3 = vmax;
    p->tpage = GetTPage(2, 0, 0, 0x100);
    p->r0 = work->r;
    p->g0 = work->g;
    p->b0 = work->b;
    p->x0 = -144; p->y0 = y_top;
    p->x1 = 0;     p->y1 = y_top;
    p->x2 = -144; p->y2 = y_bot;
    p->x3 = 0;     p->y3 = y_bot;
    SetSemiTrans(p, 0);
    work->z_image[0] = 0x800;

    p = &work->pol_image[1];
    umax = 0xA0;
    setlen(p, len);
    setcode(p, code);
    p->u0 = 0x10; p->v0 = 0;
    p->u1 = umax; p->v1 = 0;
    p->u2 = 0x10; p->v2 = vmax;
    p->u3 = umax; p->v3 = vmax;
    p->tpage = GetTPage(2, 0, 0x80, 0x100);
    p->r0 = work->r;
    p->g0 = work->g;
    p->b0 = work->b;
    p->x0 = 0;    p->y0 = y_top;
    p->x1 = 144; p->y1 = y_top;
    p->x2 = 0;    p->y2 = y_bot;
    p->x3 = 144; p->y3 = y_bot;
    SetSemiTrans(p, 0);
    work->z_image[1] = 0x800;
}

static void CopyPacks(Work *work)
{
    POLY_FT4 *src;
    POLY_FT4 *dst;
    int i;

    src = work->pol_image;
    dst = work->prim_image->packs[GV_Clock];
    for (i = 0; i < 4; i++)
    {
        *dst = *src;
        SSTOREL(work->z_image[i], dst);
        src++;
        dst++;
    }

    src = work->pol_cur;
    dst = work->prim_cur->packs[GV_Clock];
    for (i = 0; i < 9; i++)
    {
        *dst = *src;
        SSTOREL(work->z_cur[i], dst);
        src++;
        dst++;
    }

    src = work->pol;
    dst = work->prim->packs[GV_Clock];
    for (i = 0; i < 26; i++)
    {
        *dst = *src;
        SSTOREL(work->z[i], dst);
        src++;
        dst++;
    }
}

static int LoadGhostImage(Work *work, int index)
{
    int   *base;
    int   *entry;
    int    id;
    int    sector;
    int    size;
    void  *buf;
    DG_TEX *tex;

    base   = camera_dword_800C3218;
    entry  = base + index * 3;
    size   = entry[2];
    id     = entry[0];
    sector = entry[1];
    buf    = GV_Malloc(size);
    FS_LoadFileRequest(FS_FILE_BRF, sector, size, buf);
    while (FS_LoadFileSync() > 0)
    {
        mts_wait_vbl(1);
    }
    printf("Check Texture Id\n");
    tex = DG_GetTexture(id);
    if (tex->id != 0)
    {
        tex->id = 0;
        printf("This Id is Exist. So I clear This ID!\n");
    }
    else
    {
        printf("This Id is not Exist!\n");
    }
    DG_LoadInitPcx(buf, id);
    printf("Texture LoadImage Finish!\n");
    GV_Free(buf);
    return id;
}

static void InitGhostPacks(Work *work)
{
    POLY_FT4 *p;
    DG_TEX   *tex;

    p = &work->pol_image[2];
    setPolyFT4(p);
    p->r0 = work->r;
    p->g0 = work->g;
    p->b0 = work->b;
    p->x0 = -0x7F; p->y0 = -0x52;
    p->x1 = 0x7F;  p->y1 = -0x52;
    p->x2 = -0x7F; p->y2 = 0x4E;
    p->x3 = 0x7F;  p->y3 = 0x4E;
    tex = DG_GetTexture(LoadGhostImage(work, work->ghost_num - 1));
    {
        int off_x = tex->off_x;
        int w     = tex->w;
        int off_y = tex->off_y;
        int h     = tex->h;
        int u_right  = off_x + w + 1;
        int v_bottom = off_y + h + 1;
        p->u0 = off_x;
        p->v0 = off_y;
        p->u1 = u_right;
        p->v1 = off_y;
        p->u2 = off_x;
        p->v2 = v_bottom;
        p->u3 = u_right;
        p->v3 = v_bottom;
    }
    p->tpage = tex->tpage;
    p->clut  = tex->clut;
    SetSemiTrans(p, 1);
    work->z_image[2] = 0x600;

    p = &work->pol_image[3];
    setPolyFT4(p);
    p->r0 = 0;
    p->g0 = 0;
    p->b0 = 0;
    p->x0 = -0xA0; p->y0 = -0x70;
    p->x1 = 0xA0;  p->y1 = -0x70;
    p->x2 = -0xA0; p->y2 = 0x70;
    p->x3 = 0xA0;  p->y3 = 0x70;
    tex = DG_GetTexture(GV_StrCode("cam_ex_flush"));
    {
        int off_x = tex->off_x;
        int w     = tex->w;
        int off_y = tex->off_y;
        int h     = tex->h;
        int u_right  = off_x + w;
        int v_bottom = off_y + h;
        p->u0 = off_x;
        p->v0 = off_y;
        p->u1 = u_right;
        p->v1 = off_y;
        p->u2 = off_x;
        p->v2 = v_bottom;
        p->u3 = u_right;
        p->v3 = v_bottom;
    }
    p->tpage = tex->tpage;
    p->clut  = tex->clut;
    SetSemiTrans(p, 1);
    work->z_image[3] = 0;
}



void SetupGhostPhoto(Work *work)
{
    printf("This is Sinrei Photo!\n");
    printf("Sinrei No = %d\n", work->ghost_num);
    InitGhostPacks(work);
}

const char camera_aThisphotodataisfirst_800CFB68[] = "This Photo Data is First\n";
const char camera_aThisphotodataischanged_800CFB84[] = "This Photo Data is Changed\n";
const char camera_aPhotonamenod_800CFBA0[] = "photo name no = %d\n";
const char camera_aPhotonames_800CFBB4[] = "photo name = %s\n";
const char camera_aPhotonod_800CFBC8[] = "photo_no = %d\n";
const char camera_aHeaderx_800CFBD8[] = "header = %x\n";
const char camera_aSinreid_800CFBE8[] = "sinrei = %d\n";
const char camera_aRdgdbd_800CFBF8[] = "r = %d g = %d b = %d\n";
const char camera_aPrdpgdpbd_800CFC10[] = "pr = %d pg = %d pb = %d\n";
const char camera_aCompresx_800CFC2C[] = "comp_res = %x\n";

void camera_800C4394(Work *work)
{
    RECT rect;
    int i;
    int header;
    int number;
    int c;

    if (camera_dword_800D0700[13] == 0x40)
    {
        printf((char *)camera_aThisphotodataisfirst_800CFB68);
        number = camera_dword_800D0700[27] - 0x4F;
        work->field_49D4[0] = 'P';
        work->field_49D4[1] = 'H';
        work->field_49D4[2] = 'O';
        work->field_49D4[3] = 'T';
        work->field_49D4[4] = 'O';
        work->field_49D4[5] = ' ';
        work->field_49D4[6] = '0';
        work->field_4990 = number;
        work->field_49D4[7] = (unsigned char)work->field_4990 + '0';
        work->field_4960 = 0;
        work->field_4964 = 0;
        work->field_49D4[8] = 0;
        work->field_49DD[0] = ':';
        work->field_49DD[1] = 0;
    }
    else if (camera_dword_800D0700[7] == 0x66)
    {
        printf((char *)camera_aThisphotodataischanged_800CFB84);
        work->field_4990 = camera_dword_800D0700[25] - 0x4F;
        for (i = 0; camera_dword_800D0700[28 + i * 2];)
        {
            c = camera_dword_800D0700[28 + i * 2];
            if ((unsigned char)c == 0x81)
            {
                switch (camera_dword_800D0700[29 + i * 2])
                {
                case 0x40: work->field_494C[i] = ' '; break;
                case 0x46: work->field_494C[i] = ':'; break;
                case 0x48: work->field_494C[i] = '?'; break;
                case 0x49: work->field_494C[i] = '!'; break;
                case 0x6D: work->field_494C[i] = '['; break;
                case 0x6E: work->field_494C[i] = ']'; break;
                }
            }
            else if ((unsigned char)c == 0x82)
            {
                c = camera_dword_800D0700[29 + i * 2];
                work->field_494C[i] = (unsigned char)c + 0xE1;
            }
            i++;
            if (i >= 16)
            {
                i = 15;
                break;
            }
        }
        work->field_49D4[0] = 'P';
        work->field_49D4[1] = 'H';
        work->field_49D4[2] = 'O';
        work->field_49D4[3] = 'T';
        work->field_49D4[4] = 'O';
        work->field_49D4[5] = ' ';
        work->field_49D4[6] = '0';
        work->field_4960 = 0;
        work->field_4964 = i;
        c = camera_dword_800D0700[25];
        c = c + 0xE1;
        work->field_49D4[7] = c;
        work->field_49D4[8] = 0;
        work->field_49DD[0] = ':';
        work->field_49DD[1] = 0;
    }
    printf((char *)camera_aPhotonamenod_800CFBA0, work->field_4964);
    printf((char *)camera_aPhotonames_800CFBB4, work->field_494C);
    printf((char *)camera_aPhotonod_800CFBC8, work->field_4990);
    camera_dword_800D0700 += 256;
    header = LLOAD(camera_dword_800D0700);
    camera_dword_800D0700 += 4;
    printf((char *)camera_aHeaderx_800CFBD8, header);
    work->field_4980 = (header & 0xFF00) >> 8;
    work->field_4984 = ((unsigned int)header >> 16) & 0xFF;
    work->field_4988 = (unsigned int)header >> 24;
    work->field_4980 -= 128;
    work->field_4984 -= 128;
    work->field_4988 -= 128;
    work->ghost_num = header & 0xFF;
    work->r = (work->field_4980 + 100) * 255 / 200;
    work->g = (work->field_4984 + 100) * 255 / 200;
    work->b = (work->field_4988 + 100) * 255 / 200;
    printf((char *)camera_aSinreid_800CFBE8, work->ghost_num);
    printf((char *)camera_aRdgdbd_800CFBF8, work->field_4980, work->field_4984, work->field_4988);
    printf((char *)camera_aPrdpgdpbd_800CFC10, work->r, work->g, work->b);
    printf((char *)camera_aCompresx_800CFC2C, PACK_ADDR1);
    CompressImageData(work, PACK_ADDR1);
    rect.x = 0;
    rect.y = 256;
    rect.w = 288;
    rect.h = 176;
    DecompressImageData(PACK_ADDR1, &rect);
    InitImagePacks(work);
    if (work->ghost_num)
    {
        SetupGhostPhoto(work);
    }
}

int camera_800C4790(MEMCARD *pMemcard)
{
    char *buffer, *buffer_copy;
    int   size;
    short hours, minutes, seconds;
    int   file;
    int   success;
    int   retries;
    int   flags1, flags2;
    int   i, idx;

    GM_PadResetDisable = TRUE;

    size = camera_dword_800D072C->blocks_count * MEMCARD_BLOCK_SIZE;
    buffer = GV_AllocMemory(2, size);
    if (!buffer)
    {
        printf("NO MEMORY FOR FILE BODY\n");
    }

    GV_ZeroMemory(buffer, size);

    buffer[0] = 'S';
    buffer[1] = 'C';
    buffer[2] = 0x11;
    buffer[3] = camera_dword_800D072C->blocks_count;

    idx = camera_dword_800D072C->field_0[1];
    buffer_copy = buffer;

    if (idx == 0)
    {
        flags2 = GM_ClearFlag;
        idx = flags2;

        if (flags2 >= 4)
        {
            idx = 3;
            if (flags2 == 6)
            {
                idx = 0;
            }
        }

        flags2 |= (GM_Disk - 1) * 8;
    }
    else
    {
        flags2 = idx;
    }

    memcpy(buffer_copy + 96, camera_dword_800C3438[idx], 160);

    hours = (unsigned short)GM_PlayTimeHours;
    seconds = (unsigned short)GM_PlayTimeSeconds;
    minutes = seconds / 60;

    camera_dword_800D072C->make_title(buffer_copy + 4, pMemcard, hours, minutes);
    strcpy(camera_dword_800C37F8, MGS_MemoryCardName);

    camera_dword_800C37F8[12] = camera_dword_800D072C->field_0[0];
    camera_dword_800C37F8[13] = (hours / 10) + '0';
    camera_dword_800C37F8[14] = (hours % 10) + '0';
    camera_dword_800C37F8[15] = (minutes / 10) + '0';
    camera_dword_800C37F8[16] = (minutes % 10) + '0';
    camera_dword_800C37F8[17] = flags2 + '@';
    camera_dword_800C37F8[18] = camera_dword_800D072C->field_2 + '@';

    for (i = 0; i < 16; i++)
    {
        camera_dword_800C37F8[19] = 'A' + i;
        flags1 = 0;
        for (file = 0; file < pMemcard->file_count; file++)
        {
            if (!strcmp(pMemcard->files[file].name, camera_dword_800C37F8))
            {
                flags1 = 1;
            }
        }

        if (!flags1)
        {
            break;
        }
    }

    success = 0;
    camera_dword_800D072C->make_game_data(buffer_copy + 256);

    for (retries = 4; retries > 0; retries--)
    {
        memcard_write(pMemcard->port, camera_dword_800C37F8, 0, buffer, size);
        while ((i = memcard_status()) > 0)
        {
            mts_wait_vbl(2);
        }

        if (memcard_status() == 0)
        {
            success = 1;
            break;
        }
    }

    GV_FreeMemory(2, buffer);
    GM_PadResetDisable = FALSE;
    return success;
}

int LoadImageData(MEMCARD *card, int index)
{
    char         *buffer;
    int           result;
    int           retries;
    int           i;

    GM_PadResetDisable = 1;

    buffer = GV_AllocMemory(2, 0x4000);
    if (buffer == NULL)
    {
        printf("NO MEMORY FOR FILE BODY\n");
    }

    result = 0;
    retries = 4;

    camera_dword_800D0700 = (u_char *)buffer;
    camera_dword_800D0704 = buffer;

    for (; retries > 0; retries--) {
        memcard_read(card->port, card->files[index].name, 0, buffer, 0x4000);

        while (memcard_status() > 0) {
            mts_wait_vbl(2);
        }

        if (memcard_status() == 0)
        {
            *(char *)&camera_dword_800D0708 = card->port;
            for (i = 0; i < 24; i++) {
                /* per-iteration scope for p710 is required for the match */
                char *p710 = (char *)&camera_dword_800D0710;
                p710[i] = card->files[index].name[i];
            }
            printf("card_no = %d file_name = %s\n", *(unsigned char *)&camera_dword_800D0708, (char *)&camera_dword_800D0710);
            result = 1;
            break;
        }
    }

    GM_PadResetDisable = 0;
    return result;
}


const char camera_dword_800CFD34[] = {0x82, '5', 0xc2, 0x9};
const char camera_dword_800CFD38[] = {0xd0, 0x6, 0x82, '>'};
const char camera_dword_800CFD3C[] = {0xc2, '#', 0x82, '('};
const char camera_dword_800CFD40[] = {0x81, 0x17, 0x81, '&'};
const char camera_dword_800CFD44[] = {0x81, 0x4, 0x81, '>'};
const char camera_dword_800CFD48[] = {0x81, 0x19, 0xd0, 0x3};
const char camera_dword_800CFD4C[] = {0x0, 0x0, 0x0, 0x0};
const char camera_dword_800CFD50[] = {0x82, 'A', 0x82, 'B'};
const char camera_dword_800CFD54[] = {0x82, 'J', 0xd0, 0x6};
const char camera_dword_800CFD58[] = {0x82, 0xb, 0xd0, 0x6};
const char camera_dword_800CFD5C[] = {0x82, ')', 0x81, 'R'};
const char camera_dword_800CFD60[] = {0x82, '!', 0xc2, 0x7};
const char camera_dword_800CFD64[] = {0xc2, '#', 0x82, 0xf};
const char camera_dword_800CFD68[] = {0x81, 0x17, 0x81, '&'};
const char camera_dword_800CFD6C[] = {0x81, 0x4, 0x81, '>'};
const char camera_dword_800CFD70[] = {0x81, 0x19, 0xd0, 0x3};
const char camera_dword_800CFD74[] = {0x0, 0x0, 0x0, 0x0};
const char camera_dword_800CFD78[] = {0x82, 0x1b, 0xd0, 0x6};
const char camera_dword_800CFD7C[] = {0x82, '6', 0x90, 0xcd};
const char camera_dword_800CFD80[] = {0x81, '\'', 0x81, 0x19};
const char camera_dword_800CFD84[] = {0xd0, 0x3, 0x0, 0x0};
const char camera_dword_800CFD88[] = {0x82, 'A', 0x82, 'B'};
const char camera_dword_800CFD8C[] = {0x82, 'J', 0xd0, 0x6};
const char camera_dword_800CFD90[] = {0x82, 0xb, 0xd0, 0x6};
const char camera_dword_800CFD94[] = {0x82, ')', 0x81, 0xc};
const char camera_dword_800CFD98[] = {0x81, 0x15, 0x81, 0x15};
const char camera_dword_800CFD9C[] = {0x81, 'L', 0x81, '&'};
const char camera_dword_800CFDA0[] = {0x81, 0x4, 0x81, '>'};
const char camera_dword_800CFDA4[] = {0x81, 0x1b, 0x81, 'S'};
const char camera_dword_800CFDA8[] = {0xd0, 0x3, 0x0, 0x0};
const char camera_dword_800CFDAC[] = {0x82, '5', 0xc2, 0x9};
const char camera_dword_800CFDB0[] = {0xd0, 0x6, 0x82, '>'};
const char camera_dword_800CFDB4[] = {0xc2, '#', 0x82, '('};
const char camera_dword_800CFDB8[] = {0x81, '+', 0x91, 0x9};
const char camera_dword_800CFDBC[] = {0x91, '\n', 0x81, 0x17};
const char camera_dword_800CFDC0[] = {0x81, '>', 0x81, 0x17};
const char camera_dword_800CFDC4[] = {0x81, 0x1f, 0xd0, 0x3};
const char camera_dword_800CFDC8[] = {0x0, 0x0, 0x0, 0x0};
const char camera_dword_800CFDCC[] = {0x82, 0x1b, 0xd0, 0x6};
const char camera_dword_800CFDD0[] = {0x82, '6', 0x81, 0x17};
const char camera_dword_800CFDD4[] = {0x81, '>', 0x81, 0x17};
const char camera_dword_800CFDD8[] = {0x81, 0x1f, 0xd0, 0x3};
const char camera_dword_800CFDDC[] = {0x0, 0x0, 0x0, 0x0};
const char camera_dword_800CFDE0[] = {0x82, 'A', 0x82, 'B'};
const char camera_dword_800CFDE4[] = {0x82, 'J', 0xd0, 0x6};
const char camera_dword_800CFDE8[] = {0x82, 0xb, 0xd0, 0x6};
const char camera_dword_800CFDEC[] = {0x82, ')', 0x81, 0xc};
const char camera_dword_800CFDF0[] = {0x91, 0x10, 0x91, 0x11};
const char camera_dword_800CFDF4[] = {0x90, 'd', 0x81, 0x15};
const char camera_dword_800CFDF8[] = {0x81, 'L', 0x81, '&'};
const char camera_dword_800CFDFC[] = {0x81, 0x4, 0x81, '>'};
const char camera_dword_800CFE00[] = {0x81, 0x1b, 0x81, 'S'};
const char camera_dword_800CFE04[] = {0xd0, 0x3, 0x0, 0x0};
const char camera_dword_800CFE08[] = {0x90, 0x92, 0x81, 0xd};
const char camera_dword_800CFE0C[] = {0x82, '6', 0x82, 'M'};
const char camera_dword_800CFE10[] = {0xc2, '#', 0x82, 0xf};
const char camera_dword_800CFE14[] = {0x81, 0xc, 0x81, 0x1f};
const char camera_dword_800CFE18[] = {0x81, 'J', 0x81, '>'};
const char camera_dword_800CFE1C[] = {0x81, 0x1b, 0x81, 'S'};
const char camera_dword_800CFE20[] = {0xd0, 0x3, 0x0, 0x0};
const char camera_dword_800CFE24[] = {0x82, 0x8, 0x82, 'I'};
const char camera_dword_800CFE28[] = {0xd0, 0x6, 0x81, 0xc};
const char camera_dword_800CFE2C[] = {0x90, '~', 0x90, 0xca};
const char camera_dword_800CFE30[] = {0x81, 0x17, 0x81, '>'};
const char camera_dword_800CFE34[] = {0x81, 0x17, 0x81, 0x1f};
const char camera_dword_800CFE38[] = {0xd0, 0x3, 0x0, 0x0};
const char camera_dword_800CFE3C[] = {0x82, 0x1b, 0xd0, 0x6};
const char camera_dword_800CFE40[] = {0x82, '6', 0x81, '\''};
const char camera_dword_800CFE44[] = {0x81, 0xd, 0x81, '>'};
const char camera_dword_800CFE48[] = {0x81, 0x1b, 0x81, 'S'};
const char camera_dword_800CFE4C[] = {0x81, '\'', 0x81, 0x17};
const char camera_dword_800CFE50[] = {0x81, 0x1f, 0xd0, 0x3};
const char camera_dword_800CFE54[] = {0x0, 0x0, 0x0, 0x0};
const char camera_dword_800CFE58[] = {0x82, 0x1b, 0xd0, 0x6};
const char camera_dword_800CFE5C[] = {0x82, '6', 0x81, 0xc};
const char camera_dword_800CFE60[] = {0x91, 0x7, 0x91, 0x8};
const char camera_dword_800CFE64[] = {0x81, 0x17, 0x81, '>'};
const char camera_dword_800CFE68[] = {0x81, 0x17, 0x81, 0x1f};
const char camera_dword_800CFE6C[] = {0xd0, 0x3, 0x0, 0x0};
const char camera_dword_800CFE70[] = {0x0, 0x0, 0x0, 0x0};
const char camera_dword_800CFE74[] = {0x82, 'M', 0xd0, 0x6};
const char camera_dword_800CFE78[] = {0x82, ')', 0x90, 0xcd};
const char camera_dword_800CFE7C[] = {0x81, '\'', 0x81, 0x19};
const char camera_dword_800CFE80[] = {0xd0, 0x3, 0x0, 0x0};
const char camera_dword_800CFE84[] = {0x82, 'M', 0xd0, 0x6};
const char camera_dword_800CFE88[] = {0x82, ')', 0x81, 0x17};
const char camera_dword_800CFE8C[] = {0x81, '>', 0x81, 0x17};
const char camera_dword_800CFE90[] = {0x81, 0x1f, 0xd0, 0x3};
const char camera_dword_800CFE94[] = {0x0, 0x0, 0x0, 0x0};
const char camera_dword_800CFE98[] = {0x82, 0x1b, 0xd0, 0x6};
const char camera_dword_800CFE9C[] = {0x82, '6', 0x82, '5'};
const char camera_dword_800CFEA0[] = {0xc2, 0x1, 0x82, 0x4};
const char camera_dword_800CFEA4[] = {0x82, 'K', 0x81, 0xc};
const char camera_dword_800CFEA8[] = {0x81, 0x2, 0x81, 'J'};
const char camera_dword_800CFEAC[] = {0x81, '>', 0x81, 0x1b};
const char camera_dword_800CFEB0[] = {0x81, 'S', 0xd0, 0x3};
const char camera_dword_800CFEB4[] = {0x0, 0x0, 0x0, 0x0};
const char camera_dword_800CFEB8[] = {0x82, 'M', 0xd0, 0x6};
const char camera_dword_800CFEBC[] = {0x82, ')', 0x81, '\''};
const char camera_dword_800CFEC0[] = {0x81, 0xd, 0x81, '>'};
const char camera_dword_800CFEC4[] = {0x81, 0x1b, 0x81, 'S'};
const char camera_dword_800CFEC8[] = {0x81, '\'', 0x81, 0x17};
const char camera_dword_800CFECC[] = {0x81, 0x1f, 0xd0, 0x3};
const char camera_dword_800CFED0[] = {0x0, 0x0, 0x0, 0x0};
const char camera_dword_800CFED4[] = {0x82, 'M', 0xd0, 0x6};
const char camera_dword_800CFED8[] = {0x82, ')', 0x81, 0xc};
const char camera_dword_800CFEDC[] = {0x91, 0x7, 0x91, 0x8};
const char camera_dword_800CFEE0[] = {0x81, 0x17, 0x81, '>'};
const char camera_dword_800CFEE4[] = {0x81, 0x17, 0x81, 0x1f};
const char camera_dword_800CFEE8[] = {0xd0, 0x3, 0x0, 0x0};
const char camera_dword_800CFEEC[] = {0x82, '5', 0xc2, 0x9};
const char camera_dword_800CFEF0[] = {0xd0, 0x6, 0x82, '>'};
const char camera_dword_800CFEF4[] = {0xc2, '#', 0x82, '('};
const char camera_dword_800CFEF8[] = {0x81, 0x17, 0x81, '>'};
const char camera_dword_800CFEFC[] = {0x81, 0x19, 0x81, 0xb};
const char camera_dword_800CFF00[] = {0xc0, '?', 0x0, 0x0};
const char camera_dword_800CFF04[] = {0x91, 0xb, 0x90, '\''};
const char camera_dword_800CFF08[] = {0x81, 0xd, 0x81, 0x17};
const char camera_dword_800CFF0C[] = {0x81, '&', 0x81, 'H'};
const char camera_dword_800CFF10[] = {0x81, 'M', 0x81, 0x17};
const char camera_dword_800CFF14[] = {0x81, 0x4, 0x81, '\''};
const char camera_dword_800CFF18[] = {0x81, 0x19, 0x81, 0xb};
const char camera_dword_800CFF1C[] = {0xc0, '?', 0x0, 0x0};
const char camera_aFormatok_800CFF20[] = "FORMAT OK?";
const char camera_aOverwriteok_800CFF2C[] = "OVERWRITE OK?";

int SendLoadRequest(int req)
{
    camera_dword_800D0738 = req;
    printf("REQUEST %X\n", req);

    mts_slp_tsk();

    printf("RESULT %X\n", camera_dword_800D073C);
    return camera_dword_800D073C;
}

#pragma INCLUDE_ASM("asm/overlays/camera/camera_800C4D70.s")
void camera_800C4D70(void);

void StartLoadTask(int arg0)
{
    camera_dword_800D0730 = GV_AllocMemory(GV_NORMAL_MEMORY, 2048);
    if (camera_dword_800D0730 == NULL)
    {
        printf("NO MEMORY FOR STACK\n");
    }

    camera_dword_800D0728 = arg0;
    mts_start_task(MTSID_MEMORY_CARD, camera_800C4D70, camera_dword_800D0730 + 2048, 2048);
}

void move_coord_800C5388(int *arr, int len)
{
    int i;

    for (i = 0; i < len; i++, arr += 2)
    {
        arr[0] += arr[1];
    }
}

// Copy of menu_radio_do_file_mode_helper2_helper_8004A4C4
void camera_800C53B8(MenuPrim *prim, RadioFileModeStruElem *pElem)
{
    RadioFileModeUnk1 *pUnk;
    TextConfig         textConfig;

    pUnk = pElem->field_C_unk1;
    if (pElem->field_0 == 1)
    {
        move_coord_800C5388(&pUnk->field_8, 2);
        pUnk->field_18 = 0x3d482e;
    }
    textConfig.xpos = pUnk->field_8 >> 16;
    textConfig.ypos = pUnk->field_10 >> 16; // pUnk->field_10 / 65536 wouldn't match
    textConfig.flags = 0x12;
    textConfig.color = pUnk->field_18 | 0x66000000;

    _menu_number_draw_string2(prim, &textConfig, (char *)pUnk->field_4); // TODO: Fix cast
}

// Copy of menu_radio_do_file_mode_helper4_helper_8004A54C
void camera_800C5440(MenuPrim *prim, RadioFileModeStruElem *pElem)
{
    LINE_F2           *pPrim;
    RadioFileModeUnk1 *pUnk;

    pUnk = pElem->field_C_unk1;
    if (pElem->field_0 == 1)
    {
        move_coord_800C5388(&pUnk->field_4, 4);
    }

    if (pUnk->field_4 != pUnk->field_14 || pUnk->field_C != pUnk->field_1C)
    {
        _NEW_PRIM(pPrim, prim);

        LSTORE(pUnk->field_24, &pPrim->r0);
        pPrim->x0 = pUnk->field_4 >> 16;
        pPrim->y0 = pUnk->field_C >> 16;
        pPrim->x1 = pUnk->field_14 >> 16;
        pPrim->y1 = pUnk->field_1C >> 16; // pUnk->field_1C / 65536 wouldn't match
        setLineF2(pPrim);
        addPrim(prim->ot, pPrim);
    }
}

// duplicate of sub_8004A648
void camera_800C553C(MenuPrim *prim, RadioFileModeStruElem *pElem)
{
    RadioFileModeUnk1 *pUnk;
    int                x, y, w, h;
    TILE              *pTile;

    pUnk = pElem->field_C_unk1;
    if (pElem->field_0 == 1)
    {
        move_coord_800C5388(&pUnk->field_4, 4);
    }
    x = (pUnk->field_4 >> 16);
    y = (pUnk->field_C >> 16);
    w = pUnk->field_14 >> 16;
    h = pUnk->field_1C >> 16;
    x -= w / 2;
    y -= h / 2;

    _NEW_PRIM(pTile, prim);

    LSTORE(0x72A452, &pTile->r0);
    setTile(pTile);
    pTile->x0 = x;
    pTile->y0 = y;
    pTile->w = w;
    pTile->h = h;
    setSemiTrans(pTile, 0);
    addPrim(prim->ot, pTile);

    radio_draw_face_frame(prim, x, y, w, h);
    radio_draw_face_frame(prim, x, y, w, h);
}

// duplicate of menu_radio_do_file_mode_helper3_helper_8004A790
void camera_800C5684(MenuPrim *prim, RadioFileModeStruElem *pElem)
{
    RadioFileModeUnk1 *pUnk;

    pUnk = pElem->field_C_unk1;
    if (pElem->field_0 == 1)
    {
        move_coord_800C5388(&pUnk->field_4, 2);
    }

    *(short *)pUnk->field_14 = pUnk->field_4 >> 16; // TODO: Fix type of field_14
    *(short *)(pUnk->field_14 + 2) = pUnk->field_C >> 16; // pUnk->field_C / 65536 wouldn't match
    camera_800C714C(prim, (SELECT_INFO *)pUnk->field_14);
}

const char camera_aError_800CFF6C[] = "ERROR";
const char camera_aComplete_800CFF74[] = "COMPLETE";

// duplicate of init_file_mode_helper2_8004A800
// but with GV_AllocMemory(GV_NORMAL_MEMORY, ...)
// instead of GV_AllocMemory(0, ...)
void camera_800C56F4()
{
    int i;

    camera_dword_800D075C =
        (RadioFileModeStru_800ABB7C *)GV_AllocMemory(GV_NORMAL_MEMORY, sizeof(RadioFileModeStru_800ABB7C));
    if (camera_dword_800D075C == NULL)
    {
        printf("NO MEMORY FOR OBJ\n");
    }

    for (i = 0; i < 12; i++)
    {
        camera_dword_800D075C->field_0_array[i].field_0 = 0;
    }
}

const char camera_aDiscd_800CFF94[] = "DISC %d";
const char camera_aTime_800CFF9C[] = "TIME";
const char camera_aNewfileneeddblocks_800CFFA4[] = "NEW FILE [ NEED %d BLOCK%s ]";
const char camera_aS_800CFFC4[] = "S";
const char camera_dword_800CFFC8[] = "";
const char camera_aFreedblocks_800CFFCC[] = "FREE: %d BLOCK%s";

void camera_800C5750(void)
{
    GV_FreeMemory(GV_NORMAL_MEMORY, camera_dword_800D075C);
}

void camera_800C5778(int idx, int param_2, int param_3, int divisor, int idx2)
{
    RadioFileModeUnk2     *pUnk;
    RadioFileModeStruElem *pElem;

    pUnk = &camera_dword_800D075C->field_c0_array[idx];
    pElem = &camera_dword_800D075C->field_0_array[idx];

    pUnk->field_4 = camera_dword_800C3888[idx2];

    pElem->field_8_pFn = camera_800C53B8;
    pElem->field_C_unk1 = (RadioFileModeUnk1 *)pUnk;

    if (idx2 < 0)
    {
        pElem->field_0 = 0;
        return;
    }

    if (divisor <= 0)
    {
        pUnk->field_8 = param_2 * 65536;
        pUnk->field_10 = param_3 * 65536;
        pElem->field_0 = 2;
    }
    else
    {
        pUnk->field_C = (param_2 * 65536 - pUnk->field_8) / divisor;
        pUnk->field_14 = (param_3 * 65536 - pUnk->field_10) / divisor;
        pElem->field_0 = 1;
    }

    pUnk->field_18 = 0x748956;
    pElem->field_4 = divisor;
}

void camera_800C5898(int idx, int param_2, int param_3, int divisor, SELECT_INFO *field_14)
{
    RadioFileModeUnk1     *pUnk;
    RadioFileModeStruElem *pElem;

    pElem = &camera_dword_800D075C->field_0_array[idx];
    pUnk = &camera_dword_800D075C->field_220_unk1;

    pElem->field_8_pFn = camera_800C5684;
    pElem->field_C_unk1 = pUnk;

    if (divisor <= 0)
    {
        pUnk->field_4 = param_2 * 65536;
        pUnk->field_C = param_3 * 65536;
        pElem->field_0 = 2;
    }
    else
    {
        pUnk->field_8 = (param_2 * 65536 - pUnk->field_4) / divisor;
        pUnk->field_10 = (param_3 * 65536 - pUnk->field_C) / divisor;
        pElem->field_0 = 1;
    }

    pUnk->field_14 = (int)field_14;
    pElem->field_4 = divisor;
}

void camera_800C5970(int idx, int param_2, int param_3, int param_4, int param_5, int divisor) // duplicate of menu_radio_do_file_mode_helper4_8004AA68
{
    RadioFileModeUnk1     *pUnk;
    RadioFileModeStruElem *pElem;

    pElem = &camera_dword_800D075C->field_0_array[idx];

    // callers to this function use idx in range 5..8
    pUnk = &camera_dword_800D075C->field_130_array[idx - 5]; // TODO: really -5?

    pElem->field_8_pFn = camera_800C5440;
    pElem->field_C_unk1 = pUnk;
    if (divisor <= 0)
    {
        pUnk->field_4 = param_2 * 65536;
        pUnk->field_C = param_3 * 65536;
        pUnk->field_14 = param_4 * 65536;
        pUnk->field_1C = param_5 * 65536;
        pElem->field_0 = 2;
    }
    else
    {
        pUnk->field_8 = (param_2 * 65536 - pUnk->field_4) / divisor;
        pUnk->field_10 = (param_3 * 65536 - pUnk->field_C) / divisor;
        pUnk->field_18 = (param_4 * 65536 - pUnk->field_14) / divisor;
        pUnk->field_20 = (param_5 * 65536 - pUnk->field_1C) / divisor;
        pElem->field_0 = 1;
    }

    pUnk->field_24 = 0x3d482e;
    pElem->field_4 = divisor;
}

void camera_800C5AE8(int index)
{
    camera_dword_800D075C->field_0_array[index].field_0 = 0;
}

void camera_800C5B00(int param_1, int param_2, int param_3, int param_4, int divisor)
{
    RadioFileModeStruElem *pElem;
    RadioFileModeUnk1     *pUnk;

    pElem = &camera_dword_800D075C->field_0_array[11];
    pUnk = (RadioFileModeUnk1 *)&camera_dword_800D075C->field_220_unk1.field_18;

    pElem->field_8_pFn = camera_800C553C;
    pElem->field_C_unk1 = pUnk;

    if (divisor <= 0)
    {
        pUnk->field_4 = param_1 * 65536;
        pUnk->field_C = param_2 * 65536;
        pUnk->field_14 = param_3 * 65536;
        pUnk->field_1C = param_4 * 65536;
        pElem->field_0 = 2;
    }
    else
    {
        pUnk->field_8 = (param_1 * 65536 - pUnk->field_4) / divisor;
        pUnk->field_10 = (param_2 * 65536 - pUnk->field_C) / divisor;
        pUnk->field_18 = (param_3 * 65536 - pUnk->field_14) / divisor;
        pUnk->field_20 = (param_4 * 65536 - pUnk->field_1C) / divisor;
        pElem->field_0 = 1;
    }

    pElem->field_4 = divisor;
}

void camera_800C5C54(MenuPrim *prim) // duplicate of menu_radio_do_file_mode_helper6_8004AD40
{
    int                    i;
    RadioFileModeStruElem *pElem;

    pElem = camera_dword_800D075C->field_0_array;
    for (i = 0; i < 12; i++, pElem++)
    {
        if (pElem->field_0 != 0)
        {
            if (pElem->field_4 < 0)
            {
                pElem->field_4++;
            }
            else
            {
                pElem->field_8_pFn(prim, pElem);
                if (pElem->field_0 == 1 && --pElem->field_4 == 0)
                {
                    pElem->field_0 = 2;
                }
            }
        }
    }
}

void camera_800C5D2C(SPRT *sprt) // duplicate of menu/datasave.c: set_sprt_default
{
    LSTORE(0x80808080, &sprt->r0);
    setSprt(sprt);
    setClut(sprt, 960, 510);
}

// duplicate of init_radio_message_board_80040F74
// but with GV_AllocMemory(GV_NORMAL_MEMORY, ...)
// instead of GV_AllocMemory(0, ...)
// and with one font_set_color missing
void camera_800C5D54(MenuWork *work)
{
    KCB  local_kcb;
    KCB *allocated_kcb;

    if (work->field_214_font == NULL)
    {
        KCB *ptr_local_kcb = &local_kcb;

        GV_ZeroMemory(ptr_local_kcb, sizeof(KCB));
        ClearImage(&camera_dword_800C389C, 0, 0, 0);

        font_init_kcb(ptr_local_kcb, &camera_dword_800C389C, 960, 510);
        font_set_kcb(ptr_local_kcb, -1, -1, 0, 6, 2, 0);

        allocated_kcb = (KCB *)GV_AllocMemory(GV_NORMAL_MEMORY, font_get_buffer_size(ptr_local_kcb) + sizeof(KCB));
        font_set_buffer(ptr_local_kcb, allocated_kcb + 1);
        font_set_color(ptr_local_kcb, 0, 0x6739, 0);
        font_set_color(ptr_local_kcb, 1, 0x3bef, 0);
        font_set_color(ptr_local_kcb, 2, 0x3a4b, 0);
        // font_set_color(ptr_local_kcb, 3, 0x1094, 0);
        font_clut_update(ptr_local_kcb);

        work->field_214_font = allocated_kcb;
        memcpy(allocated_kcb, ptr_local_kcb, sizeof(KCB));

        camera_dword_800D0760 = NULL;
    }
}

// duplicate of drawCaption_8004AE3C
void drawCaption_800C5EB4(MenuWork *work, const char *caption)
{
    int  height;
    KCB *kcb;

    kcb = work->field_214_font;

    height = kcb->height;
    kcb->height = 14;
    font_clear(kcb);
    kcb->height = height;

    font_draw_string(kcb, 0, 0, caption, 0);
    font_update(kcb);
}

// duplicate of sub_8004AEA8
void camera_800C5F20(SELECT_INFO *info)
{
    int   top;
    int   i, y;
    int   count;
    int   x, val2;
    KCB  *kcb;
    char  mes[32];
    char *name;

    kcb = info->kcb;
    x = 0;
    font_clear(kcb);

    val2 = 14;
    y = val2;
    count = info->max_num - info->top;
    if (count > 6)
    {
        count = 6;
    }

    top = info->top;
    for (i = 0; i < count; i++, y += 14)
    {
        if (i == 4)
        {
            x = 128;
            y = val2;
        }

        name = info->menu[i + top].mes;
        if (name[0] != '\0')
        {
            camera_dword_800D072C->make_menu(mes, name);
            font_draw_string(kcb, x, y, mes, 2);
        }
    }

    font_draw_string(kcb, 0, 0, info->message, 0);
    font_update(kcb);
}

// duplicate of show_message_8004AFE4
void camera_800C6054(MenuWork *work, u_long *ot, SELECT_INFO *info)
{
    unsigned int xoff;
    SPRT        *pPrim;
    KCB         *kcb;

    kcb = work->field_214_font;

    NEW_PRIM(pPrim, work);

    camera_800C5D2C(pPrim);

    xoff = kcb->max_width;

    pPrim->y0 = 200;
    pPrim->v0 = 4;
    pPrim->w = 252;
    pPrim->h = 14;
    pPrim->u0 = 0;
    pPrim->x0 = 160 - xoff / 2;

    addPrim(ot, pPrim);
}

void camera_800C6110(MenuWork *work, u_long *ot, SELECT_INFO *info)
{
    TextConfig config;

    char saveid[16];
    char discnum[16];
    char newfile[32];
    char freeBlocksText[32];

    LINE_F2  *pLine;
    SPRT     *pSprt;
    TILE     *pTile;
    POLY_FT4 *pPoly;
    DR_TPAGE *pTpage;

    int          row;
    int          freeBlocksCount;
    int          rows;
    int          top;
    int          u;
    int          v;
    int          box_w;
    int          row_h;
    MENU_CURPOS *pos;
    MenuPrim    *prim;

    int tpage;
    int y;
    int i;
    int h;
    int x;

    u_int buf_x;
    u_int buf_y;

    int height, width;

    prim = work->prim;

    if (info->max_num == 0)
    {
        return;
    }

    buf_x = 0;
    top = info->top;
    rows = info->max_num - info->top;

    buf_y = 200;
    if (rows > 6)
    {
        rows = 6;
    }
    u = 0;
    v = 274;

    y = 80;

    width = 210;

    height = 18;
    if (info->open_count > 0)
    {
        if (--info->open_count >= 5)
        {
            return;
        }

        box_w = (4 - info->open_count) * (width / 4);
    }
    else
    {
        box_w = width;
    }

    if (info->field_18 > 0)
    {
        row_h = --info->field_18 * (height / 4);
    }
    else if (info->field_18 == 0)
    {
        row_h = 0;
    }
    else
    {
        row_h = height;
    }

    for (row = 0; row < rows; row++)
    {
        _NEW_PRIM(pTile, prim);
        LSTORE(0, &pTile->r0);

        setXY0(pTile, buf_x, buf_y);
        setWH(pTile, width, height);

        setTile(pTile);
        addPrim(prim->ot, pTile);

        tpage = 293;
        if (GV_Clock == 0)
        {
            tpage = 288;
        }

        _NEW_PRIM(pPoly, prim);
        LSTORE(0x80808080, &pPoly->r0);

        if ((top + row) == info->current)
        {
            h = height;
        }
        else
        {
            h = row_h;
        }

        pPoly->x0 = 160 - (box_w / 2);
        pPoly->y0 = y;

        pPoly->x1 = 160 - (box_w / 2) + box_w;
        pPoly->y1 = y;

        pPoly->x2 = 160 - (box_w / 2);
        pPoly->y2 = y + h;

        pPoly->x3 = 160 - (box_w / 2) + box_w;
        pPoly->y3 = y + h;

        setUVWH(pPoly, buf_x, buf_y, width, height);

        pPoly->tpage = tpage;

        setPolyFT4(pPoly);
        setSemiTrans(pPoly, 1);

        addPrim(prim->ot, pPoly);

        if (((top + row) == info->current) && (info->enable != 0))
        {
            camera_800C5B00(160, y + 9, info->height, 16, 2);
        }

        config.color = 0x66748956;
        config.flags = 0;
        y += h;

        if ((info->menu[top + row].num >= 0) && (info->menu[top + row].num < 16))
        {
            pos = &info->menu[top + row];

            if (pos->mes[0] == 'G')
            {
                config.xpos = buf_x + 178;
                config.ypos = buf_y + 3;
                sprintf(discnum, (char *)camera_aDiscd_800CFF94, ((pos->mes[5] - ('A' - 1)) >> 3) + 1);
                _menu_number_draw_string(prim, &config, discnum);
            }
            else
            {
                config.xpos = buf_x + 178;
                config.ypos = buf_y + 3;
                _menu_number_draw_string(prim, &config, camera_aTime_800CFF9C);
            }

            config.xpos = buf_x + 180;
            config.ypos = buf_y + 10;

            saveid[0] = pos->mes[1];
            saveid[1] = pos->mes[2];
            saveid[2] = ':';
            saveid[3] = pos->mes[3];
            saveid[4] = pos->mes[4];

            saveid[5] = 0;
            _menu_number_draw_string(prim, &config, saveid);
        }
        else
        {
            int blocksCount;

            config.ypos = buf_y + 8;
            config.flags = 0x2;
            config.xpos = buf_x + (box_w / 2);
            blocksCount = camera_dword_800D072C->blocks_count;
            sprintf(newfile, (char *)camera_aNewfileneeddblocks_800CFFA4, blocksCount, (blocksCount >= 2) ? camera_aS_800CFFC4 : camera_dword_800CFFC8);

            _menu_number_draw_string2(prim, &config, newfile);
        }

        if (row == 4)
        {
            u = 128;
            v = 274;
        }

        _NEW_PRIM(pSprt, prim);
        camera_800C5D2C(pSprt);

        setUV0(pSprt, u, v);
        setWH(pSprt, 128, 14);
        setXY0(pSprt, buf_x, buf_y + 5);

        addPrim(ot, pSprt);

        _NEW_PRIM(pTpage, prim);
        setDrawTPage(pTpage, 0, 1, getTPage(0, 1, 960, 256));
        addPrim(prim->ot, pTpage);

        v += 14;
    }

    x = -(box_w + 10) / 2;

    for (i = 0; i < 2; i++)
    {
        _NEW_PRIM(pLine, prim);

        pLine->x0 = pLine->x1 = x + 160;
        pLine->y0 = 78;
        pLine->y1 = y + 4;

        LSTORE(0x748956, &pLine->r0);

        setLineF2(pLine);
        setSemiTrans(pLine, 1);
        addPrim(prim->ot, pLine);

        x += 10 + box_w;
    }

    if (info->field_18 >= 0)
    {
        return;
    }

    freeBlocksCount = camera_dword_800D0748[camera_dword_800C3880]->free_blocks;

    if (camera_dword_800D0754->max_num == 1)
    {
        config.xpos = 160;
    }
    else if (camera_dword_800C3880 == 0)
    {
        config.xpos = 96;
    }
    else
    {
        config.xpos = 224;
    }

    config.ypos = 68;
    config.flags = 0x2;
    config.color = 0x66748956;

    sprintf(freeBlocksText, (char *)camera_aFreedblocks_800CFFCC, freeBlocksCount, (freeBlocksCount > 1) ? camera_aS_800CFFC4 : camera_dword_800CFFC8);
    _menu_number_draw_string2(prim, &config, freeBlocksText);

    /* Blinking effect. */
    if ((GV_Time % 32) > 10)
    {
        /* If the list scrolled up at least once, it means there are more
         * entries above the visible ones, so show the upper triangle. */
        if (top > 0)
        {
            menu_draw_triangle(work->prim, &camera_dword_800C38A4);
        }

        /* If there are more entries below the visible ones
         * (which are always six), show the lower triangle. */
        if ((top + 6) < info->max_num)
        {
            menu_draw_triangle(work->prim, &camera_dword_800C38B4);
        }
    }
}

void camera_800C68BC(char *arg0, char *arg1)
{
    strcpy(arg0, arg1 + 0xC);
}

void camera_800C68DC(void *ptr)
{
    printf("close info\n");

    if (ptr)
    {
        GV_FreeMemory(GV_NORMAL_MEMORY, ptr);
    }
}

void camera_800C6918(void **arg0, int arg1)
{
    void *temp_v0;

    if (*arg0 == NULL)
    {
        temp_v0 = GV_AllocMemory(GV_NORMAL_MEMORY, (arg1 * 0x24) + 0x24);
        *arg0 = temp_v0;
        if (temp_v0 == NULL)
        {
            printf("NO MEMORY FOR INFO\n");
        }
        printf("alloc info %X\n", (int)*arg0);
    }
}

// See also updateCurrentEntry_8004B9C4() in datasave.c
void updateCurrentEntry_800C6984(SELECT_INFO *info, int dir)
{
    short top;
    short newIndex;
    int   previousIndex;

    previousIndex = info->current;
    newIndex = info->current + dir;
    info->current = newIndex;
    if (newIndex < 0)
    {
        info->current = 0;
    }
    else if (newIndex >= info->max_num)
    {
        info->current = info->max_num - 1;
    }
    else
    {
        top = info->top;
        if (newIndex < top)
        {
            info->top = newIndex;
        }
        else if (newIndex >= (top + 6))
        {
            info->top = newIndex - 5;
        }
    }
    if (info->current != previousIndex)
    {
        GM_SeSet2(0, 0x3F, SE_MENU_CURSOR);
    }
    camera_800C5F20(info);
}

// duplicate of menu_radio_do_file_mode_helper12_8004BA80
int camera_800C6A40(MenuWork *work, MEMCARD *pMemcard, const char *param_3,
                    SELECT_INFO *info)
{
    MENU_CURPOS *pIter;
    MEMCARD_FILE       *pMcFile;
    int                  i;

    pIter = info->menu;

    strcpy(camera_dword_800C37F8, MGS_MemoryCardName);
    camera_dword_800C37F8[12] = camera_dword_800D072C->field_0[0];

    for (i = 0; i < pMemcard->file_count; i++)
    {
        pMcFile = &pMemcard->files[i];
        printf("FILE %s\n", pMcFile->name);

        if (strncmp(pMcFile->name, camera_dword_800C37F8, 13) == 0)
        {
            camera_800C68BC(pIter->mes, pMcFile->name);
            pIter->num = i;
            pIter++;
        }
    }

    if (camera_dword_800D0728 == 0 && pMemcard->free_blocks >= camera_dword_800D072C->blocks_count)
    {
        memcpy(pIter->mes, (char *)camera_dword_800CFFC8, 1);
        pIter->num = 16;
        pIter++;
    }

    info->kcb = work->field_214_font;
    info->max_num = pIter - info->menu;

    if (camera_dword_800D072C->field_0[0] != 71)
    {
        if (info->max_num && pIter[-1].num == 16)
        {
            info->current = info->max_num - 1;
        }
        else
        {
            info->current = 0;
        }
    }
    else if (camera_dword_800C342C == -1 || camera_dword_800C342C >= info->max_num)
    {
        if (camera_dword_800D0728 == 0 && info->max_num && pIter[-1].num == 16)
        {
            info->current = info->max_num - 1;
        }
        else
        {
            info->current = 0;
        }
    }
    else
    {
        info->current = camera_dword_800C342C;
    }

    info->top = 0;
    info->message = param_3;
    info->field_E = -1;
    info->xofs = 40;
    info->yofs = 40;
    info->open_count = 8;
    info->move_dir = 0;
    info->field_18 = -1;
    info->height = 240;
    info->enable = 1;
    updateCurrentEntry_800C6984(info, 0);
    return info->max_num != 0;
}

int camera_800C6CCC(GV_PAD *pad, int *pOut, SELECT_INFO *info)
{
    int newDir;
    int field_20;
    int press;
    int status;

    if (camera_dword_800C3434 != 0)
    {
        camera_dword_800C3434 = 0;
        pad->press |= PAD_CIRCLE;
    }
    else
    {
        status = pad->status;
        if (info->max_num != 0)
        {
            if (status & (PAD_DOWN | PAD_UP))
            {
                newDir = 1;
                if (status & PAD_UP)
                {
                    newDir = -1;
                }
                if (info->move_dir == newDir)
                {
                    if (--info->move_dir_delay < 0)
                    {
                        updateCurrentEntry_800C6984(info, newDir);
                        info->move_dir_delay = 2;
                    }
                }
                else
                {
                    updateCurrentEntry_800C6984(info, newDir);
                    info->move_dir_delay = 10;
                    info->move_dir = newDir;
                }
            }
            else
            {
                info->move_dir = 0;
            }
        }
    }

    press = pad->press;
    if (press & PAD_CIRCLE)
    {
        GM_SeSet2(0, 0x3F, SE_MENU_SELECT);
        if (info->max_num == 0)
        {
            *pOut = -1;
            return 1;
        }
        field_20 = info->menu[info->current].num;
        *pOut = field_20;
        if (camera_dword_800D072C->field_0[0] == 71)
        {
            if (field_20 < 16)
            {
                camera_dword_800C342C = info->current;
            }
            else
            {
                camera_dword_800C342C = -1;
            }
        }
        return 1;
    }
    if (press & PAD_CROSS)
    {
        GM_SeSet2(0, 0x3F, SE_MENU_EXIT);
        *pOut = info->field_E;
        return 1;
    }
    return 0;
}

const char *memory_card_names[] = {
    "MEMORY CARD 1",
    "MEMORY CARD 2",
};

const char camera_aNocard_800D003C[] = "NO CARD";
const char camera_aSaving_800D0044[] = "SAVING...";
const char camera_aNospace_800D0050[] = "NO SPACE";
const char camera_aPhotodata_800D005C[] = "PHOTO DATA";
const char camera_aLoading_800D0068[] = "LOADING...";
const char camera_aNofile_800D0074[] = "NO FILE";
const char camera_aSelectmemorycard_800D007C[] = "SELECT MEMORY CARD";

const char *option_names[] = {
    "YES",
    "NO"
};

const char camera_aPresstoexit_800D0098[] = "PRESS * TO EXIT";
const char camera_aResd_800D00A8[] = "Res %d\n";
const char camera_aPresstoselectmemorycard_800D00B0[] = "PRESS * TO SELECT MEMORY CARD";
const char camera_aEndsavemode_800D00D0[] = "END SAVE MODE\n";
const char camera_aEndstated_800D00E0[] = "END STATE %d\n";

// duplicate of menu_radio_do_file_mode_helper14_8004BE98
void camera_800C6E78(MenuWork *work, char *param_2, SELECT_INFO *info)
{
    MENU_CURPOS *infoChild;
    int                  idx, idx_copy;
    int                  memoryCardNo;
    int                  bit;
    int                  minusOne;

    infoChild = info->menu;
    idx = -1;
    for (memoryCardNo = 0; memoryCardNo < 2; memoryCardNo++)
    {
        int *new_var;
        new_var = &camera_dword_800C3884;
        bit = 1;
        bit <<= memoryCardNo;

        if (*new_var & bit)
        {
            strcpy(infoChild->mes, memory_card_names[memoryCardNo]);
            infoChild->num = memoryCardNo;
            if (memoryCardNo == camera_dword_800C3430)
            {
                idx = infoChild - info->menu;
            }
            infoChild++;
        }
    }

    idx_copy = idx;
    if (infoChild == info->menu)
    {
        memcpy(&info->menu[0].mes, camera_aNocard_800D003C, 8);
        infoChild->num = 2;
        infoChild = &info->menu[1];
    }

    info->kcb = work->field_214_font;
    info->max_num = infoChild - info->menu;

    if (idx_copy < 0)
    {
        idx_copy = 0;
    }

    minusOne = -1;
    do {} while (0);

    info->xofs = 160;
    info->yofs = 100;
    info->current = idx_copy;
    info->top = 0;
    info->message = param_2;
    info->field_E = minusOne;
    info->width = 128;
    info->field_18 = minusOne;
    info->open_count = 4;
    info->height = 128;
    info->enable = 1;
    info->move_dir = 0;
}

// duplicate of menu_radio_do_file_mode_helper15_8004C04C, but with one missing line
void camera_800C703C(MenuWork *work, const char **srcs, int cnt, int field_4, const char *field_20,
                     SELECT_INFO *info)
{
    KCB                 *kcb;
    const char          *src;
    int                  i;
    MENU_CURPOS *dest;

    dest = info->menu;
    for (i = 0; i < cnt; i++, dest++)
    {
        src = srcs[i];
        strcpy(dest->mes, src);
        dest->num = i;
    }

    kcb = work->field_214_font;

    info->max_num = dest - info->menu;
    info->current = field_4;
    info->top = 0;
    info->message = field_20;
    info->field_E = 1;
    info->xofs = 160;
    info->move_dir = 0;
    info->enable = 1;
    info->yofs = 128;
    info->width = 64;
    info->height = 32;
    // info->field_16 = 4;
    info->kcb = kcb;
}

// duplicate of menu_radio_do_file_mode_helper16_8004C164
void camera_800C714C(MenuPrim *prim, SELECT_INFO *info)
{
    int        i;
    int        xpos, ypos;
    TextConfig textConfig;

    textConfig.flags = 0x12;
    if (info->enable != 0)
    {
        textConfig.color = 0x66748956;
    }
    else
    {
        textConfig.color = 0x663d482e;
    }
    textConfig.xpos = info->xofs;
    textConfig.ypos = info->yofs;
    _menu_number_draw_string2(prim, &textConfig, info->message);
    if (info->max_num == 1)
    {
        xpos = info->xofs;
    }
    else
    {
        xpos = info->xofs - info->width / 2;
    }
    for (i = 0; i < info->max_num; i++, xpos += info->width)
    {
        textConfig.xpos = xpos;
        ypos = info->yofs;
        textConfig.ypos = ypos + 12;

        if (i == info->current)
        {
            textConfig.color = 0x66748956;
            if (info->enable != 0)
            {
                ypos += 16;
                camera_800C5B00(textConfig.xpos, ypos, info->height, 12, 2);
            }
        }
        else
        {
            textConfig.color = 0x663d482e;
        }
        _menu_number_draw_string2(prim, &textConfig, info->menu[i].mes);
    }
}

int camera_800C72CC(GV_PAD *pad, int *pOut, SELECT_INFO *info)
{
    int status;
    int press;

    status = pad->status;
    if (info->max_num >= 2)
    {
        if (status & PAD_LEFT)
        {
            if (info->current != 0)
            {
                GM_SeSet2(0, 0x3F, SE_MENU_CURSOR);
                info->current = 0;
            }
        }
        else if ((status & PAD_RIGHT) && info->current == 0)
        {
            GM_SeSet2(0, 0x3F, SE_MENU_CURSOR);
            info->current = 1;
        }
    }

    press = pad->press;
    if (press & PAD_CIRCLE)
    {
        *pOut = info->menu[info->current].num;
        GM_SeSet2(0, 0x3F, SE_MENU_SELECT);
        return 1;
    }

    if (press & PAD_CROSS)
    {
        GM_SeSet2(0, 0x3F, SE_MENU_EXIT);
        *pOut = info->field_E;
        return 1;
    }

    return 0;
}

int camera_800C73E4(MenuWork *work, GV_PAD *pPad)
{
    TextConfig   textConfig1, textConfig2;
    int          res1, res2, res3;
    const char **captions;
    SELECT_INFO *info;
    int          xpos;
    int          divisor;
    int          ypos;
    unsigned int flags;
    DR_TPAGE    *tpage;
    u_long      *ot;
    int          flagsExtracted;

    ot = work->prim->ot;
    if (camera_dword_800D0728 == 0)
    {
        captions = camera_dword_800C3810;
        camera_dword_800C3888[0] = camera_dword_800D072C->field_4_name;
        camera_dword_800C3888[1] = camera_aSaving_800D0044;
        camera_dword_800C3888[3] = camera_aNospace_800D0050;
    }
    else
    {
        captions = camera_dword_800C3840;
        camera_dword_800C3888[0] = camera_aPhotodata_800D005C;
        camera_dword_800C3888[1] = camera_aLoading_800D0068;
        camera_dword_800C3888[3] = camera_aNofile_800D0074;
    }
    switch (camera_dword_800D0764)
    {
    case 0:
        sub_80048124();
        camera_dword_800D0768 = 0;
        camera_800C5D54(work);
        font_set_color(work->field_214_font, 1, 0x19F2, 0);
        font_clut_update(work->field_214_font);
        camera_dword_800D0764 = 1;
        camera_dword_800D076C = NULL;
        camera_dword_800D0758 = NULL;
        camera_dword_800D0754 = NULL;
        camera_dword_800D0750 = NULL;
        camera_800C5778(0, 160, 100, 0, 0);
        camera_800C5B00(160, 0x67, 0x60, 0xC, 0);
        GM_SeSet2(0, 0x3F, SE_MENU_SELECT);
        camera_dword_800C3434 = 0;
        camera_dword_800C3880 = -1;
        break;
    case 1:
        camera_800C5778(3, 160, 0x80, 0, -1);
        flags = camera_dword_800D0738;
        if (flags == 0)
        {
            break;
        }
        if (flags == 0xC1000001)
        {
            if (camera_dword_800D0728 == 0)
            {
                strcpy(camera_dword_800D0750->menu[camera_dword_800D0750->current].mes,
                       camera_dword_800C37F8 + 0xc);
                camera_dword_800D0750->menu[camera_dword_800D0750->current].num = 0;
                camera_800C5F20(camera_dword_800D0750);
            }
            camera_800C5778(2, 160, 0x80, 0, 2);
        }
        if (flags == 0x1000009)
        {
            camera_800C5778(2, 160, 0x80, 0, 1);
            camera_800C5970(8, 160, 0x6E, 160, 0x7A, 0);
            camera_800C5B00(160, 0x83, 0x60, 0xC, 4);
        }
        if (flags & 0x04000000)
        {
            camera_800C5778(2, 160, 0x80, 0, 4);
            camera_800C5B00(160, 0x83, 0x60, 0xC, 4);
        }
        if (flags & 0x01000000)
        {
            drawCaption_800C5EB4(work, captions[(unsigned char)camera_dword_800D0738]);
            camera_dword_800D0768 = 0xF;
        }
        if (flags & 0x40000000)
        {
            camera_dword_800D0764 = 2;
            camera_dword_800D0768 = 1;
        }
        else if (flags & 0x20000000)
        {
            camera_dword_800D0768 = 0;
            switch ((unsigned char)camera_dword_800D0738)
            {
            case 0:
                camera_dword_800D0764 = 4;
                camera_800C6918((void **)&camera_dword_800D0750, 0x11);
                camera_dword_800D076C = camera_dword_800D0750;
                if (camera_800C6A40(work, camera_dword_800D0748[camera_dword_800C3880], camera_dword_800CFFC8,
                                    camera_dword_800D0750) == 0)
                {
                    drawCaption_800C5EB4(work, captions[4]);
                    camera_dword_800D0768 = 1;
                    camera_800C5778(3, 160, 0x80, 0, 3);
                    camera_800C5B00(160, 0x83, 0x60, 0xC, 4);
                    camera_dword_800D0734 = 3;
                }
                if (camera_dword_800D0754 == NULL)
                {
                    camera_800C6918((void **)&camera_dword_800D0754, 3);
                    camera_800C6E78(work, (char *)camera_aSelectmemorycard_800D007C, camera_dword_800D0754);
                    divisor = -4;
                    camera_dword_800D0754->enable = 0;
                }
                else
                {
                    divisor = 4;
                }
                camera_800C5778(0, 0x40, 0x18, 4, 0);
                camera_800C5898(4, 160, 0x28, divisor, camera_dword_800D0754);
                camera_800C5970(5, 0x6C, 0x1A, 160, 0x1A, divisor);
                camera_800C5970(6, 160, 0x1A, 160, 0x24, divisor);
                info = camera_dword_800D0754;
                if (camera_dword_800D0754->max_num == 1)
                {
                    xpos = info->xofs;
                }
                else
                {
                    xpos = info->xofs - info->width / 2;
                    if (info->current == 1)
                    {
                        xpos += info->width;
                    }
                }

                if (camera_dword_800D076C->max_num == 0)
                {
                    xpos = info->xofs;
                    ypos = 0x7A;
                }
                else
                {
                    ypos = 0x40;
                }
                camera_800C5970(7, xpos, 0x3C, xpos, ypos, -4);
                camera_800C5AE8(8);
                break;
            case 1:
                if (camera_dword_800D0754 != NULL)
                {
                    divisor = 4;
                }
                else
                {
                    divisor = -4;
                }
                if (camera_dword_800D0750 != NULL)
                {
                    camera_800C68DC(camera_dword_800D0750);
                    camera_dword_800D0750 = NULL;
                }
                camera_800C6918((void **)&camera_dword_800D0754, 3);
                camera_dword_800D076C = camera_dword_800D0754;
                camera_800C6E78(work, (char *)camera_aSelectmemorycard_800D007C, camera_dword_800D0754);
                camera_dword_800D0764 = 3;
                camera_800C5778(0, 160, 0x18, 4, 0);
                camera_800C5898(4, 160, 100, divisor, camera_dword_800D0754);
                camera_800C5970(5, 160, 0x1A, 160, 0x1A, divisor);
                camera_800C5970(6, 160, 0x20, 160, 0x60, divisor);
                camera_800C5AE8(7);
                camera_800C5AE8(8);
                break;
            }
        }
        else if (flags & 0x10000000)
        {

            flagsExtracted = ((flags >> 20) ^ 1);
            flagsExtracted &= 1;
            camera_dword_800D0764 = 5;
            camera_800C6918((void **)&camera_dword_800D0758, 2);
            camera_dword_800D076C = camera_dword_800D0758;
            camera_800C703C(work, option_names, 2, flagsExtracted,
                            camera_dword_800C3878[(unsigned char)camera_dword_800D0738], camera_dword_800D0758);
            drawCaption_800C5EB4(work, camera_dword_800C3870[(unsigned char)camera_dword_800D0738]);
            camera_dword_800D0768 = 1;
        }
        else if ((int)flags < 0)
        {
            camera_dword_800D0764 = 6;
            camera_dword_800D0738 = 0;
            mts_wup_tsk(MTSID_MEMORY_CARD);
        }
        else
        {
            camera_dword_800D0764 = 1;
            camera_dword_800D0738 = 0;
            mts_wup_tsk(MTSID_MEMORY_CARD);
        }
        break;
    case 2:
        if (pPad->press & (PAD_TRIANGLE | PAD_CROSS | PAD_SQUARE | PAD_CIRCLE))
        {
            camera_dword_800D0768 = 0;
            if (camera_dword_800D0738 < 0)
            {
                camera_dword_800D0764 = 6;
            }
            else
            {
                camera_dword_800D0764 = 1;
            }
            camera_dword_800D0738 = 0;
            mts_wup_tsk(MTSID_MEMORY_CARD);
            camera_800C5778(3, 160, 0x80, 0, -1);
            camera_800C5778(2, 160, 0x80, 0, -1);
        }
        else
        {
            draw_radio_wait_mark(work, ot);
        }
        break;
    case 3:
        if (camera_dword_800C3884 & 0x80)
        {
            camera_800C6E78(work, (char *)camera_aSelectmemorycard_800D007C, camera_dword_800D0754);
            camera_dword_800C3884 &= ~0x80;
        }
        textConfig1.xpos = 160;
        textConfig1.ypos = 0xC8;
        textConfig1.flags = 0x12;
        textConfig1.color = 0x66748956;
        _menu_number_draw_string2(work->prim, &textConfig1, camera_aPresstoexit_800D0098);
        if (camera_800C72CC(pPad, &res1, camera_dword_800D0754) != 0)
        {
            printf((char *)camera_aResd_800D00A8, res1);
            camera_dword_800D0738 = 0;
            camera_dword_800D0764 = 1;
            camera_dword_800D0768 = 0;
            camera_dword_800D0754->enable = 0;
            camera_dword_800D073C = res1;
        }
        break;
    case 5:
        if (camera_800C72CC(pPad, &res2, camera_dword_800D0758) != 0)
        {
            printf((char *)camera_aResd_800D00A8, res2);
            camera_dword_800D0758->enable = 0;
            if (res2 == -1)
            {
                camera_800C5AE8(8);
            }
            camera_dword_800D0738 = 0;
            camera_dword_800D073C = res2;
            mts_wup_tsk(MTSID_MEMORY_CARD);
            camera_dword_800D0764 = 1;
            camera_dword_800D0768 = 0;
        }
        else
        {
            camera_800C714C(work->prim, camera_dword_800D076C);
            if (camera_dword_800D0750 != NULL)
            {
                camera_800C5970(8, 160, 0x6E, 160, 0x7A, 0);
            }
        }
        break;
    case 4:
        if (camera_dword_800D0750->max_num != 0)
        {
            textConfig2.xpos = 160;
            textConfig2.ypos = 0xC8;
            textConfig2.flags = 0x12;
            textConfig2.color = 0x66748956;
            _menu_number_draw_string2(work->prim, &textConfig2, camera_aPresstoselectmemorycard_800D00B0);
        }
        if (camera_800C6CCC(pPad, &res3, camera_dword_800D0750) != 0)
        {
            printf((char *)camera_aResd_800D00A8, res3);
            camera_dword_800D0750->enable = 0;
            if (res3 == -1)
            {
                camera_800C68DC(camera_dword_800D0750);
                camera_dword_800D0750 = NULL;
            }
            else
            {
                camera_dword_800D0750->field_18 = 4;
            }
            camera_dword_800D073C = res3;
            if (camera_dword_800D0764 == 4)
            {
                camera_dword_800D0738 = 0;
                mts_wup_tsk(MTSID_MEMORY_CARD);
            }
            camera_dword_800D0764 = 1;
            camera_dword_800D0768 = 0;
        }
        break;
    case 6:
        if (mts_get_task_status(MTSID_MEMORY_CARD) == 0)
        {
            printf((char *)camera_aEndsavemode_800D00D0);
            camera_800C68DC(camera_dword_800D0750);
            camera_800C68DC(camera_dword_800D0754);
            camera_800C68DC(camera_dword_800D0758);
            camera_800C5750();
            GV_FreeMemory(GV_NORMAL_MEMORY, camera_dword_800D0730);
            GM_Result = camera_dword_800D0734;
            printf((char *)camera_aEndstated_800D00E0, GM_Result);
            if (camera_dword_800D0728 != 2)
            {
                font_set_color(work->field_214_font, 1, 0x3BEF, 0);
                return 1;
            }
            return 2;
        }
        break;
    }
    if (camera_dword_800D0768 >= 2)
    {
        camera_dword_800D0768--;
    }
    else if (camera_dword_800D0768 > 0)
    {
        camera_800C6054(work, ot, camera_dword_800D076C);
    }
    NEW_PRIM(tpage, work);
    setDrawTPage(tpage, 0, 1, getTPage(0, 1, 960, 256));
    addPrim(ot, tpage);
    if (camera_dword_800D0750 != NULL)
    {
        camera_800C6110(work, ot, camera_dword_800D0750);
    }
    camera_800C5C54(work->prim);
    return 0;
}

void camera_800C7FF4(int code, char **pAreaNameForMenu, char **pAreaNameForSaveData)
{
    int i;

    if (code == 0)
    {
        *pAreaNameForMenu = "NO PLACE";
        *pAreaNameForSaveData = "\x81\x40";
    }

    GCL_SetArgTop((unsigned char *)camera_dword_800D0770);

    for (i = 0; i < code; i++)
    {
        if (GCL_NextStr() == 0)
        {
            return;
        }
        *pAreaNameForMenu = GCL_GetString((char *)GCL_NextStr());
        if (camera_dword_800D0774 > 0 && camera_dword_800D0728 == 0)
        {
            *pAreaNameForSaveData = GCL_GetString((char *)GCL_NextStr());
        }
    }
}

char camera_dword_800C38D4[] = "\x82\x63\x82\x8F\x82\x83\x82\x8B"; /* Ｄｏｃｋ */

void camera_800C80E4(char *out, MEMCARD *unused, int hours, int minutes)
{
    char  playTime[11];
    char *discard;
    char *areaName;

    playTime[0] = 0x82;
    playTime[1] = (hours / 10) + 0x4F;
    playTime[2] = 0x82;
    playTime[3] = (hours % 10) + 0x4F;
    playTime[4] = 0x81;
    playTime[5] = 0x46;
    playTime[6] = 0x82;
    playTime[7] = (minutes / 10) + 0x4F;
    playTime[8] = 0x82;
    playTime[9] = (minutes % 10) + 0x4F;
    playTime[10] = '\0';

    if (camera_dword_800D0774 == 0)
    {
        camera_800C7FF4(1, &discard, &areaName);
        areaName = camera_dword_800C38D4;
    }
    else
    {
        camera_800C7FF4(camera_dword_800D0774, &discard, &areaName);
    }

    sprintf(out, "%s%s%s%s%s", "\x82\x6c\x82\x66\x82\x72\x81\xe7", "\x81\x40", playTime, "\x81\x40", areaName);
}

void camera_800C8208(char *out, char *in)
{
    sprintf(out, "PHOTO %02d\n", in[6] - 0x40);
}

void jpegcam_initSaveBuffer_800C8234(char *arg0)
{
    int chunkSize;
    int totalSavedSize = 0x100;
    char *buff = arg0;

    GM_SaveCount++;

    while (1)
    {
        chunkSize = GCL_MakeSaveFile(buff);
        totalSavedSize += chunkSize;
        if (totalSavedSize + chunkSize > MEMCARD_BLOCK_SIZE)
        {
            break;
        }
        buff += chunkSize;
        printf("*");
    }
}

void camera_800C82B0(DATA_INFO *arg0, int arg1)
{
    camera_dword_800D0764 = 0;
    camera_dword_800D072C = arg0;
    camera_800C56F4();
    StartLoadTask(arg1);
}


DATA_INFO save_data_info = {
    {0x43, 0x00},
    0,
    1,
    "SAVE DATA",
    camera_800C80E4,
    camera_800C8208,
    jpegcam_initSaveBuffer_800C8234,
};

void camera_800C82EC(void)
{
    camera_800C82B0(&save_data_info, 1);
}

void camera_800C8314(MenuPrim *prim, CINFO *caption)
{
    DR_TPAGE *tpage;

    _NEW_PRIM(tpage, prim);
    setlen(tpage, 1);
    tpage->code[0] = 0xE100061F | ((caption->flag >> 3) & 0x60);
    addPrim(prim->ot, tpage);
}

char camera_dword_800C38F4[] = {
    '.', 2,
    '@', 2,
    ':', 2,
    '_', 4,
    '!', 2,
    '?', 6,
    '+', 6,
    '-', 6,
    '/', 6,
    '*', 6,
    '{', 3,
    '}', 3,
    '\0', 0
};

void camera_800C838C(MenuPrim *prim, CINFO *caption, char *str)
{
    SPRT   *sprt;
    u_long *ot;
    int     x;
    int     color;
    int     c;
    int     u, v, w;
    char   *tbl;

    x = caption->x;
    ot = prim->ot;
    color = caption->color;

    for (; *str; str++)
    {
        c = *str | 0x20;

        if ((unsigned int)(c - '0') < 10)
        {
            u = (c - '0') * 8;
            v = 0xF8;
            w = 9;
        }
        else if ((unsigned int)(c - 'a') < 26)
        {
            if (c == 'i')
            {
                x += 3;
                u = 0x40;
                v = 0xF2;
                w = 6;
            }
            else
            {
                u = (c - 'a') * 8;
                v = 0xF2;
                w = 9;
            }
        }
        else if (c == ' ')
        {
            x += 9;
            continue;
        }
        else
        {
            u = 0;
            for (tbl = (char *)&camera_dword_800C38F4;; tbl += 2, u += 8)
            {
                if (*tbl == c)
                {
                    if (c == '!' || c == ':' || c == '[' || c == ']')
                    {
                        x += 3;
                        u += 0x50;
                        v = 0xF8;
                        w = 6;
                    }
                    else
                    {
                        u += 0x50;
                        v = 0xF8;
                        w = 9;
                    }
                    break;
                }
            }
        }

        _NEW_PRIM(sprt, prim);
        *sprt = camera_sprt_800D0780;
        *(int *)&sprt->r0 = color;
        sprt->x0 = x;
        sprt->y0 = caption->y;
        sprt->u0 = u;
        sprt->v0 = v;
        x += w;
        addPrim(ot, sprt);
    }
}

void camera_800C8554(CINFO *caption, int x, int y, int flag)
{
    caption->x = x;
    caption->y = y;
    caption->flag = flag;
}

/* TODO: not SELECT_INFO */
void camera_800C8564(MenuPrim *prim, CINFO *caption, char *arg2)
{
    char sp10[64];

    sprintf(sp10, arg2);
    camera_800C838C(prim, caption, sp10);
    camera_800C8314(prim, caption);
}

void camera_800C85B8(CINFO *caption, int r, int g, int b)
{
    caption->color = r | (g << 8) | (b << 16) | (GPU_CODE_SPRT << 24);
}

void camera_800C85D8(void)
{
    short sp0[4];
    SPRT *sprt;

    // Let's waste cycles by puting unused stuff on stack:
    sp0[0] = 976;
    sp0[1] = 511;
    sp0[2] = 16;
    sp0[3] = 1;

    sprt = &camera_sprt_800D0780;
    LSTORE(0x80808080, &sprt->r0);
    setUV0(sprt, 0, 242);
    setWH(sprt, 8, 6);
    setSprt(sprt);
    setClut(sprt, 976, 511);
}

void camera_800C864C(Work *work)
{
    int i;

    for (i = 3; i >= 0; i--)
    {
        work->z_image[i] = 0;
    }

    for (i = 8; i >= 0; i--)
    {
        work->z_cur[i] = 0;
    }

    for (i = 0x19; i >= 0; i--)
    {
        work->z[i] = 0;
    }
}

void camera_800C869C(Work *work)
{
    int i;

    for (i = 8; i >= 0; i--)
    {
        work->z_cur[i] = 0;
    }
}

void camera_800C86BC(Work *work, int x, int y, int w, int h, int color, int unused)
{
    POLY_FT4 *p;
    int i;
    int xl0, xl1, xr0, xr1, yt0, yt1, yb0, yb1;
    int xw, yh;

    p = work->pol_cur;
    for (i = 0; i < 9; i++)
    {
        work->z_cur[i] = 0x400;
        setRGB0(&p[i], color, color, color);
    }

    xw = x + w;
    yh = y + h;
    xl0 = x - 6;   xl1 = x + 2;
    yt0 = y - 6;   yt1 = y + 2;
    xr0 = xw - 2;  xr1 = xw + 6;
    yb0 = yh - 2;  yb1 = yh + 6;

    /* corners */
    setXY4(&p[0], xl0, yt0, xl1, yt0, xl0, yt1, xl1, yt1);
    setXY4(&p[1], xr0, yt0, xr1, yt0, xr0, yt1, xr1, yt1);
    setXY4(&p[2], xl0, yb0, xl1, yb0, xl0, yb1, xl1, yb1);
    setXY4(&p[3], xr0, yb0, xr1, yb0, xr0, yb1, xr1, yb1);
    /* edges */
    setXY4(&p[4], xl1, yt0, xr0, yt0, xl1, yt1, xr0, yt1);
    setXY4(&p[5], xl1, yb0, xr0, yb0, xl1, yb1, xr0, yb1);
    setXY4(&p[6], xl0, yt1, xl1, yt1, xl0, yb0, xl1, yb0);
    setXY4(&p[7], xr0, yt1, xr1, yt1, xr0, yb0, xr1, yb0);
    /* center */
    setXY4(&p[8], xl1, yt1, xr0, yt1, xl1, yb0, xr0, yb0);
}

void camera_800C884C(Work *work, int x, int y, int w, int h, int color, int unused)
{
    POLY_FT4 *p;
    int i;
    int xl0, xl1, xr0, xr1, yt0, yt1, yb0, yb1;
    int xw, yh;

    p = work->pol_cur;
    for (i = 0; i < 9; i++)
    {
        work->z_cur[i] = 0x200;
        setRGB0(&p[i], color, color, color);
    }

    xw = x + w;
    yh = y + h;
    xl0 = x - 6;   xl1 = x + 2;
    yt0 = y - 6;   yt1 = y + 2;
    xr0 = xw - 2;  xr1 = xw + 6;
    yb0 = yh - 2;  yb1 = yh + 6;

    /* corners */
    setXY4(&p[0], xl0, yt0, xl1, yt0, xl0, yt1, xl1, yt1);
    setXY4(&p[1], xr0, yt0, xr1, yt0, xr0, yt1, xr1, yt1);
    setXY4(&p[2], xl0, yb0, xl1, yb0, xl0, yb1, xl1, yb1);
    setXY4(&p[3], xr0, yb0, xr1, yb0, xr0, yb1, xr1, yb1);
    /* edges */
    setXY4(&p[4], xl1, yt0, xr0, yt0, xl1, yt1, xr0, yt1);
    setXY4(&p[5], xl1, yb0, xr0, yb0, xl1, yb1, xr0, yb1);
    setXY4(&p[6], xl0, yt1, xl1, yt1, xl0, yb0, xl1, yb0);
    setXY4(&p[7], xr0, yt1, xr1, yt1, xr0, yb0, xr1, yb0);
    /* center */
    setXY4(&p[8], xl1, yt1, xr0, yt1, xl1, yb0, xr0, yb0);
}

void camera_800C89DC(Work *work)
{
    POLY_FT4 *p = work->pol_image;
    int counter = work->time;
    int rgb;

    if (counter < 31)
    {
        return;
    }

    if (counter < 47)
    {
        work->z_image[3] = 0x100;
        rgb = (counter - 30) * 255 / 16;
        p[3].r0 = rgb;
        p[3].g0 = rgb;
        p[3].b0 = rgb;
        return;
    }
    if (counter < 75)
    {
        work->z_image[2] = 0;
        work->ghost_num = 0;
        work->z[2] = 0x200;
        work->z[3] = 0x200;
        work->z[4] = 0x200;
        work->z[25] = NULL;
        work->z[22] = NULL;
        return;
    }
    if (counter < 91)
    {
        rgb = 0xFF - (counter - 74) * 255 / 16;
        p[3].r0 = rgb;
        p[3].g0 = rgb;
        p[3].b0 = rgb;
        return;
    }

    work->field_28 = 3;
    work->field_2C = 0;
    work->time = 0;
    camera_800C86BC(work, -0x90, 0x5A, 0x70, 0xC, 0xFF, 0);
}

void camera_800C8AD4(Work *work)
{
    int status;
    int press;
    int changed;
    int action;
    int i;

    status = work->pad->status;
    press = work->pad->press;
    if (status != 0)
    {
        if (work->field_49C0 == 0)
        {
            if (press & PAD_CIRCLE)
            {
                work->field_49C4 = 4;
                work->field_49C0 = 6;
            }
            else if (press & PAD_CROSS)
            {
                work->field_49C4 = 5;
                work->field_49C0 = 6;
            }
            else if (press & PAD_RIGHT)
            {
                work->field_49C4 = 2;
                work->field_49C0 = 6;
            }
            else if (press & PAD_LEFT)
            {
                work->field_49C4 = 3;
                work->field_49C0 = 6;
            }
            else if (press & PAD_UP)
            {
                work->field_49C4 = 0;
                work->field_49C0 = 6;
            }
            else if (press & PAD_DOWN)
            {
                work->field_49C4 = 1;
                work->field_49C0 = 6;
            }
            else if (status & PAD_RIGHT)
            {
                work->field_49C4 = 2;
                work->field_49C0 = 1;
            }
            else if (status & PAD_LEFT)
            {
                work->field_49C4 = 3;
                work->field_49C0 = 1;
            }
            else if (status & PAD_UP)
            {
                work->field_49C4 = 0;
                work->field_49C0 = 1;
            }
            else if (status & PAD_DOWN)
            {
                work->field_49C4 = 1;
                work->field_49C0 = 1;
            }
        }
        else
        {
            switch (work->field_49C4)
            {
            case 4:
                if (status & PAD_RIGHT)
                {
                    work->field_49C4 = 2;
                    work->field_49C0 = 1;
                }
                else if (status & PAD_LEFT)
                {
                    work->field_49C4 = 3;
                    work->field_49C0 = 1;
                }
                else if (status & PAD_UP)
                {
                    work->field_49C4 = 0;
                    work->field_49C0 = 1;
                }
                else if (status & PAD_DOWN)
                {
                    work->field_49C4 = 1;
                    work->field_49C0 = 1;
                }
                else
                {
                    work->field_49C0 = 0;
                }
                break;
            case 5:
                if (status & PAD_RIGHT)
                {
                    work->field_49C4 = 2;
                    work->field_49C0 = 1;
                }
                else if (status & PAD_LEFT)
                {
                    work->field_49C4 = 3;
                    work->field_49C0 = 1;
                }
                else if (status & PAD_UP)
                {
                    work->field_49C4 = 0;
                    work->field_49C0 = 1;
                }
                else if (status & PAD_DOWN)
                {
                    work->field_49C4 = 1;
                    work->field_49C0 = 1;
                }
                else
                {
                    work->field_49C0 = 0;
                }
                break;
            case 0:
                if (status & PAD_UP)
                {
                    work->field_49C0++;
                }
                else if (status & PAD_RIGHT)
                {
                    work->field_49C4 = 2;
                    work->field_49C0 = 1;
                }
                else if (status & PAD_LEFT)
                {
                    work->field_49C4 = 3;
                    work->field_49C0 = 1;
                }
                else if (status & PAD_DOWN)
                {
                    work->field_49C4 = 1;
                    work->field_49C0 = 1;
                }
                else
                {
                    work->field_49C0 = 0;
                }
                break;
            case 1:
                if (status & PAD_DOWN)
                {
                    work->field_49C0++;
                }
                else if (status & PAD_RIGHT)
                {
                    work->field_49C4 = 2;
                    work->field_49C0 = 1;
                }
                else if (status & PAD_LEFT)
                {
                    work->field_49C4 = 3;
                    work->field_49C0 = 1;
                }
                else if (status & PAD_UP)
                {
                    work->field_49C4 = 0;
                    work->field_49C0 = 1;
                }
                else
                {
                    work->field_49C0 = 0;
                }
                break;
            case 2:
                if (status & PAD_RIGHT)
                {
                    work->field_49C0++;
                }
                else if (status & PAD_LEFT)
                {
                    work->field_49C4 = 3;
                    work->field_49C0 = 1;
                }
                else if (status & PAD_UP)
                {
                    work->field_49C4 = 0;
                    work->field_49C0 = 1;
                }
                else if (status & PAD_DOWN)
                {
                    work->field_49C4 = 1;
                    work->field_49C0 = 1;
                }
                else
                {
                    work->field_49C0 = 0;
                }
                break;
            case 3:
                if (status & PAD_LEFT)
                {
                    work->field_49C0++;
                }
                else if (status & PAD_RIGHT)
                {
                    work->field_49C4 = 2;
                    work->field_49C0 = 1;
                }
                else if (status & PAD_UP)
                {
                    work->field_49C4 = 0;
                    work->field_49C0 = 1;
                }
                else if (status & PAD_DOWN)
                {
                    work->field_49C4 = 1;
                    work->field_49C0 = 1;
                }
                else
                {
                    work->field_49C0 = 0;
                }
                break;
            }
        }
    }
    else
    {
        work->field_49C0 = 0;
    }
    changed = 0;
    if (work->field_49C0 >= 6)
    {
        changed = 1;
        work->field_49C0 = 1;
    }
    if (changed)
    {
        action = work->field_49C4;
        if (action == 2 || action == 3 || action == 0 || action == 1)
        {
            GM_SeSet2(0, 0x3F, SE_R_TUNE01);
        }
        switch (work->field_4940)
        {
        case 0:
            if (action == 2)
            {
                work->field_4940 = 1;
                camera_800C884C(work, -84, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 13;
                camera_800C884C(work, -98, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 26;
                camera_800C884C(work, -98, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 42;
                camera_800C884C(work, 135, 65, 9, 8, 255, 0);
            }
            break;
        case 1:
            if (action == 2)
            {
                work->field_4940 = 2;
                camera_800C884C(work, -70, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 14;
                camera_800C884C(work, -84, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 27;
                camera_800C884C(work, -84, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 0;
                camera_800C884C(work, -98, 65, 10, 8, 255, 0);
            }
            break;
        case 2:
            if (action == 2)
            {
                work->field_4940 = 3;
                camera_800C884C(work, -56, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 15;
                camera_800C884C(work, -70, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 28;
                camera_800C884C(work, -70, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 1;
                camera_800C884C(work, -84, 65, 10, 8, 255, 0);
            }
            break;
        case 3:
            if (action == 2)
            {
                work->field_4940 = 4;
                camera_800C884C(work, -42, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 16;
                camera_800C884C(work, -56, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 29;
                camera_800C884C(work, -56, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 2;
                camera_800C884C(work, -70, 65, 10, 8, 255, 0);
            }
            break;
        case 4:
            if (action == 2)
            {
                work->field_4940 = 5;
                camera_800C884C(work, -28, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 17;
                camera_800C884C(work, -42, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 30;
                camera_800C884C(work, -42, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 3;
                camera_800C884C(work, -56, 65, 10, 8, 255, 0);
            }
            break;
        case 5:
            if (action == 2)
            {
                work->field_4940 = 6;
                camera_800C884C(work, -14, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 18;
                camera_800C884C(work, -28, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 31;
                camera_800C884C(work, -28, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 4;
                camera_800C884C(work, -42, 65, 10, 8, 255, 0);
            }
            break;
        case 6:
            if (action == 2)
            {
                work->field_4940 = 7;
                camera_800C884C(work, 0, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 19;
                camera_800C884C(work, -14, 76, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 5;
                camera_800C884C(work, -28, 65, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 32;
                camera_800C884C(work, -14, 87, 10, 8, 255, 0);
            }
            break;
        case 7:
            if (action == 2)
            {
                work->field_4940 = 8;
                camera_800C884C(work, 14, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 20;
                camera_800C884C(work, 0, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 33;
                camera_800C884C(work, 0, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 6;
                camera_800C884C(work, -14, 65, 10, 8, 255, 0);
            }
            break;
        case 8:
            if (action == 2)
            {
                work->field_4940 = 9;
                camera_800C884C(work, 28, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 21;
                camera_800C884C(work, 14, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 34;
                camera_800C884C(work, 14, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 7;
                camera_800C884C(work, 0, 65, 10, 8, 255, 0);
            }
            break;
        case 9:
            if (action == 2)
            {
                work->field_4940 = 10;
                camera_800C884C(work, 42, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 22;
                camera_800C884C(work, 28, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 35;
                camera_800C884C(work, 28, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 8;
                camera_800C884C(work, 14, 65, 10, 8, 255, 0);
            }
            break;
        case 10:
            if (action == 2)
            {
                work->field_4940 = 11;
                camera_800C884C(work, 56, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 23;
                camera_800C884C(work, 42, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 36;
                camera_800C884C(work, 42, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 9;
                camera_800C884C(work, 28, 65, 10, 8, 255, 0);
            }
            break;
        case 11:
            if (action == 2)
            {
                work->field_4940 = 12;
                camera_800C884C(work, 70, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 24;
                camera_800C884C(work, 56, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 38;
                camera_800C884C(work, 56, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 10;
                camera_800C884C(work, 42, 65, 10, 8, 255, 0);
            }
            break;
        case 12:
            if (action == 2)
            {
                work->field_4940 = 39;
                camera_800C884C(work, 84, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 25;
                camera_800C884C(work, 70, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 37;
                camera_800C884C(work, 70, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 11;
                camera_800C884C(work, 56, 65, 10, 8, 255, 0);
            }
            break;
        case 13:
            if (action == 2)
            {
                work->field_4940 = 14;
                camera_800C884C(work, -84, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 0;
                camera_800C884C(work, -98, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 26;
                camera_800C884C(work, -98, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 44;
                camera_800C884C(work, 98, 76, 46, 8, 255, 0);
            }
            break;
        case 14:
            if (action == 2)
            {
                work->field_4940 = 15;
                camera_800C884C(work, -70, 76, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 13;
                camera_800C884C(work, -98, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 1;
                camera_800C884C(work, -84, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 27;
                camera_800C884C(work, -84, 87, 10, 8, 255, 0);
            }
            break;
        case 15:
            if (action == 2)
            {
                work->field_4940 = 16;
                camera_800C884C(work, -56, 76, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 14;
                camera_800C884C(work, -84, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 2;
                camera_800C884C(work, -70, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 28;
                camera_800C884C(work, -70, 87, 10, 8, 255, 0);
            }
            break;
        case 16:
            if (action == 2)
            {
                work->field_4940 = 17;
                camera_800C884C(work, -42, 76, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 15;
                camera_800C884C(work, -70, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 3;
                camera_800C884C(work, -56, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 29;
                camera_800C884C(work, -56, 87, 10, 8, 255, 0);
            }
            break;
        case 17:
            if (action == 2)
            {
                work->field_4940 = 18;
                camera_800C884C(work, -28, 76, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 16;
                camera_800C884C(work, -56, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 4;
                camera_800C884C(work, -42, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 30;
                camera_800C884C(work, -42, 87, 10, 8, 255, 0);
            }
            break;
        case 18:
            if (action == 2)
            {
                work->field_4940 = 19;
                camera_800C884C(work, -14, 76, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 17;
                camera_800C884C(work, -42, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 5;
                camera_800C884C(work, -28, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 31;
                camera_800C884C(work, -28, 87, 10, 8, 255, 0);
            }
            break;
        case 19:
            if (action == 2)
            {
                work->field_4940 = 20;
                camera_800C884C(work, 0, 76, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 18;
                camera_800C884C(work, -28, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 6;
                camera_800C884C(work, -14, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 32;
                camera_800C884C(work, -14, 87, 10, 8, 255, 0);
            }
            break;
        case 20:
            if (action == 2)
            {
                work->field_4940 = 21;
                camera_800C884C(work, 14, 76, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 19;
                camera_800C884C(work, -14, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 7;
                camera_800C884C(work, 0, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 33;
                camera_800C884C(work, 0, 87, 10, 8, 255, 0);
            }
            break;
        case 21:
            if (action == 2)
            {
                work->field_4940 = 22;
                camera_800C884C(work, 28, 76, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 20;
                camera_800C884C(work, 0, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 8;
                camera_800C884C(work, 14, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 34;
                camera_800C884C(work, 14, 87, 10, 8, 255, 0);
            }
            break;
        case 22:
            if (action == 2)
            {
                work->field_4940 = 23;
                camera_800C884C(work, 42, 76, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 21;
                camera_800C884C(work, 14, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 9;
                camera_800C884C(work, 28, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 35;
                camera_800C884C(work, 28, 87, 10, 8, 255, 0);
            }
            break;
        case 23:
            if (action == 2)
            {
                work->field_4940 = 24;
                camera_800C884C(work, 56, 76, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 22;
                camera_800C884C(work, 28, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 10;
                camera_800C884C(work, 42, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 36;
                camera_800C884C(work, 42, 87, 10, 8, 255, 0);
            }
            break;
        case 24:
            if (action == 2)
            {
                work->field_4940 = 25;
                camera_800C884C(work, 70, 76, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 23;
                camera_800C884C(work, 42, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 11;
                camera_800C884C(work, 56, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 38;
                camera_800C884C(work, 56, 87, 10, 8, 255, 0);
            }
            break;
        case 25:
            if (action == 2)
            {
                work->field_4940 = 40;
                camera_800C884C(work, 84, 76, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 24;
                camera_800C884C(work, 56, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 12;
                camera_800C884C(work, 70, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 37;
                camera_800C884C(work, 70, 87, 10, 8, 255, 0);
            }
            break;
        case 26:
            if (action == 2)
            {
                work->field_4940 = 27;
                camera_800C884C(work, -84, 87, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 13;
                camera_800C884C(work, -98, 76, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 0;
                camera_800C884C(work, -98, 65, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 45;
                camera_800C884C(work, 88, 87, 56, 8, 255, 0);
            }
            break;
        case 27:
            if (action == 2)
            {
                work->field_4940 = 28;
                camera_800C884C(work, -70, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 26;
                camera_800C884C(work, -98, 87, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 14;
                camera_800C884C(work, -84, 76, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 1;
                camera_800C884C(work, -84, 65, 10, 8, 255, 0);
            }
            break;
        case 28:
            if (action == 2)
            {
                work->field_4940 = 29;
                camera_800C884C(work, -56, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 27;
                camera_800C884C(work, -84, 87, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 15;
                camera_800C884C(work, -70, 76, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 2;
                camera_800C884C(work, -70, 65, 10, 8, 255, 0);
            }
            break;
        case 29:
            if (action == 2)
            {
                work->field_4940 = 30;
                camera_800C884C(work, -42, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 28;
                camera_800C884C(work, -70, 87, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 16;
                camera_800C884C(work, -56, 76, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 3;
                camera_800C884C(work, -56, 65, 10, 8, 255, 0);
            }
            break;
        case 30:
            if (action == 2)
            {
                work->field_4940 = 31;
                camera_800C884C(work, -28, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 29;
                camera_800C884C(work, -56, 87, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 17;
                camera_800C884C(work, -42, 76, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 4;
                camera_800C884C(work, -42, 65, 10, 8, 255, 0);
            }
            break;
        case 31:
            if (action == 2)
            {
                work->field_4940 = 32;
                camera_800C884C(work, -14, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 30;
                camera_800C884C(work, -42, 87, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 18;
                camera_800C884C(work, -28, 76, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 5;
                camera_800C884C(work, -28, 65, 10, 8, 255, 0);
            }
            break;
        case 32:
            if (action == 2)
            {
                work->field_4940 = 33;
                camera_800C884C(work, 0, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 31;
                camera_800C884C(work, -28, 87, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 19;
                camera_800C884C(work, -14, 76, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 6;
                camera_800C884C(work, -14, 65, 10, 8, 255, 0);
            }
            break;
        case 33:
            if (action == 2)
            {
                work->field_4940 = 34;
                camera_800C884C(work, 14, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 32;
                camera_800C884C(work, -14, 87, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 20;
                camera_800C884C(work, 0, 76, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 7;
                camera_800C884C(work, 0, 65, 10, 8, 255, 0);
            }
            break;
        case 34:
            if (action == 2)
            {
                work->field_4940 = 35;
                camera_800C884C(work, 28, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 33;
                camera_800C884C(work, 0, 87, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 21;
                camera_800C884C(work, 14, 76, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 8;
                camera_800C884C(work, 14, 65, 10, 8, 255, 0);
            }
            break;
        case 35:
            if (action == 2)
            {
                work->field_4940 = 36;
                camera_800C884C(work, 42, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 34;
                camera_800C884C(work, 14, 87, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 22;
                camera_800C884C(work, 28, 76, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 9;
                camera_800C884C(work, 28, 65, 10, 8, 255, 0);
            }
            break;
        case 36:
            if (action == 2)
            {
                work->field_4940 = 38;
                camera_800C884C(work, 56, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 35;
                camera_800C884C(work, 28, 87, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 23;
                camera_800C884C(work, 42, 76, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 10;
                camera_800C884C(work, 42, 65, 10, 8, 255, 0);
            }
            break;
        case 38:
            if (action == 2)
            {
                work->field_4940 = 37;
                camera_800C884C(work, 70, 87, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 36;
                camera_800C884C(work, 42, 87, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 24;
                camera_800C884C(work, 56, 76, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 11;
                camera_800C884C(work, 56, 65, 10, 8, 255, 0);
            }
            break;
        case 37:
            if (action == 2)
            {
                work->field_4940 = 45;
                camera_800C884C(work, 88, 87, 56, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 38;
                camera_800C884C(work, 56, 87, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 25;
                camera_800C884C(work, 70, 76, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 12;
                camera_800C884C(work, 70, 65, 10, 8, 255, 0);
            }
            break;
        case 40:
            if (action == 2)
            {
                work->field_4940 = 44;
                camera_800C884C(work, 98, 76, 46, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 25;
                camera_800C884C(work, 70, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 39;
                camera_800C884C(work, 84, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 37;
                camera_800C884C(work, 70, 87, 10, 8, 255, 0);
            }
            break;
        case 39:
            if (action == 2)
            {
                work->field_4940 = 41;
                camera_800C884C(work, 98, 65, 10, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 12;
                camera_800C884C(work, 70, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 40;
                camera_800C884C(work, 84, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 37;
                camera_800C884C(work, 70, 87, 10, 8, 255, 0);
            }
            break;
        case 41:
            if (action == 2)
            {
                work->field_4940 = 43;
                camera_800C884C(work, 121, 65, 9, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 39;
                camera_800C884C(work, 84, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 44;
                camera_800C884C(work, 98, 76, 46, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 45;
                camera_800C884C(work, 88, 87, 56, 8, 255, 0);
            }
            break;
        case 43:
            if (action == 2)
            {
                work->field_4940 = 42;
                camera_800C884C(work, 135, 65, 9, 8, 255, 0);
            }
            else if (action == 3)
            {
                work->field_4940 = 41;
                camera_800C884C(work, 98, 65, 10, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 44;
                camera_800C884C(work, 98, 76, 46, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 45;
                camera_800C884C(work, 88, 87, 56, 8, 255, 0);
            }
            break;
        case 42:
            if (action == 3)
            {
                work->field_4940 = 43;
                camera_800C884C(work, 121, 65, 9, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 44;
                camera_800C884C(work, 98, 76, 46, 8, 255, 0);
            }
            else if (action == 2)
            {
                work->field_4940 = 0;
                camera_800C884C(work, -98, 65, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 45;
                camera_800C884C(work, 88, 87, 56, 8, 255, 0);
            }
            break;
        case 44:
            if (action == 3)
            {
                work->field_4940 = 40;
                camera_800C884C(work, 84, 76, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 42;
                camera_800C884C(work, 135, 65, 9, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 45;
                camera_800C884C(work, 88, 87, 56, 8, 255, 0);
            }
            else if (action == 2)
            {
                work->field_4940 = 13;
                camera_800C884C(work, -98, 76, 10, 8, 255, 0);
            }
            break;
        case 45:
            if (action == 3)
            {
                work->field_4940 = 37;
                camera_800C884C(work, 70, 87, 10, 8, 255, 0);
            }
            else if (action == 0)
            {
                work->field_4940 = 44;
                camera_800C884C(work, 98, 76, 46, 8, 255, 0);
            }
            else if (action == 1)
            {
                work->field_4940 = 42;
                camera_800C884C(work, 135, 65, 9, 8, 255, 0);
            }
            else if (action == 2)
            {
                work->field_4940 = 26;
                camera_800C884C(work, -98, 87, 10, 8, 255, 0);
            }
            break;
        }
        if (action == 5)
        {
            if (work->field_4960 > 0)
            {
                work->field_4960--;
            }
        }
        else if (action == 4)
        {
            switch (work->field_4940)
            {
            case 44:
                GM_SeSet2(0, 0x3F, SE_MENU_SELECT);
                if (work->ghost_num == 0)
                {
                    work->field_493C = 2;
                }
                else
                {
                    work->field_493C = 4;
                }
                work->time = 0;
                for (i = 0; i < 16; i++)
                {
                    work->field_494C[i] = work->field_4994[i];
                }
                camera_800C869C(work);
                break;
            case 45:
                GM_SeSet2(0, 0x3F, SE_MENU_EXIT);
                if (work->ghost_num == 0)
                {
                    work->field_493C = 2;
                }
                else
                {
                    work->field_493C = 4;
                }
                work->time = 0;
                camera_800C869C(work);
                break;
            case 42:
                if (work->field_4964 > work->field_4960)
                {
                    work->field_4960++;
                }
                break;
            case 43:
                if (work->field_4960 > 0)
                {
                    work->field_4960--;
                }
                break;
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            case 16:
            case 17:
            case 18:
            case 19:
            case 20:
            case 21:
            case 22:
            case 23:
            case 24:
            case 25:
                if (work->field_4960 < 15)
                {
                    GM_SeSet2(0, 0x3F, 0xB2);
                    work->field_4994[work->field_4960] = (unsigned char)work->field_4940 + 65;
                    if (work->field_4960 == work->field_4964)
                    {
                        work->field_4964 = work->field_4960 + 1;
                    }
                    work->field_4960++;
                }
                else if (work->field_4960 == 15)
                {
                    GM_SeSet2(0, 0x3F, 0xB2);
                    work->field_4994[work->field_4960] = (unsigned char)work->field_4940 + 65;
                    work->field_4940 = 44;
                    camera_800C884C(work, 98, 76, 46, 8, 255, 0);
                }
                break;
            case 26:
            case 27:
            case 28:
            case 29:
            case 30:
            case 31:
            case 32:
            case 33:
            case 34:
            case 35:
                if (work->field_4960 < 15)
                {
                    GM_SeSet2(0, 0x3F, 0xB2);
                    work->field_4994[work->field_4960] = (unsigned char)work->field_4940 + 22;
                    if (work->field_4960 == work->field_4964)
                    {
                        work->field_4964 = work->field_4960 + 1;
                    }
                    work->field_4960++;
                }
                else if (work->field_4960 == 15)
                {
                    GM_SeSet2(0, 0x3F, 0xB2);
                    work->field_4994[work->field_4960] = (unsigned char)work->field_4940 + 22;
                    work->field_4940 = 44;
                    camera_800C884C(work, 98, 76, 46, 8, 255, 0);
                }
                break;
            case 36:
                if (work->field_4960 < 15)
                {
                    GM_SeSet2(0, 0x3F, 0xB2);
                    work->field_4994[work->field_4960] = 58;
                    if (work->field_4960 == work->field_4964)
                    {
                        work->field_4964 = work->field_4960 + 1;
                    }
                    work->field_4960++;
                }
                else if (work->field_4960 == 15)
                {
                    GM_SeSet2(0, 0x3F, 0xB2);
                    work->field_4994[work->field_4960] = 58;
                    work->field_4940 = 44;
                    camera_800C884C(work, 98, 76, 46, 8, 255, 0);
                }
                break;
            case 37:
                if (work->field_4960 < 15)
                {
                    GM_SeSet2(0, 0x3F, 0xB2);
                    work->field_4994[work->field_4960] = 93;
                    if (work->field_4960 == work->field_4964)
                    {
                        work->field_4964 = work->field_4960 + 1;
                    }
                    work->field_4960++;
                }
                else if (work->field_4960 == 15)
                {
                    GM_SeSet2(0, 0x3F, 0xB2);
                    work->field_4994[work->field_4960] = 93;
                    work->field_4940 = 44;
                    camera_800C884C(work, 98, 76, 46, 8, 255, 0);
                }
                break;
            case 38:
                if (work->field_4960 < 15)
                {
                    GM_SeSet2(0, 0x3F, 0xB2);
                    work->field_4994[work->field_4960] = 91;
                    if (work->field_4960 == work->field_4964)
                    {
                        work->field_4964 = work->field_4960 + 1;
                    }
                    work->field_4960++;
                }
                else if (work->field_4960 == 15)
                {
                    GM_SeSet2(0, 0x3F, 0xB2);
                    work->field_4994[work->field_4960] = 91;
                    work->field_4940 = 44;
                    camera_800C884C(work, 98, 76, 46, 8, 255, 0);
                }
                break;
            case 39:
                if (work->field_4960 < 15)
                {
                    GM_SeSet2(0, 0x3F, 0xB2);
                    work->field_4994[work->field_4960] = 33;
                    if (work->field_4960 == work->field_4964)
                    {
                        work->field_4964 = work->field_4960 + 1;
                    }
                    work->field_4960++;
                }
                else if (work->field_4960 == 15)
                {
                    GM_SeSet2(0, 0x3F, 0xB2);
                    work->field_4994[work->field_4960] = 33;
                    work->field_4940 = 44;
                    camera_800C884C(work, 98, 76, 46, 8, 255, 0);
                }
                break;
            case 40:
                if (work->field_4960 < 15)
                {
                    GM_SeSet2(0, 0x3F, 0xB2);
                    work->field_4994[work->field_4960] = 63;
                    if (work->field_4960 == work->field_4964)
                    {
                        work->field_4964 = work->field_4960 + 1;
                    }
                    work->field_4960++;
                }
                else if (work->field_4960 == 15)
                {
                    GM_SeSet2(0, 0x3F, 0xB2);
                    work->field_4994[work->field_4960] = 63;
                    work->field_4940 = 44;
                    camera_800C884C(work, 98, 76, 46, 8, 255, 0);
                }
                break;
            case 41:
                if (work->field_4960 < 15)
                {
                    GM_SeSet2(0, 0x3F, 0xB2);
                    work->field_4994[work->field_4960] = 32;
                    if (work->field_4960 == work->field_4964)
                    {
                        work->field_4964 = work->field_4960 + 1;
                    }
                    work->field_4960++;
                }
                else if (work->field_4960 == 15)
                {
                    GM_SeSet2(0, 0x3F, 0xB2);
                    work->field_4994[work->field_4960] = 32;
                    work->field_4940 = 44;
                    camera_800C884C(work, 98, 76, 46, 8, 255, 0);
                }
                break;
            }
        }
    }
}

const char camera_a_800D02DC[] = "-";

void camera_800CA918(Work *work)
{
    int state = work->field_493C;
    int counter = work->time;
    POLY_FT4 *polys = work->pol;
    int x, y;
    CINFO *caption;

    switch (state)
    {
    case 0:
        if (counter < 5)
        {
            x = (counter * 183 / 4) - 144;
            setXYWH(&polys[2], x, 90, 112, 12);
            x = (counter * 183 / 4) - 5;
            setXYWH(&polys[3], x, 90, 68, 12);
            x = (counter * 183 / 4) + 90;
            setXYWH(&polys[4], x, 90, 54, 12);
        }
        else if (counter < 9)
        {
            work->z[2] = 0;
            work->z[3] = 0;
            work->z[4] = 0;
            work->z[8] = 0x400;
            work->z[9] = 0x400;
            work->z[10] = 0x400;
            y = 89 - ((counter - 4) * 58 / 4);
            setXYWH(&polys[8], 39, y, 112, 12);
            y = 105 - ((counter - 4) * 58 / 4);
            setXYWH(&polys[9], -104, y, 128, 54);
            setXYWH(&polys[10], 24, y, 128, 54);
        }
        else
        {
            camera_800C884C(work, -98, 65, 10, 8, 255, 0);
            work->field_493C = 1;
            work->field_4940 = 0;
        }
        break;
    case 3:
        if (counter < 5)
        {
            x = (counter * 193 / 4) - 144;
            setXYWH(&polys[16], x, 90, 104, 12);
            x = (counter * 193 / 4) - 42;
            setXYWH(&polys[17], x, 90, 60, 12);
            x = (counter * 193 / 4) + 17;
            setXYWH(&polys[18], x, 90, 84, 12);
            x = (counter * 193 / 4) + 100;
            setXYWH(&polys[19], x, 90, 44, 12);
        }
        else if (counter < 9)
        {
            work->z[16] = 0;
            work->z[17] = 0;
            work->z[18] = 0;
            work->z[19] = 0;
            work->z[23] = 0x400;
            work->z[9] = 0x400;
            work->z[10] = 0x400;
            y = 89 - ((counter - 4) * 58 / 4);
            setXYWH(&polys[23], 49, y, 104, 12);
            y = 105 - ((counter - 4) * 58 / 4);
            setXYWH(&polys[9], -104, y, 128, 54);
            setXYWH(&polys[10], 24, y, 128, 54);
        }
        else
        {
            camera_800C884C(work, -98, 65, 10, 8, 255, 0);
            work->field_493C = 1;
            work->field_4940 = 0;
        }
        break;
    case 1:
        caption = &work->caption_info;
        camera_800C8554(caption, 68, 162, 16);
        camera_800C85B8(caption, 112, 192, 128);
        camera_800C8564(&work->menu_prim, caption, work->field_4994);
        MENU_Locate(work->field_4960 * 9 + 68, 167, 16);
        MENU_Color(112, 192, 128);
        MENU_Printf((char *)camera_a_800D02DC);
        camera_800C8AD4(work);
        break;
    case 2:
        if (counter < 5)
        {
            y = 31 + (counter * 58 / 4);
            setXYWH(&polys[8], 39, y, 112, 12);
            y = 47 + (counter * 58 / 4);
            setXYWH(&polys[9], -104, y, 128, 54);
            setXYWH(&polys[10], 24, y, 128, 54);
        }
        else if (counter < 9)
        {
            work->z[2] = 0x200;
            work->z[3] = 0x200;
            work->z[4] = 0x200;
            work->z[8] = 0;
            work->z[9] = 0;
            work->z[10] = 0;
            x = 39 - ((counter - 4) * 183 / 4);
            setXYWH(&polys[2], x, 90, 112, 12);
            x = 178 - ((counter - 4) * 183 / 4);
            setXYWH(&polys[3], x, 90, 68, 12);
            x = 273 - ((counter - 4) * 183 / 4);
            setXYWH(&polys[4], x, 90, 54, 12);
        }
        else
        {
            work->field_28 = 3;
            work->field_2C = 0;
            work->time = 0;
            camera_800C86BC(work, -144, 90, 112, 12, 255, 0);
        }
        break;
    case 4:
        if (counter < 5)
        {
            y = 31 + (counter * 58 / 4);
            setXYWH(&polys[23], 49, y, 104, 12);
            y = 47 + (counter * 58 / 4);
            setXYWH(&polys[9], -104, y, 128, 54);
            setXYWH(&polys[10], 24, y, 128, 54);
        }
        else if (counter < 9)
        {
            work->z[16] = 0x200;
            work->z[17] = 0x200;
            work->z[18] = 0x200;
            work->z[19] = 0x200;
            work->z[23] = 0;
            work->z[9] = 0;
            work->z[10] = 0;
            x = 49 - ((counter - 4) * 193 / 4);
            setXYWH(&polys[16], x, 90, 104, 12);
            x = 151 - ((counter - 4) * 193 / 4);
            setXYWH(&polys[17], x, 90, 60, 12);
            x = 210 - ((counter - 4) * 193 / 4);
            setXYWH(&polys[18], x, 90, 84, 12);
            x = 293 - ((counter - 4) * 193 / 4);
            setXYWH(&polys[19], x, 90, 44, 12);
        }
        else
        {
            work->field_28 = 3;
            work->field_2C = 3;
            work->time = 0;
            camera_800C86BC(work, -144, 90, 104, 12, 255, 0);
        }
        break;
    }
}

void camera_800CB024(Work *work)
{
    int press = work->pad->press;
    int held = work->pad->status;
    switch (work->field_4948)
    {
    case 0:
        if (press & PAD_DOWN)
        {
            work->field_4948 = 1;
            GM_SeSet2(0, 0x3F, SE_MENU_CURSOR);
            camera_800C884C(work, -143, 65, 10, 8, 255, 0);
        }
        else if (held & PAD_RIGHT)
        {
            if (work->field_4980 < 100)
            {
                GM_SeSet2(0, 0x3F, SE_R_TUNE01);
                work->field_4980++;
            }
        }
        else if (held & PAD_LEFT)
        {
            if (work->field_4980 > -100)
            {
                GM_SeSet2(0, 0x3F, SE_R_TUNE01);
                work->field_4980--;
            }
        }
        else if (held & PAD_R1)
        {
            if (work->field_4980 <= 90)
            {
                GM_SeSet2(0, 0x3F, SE_R_TUNE01);
                work->field_4980 += 10;
            }
            else if (work->field_4980 < 100)
            {
                GM_SeSet2(0, 0x3F, SE_R_TUNE01);
                work->field_4980 = 100;
            }
        }
        else if (held & PAD_L1)
        {
            if (work->field_4980 >= -90)
            {
                GM_SeSet2(0, 0x3F, SE_R_TUNE01);
                work->field_4980 -= 10;
            }
            else if (work->field_4980 > -100)
            {
                GM_SeSet2(0, 0x3F, SE_R_TUNE01);
                work->field_4980 = -100;
            }
        }
        break;
    case 1:
        if (press & PAD_DOWN)
        {
            work->field_4948 = 2;
            GM_SeSet2(0, 0x3F, SE_MENU_CURSOR);
            camera_800C884C(work, -143, 77, 10, 8, 255, 0);
        }
        else if (press & PAD_UP)
        {
            work->field_4948 = 0;
            GM_SeSet2(0, 0x3F, SE_MENU_CURSOR);
            camera_800C884C(work, -143, 53, 10, 8, 255, 0);
        }
        else if (held & PAD_RIGHT)
        {
            if (work->field_4984 < 100)
            {
                GM_SeSet2(0, 0x3F, SE_R_TUNE01);
                work->field_4984++;
            }
        }
        else if (held & PAD_LEFT)
        {
            if (work->field_4984 > -100)
            {
                GM_SeSet2(0, 0x3F, SE_R_TUNE01);
                work->field_4984--;
            }
        }
        else if (held & PAD_R1)
        {
            if (work->field_4984 <= 90)
            {
                GM_SeSet2(0, 0x3F, SE_R_TUNE01);
                work->field_4984 += 10;
            }
            else if (work->field_4984 < 100)
            {
                GM_SeSet2(0, 0x3F, SE_R_TUNE01);
                work->field_4984 = 100;
            }
        }
        else if (held & PAD_L1)
        {
            if (work->field_4984 >= -90)
            {
                GM_SeSet2(0, 0x3F, SE_R_TUNE01);
                work->field_4984 -= 10;
            }
            else if (work->field_4984 > -100)
            {
                GM_SeSet2(0, 0x3F, SE_R_TUNE01);
                work->field_4984 = -100;
            }
        }
        break;
    case 2:
        if (press & PAD_DOWN)
        {
            work->field_4948 = 3;
            GM_SeSet2(0, 0x3F, SE_MENU_CURSOR);
            camera_800C884C(work, -129, 92, 28, 8, 255, 0);
        }
        else if (press & PAD_UP)
        {
            work->field_4948 = 1;
            GM_SeSet2(0, 0x3F, SE_MENU_CURSOR);
            camera_800C884C(work, -143, 65, 10, 8, 255, 0);
        }
        else if (held & PAD_RIGHT)
        {
            if (work->field_4988 < 100)
            {
                GM_SeSet2(0, 0x3F, SE_R_TUNE01);
                work->field_4988++;
            }
        }
        else if (held & PAD_LEFT)
        {
            if (work->field_4988 > -100)
            {
                GM_SeSet2(0, 0x3F, SE_R_TUNE01);
                work->field_4988--;
            }
        }
        else if (held & PAD_R1)
        {
            if (work->field_4988 <= 90)
            {
                GM_SeSet2(0, 0x3F, SE_R_TUNE01);
                work->field_4988 += 10;
            }
            else if (work->field_4988 < 100)
            {
                GM_SeSet2(0, 0x3F, SE_R_TUNE01);
                work->field_4988 = 100;
            }
        }
        else if (held & PAD_L1)
        {
            if (work->field_4988 >= -90)
            {
                GM_SeSet2(0, 0x3F, SE_R_TUNE01);
                work->field_4988 -= 10;
            }
            else if (work->field_4988 > -100)
            {
                GM_SeSet2(0, 0x3F, SE_R_TUNE01);
                work->field_4988 = -100;
            }
        }
        break;
    case 3:
        if (press & PAD_UP)
        {
            work->field_4948 = 2;
            GM_SeSet2(0, 0x3F, SE_MENU_CURSOR);
            camera_800C884C(work, -143, 77, 10, 8, 255, 0);
        }
        else if (press & PAD_RIGHT)
        {
            work->field_4948 = 4;
            GM_SeSet2(0, 0x3F, SE_MENU_CURSOR);
            camera_800C884C(work, -81, 92, 48, 8, 255, 0);
        }
        break;
    case 4:
        if (press & PAD_UP)
        {
            work->field_4948 = 2;
            GM_SeSet2(0, 0x3F, SE_MENU_CURSOR);
            camera_800C884C(work, -143, 77, 10, 8, 255, 0);
        }
        else if (press & PAD_RIGHT)
        {
            work->field_4948 = 5;
            GM_SeSet2(0, 0x3F, SE_MENU_CURSOR);
            camera_800C884C(work, -25, 92, 56, 8, 255, 0);
        }
        else if (press & PAD_LEFT)
        {
            work->field_4948 = 3;
            GM_SeSet2(0, 0x3F, SE_MENU_CURSOR);
            camera_800C884C(work, -129, 92, 28, 8, 255, 0);
        }
        break;
    case 5:
        if (press & PAD_UP)
        {
            work->field_4948 = 2;
            GM_SeSet2(0, 0x3F, SE_MENU_CURSOR);
            camera_800C884C(work, -143, 77, 10, 8, 255, 0);
        }
        else if (press & PAD_LEFT)
        {
            work->field_4948 = 4;
            GM_SeSet2(0, 0x3F, SE_MENU_CURSOR);
            camera_800C884C(work, -81, 92, 48, 8, 255, 0);
        }
        break;
    }
    if (press & PAD_CROSS)
    {
        if (work->ghost_num == 0)
            work->field_4944 = 2;
        else
            work->field_4944 = 4;
        work->time = 0;
        camera_800C869C(work);
        work->field_4980 = work->field_4974;
        work->field_4984 = work->field_4978;
        work->field_4988 = work->field_497C;
        work->r = (work->field_4980 + 100) * 255 / 200;
        work->g = (work->field_4984 + 100) * 255 / 200;
        work->b = (work->field_4988 + 100) * 255 / 200;
        GM_SeSet2(0, 0x3F, SE_MENU_EXIT);
    }
    else if (press & PAD_CIRCLE)
    {
        if (work->field_4948 == 3)
        {
            if (work->ghost_num == 0)
                work->field_4944 = 2;
            else
                work->field_4944 = 4;
            work->time = 0;
            camera_800C869C(work);
            GM_SeSet2(0, 0x3F, SE_MENU_SELECT);
        }
        else if (work->field_4948 == 5)
        {
            if (work->ghost_num == 0)
                work->field_4944 = 2;
            else
                work->field_4944 = 4;
            work->time = 0;
            camera_800C869C(work);
            work->field_4980 = work->field_4974;
            work->field_4984 = work->field_4978;
            work->field_4988 = work->field_497C;
            work->r = (work->field_4980 + 100) * 255 / 200;
            work->g = (work->field_4984 + 100) * 255 / 200;
            work->b = (work->field_4988 + 100) * 255 / 200;
            GM_SeSet2(0, 0x3F, SE_MENU_EXIT);
        }
        else if (work->field_4948 == 4)
        {
            work->field_4980 = 0;
            work->field_4984 = 0;
            work->field_4988 = 0;
            work->r = (work->field_4980 + 100) * 255 / 200;
            work->g = (work->field_4984 + 100) * 255 / 200;
            work->b = (work->field_4988 + 100) * 255 / 200;
            GM_SeSet2(0, 0x3F, SE_MENU_SELECT);
        }
    }
}

void camera_800CB8AC(Work *work)
{
    POLY_FT4 *p;
    POLY_FT4 *p2;
    int       value;
    int       x0;
    short     x1;

    p = work->pol_image;
    p2 = work->pol;

    work->r = (work->field_4980 + 100) * 255 / 200;
    work->g = (work->field_4984 + 100) * 255 / 200;
    work->b = (work->field_4988 + 100) * 255 / 200;

    MENU_Locate(41, 166, 0);
    MENU_Color(86, 137, 116);
    if (work->field_4980 != 0)
    {
        if (work->field_4980 > 0)
        {
            MENU_Printf("+");
        }
        else
        {
            MENU_Printf(camera_a_800D02DC);
        }
    }

    MENU_Locate(41, 178, 0);
    MENU_Color(86, 137, 116);
    if (work->field_4984 != 0)
    {
        if (work->field_4984 > 0)
        {
            MENU_Printf("+");
        }
        else
        {
            MENU_Printf(camera_a_800D02DC);
        }
    }

    MENU_Locate(41, 190, 0);
    MENU_Color(86, 137, 116);
    if (work->field_4988 != 0)
    {
        if (work->field_4988 > 0)
        {
            MENU_Printf("+");
        }
        else
        {
            MENU_Printf(camera_a_800D02DC);
        }
    }

    MENU_Locate(46, 166, 0);
    MENU_Color(86, 137, 116);
    value = work->field_4980;
    if (value >= 0)
    {
        MENU_Printf("%3d", value);
    }
    else
    {
        MENU_Printf("%3d", -value);
    }

    MENU_Locate(46, 178, 0);
    MENU_Color(86, 137, 116);
    value = work->field_4984;
    if (value >= 0)
    {
        MENU_Printf("%3d", value);
    }
    else
    {
        MENU_Printf("%3d", -value);
    }

    MENU_Locate(46, 190, 0);
    MENU_Color(86, 137, 116);
    value = work->field_4988;
    if (value >= 0)
    {
        MENU_Printf("%3d", value);
    }
    else
    {
        MENU_Printf("%3d", -value);
    }

    p[0].r0 = work->r;
    p[0].g0 = work->g;
    p[0].b0 = work->b;
    p[1].r0 = work->r;
    p[1].g0 = work->g;
    p[1].b0 = work->b;
    p[2].r0 = work->r;
    p[2].g0 = work->g;
    p[2].b0 = work->b;

    x0 = (work->field_4980 + 100) * 88 / 200 - 72;
    x1 = (work->field_4980 + 100) * 88 / 200 - 68;
    setXY4(&p2[13], x0, 52, x1, 52, x0, 62, x1, 62);

    x0 = (work->field_4984 + 100) * 88 / 200 - 72;
    x1 = (work->field_4984 + 100) * 88 / 200 - 68;
    setXY4(&p2[14], x0, 64, x1, 64, x0, 74, x1, 74);

    x0 = (work->field_4988 + 100) * 88 / 200 - 72;
    x1 = (work->field_4988 + 100) * 88 / 200 - 68;
    setXY4(&p2[15], x0, 76, x1, 76, x0, 86, x1, 86);
}

void camera_800CBCC8(Work *work)
{
    GV_PAD   *pad   = work->pad;
    int       state = work->option;
    u_short   press = pad->press;

    switch (state)
    {
    case 0:
        if (press & PAD_RIGHT)
        {
            work->option = 1;
            camera_800C884C(work, 0x30, 0x5A, 0x26, 0xC, 0xFF, 0);
            GM_SeSet2(0, 0x3F, SE_MENU_CURSOR);
            break;
        }
        if (press & PAD_CIRCLE)
        {
            work->state = 2;
            work->time = 0;
            camera_800C869C(work);
            GM_SeSet2(0, 0x3F, 0xB1);
            break;
        }
        if (press & PAD_CROSS)
        {
            work->state = 3;
            work->time = 0;
            camera_800C869C(work);
            GM_SeSet2(0, 0x3F, SE_MENU_EXIT);
        }
        break;
    case 1:
        if (press & PAD_LEFT)
        {
            work->option = 0;
            camera_800C884C(work, 3, 0x5A, 0x1A, 0xC, 0xFF, 0);
            GM_SeSet2(0, 0x3F, SE_MENU_CURSOR);
            break;
        }
        if (press & PAD_CIRCLE)
        {
            work->state = 3;
            work->time = 0;
            camera_800C869C(work);
            GM_SeSet2(0, 0x3F, SE_MENU_EXIT);
            break;
        }
        if (press & PAD_CROSS)
        {
            work->state = 3;
            work->time = 0;
            camera_800C869C(work);
            GM_SeSet2(0, 0x3F, SE_MENU_EXIT);
        }
        break;
    }
}

void camera_800CBDE4( Work *work )
{
    int press, time, x, y;
    POLY_FT4 *p;

    press = work->pad->press;
    time = work->time;
    p = work->pol;

    switch ( work->state )
    {
    case 0:
        if ( time < 5 )
        {
            x = -144 - time * 167 / 4;
            setXYWH( &p[ 16 ], x, 90, 104, 12 );

            x = -42 - time * 167 / 4;
            setXYWH( &p[ 17 ], x, 90, 60, 12 );

            x = 17 - time * 167 / 4;
            setXYWH( &p[ 18 ], x, 90, 84, 12 );
        }
        else if ( time < 7 )
        {
            work->z[ 25 ] = 1024;
            work->z[ 20 ] = 1024;
            work->z[ 21 ] = 1024;
            work->z[ 16 ] = 0;
            work->z[ 17 ] = 0;
            work->z[ 18 ] = 0;

            y = 90 - ( time - 4 ) * 15;
            setXYWH( &p[ 25 ], -150, y, 84, 12 );

            y = 120 - ( time - 4 ) * 16;
            setXYWH( &p[ 20 ], -150, y, 144, 14 );

            y = 120 - ( time - 4 ) * 16;
            setXYWH( &p[ 21 ], -6, y, 128, 14 );

            y = 90 + ( time - 4 ) * 16;
            setXYWH( &p[ 19 ], 100, y, 44, 12 );
        }
        else if ( time == 7 )
        {
            work->z[ 19 ] = 0;
        }
        else if ( time == 8 )
        {
            if ( ( GV_Time % 32 ) > 10 )
            {
                menu_draw_triangle( &work->menu_prim, &camera_dword_800C341C );
            }

            if ( !(press & ( 0x20 | 0x40 ) ) )
            {
                work->time--;
            }
        }
        else if ( time == 9 )
        {
            work->z[ 22 ] = 1024;
            work->z[ 20 ] = 0;
            work->z[ 21 ] = 0;

            setXYWH( &p[ 22 ], -140, 88, 228, 14 );

            work->state = 1;
            work->option = 0;
            camera_800C884C( work, 3, 90, 26, 12, 255, 0 );
        }

        MENU_Locate( 26, 14, 0 );
        MENU_Color( 58, 92, 78 );
        MENU_Printf( work->field_49D4 );

        MENU_Locate( 75, 14, 0 );
        MENU_Color( 58, 92, 78 );
        MENU_Printf( work->field_49DD );

        camera_800C8554( &work->caption_info, 83, 13, 16 );
        camera_800C85B8( &work->caption_info, 86, 137, 116 );
        camera_800C8564( &work->menu_prim, &work->caption_info, work->field_494C );
        break;
    case 1:
        MENU_Locate( 26, 14, 0 );
        MENU_Color( 58, 92, 78 );
        MENU_Printf( work->field_49D4 );

        MENU_Locate( 75, 14, 0 );
        MENU_Color( 58, 92, 78 );
        MENU_Printf( work->field_49DD );

        camera_800C8554( &work->caption_info, 83, 13, 16 );
        camera_800C85B8( &work->caption_info, 86, 137, 116 );
        camera_800C8564( &work->menu_prim, &work->caption_info, work->field_494C );
        camera_800CBCC8( work );
        break;
    case 2:
        camera_800C89DC( work );
        break;
    case 3:
        if ( time < 3 )
        {
            work->z[ 19 ] = 512;

            y = 60 + time * 15;
            setXYWH( &p[ 25 ], -150, y, 84, 12 );

            y = 88 + time * 16;
            setXYWH( &p[ 22 ], -140, y, 228, 14 );

            y = 122 - time * 16;
            setXYWH( &p[ 19 ], 100, y, 44, 12 );
        }
        else if ( time < 7 )
        {
            work->z[ 16 ] = 512;
            work->z[ 17 ] = 512;
            work->z[ 18 ] = 512;
            work->z[ 22 ] = 0;
            work->z[ 25 ] = 0;

            x = -311 + ( time - 2 ) * 167 / 4;
            setXYWH( &p[ 16 ], x, 90, 104, 12 );

            x = -209 + ( time - 2 ) * 167 / 4;
            setXYWH( &p[ 17 ], x, 90, 60, 12 );

            x = -150 + ( time - 2 ) * 167 / 4;
            setXYWH( &p[ 18 ], x, 90, 84, 12 );
        }
        else
        {
            work->field_2C = 5;
            work->field_28 = 3;
            camera_800C86BC( work, 17, 90, 84, 12, 255, 0 );
            work->time = 0;
        }

        MENU_Locate( 26, 14, 0 );
        MENU_Color( 58, 92, 78 );
        MENU_Printf( work->field_49D4 );

        MENU_Locate( 75, 14, 0 );
        MENU_Color( 58, 92, 78 );
        MENU_Printf( work->field_49DD );

        camera_800C8554( &work->caption_info, 83, 13, 16 );
        camera_800C85B8( &work->caption_info, 86, 137, 116 );
        camera_800C8564( &work->menu_prim, &work->caption_info, work->field_494C );
        break;
    }
}

void camera_800CC3C8( Work *work )
{
    int time, x, y;
    POLY_FT4 *p;

    time = work->time;
    p = work->pol;

    switch( work->field_4944 )
    {
    case 0:
        if ( time < 5 )
        {
            x = -144 - time * 145 / 4;
            setXYWH( &p[ 2 ], x, 90, 112, 12 );

            x = -5 - time * 145 / 4;
            setXYWH( &p[ 3 ], x, 90, 68, 12 );
        }
        else if ( time < 9 )
        {
            work->z[ 2 ] = 0;
            work->z[ 3 ] = 0;
            work->z[ 11 ] = 1024;
            work->z[ 12 ] = 1024;

            y = 90 - ( time - 4 ) * 70 / 4;
            setXYWH( &p[ 11 ], -150, y, 68, 12 );

            y = 106 - ( time - 4 ) * 70 / 4;
            setXYWH( &p[ 12 ], -150, y, 188, 66 );

            y = 90 + ( time - 4 ) * 70 / 4;
            setXYWH( &p[ 4 ], 90, y, 54, 12 );
        }
        else
        {
            work->z[ 4 ] = 0;
            work->z[ 13 ] = 512;
            work->z[ 14 ] = 512;
            work->z[ 15 ] = 512;

            x = -72 + ( work->field_4980 + 100 ) * 88 / 200;
            setXYWH( &p[ 13 ], x, 52, 4, 10 );

            x = -72 + ( work->field_4984 + 100 ) * 88 / 200;
            setXYWH( &p[ 14 ], x, 64, 4, 10 );

            x = -72 + ( work->field_4988 + 100 ) * 88 / 200;
            setXYWH( &p[ 15 ], x, 76, 4, 10 );

            camera_800C884C( work, -143, 53, 10, 8, 255, 0 );
            work->field_4944 = 1;
            work->field_4948 = 0;
        }
        break;
    case 3:
        if ( time < 5 )
        {
            x = -144 - time * 27;
            setXYWH( &p[ 16 ], x, 90, 104, 12 );

            x = -42 - time * 27;
            setXYWH( &p[ 17 ], x, 90, 60, 12 );
        }
        else if ( time < 9 )
        {
            work->z[ 16 ] = 0;
            work->z[ 17 ] = 0;
            work->z[ 24 ] = 1024;
            work->z[ 12 ] = 1024;

            y = 90 - ( time - 4 ) * 70 / 4;
            setXYWH( &p[ 24 ], -150, y, 60, 12 );

            y = 106 - ( time - 4 ) * 70 / 4;
            setXYWH( &p[ 12 ], -150, y, 188, 66 );

            y = 90 + ( time - 4 ) * 70 / 4;
            setXYWH( &p[ 18 ], 17, y, 84, 12 );

            y = 90 + ( time - 4 ) * 70 / 4;
            setXYWH( &p[ 19 ], 100, y, 44, 12 );
        }
        else
        {
            work->z[ 18 ] = 0;
            work->z[ 19 ] = 0;
            work->z[ 13 ] = 512;
            work->z[ 14 ] = 512;
            work->z[ 15 ] = 512;

            x = -72 + ( work->field_4980 + 100 ) * 88 / 200;
            setXYWH( &p[ 13 ], x, 52, 4, 10 );

            x = -72 + ( work->field_4984 + 100 ) * 88 / 200;
            setXYWH( &p[ 14 ], x, 64, 4, 10 );

            x = -72 + ( work->field_4988 + 100 ) * 88 / 200;
            setXYWH( &p[ 15 ], x, 76, 4, 10 );

            camera_800C884C( work, -143, 53, 10, 8, 255, 0 );
            work->field_4944 = 1;
            work->field_4948 = 0;
        }
        break;
    case 1:
        camera_800CB024( work );
        camera_800CB8AC( work );
        break;
    case 2:
        if ( time < 5 )
        {
            work->z[ 4 ] = 512;
            work->z[ 13 ] = 0;
            work->z[ 14 ] = 0;
            work->z[ 15 ] = 0;

            y = 20 + time * 70 / 4;
            setXYWH( &p[ 11 ], -150, y, 68, 12 );

            y = 36 + time * 70 / 4;
            setXYWH( &p[ 12 ], -150, y, 188, 66 );

            y = 160 - time * 70 / 4;
            setXYWH( &p[ 4 ], 90, y, 54, 12 );
        }
        else if ( time < 9 )
        {
            work->z[ 2 ] = 512;
            work->z[ 3 ] = 512;
            work->z[ 11 ] = 0;
            work->z[ 12 ] = 0;

            x = -289 + ( time - 4 ) * 145 / 4;
            setXYWH( &p[ 2 ], x, 90, 112, 12 );

            x = -150 + ( time - 4 ) * 145 / 4;
            setXYWH( &p[ 3 ], x, 90, 68, 12 );
        }
        else
        {
            work->field_28 = 3;
            work->field_2C = 1;
            work->time = 0;
            camera_800C86BC( work, -5, 90, 68, 12, 255, 0 );
        }
        break;
    case 4:
        if ( time < 5 )
        {
            work->z[ 18 ] = 512;
            work->z[ 19 ] = 512;
            work->z[ 13 ] = 0;
            work->z[ 14 ] = 0;
            work->z[ 15 ] = 0;

            y = 20 + time * 70 / 4;
            setXYWH( &p[ 24 ], -150, y, 60, 12 );

            y = 36 + time * 70 / 4;
            setXYWH( &p[ 12 ], -150, y, 188, 66 );

            y = 160 - time * 70 / 4;
            setXYWH( &p[ 18 ], 17, y, 84, 12 );

            y = 160 - time * 70 / 4;
            setXYWH( &p[ 19 ], 100, y, 44, 12 );
        }
        else if ( time < 9 )
        {
            work->z[ 16 ] = 512;
            work->z[ 17 ] = 512;
            work->z[ 24 ] = 0;
            work->z[ 12 ] = 0;

            x = -252 + ( time - 4 ) * 27;
            setXYWH( &p[ 16 ], x, 90, 104, 12 );

            x = -150 + ( time - 4 ) * 27;
            setXYWH( &p[ 17 ], x, 90, 60, 12 );
        }
        else
        {
            work->field_28 = 3;
            work->field_2C = 4;
            work->time = 0;
            camera_800C86BC( work, -42, 90, 60, 12, 255, 0 );
        }
        break;
    }
}

void camera_800CCBB0( Work *work )
{
    int i;

    if ( work->pad->press & PAD_CROSS )
    {
        if ( work->field_49E0 != 0 )
        {
            GM_SeSet2( 0, 63, SE_MENU_EXIT );
            work->field_28 = 7;
            work->field_498C = 0;
            work->time = 0;
            camera_800C864C( work );
        }
        else
        {
            GM_SeSet2( 0, 63, SE_MENU_EXIT );
            work->field_28 = 0;
            camera_800C864C( work );
            work->time = 0;
            GV_FreeMemory( 2, camera_dword_800D0704 );
            camera_800C82EC();
        }
    }
    else if ( work->pad->press & PAD_CIRCLE )
    {
        switch( work->field_2C )
        {
        case 0:
            GM_SeSet2( 0, 63, SE_MENU_SELECT );
            work->field_28 = 4;
            work->field_493C = 0;
            work->time = 0;
            work->field_4960 = 0;

            for ( i = 0; i < 16; i++ )
            {
                work->field_4994[ i ] = work->field_494C[ i ];
            }

            camera_800C869C( work );
            work->field_49E0 = 1;
            break;
        case 1:
            GM_SeSet2( 0, 63, SE_MENU_SELECT );
            work->field_28 = 5;
            work->field_4944 = 0;
            work->time = 0;
            camera_800C869C( work );
            work->field_49E0 = 1;
            work->field_4974 = work->field_4980;
            work->field_4978 = work->field_4984;
            work->field_497C = work->field_4988;
            work->r = ( work->field_4980 + 100 ) * 255 / 200;
            work->g = ( work->field_4984 + 100 ) * 255 / 200;
            work->b = ( work->field_4988 + 100 ) * 255 / 200;
            break;
        case 2:
            if ( work->field_49E0 != 0 )
            {
                GM_SeSet2( 0, 63, SE_MENU_EXIT );
                work->field_28 = 7;
                work->field_498C = 0;
                work->time = 0;
                camera_800C864C( work );
            }
            else
            {
                GM_SeSet2( 0, 63, SE_MENU_EXIT );
                work->field_28 = 0;
                camera_800C864C( work );
                work->time = 0;
                GV_FreeMemory( 2, camera_dword_800D0704 );
                camera_800C82EC();
            }
            break;
        case 3:
            GM_SeSet2( 0, 63, SE_MENU_SELECT );
            work->field_28 = 4;
            work->field_493C = 3;
            work->time = 0;
            work->field_4960 = 0;

            for ( i = 0; i < 16; i++ )
            {
                work->field_4994[ i ] = work->field_494C[ i ];
            }

            camera_800C869C( work );
            work->field_49E0 = 1;
            break;
        case 4:
            GM_SeSet2( 0, 63, SE_MENU_SELECT );
            work->field_28 = 5;
            work->field_4944 = 3;
            work->time = 0;
            camera_800C869C( work );
            work->field_49E0 = 1;
            work->field_4974 = work->field_4980;
            work->field_4978 = work->field_4984;
            work->field_497C = work->field_4988;
            work->r = ( work->field_4980 + 100 ) * 255 / 200;
            work->g = ( work->field_4984 + 100 ) * 255 / 200;
            work->b = ( work->field_4988 + 100 ) * 255 / 200;
            break;
        case 5:
            GM_SeSet2( 0, 63, SE_MENU_SELECT );
            work->field_28 = 6;
            work->state = 0;
            work->time = 0;
            camera_800C869C( work );
            work->field_49E0 = 1;
            break;
        case 6:
            if ( work->field_49E0 != 0 )
            {
                GM_SeSet2( 0, 63, SE_MENU_EXIT );
                work->field_28 = 7;
                work->field_498C = 0;
                work->time = 0;
                camera_800C864C( work );
            }
            else
            {
                GM_SeSet2( 0, 63, SE_MENU_EXIT );
                work->field_28 = 0;
                camera_800C864C( work );
                work->time = 0;
                GV_FreeMemory( 2, camera_dword_800D0704 );
                camera_800C82EC();
            }
            break;
        }
    }
    else if ( work->pad->press & PAD_L )
    {
        switch( work->field_2C )
        {
        case 2:
            GM_SeSet2( 0, 63, SE_MENU_CURSOR );
            work->field_2C = 1;
            camera_800C86BC( work, -5, 90, 68, 12, 255, 0 );
            break;
        case 1:
            GM_SeSet2( 0, 63, SE_MENU_CURSOR );
            work->field_2C = 0;
            camera_800C86BC( work, -144, 90, 112, 12, 255, 0 );
            break;
        case 4:
            GM_SeSet2( 0, 63, SE_MENU_CURSOR );
            work->field_2C = 3;
            camera_800C86BC( work, -144, 90, 104, 12, 255, 0 );
            break;
        case 5:
            GM_SeSet2( 0, 63, SE_MENU_CURSOR );
            work->field_2C = 4;
            camera_800C86BC( work, -42, 90, 60, 12, 255, 0 );
            break;
        case 6:
            GM_SeSet2( 0, 63, SE_MENU_CURSOR );
            work->field_2C = 5;
            camera_800C86BC( work, 17, 90, 84, 12, 255, 0 );
            break;
        }
    }
    else if ( work->pad->press & PAD_R )
    {
        switch( work->field_2C )
        {
        case 0:
            GM_SeSet2( 0, 63, SE_MENU_CURSOR );
            work->field_2C = 1;
            camera_800C86BC( work, -5, 90, 68, 12, 255, 0 );
            break;
        case 1:
            GM_SeSet2( 0, 63, SE_MENU_CURSOR );
            work->field_2C = 2;
            camera_800C86BC( work, 90, 90, 54, 12, 255, 0 );
            break;
        case 3:
            GM_SeSet2( 0, 63, SE_MENU_CURSOR );
            work->field_2C = 4;
            camera_800C86BC( work, -42, 90, 60, 12, 255, 0 );
            break;
        case 4:
            GM_SeSet2( 0, 63, SE_MENU_CURSOR );
            work->field_2C = 5;
            camera_800C86BC( work, 17, 90, 84, 12, 255, 0 );
            break;
        case 5:
            GM_SeSet2( 0, 63, SE_MENU_CURSOR );
            work->field_2C = 6;
            camera_800C86BC( work, 100, 90, 44, 12, 255, 0 );
            break;
        }
    }
}

const char camera_dword_800D0384[] = {0x82, 0xb, 0xd0, 0x6};
const char camera_dword_800D0388[] = {0x82, ')', 0x81, 0xc};
const char camera_dword_800D038C[] = {0x90, '4', 0x81, '$'};
const char camera_dword_800D0390[] = {0x81, 0xb, 0x81, 'J'};
const char camera_dword_800D0394[] = {0x81, '>', 0x81, 0x1b};
const char camera_dword_800D0398[] = {0x81, 'S', 0xd0, 0x3};
const char camera_dword_800D039C[] = {0x0, 0x0, 0x0, 0x0};
const char camera_dword_800D03A0[] = {0x82, 0x1b, 0xd0, 0x6};
const char camera_dword_800D03A4[] = {0x82, '6', 0x90, 0xcd};
const char camera_dword_800D03A8[] = {0x81, '+', 0x82, 0x8};
const char camera_dword_800D03AC[] = {0x82, 'I', 0xd0, 0x6};
const char camera_dword_800D03B0[] = {0x81, 0xc, 0x90, '~'};
const char camera_dword_800D03B4[] = {0x90, 0xca, 0x81, 0x17};
const char camera_dword_800D03B8[] = {0x81, '>', 0x81, 0x17};
const char camera_dword_800D03BC[] = {0x81, 0x1f, 0xd0, 0x3};
const char camera_dword_800D03C0[] = {0x0, 0x0, 0x0, 0x0};

void camera_800CD0A0(MenuPrim *prim, int x, int y, int w, int h)
{
    TILE *pTile;

    _NEW_PRIM(pTile, prim);
    LSTORE(0x72A452, &pTile->r0);
    setTile(pTile);
    pTile->x0 = x;
    pTile->y0 = y;
    pTile->w = w;
    pTile->h = h;
    setSemiTrans(pTile, 0);
    addPrim(prim->ot, pTile);

    radio_draw_face_frame(prim, x, y, w, h);
    radio_draw_face_frame(prim, x, y, w, h);
}

static inline void camera_AddTpage(Work *work)
{
    DR_TPAGE *pTpage;

    pTpage = (DR_TPAGE *)work->menu.prim->next;
    work->menu.prim->next += sizeof(DR_TPAGE);
    pTpage->code[0] = 0xE100023F;
    setlen(pTpage, 1);
    addPrim(work->menu_prim.ot, pTpage);
}

void camera_800CD198(Work *work)
{
    u_short press;
    int     dt;

    press = work->pad->press;

    switch (work->field_498C)
    {
    case 0:
        if (work->time < 5)
        {
            MENU_Locate(100, 90, 16);
            MENU_Color(86, 137, 116);
            MENU_Printf(camera_aOverwriteok_800CFF2C);
            camera_800CD0A0(&work->menu_prim, 92, 85, 130, 15);
            return;
        }

        if (work->time < 10)
        {
            MENU_Locate(100, 90 - (work->time - 4) * 8, 16);
            MENU_Color(86, 137, 116);
            MENU_Printf(camera_aOverwriteok_800CFF2C);
            camera_800CD0A0(&work->menu_prim, 92, 85, 130, 15);
            return;
        }

        if (work->time == 10)
        {
            MENU_Locate(100, 50, 16);
            MENU_Color(86, 137, 116);
            MENU_Printf(camera_aOverwriteok_800CFF2C);
            MENU_Locate(100, 105, 16);
            MENU_Color(46, 72, 61);
            MENU_Printf("YES");
            MENU_Locate(200, 105, 16);
            MENU_Color(192, 192, 192);
            MENU_Printf("NO");
            camera_800CD0A0(&work->menu_prim, 92, 85, 130, 15);
            return;
        }

        if (work->time < 14)
        {
            MENU_Locate(100, 50, 16);
            MENU_Color(86, 137, 116);
            MENU_Printf(camera_aOverwriteok_800CFF2C);
            MENU_Locate(100, 105, 16);
            MENU_Color(46, 72, 61);
            MENU_Printf("YES");
            MENU_Locate(200, 105, 16);
            MENU_Color(192, 192, 192);
            MENU_Printf("NO");
            dt = work->time - 10;
            camera_800CD0A0(&work->menu_prim, (dt << 5) + 92, dt * 5 + 85, 130 - dt * 30, 15);
            return;
        }

        work->field_498C = 2;
        MENU_Locate(100, 50, 16);
        MENU_Color(86, 137, 116);
        MENU_Printf(camera_aOverwriteok_800CFF2C);
        MENU_Locate(100, 105, 16);
        MENU_Color(46, 72, 61);
        MENU_Printf("YES");
        MENU_Locate(200, 105, 16);
        MENU_Color(192, 192, 192);
        MENU_Printf("NO");
        camera_800CD0A0(&work->menu_prim, 188, 100, 40, 15);
        drawCaption_800C5EB4(&work->menu, work->field_49E4);
        work->field_49D0 = 3;
        return;

    case 1:
        MENU_Locate(100, 50, 16);
        MENU_Color(86, 137, 116);
        MENU_Printf(camera_aOverwriteok_800CFF2C);
        MENU_Locate(100, 105, 16);
        MENU_Color(192, 192, 192);
        MENU_Printf("YES");
        MENU_Locate(200, 105, 16);
        MENU_Color(46, 72, 61);
        MENU_Printf("NO");
        camera_800CD0A0(&work->menu_prim, 92, 100, 40, 15);
        camera_800C6054(&work->menu, work->menu_prim.ot, NULL);

        camera_AddTpage(work);

        if (press & PAD_RIGHT)
        {
            work->field_498C = 2;
            GM_SeSet2(0, 63, 31);
            return;
        }

        if (press & PAD_CIRCLE)
        {
            work->field_28 = 8;
            work->field_49C8 = 0;
            GM_SeSet2(0, 63, 32);
            return;
        }

        if (press & PAD_CROSS)
        {
            GM_SeSet2(0, 63, 33);
            work->field_28 = 0;
            GV_FreeMemory(2, camera_dword_800D0704);
            camera_800C82EC();
        }
        return;

    case 2:
        MENU_Locate(100, 50, 16);
        MENU_Color(86, 137, 116);
        MENU_Printf(camera_aOverwriteok_800CFF2C);
        MENU_Locate(100, 105, 16);
        MENU_Color(46, 72, 61);
        MENU_Printf("YES");
        MENU_Locate(200, 105, 16);
        MENU_Color(192, 192, 192);
        MENU_Printf("NO");
        camera_800CD0A0(&work->menu_prim, 188, 100, 40, 15);
        camera_800C6054(&work->menu, work->menu_prim.ot, NULL);

        camera_AddTpage(work);

        if (press & PAD_LEFT)
        {
            work->field_498C = 1;
            GM_SeSet2(0, 63, 31);
            return;
        }

        if (press & PAD_CIRCLE)
        {
            GM_SeSet2(0, 63, 33);
            work->field_28 = 0;
            GV_FreeMemory(2, camera_dword_800D0704);
            camera_800C82EC();
            return;
        }

        if (press & PAD_CROSS)
        {
            GM_SeSet2(0, 63, 33);
            work->field_28 = 0;
            GV_FreeMemory(2, camera_dword_800D0704);
            camera_800C82EC();
        }
        return;
    }
}

typedef struct {
    char magic[4];
    char title[64];
    char data[188];
} PhotoHeader;

void camera_800CD790(Work *work)
{
    PhotoHeader header;
    char title[64];
    char name[40];
    unsigned int packed;
    char *file;
    int i;
    unsigned char c;
    unsigned char r, g, b;

    file = camera_dword_800D0704;
    memcpy(&header, file, sizeof(header));
    name[0] = 0x82;
    name[1] = work->field_4990 / 10 + 0x4F;
    name[2] = 0x82;
    name[3] = work->field_4990 % 10 + 0x4F;
    name[4] = 0x81;
    name[5] = 0x40;
    for (i = 0; i <= work->field_4964; i++)
    {
        c = work->field_494C[i];
        if (c == ' ')
        {
            name[i * 2 + 6] = 0x81;
            name[i * 2 + 7] = 0x40;
        }
        else if (c == ':')
        {
            name[i * 2 + 6] = 0x81;
            name[i * 2 + 7] = 0x46;
        }
        else if (c == '?')
        {
            name[i * 2 + 6] = 0x81;
            name[i * 2 + 7] = 0x48;
        }
        else if (c == '!')
        {
            name[i * 2 + 6] = 0x81;
            name[i * 2 + 7] = 0x49;
        }
        else if (c == '[')
        {
            name[i * 2 + 6] = 0x81;
            name[i * 2 + 7] = 0x6D;
        }
        else if (c == ']')
        {
            name[i * 2 + 6] = 0x81;
            name[i * 2 + 7] = 0x6E;
        }
        else if (c >= '0' && c <= '9')
        {
            name[i * 2 + 6] = 0x82;
            name[i * 2 + 7] = c - '0' + 0x4F;
        }
        else
        {
            name[i * 2 + 6] = 0x82;
            name[i * 2 + 7] = c - 'A' + 0x60;
        }
    }
    name[i * 2 + 6] = 0;
    sprintf(title, "%s%s%s%s", "\x82\x6c\x82\x66\x82\x72", "\x81\x40", "\x8e\xca\x90\x5e\x82\x6d\x82\x8f\x81\x44", name);
    title[6] = 0x81;
    title[7] = 0xE7;
    for (i = 0; i < 64; i++)
    {
        header.title[i] = title[i];
    }
    GV_CopyMemory(&header, file, sizeof(header));
    r = work->field_4980 - 128;
    g = work->field_4984 - 128;
    b = work->field_4988 - 128;
    packed = ((unsigned int)b << 24) | (g << 16) | (r << 8) | (unsigned char)work->ghost_num;
    file += 256;
    GV_CopyMemory(&packed, file, 4);
}

char *camera_dword_800C3910[] = {
    (char *)0x800CFF04,
    (char *)0x800CFD78,
    (char *)0x800D03A0,
    (char *)0x800CFE58,
    (char *)0x800D0384,
    (char *)0x800CFE3C,
    (char *)0x800CFE3C,
};

void camera_800CDAB4(Work *work)
{
    int ret;
    int i;
    int j;
    int found;
    int diff;
    int status;
    long st;
    int phase;
    char *ref;

    ret = memcard_check(*(unsigned char *)&camera_dword_800D0708);
    printf( "res = %x\n", ret );
    if (ret & 0x1000000)
    {
        i = 0;
        work->card = memcard_files(*(unsigned char *)&camera_dword_800D0708);
        found = i;
        if (work->card->file_count != 0)
        {
            do
            {
                printf( "%s\n" , work->card->files[i].name);
                diff = 0;
                for (j = 0; j < 24; j++)
                {
                    if (work->card->files[i].name[j] != (ref = (char *)&camera_dword_800D0710)[j])
                    {
                        diff = 1;
                    }
                }
                if (diff == 0)
                {
                    printf( "find!\n" );
                    found = 1;
                }
                i++;
            } while (i < work->card->file_count);
        }
        if (found)
        {
            work->field_49C8 = 1;
            printf( "phase is changed but data find\n" );
        }
        else if (work->card) /* branch duplicated to match */
        {
            work->field_49C8 = 5;
            work->time = 0;
            printf( "phase is changed\n" );
            drawCaption_800C5EB4(&work->menu, camera_dword_800C3910[6]);
            work->field_49D0 = 3;
        }
        else
        {
            work->field_49C8 = 5;
            work->time = 0;
            printf( "phase is changed\n" );
            drawCaption_800C5EB4(&work->menu, camera_dword_800C3910[6]);
            work->field_49D0 = 3;
        }
    }
    else if (ret != 0)
    {
        printf( "phase is changed\n" );
        status = ret;
        status = status & 0xFF;
        phase = 3;
        st = status;
        if (st == phase || st == 0x80000000 || st == 1)
        {
            work->field_49C8 = 5;
            work->time = 0;
            drawCaption_800C5EB4(&work->menu, camera_dword_800C3910[2]);
            work->field_49D0 = phase;
        }
    }
    else
    {
        work->field_49C8 = 1;
        printf( "phase is not changed\n" );
    }
}

void camera_800CDCA4( Work *work )
{
    MENU_Locate( 100, 50, 16 );
    MENU_Color( 86, 137, 116 );
    MENU_Printf( camera_aOverwriteok_800CFF2C );

    MENU_Locate( 100, 105, 16 );
    MENU_Color( 192, 192, 192 );
    MENU_Printf( "YES" );

    MENU_Locate( 200, 105, 16 );
    MENU_Color( 46, 72, 61 );
    MENU_Printf( "NO" );

    camera_800CD0A0( &work->menu_prim, 92, 100, 40, 15 );

    switch( work->field_49C8 )
    {
    case 0:
        drawCaption_800C5EB4( &work->menu, camera_dword_800C3910[ 1 ] );
        work->field_49D0 = 1;
        camera_800CDAB4( work );
        break;
    case 1:
        printf( "save data delete\n" );

        if ( memcard_delete( camera_dword_800D0708, camera_dword_800D0710 ) )
        {
            printf( "delete success\n" );
            printf( "new memdata get\n" );
            work->card = memcard_files( camera_dword_800D0708 );
            work->field_49C8 = 2;
        }
        else
        {
            printf( "delete fail\n" );
            drawCaption_800C5EB4( &work->menu, camera_dword_800C3910[ 2 ] );
            work->field_49D0 = 3;
        }
        break;
    case 2:
        printf( "new data create\n" );
        camera_800CD790( work );
        work->field_49C8 = 3;
        break;
    case 3:
        printf( "new data write\n" );
        memcard_write( work->card->port, camera_dword_800D0710, 0, camera_dword_800D0704, 16384 );

        while ( memcard_status() > 0 )
        {
            mts_wait_vbl( 2 );
        }

        if ( memcard_status() == 0 )
        {
            printf( "new data write ok\n" );
            work->field_49C8 = 4;
            work->time = 0;
            drawCaption_800C5EB4( &work->menu, camera_dword_800C3910[ 3 ] );
            work->field_49D0 = 3;
        }
        break;
    case 4:
    case 5:
        if ( work->time >= 30 )
        {
            work->field_28 = 0;
            GV_FreeMemory( GV_NORMAL_MEMORY, camera_dword_800D0704 );
            camera_800C82EC();
        }
        break;
    }
}

void camera_800CDF18( Work *work )
{
    POLY_FT4 *p;
    int state, i;
    DR_TPAGE *tpage;

    p = work->pol;

    switch( work->field_28 )
    {
    case 0:
        state = camera_800C73E4( &work->menu, &GV_PadData[ 2 ] );

        if ( state == 1 )
        {
            work->field_28 = 9;
        }

        if ( state == 2 )
        {
            work->field_28 = 1;
            work->field_49E0 = 0;

            for ( i = 0; i < 16; i++ )
            {
                work->field_494C[ i ] = ' ';
                work->field_4994[ i ] = ' ';
            }

            work->field_495C = 0;
            work->field_49A4 = 0;
        }
        break;
    case 1:
        camera_800C4394( work );
        work->field_28 = 3;

        if ( work->ghost_num == 0 )
        {
            work->field_2C = 0;
            work->time = 0;

            work->z[ 0 ] = 1536;
            work->z[ 1 ] = 1536;
            work->z[ 2 ] = 512;
            work->z[ 3 ] = 512;
            work->z[ 4 ] = 512;
            work->z[ 5 ] = 1536;
            work->z[ 6 ] = 1536;
            work->z[ 7 ] = 1536;
            camera_800C86BC( work, -144, 90, 112, 12, 255, 0 );
        }
        else
        {
            work->field_2C = 3;
            work->time = 0;

            work->z[ 0 ] = 1536;
            work->z[ 1 ] = 1536;
            work->z[ 16 ] = 512;
            work->z[ 17 ] = 512;
            work->z[ 18 ] = 512;
            work->z[ 19 ] = 512;
            work->z[ 5 ] = 1536;
            work->z[ 6 ] = 1536;
            work->z[ 7 ] = 1536;

            camera_800C86BC( work, -144, 90, 104, 12, 255, 0 );
            setXYWH( &p[ 16 ], -144, 90, 104, 12 );
            setXYWH( &p[ 17 ], -42, 90, 60, 12 );
            setXYWH( &p[ 18 ], 17, 90, 84, 12 );
            setXYWH( &p[ 19 ], 100, 90, 44, 12 );
        }
        break;
    case 3:
        MENU_Locate( 26, 14, 0 );
        MENU_Color( 58, 92, 78 );
        MENU_Printf( work->field_49D4 );

        MENU_Locate( 75, 14, 0 );
        MENU_Color( 58, 92, 78 );
        MENU_Printf( work->field_49DD );

        camera_800C8554( &work->caption_info, 83, 13, 16 );
        camera_800C85B8( &work->caption_info, 86, 137, 116 );
        camera_800C8564( &work->menu_prim, &work->caption_info, work->field_494C );
        camera_800CCBB0( work );
        break;
    case 4:
        MENU_Locate( 26, 14, 0 );
        MENU_Color( 58, 92, 78 );
        MENU_Printf( work->field_49D4 );

        MENU_Locate( 75, 14, 0 );
        MENU_Color( 58, 92, 78 );
        MENU_Printf( work->field_49DD );

        camera_800C8554( &work->caption_info, 83, 13, 16 );
        camera_800C85B8( &work->caption_info, 86, 137, 116 );
        camera_800C8564( &work->menu_prim, &work->caption_info, work->field_494C );
        camera_800CA918( work );
        break;
    case 5:
        MENU_Locate( 26, 14, 0 );
        MENU_Color( 58, 92, 78 );
        MENU_Printf( work->field_49D4 );

        MENU_Locate( 75, 14, 0 );
        MENU_Color( 58, 92, 78 );
        MENU_Printf( work->field_49DD );

        camera_800C8554( &work->caption_info, 83, 13, 16 );
        camera_800C85B8( &work->caption_info, 86, 137, 116 );
        camera_800C8564( &work->menu_prim, &work->caption_info, work->field_494C );
        camera_800CC3C8( work );
        break;
    case 6:
        camera_800CBDE4( work );
        break;
    case 7:
        camera_800CD198( work );
        break;
    case 8:
        camera_800CDCA4( work );

        if ( work->field_49D0 > 1 )
        {
            work->field_49D0--;
        }
        else
        {
            camera_800C6054( &work->menu, work->menu_prim.ot, NULL );
            NEW_PRIM( tpage, ( &work->menu ) );
            setDrawTPage( tpage, 0, 1, getTPage( 0, 1, 960, 256 ) );
            addPrim( work->menu_prim.ot, tpage );
        }
        break;
    case 9:
        GCL_ExecProc( work->end_proc, 0 );
        GV_DestroyActor( work );
        break;
    }
}

void CameraAct_800CE404(Work *work)
{
    work->menu_prim.next = work->menu_prim.buf[GV_Clock];
    work->menu_prim.ot = DG_Chanl(1)->ot[GV_Clock];

    camera_800CDF18(work);
    CopyPacks(work);
    work->time++;
}

static void Die(Work *work)
{
    GM_FreePrim(work->prim_image);
    GM_FreePrim(work->prim_cur);
    GM_FreePrim(work->prim);
}

static void InitPack(Work *work, POLY_FT4 *poly, int x0, int y0, int x1, int y1, int abe)
{
    setPolyFT4(poly);
    setRGB0(poly, 128, 128, 128);
    poly->x0 = x0;
    poly->y0 = y0;
    poly->y1 = y0;
    poly->x2 = x0;
    poly->x1 = x1;
    poly->y2 = y1;
    poly->x3 = x1;
    poly->y3 = y1;
    SetSemiTrans(poly, abe);
}

static void Init_Res(Work *work, int name, POLY_FT4 *poly, int x0, int y0, int x1, int y1, int abe, int mode)
{
    DG_TEX *tex;

    InitPack(work, poly, x0, y0, x1, y1, abe);
    tex = DG_GetTexture(name);

    if (mode == 0)
    {
        int offx, offx2, offx3;
        int offy, offy2;

        offx = tex->off_x;
        offx2 = offx + tex->w;
        offy = tex->off_y;
        offx3 = offx2 + 1;
        offy2 = offy + tex->h + 1;

        setUV4(poly, offx, offy, offx3, offy, offx, offy2, offx3, offy2);
        poly->tpage = tex->tpage;
        poly->clut = tex->clut;
    }

    else if (mode == 1)
    {
        int offx, offx2, offx3;
        int offy, offy2;

        offx = tex->off_x;
        offx2 = offx + tex->w;
        offy = tex->off_y;
        offx3 = offx2 + 1;
        offy2 = offy + tex->h;

        setUV4(poly, offx, offy, offx3, offy, offx, offy2, offx3, offy2);
        poly->tpage = tex->tpage;
        poly->clut = tex->clut;
    }

    else if (mode == 2)
    {
        int offx, offx2;
        int offy, offy2;

        offx = tex->off_x;
        offx2 = offx + tex->w;
        offy = tex->off_y;
        offy2 = offy + tex->h + 1;

        setUV4(poly, offx, offy, offx2, offy, offx, offy2, offx2, offy2);
        poly->tpage = tex->tpage;
        poly->clut = tex->clut;
    }

    else if (mode == 3)
    {
        int offx, offx2;
        int offy, offy2;

        offx = tex->off_x;
        offx2 = offx + tex->w;
        offy = tex->off_y;
        offy2 = offy + tex->h;

        setUV4(poly, offx, offy, offx2, offy, offx, offy2, offx2, offy2);
        poly->tpage = tex->tpage;
        poly->clut = tex->clut;
    }
}

static int GetResources(Work *work, int map)
{
    POLY_FT4 *poly;
    int       i;

    GM_CurrentMap = map;

    work->prim_image = GM_MakePrim(PRIM_TYPE, 4, NULL, NULL);
    work->prim_cur = GM_MakePrim(PRIM_TYPE, 9, NULL, NULL);
    work->prim = GM_MakePrim(PRIM_TYPE, 26, NULL, NULL);

    for (i = 3; i >= 0; i--)
    {
        work->z_image[i] = 0;
    }

    poly = work->pol_cur;
    i = 0;

    Init_Res(work, GV_StrCode("cur_lu"), poly, 0, 0, 0, 0, 1, 0);
    poly++;
    work->z_cur[i] = NULL;
    i++;

    Init_Res(work, GV_StrCode("cur_ru"), poly, 0, 0, 0, 0, 1, 0);
    poly++;
    work->z_cur[i] = NULL;
    i++;

    Init_Res(work, GV_StrCode("cur_ld"), poly, 0, 0, 0, 0, 1, 0);
    poly++;
    work->z_cur[i] = NULL;
    i++;

    Init_Res(work, GV_StrCode("cur_rd"), poly, 0, 0, 0, 0, 1, 0);
    poly++;
    work->z_cur[i] = NULL;
    i++;

    Init_Res(work, GV_StrCode("cur_u"), poly, 0, 0, 0, 0, 1, 2);
    poly++;
    work->z_cur[i] = NULL;
    i++;

    Init_Res(work, GV_StrCode("cur_d"), poly, 0, 0, 0, 0, 1, 2);
    poly++;
    work->z_cur[i] = NULL;
    i++;

    Init_Res(work, GV_StrCode("cur_l"), poly, 0, 0, 0, 0, 1, 1);
    poly++;
    work->z_cur[i] = NULL;
    i++;

    Init_Res(work, GV_StrCode("cur_r"), poly, 0, 0, 0, 0, 1, 1);
    poly++;
    work->z_cur[i] = NULL;
    i++;

    Init_Res(work, GV_StrCode("cur_c"), poly, 0, 0, 0, 0, 1, 3);
    poly++;
    work->z_cur[i] = NULL;
    i++;

    poly = work->pol;
    i = 0;

    Init_Res(work, GV_StrCode("cam_album"), poly, 60, -102, 144, -90, 0, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->z[i] = NULL;
    i++;

    Init_Res(work, GV_StrCode("cam_frame"), poly, -144, -102, 60, -90, 0, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->z[i] = NULL;
    i++;

    Init_Res(work, GV_StrCode("cam_name"), poly, -144, 90, -32, 102, 1, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->z[i] = NULL;
    i++;

    Init_Res(work, GV_StrCode("cam_color"), poly, -5, 90, 63, 102, 1, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->z[i] = NULL;
    i++;

    Init_Res(work, GV_StrCode("cam_exit"), poly, 90, 90, 144, 102, 1, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->z[i] = NULL;
    i++;

    Init_Res(work, GV_StrCode("cam_line1"), poly, -144, 84, 144, 86, 0, 2);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->z[i] = NULL;
    i++;

    Init_Res(work, GV_StrCode("cam_line2"), poly, 142, -90, 146, 86, 0, 1);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->z[i] = NULL;
    i++;

    Init_Res(work, GV_StrCode("cam_line3"), poly, -146, -90, -142, 86, 0, 1);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->z[i] = NULL;
    i++;

    Init_Res(work, GV_StrCode("cam_name_b"), poly, -146, -90, -142, 86, 0, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->z[i] = NULL;
    i++;

    Init_Res(work, GV_StrCode("cam_name_entry_l"), poly, -146, -90, -142, 86, 0, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->z[i] = NULL;
    i++;

    Init_Res(work, GV_StrCode("cam_name_entry_r"), poly, -146, -90, -142, 86, 0, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->z[i] = NULL;
    i++;

    Init_Res(work, GV_StrCode("cam_color_b"), poly, -146, -90, -142, 86, 0, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->z[i] = NULL;
    i++;

    Init_Res(work, GV_StrCode("cam_color_ad"), poly, -146, -90, -142, 86, 0, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->z[i] = NULL;
    i++;

    Init_Res(work, GV_StrCode("cam_color_cur"), poly, -146, -90, -142, 86, 0, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->z[i] = NULL;
    i++;

    Init_Res(work, GV_StrCode("cam_color_cur"), poly, -146, -90, -142, 86, 0, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->z[i] = NULL;
    i++;

    Init_Res(work, GV_StrCode("cam_color_cur"), poly, -146, -90, -142, 86, 0, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->z[i] = NULL;
    i++;

    Init_Res(work, GV_StrCode("cam_ex_name"), poly, -144, 90, -40, 102, 1, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->z[i] = NULL;
    i++;

    Init_Res(work, GV_StrCode("cam_ex_color"), poly, -42, 90, 18, 102, 1, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->z[i] = NULL;
    i++;

    Init_Res(work, GV_StrCode("cam_ex_exor"), poly, 17, 90, 101, 102, 1, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->z[i] = NULL;
    i++;

    Init_Res(work, GV_StrCode("cam_ex_exit"), poly, 100, 90, 144, 102, 1, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->z[i] = NULL;
    i++;

    Init_Res(work, GV_StrCode("cam_ex_ji1_l"), poly, -139, 90, 5, 104, 1, 0);
    setRGB0(poly, 192, 192, 192);
    poly++;
    work->z[i] = NULL;
    i++;

    Init_Res(work, GV_StrCode("cam_ex_ji1_r"), poly, 5, 90, 133, 104, 1, 0);
    setRGB0(poly, 192, 192, 192);
    poly++;
    work->z[i] = NULL;
    i++;

    Init_Res(work, GV_StrCode("cam_ex_ji2"), poly, -139, 90, 89, 104, 1, 0);
    setRGB0(poly, 192, 192, 192);
    poly++;
    work->z[i] = NULL;
    i++;

    Init_Res(work, GV_StrCode("cam_ex_name_b"), poly, -146, -90, -142, 86, 0, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->z[i] = NULL;
    i++;

    Init_Res(work, GV_StrCode("cam_ex_color_b"), poly, -146, -90, -142, 86, 0, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->z[i] = NULL;
    i++;

    Init_Res(work, GV_StrCode("cam_ex_exor_b"), poly, -146, -90, -142, 86, 0, 0);
    setRGB0(poly, 86, 137, 116);
    poly++;
    work->z[i] = NULL;
    i++;

    if (GCL_GetOption('e') != NULL)
    {
        work->end_proc = GCL_StrToInt(GCL_NextStr());
    }
    else
    {
        work->end_proc = -1;
    }

    for (i = 0; i <= 0; i++)
    {
        work->field_49E4 = GCL_GetString(GCL_NextStr());
    }

    work->pad = &GV_PadData[2];
    work->field_28 = 0;
    work->time = 0;

    work->menu.prim = &work->menu_prim;
    work->menu_prim.buf[0] = work->primbuf[0];
    work->menu_prim.buf[1] = work->primbuf[1];

    camera_800C85D8();
    camera_800C82EC();

    work->field_49E0 = 0;
    return 0;
}

void *NewJpeg(int name, int where, int argc, char **argv)
{
    Work *work;

    GM_GameStatus |= STATE_ALL_OFF;

    work = GV_NewActor(GV_ACTOR_MANAGER, sizeof(Work));
    if (work != NULL)
    {
        GV_SetNamedActor(&work->actor, CameraAct_800CE404, Die, "camera.c");

        if (GetResources(work, where) < 0)
        {
            GV_DestroyActor(&work->actor);
            return NULL;
        }
    }
    return (void *)work;
}
