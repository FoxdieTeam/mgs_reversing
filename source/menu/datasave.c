#include "menuman.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "mgstype.h"
#include "libgv.h"
#include "libdg.h"
#include "libgcl.h"
#include "game.h"
#include "menu/radio.h"
#include "memcard/memcard.h"
#include "mts.h"
#include "taskid.h"

/*---------------------------------------------------------------------------*/
// gp
int          SECTION(".sbss") dword_800ABB44;
int          SECTION(".sbss") cardman_task_mode;
DATA_INFO   *SECTION(".sbss") data_info;
void        *SECTION(".sbss") stack_800ABB50;
int          SECTION(".sbss") dword_800ABB54;
int          SECTION(".sbss") dword_800ABB58;
int          SECTION(".sbss") dword_800ABB5C;
int          SECTION(".sbss") mcd_last_check_800ABB60[2];
MEMCARD     *SECTION(".sbss") mcd_last_file_800ABB68[2];
SELECT_INFO *SECTION(".sbss") dword_800ABB70;
SELECT_INFO *SECTION(".sbss") dword_800ABB74;
SELECT_INFO *SECTION(".sbss") dword_800ABB78;
MENU_OBJBUF *SECTION(".sbss") objbuf;
int          SECTION(".sbss") dword_800ABB80;
int          SECTION(".sbss") dword_800ABB84;
SELECT_INFO *SECTION(".sbss") dword_800ABB88;
int          SECTION(".sbss") dword_800ABB8C;
int          SECTION(".sbss") dword_800ABB90;
int          SECTION(".sbss") dword_800ABB94;
/*---------------------------------------------------------------------------*/

extern char *MGS_MemoryCardName; /* in mgs.c */

#ifdef PAL
int clutsAndIcons_8009E774[6][40] = {
    {
        0x14A50421, 0x2D6B2108, 0x463139CE, 0x60491661, 0x363929D6, 0x10550C13, 0x151814B7, 0x19BC195A,
        0x12211, 0xEEA00310, 0x20000000, 0xEEC00331, 0x23210012, 0xEEB20243, 0x33332213, 0xEEA10134,
        0x44422233, 0xEEA10123, 0x34322343, 0xEED11212, 0x24444443, 0xEEE02221, 0x24444343, 0xEEE30132,
        0x23444233, 0xEEE00133, 0x22334301, 0xEEB00123, 0x21224420, 0xED000113, 0x22100100, 0xEA100202,
        0x32112344, 0xD1100201, 0x23233200, 0xB1000200, 0x2212100, 0x11000220, 0x1211244, 0x11001241,
    },
    {
        0x14A50421, 0x2D6B2108, 0x463139CE, 0x60491661, 0x363929D6, 0x10550C13, 0x151814B7, 0x19BC195A,
        0x11124444, 0x22221131, 0x21000134, 0x22210222, 0x1114, 0x10001230, 0x10000124, 0x241,
        0x11123234, 0x20234, 0x43334444, 0x10234, 0x44444444, 0x221233, 0x44444444, 0x21011133,
        0x34444444, 0x22100123, 0x34444334, 0x11110013, 0x33444421, 0x11000012, 0x33433443, 0x100001,
        0x23320211, 0xB001001, 0x13333233, 0xBAC10000, 0x1333310, 0xDCB10100, 0x20133444, 0xEECBC100,
    },
    {
        0x14A50421, 0x2D6B2108, 0x463139CE, 0x60491661, 0x363929D6, 0x10550C13, 0x151814B7, 0x19BC195A,
        0x1343023, 0x11102021, 0x13444312, 0x11001020, 0x3444301, 0x120, 0x22343113, 0x10021,
        0x32211213, 0x10012, 0x33334433, 0x21002, 0x24444433, 0x11002002, 0x24444334, 0x22210001,
        0x23444314, 0xAB100010, 0x12444302, 0xCDA10011, 0x22344421, 0xEEBA0002, 0x22212333, 0xEEEC1001,
        0x21200100, 0xEEC10100, 0x12122344, 0xEC312200, 0x2112310, 0xD4233101, 0x1222332, 0x43332102,
    },
    {
        0x14A50421, 0x2D6B2108, 0x463139CE, 0x217414EF, 0x363929D6, 0x10550C13, 0x151814B7, 0x19BC195A,
        0x34455555, 0xFFA12022, 0x255300, 0xFFA12300, 0x241CD, 0xFFA12240, 0x21000BDA, 0xFFA11234,
        0x445521CD, 0xFFB11223, 0x34455300, 0xFFDA1123, 0x33445552, 0xFFFA1122, 0x33445551, 0xFFFA1112,
        0x12344551, 0xFFFB1221, 0x31344551, 0xFFFDA122, 0x31334451, 0xFFFFA112, 0x22014451, 0xFFFFB012,
        0x24213451, 0xFFFFB111, 0x22313441, 0xFFFFB201, 0x22311111, 0xFFFFA310, 0x2333344, 0xFFFFA320,
    },
    {
        0x14A50421, 0x35AD2529, 0x88A4631, 0x217414EF, 0x363929D6, 0x49035844, 0x2A4139A2, 0x1E8316E0,
        0x10013444, 0xEE021020, 0x12221234, 0xEA010031, 0x12224, 0xD0000032, 0x10001224, 0xC0200030,
        0x10022324, 0xC0410332, 0x32233434, 0xC0210333, 0x44444444, 0xC0110233, 0x44444444, 0xEA010133,
        0x44444434, 0xECA10133, 0x34444432, 0xEECBA023, 0x34433443, 0xEEEDD013, 0x33421211, 0xEEEED102,
        0x33333222, 0xEEEEC101, 0x13343310, 0xEEED0100, 0x1334444, 0xEEEA1002, 0x123444, 0xEED01013,
    },
    {
        0x14A50421, 0x35AD2529, 0x88A4631, 0x217414EF, 0x363929D6, 0x44693427, 0x60CD508B, 0x64896CEF,
        0x11001123, 0xEED00210, 0x10000003, 0xEEB01100, 0x11201013, 0xEB200210, 0x12212124, 0xEB020221,
        0x22322234, 0xEC211123, 0x44322144, 0xEDB10123, 0x33321234, 0xEEC01012, 0x23211023, 0xEEEB0112,
        0x22122102, 0xEEED1121, 0x21222332, 0xEEED2122, 0x10121100, 0xEEEC0122, 0x10123433, 0xEEEA0021,
        0x12222100, 0xEEC00021, 0x1221111, 0xEEA00102, 0x22222222, 0xEB000301, 0x12122333, 0xA0000310,
    },
};
#else
int clutsAndIcons_8009E774[6][40] = {
    {
        // CLUT for icon 1 (8 * 4 bytes = 32 bytes)
        0x24A51421, 0x45AD3529, 0x88A5631, 0x217414EF, 0x363929D6, 0x10750C13, 0x195A14D8, 0xEEB19BC,
        // Icon 1 (32 * 4 bytes = 128 bytes): Snake
        0x12211,    0xEA00310, 0x20000000, 0xEC00331, 0x23210012, 0xEB20243, 0x33332213, 0xEA10134,
        0x44422233, 0xEA10123, 0x34322343, 0xED11212, 0x24444443, 0xEE02221, 0x24444343, 0xEE30132,
        0x23444233, 0xEE00133, 0x22334301, 0xEB00123, 0x21224420, 0xD000113, 0x22100100, 0xA100202,
        0x32112344, 0x1100201, 0x23233200, 0x1000200, 0x2212222,  0x1000220, 0,          0,
    },
    {
        // CLUT for icon 2
        0x24A51421, 0x45AD3529, 0x88A5631, 0x217414EF, 0x363929D6, 0x10750C13, 0x195A14D8, 0xEEB19BC,
        // Icon 2: Meryl
        0x11124444, 0x2221131, 0x21000134, 0x2210222, 0x1114,     0x1230,    0x10000124, 0x241,
        0x11123234, 0x20234,   0x43334444, 0x10234,   0x44444444, 0x221233,  0x44444444, 0x1011133,
        0x34444444, 0x2100123, 0x34444334, 0x1110023, 0x33444421, 0x1000012, 0x33433443, 0x100002,
        0x23320211, 0xB001001, 0x13333233, 0xAC10000, 0x1333322,  0xCB10100, 0,          0,
    },
    {
        // CLUT for icon 3
        0x24A51421, 0x45AD3529, 0x88A5631, 0x217414EF, 0x363929D6, 0x10750C13, 0x195A14D8, 0xEEB19BC,
        // Icon 3: Otacon
        0x1343023,  0x1102021, 0x13444312, 0x1001020, 0x3444301,  0x120,     0x22343113, 0x10021,
        0x32211213, 0x10012,   0x33334433, 0x21002,   0x24444433, 0x1002002, 0x24444334, 0x2210001,
        0x23444314, 0xB100010, 0x12444302, 0xDA10011, 0x22344421, 0xEBA0002, 0x22212333, 0xEEC1001,
        0x21310100, 0xEC10100, 0x12132344, 0xC312200, 0x2112222,  0x4233101, 0,          0,
    },
    {
        // CLUT for icon 4
        0x2CA51C21, 0x456B3908, 0x5E3151CE, 0x217414EF, 0x363929D6, 0x10550C13, 0x151814B7, 0x19BC195A,
        // Icon 4: Ninja
        0x34455555, 0xFA12022, 0x255300,   0xFA12300, 0x241CD,    0xFA12240, 0x21000BDA, 0xFA11234,
        0x445521CD, 0xFB11223, 0x34455300, 0xFDA1123, 0x33445552, 0xFFA1122, 0x33445551, 0xFFA1112,
        0x12344551, 0xFFB1221, 0x31344551, 0xFFDA122, 0x31334451, 0xFFFA112, 0x22014451, 0xFFFB012,
        0x24213451, 0xFFFB111, 0x22313441, 0xFFFB201, 0x22312341, 0xFFFA310, 0,          0,
    },
    {
        // CLUT for icon 5
        0x14A90425, 0x35B1252D, 0x88A4635, 0x217414EF, 0x363929D6, 0x49035844, 0x2A4139A2, 0x1E8316E0,
        // Icon 5: Mei Ling
        0x10013444, 0xE021020, 0x12221234, 0xA010031, 0x12224,    0x32,      0x10001224, 0x200030,
        0x10022324, 0x410332,  0x32233434, 0x210333,  0x44444444, 0x110233,  0x44444444, 0xA010133,
        0x44444434, 0xCA10133, 0x34444432, 0xECBA023, 0x34433443, 0xEEDD013, 0x33421211, 0xEEED102,
        0x23333222, 0xEEEC101, 0x12334310, 0xEED0100, 0x1233444,  0xEEA1002, 0,          0,
    },
    {
        // CLUT for icon 6
        0x14A90425, 0x35B1252D, 0x88A4635, 0x217414EF, 0x363929D6, 0x44693427, 0x60CD508B, 0x64896CEF,
        // Icon 6: Campbell
        0x11001123, 0xED00210, 0x10000003, 0xEB01100, 0x11201013, 0xB200210, 0x12212124, 0xB020221,
        0x22322234, 0xC211123, 0x44322144, 0xDB10123, 0x33321234, 0xEC01012, 0x23211023, 0xEEB0112,
        0x22122102, 0xEED1121, 0x21222332, 0xEED2122, 0x10121100, 0xEEC0122, 0x10123433, 0xEEA0021,
        0x12222100, 0xEC00021, 0x1221111,  0xEA00102, 0x22222333, 0xB000301, 0,          0
    }
};
#endif

extern MenuWork Work;

char memoryCardFileName[] = "BISLPM-99999        ";

STATIC int dword_800AB6EC = 0;
STATIC int dword_800AB6F0 = -1;
STATIC int dword_800AB6F4 = 0;

static inline KCB* GET_KCB( MenuWork *work )
{
    return work->kcb;
}

static int menu_cardman_save_file(MEMCARD *card)
{
    int size;
    int hours, minutes;
    int c99;
    int file;
    char *buffer, *buffer_copy;
    int success;
    int retries;
    int level;
    int flags1, flags2;
    int i, idx;

    GM_PadResetDisable = TRUE;

    size = data_info->blocks_count * MEMCARD_BLOCK_SIZE;
    buffer = GV_AllocMemory(GV_PACKET_MEMORY0, size);
    if (!buffer)
    {
        printf("NO MEMORY FOR FILE BODY\n");
    }

    GV_ZeroMemory(buffer, size);

    buffer[0] = 'S';
    buffer[1] = 'C';
    buffer[2] = 0x11;   // static icon
    buffer[3] = data_info->blocks_count;

    idx = data_info->field_0[1];
    buffer_copy = buffer;
    c99 = 99;

    if (idx == 0)
    {
#ifdef PAL
        /* PAL: the if/else chain ends the CSE path, so lv[1] stays lv + 2 */
        short *lv = &GM_ClearFlag;

        flags2 = lv[0];

        if (flags2 < 4)
        {
            idx = flags2;
        }
        else if (flags2 == 6)
        {
            idx = 0;
        }
        else
        {
            idx = 3;
        }

        flags2 |= (lv[1] - 1) * 8;
#else
        idx = GM_ClearFlag;
        flags1 = GM_ClearFlag;

        if (flags1 >= 4)
        {
        idx = 3;
        if (flags1 == 6)
        {
            idx = 0;
        }
        }

        flags2 = flags1 | ((GM_Disk - 1) * 8);
#endif
    }
    else
    {
        flags2 = idx;
    }

    // 96: start position (offset) of CLUT.
    // 160 = 32 + 128 = CLUT + icon
    // The save data title, which comes before the CLUT, is set few lines below.
    memcpy(buffer_copy + 96, clutsAndIcons_8009E774[idx], 160);

    hours = GM_PlayTimeHours;
    minutes = GM_PlayTimeSeconds / 60;
    if (hours > 99)
    {
#ifdef PAL
        minutes = 99;
        hours = 99;
#else
        minutes = hours = c99;
#endif
    }

    // 4: start position (offset) of save data title.
    data_info->make_title(buffer_copy + 4, card, hours, minutes); // Calls makeTitle_8004D008()
    strcpy(memoryCardFileName, MGS_MemoryCardName);

    // 12: start position (offset) of the public part of the memory card file name.
    memoryCardFileName[12] = data_info->field_0[0];
    memoryCardFileName[13] = (hours / 10) + '0';
    memoryCardFileName[14] = (hours % 10) + '0';

    if (data_info->field_0[0] == 71)
    {
        level = GM_GameLevel;
    }
    else
    {
        level = 0;
    }

#ifndef PAL
    if (level < 0)
    {
        level = 0;
        memoryCardFileName[13] |= 0x40;
    }
#endif

    memoryCardFileName[15] = ((minutes / 10) + '0') + ((level & 2) << 5);
    memoryCardFileName[16] = ((minutes % 10) + '0') + ((level & 1) << 6);
    memoryCardFileName[17] = flags2 + '@';
    memoryCardFileName[18] = data_info->field_2 + '@';

#ifndef PAL
    if (data_info->field_0[0] == 71 && data_info->field_2 == 1)
    {
        memoryCardFileName[13] &= 0x40;
        memoryCardFileName[13] |= 0x3A;
        memoryCardFileName[14] = GM_Result + '@';
    }
#endif

    for (i = 0; i < 16; i++)
    {
        flags1 = 0;
        memoryCardFileName[19] = 'A' + i;
        for (file = 0; file < card->file_count; file++)
        {
            if (!strcmp(card->files[file].name, memoryCardFileName))
            {
                flags1 = 1;
            }
        }

        if (!flags1)
        {
            break;
        }
    }

    // 256: start position (offset) of game data (as there is only one icon).
    data_info->make_game_data(buffer_copy + 256); // Calls writeGameData()

    // Now try to physically write to the memory card.
    success = 0;
    for (retries = 4; retries > 0; retries--)
    {
        memcard_write(card->port, memoryCardFileName, 0, buffer, size);
#ifdef PAL
        while (memcard_status() > 0)
#else
        while ((flags2 = memcard_status()) > 0)
#endif
        {
            mts_wait_vbl(2);
        }

        if (memcard_status() == 0)
        {
            // Mark successful write and stop retrying.
            success = 1;
            break;
        }
    }

    GV_FreeMemory(GV_PACKET_MEMORY0, buffer);
    GM_PadResetDisable = FALSE;
    return success;
}

#ifdef PAL
const char *saveCaptions_8009EB4C[] = {
    "\x00",
    "Guardado completado.",
    "Fallo al guardar.",
    "Ocurri\x1f\x18 un error al guardar.",
    "No hay bloques vac\x1f\x13os.",
    "Tarjeta de Memoria no formateada.",
    "Datos guardados.",
    "Fallo al formatear.",
    "Tarjeta de Memoria no detectada.",
    "Guardando...",
    "Comprobando Tarjeta de Memoria...",
    "Formateando Tarjeta de Memoria...",
};

const char *loadCaptions_8009EB7C[] = {
    "\x00",
    "Carga completada.",
    "Fallo al cargar.",
    "Ocurri\x1f\x18 un error al cargar.",
    "Ning\x1f\x1dn archivo guardado.",
    "Tarjeta de Memoria no formateada.",
    "Datos cargados.",
    "Fallo al formatear.",
    "Tarjeta de Memoria no detectada.",
    "Cargando...",
    "Comprobando Tarjeta de Memoria.",
    "Formateando Tarjeta de Memoria.",
};
#else
const char *saveCaptions_8009EB4C[] = {
    "\x00", // Different from the other empty strings used below for some reason
    // セーブが完了しました。 (Save completed.)
    "\x82\x1b\xd0\x06\x82\x36\x81\x0c\x91\x07\x91\x08\x81\x17\x81\x3e\x81\x17\x81\x1f\xd0\x03",
    // セーブできませんでした。 (Could not save.)
    "\x82\x1b\xd0\x06\x82\x36\x81\x27\x81\x0d\x81\x3e\x81\x1b\x81\x53\x81\x27\x81\x17\x81\x1f\xd0\x03",
    // エラーが発生しました。 (An error occurred.)
    "\x82\x08\x82\x49\xd0\x06\x81\x0c\x90\x7e\x90\xca\x81\x17\x81\x3e\x81\x17\x81\x1f\xd0\x03",
    // 空きブロックがたりません。 (Not enough empty blocks.)
    "\x90\x92\x81\x0d\x82\x36\x82\x4d\xc2\x23\x82\x0f\x81\x0c\x81\x1f\x81\x4a\x81\x3e\x81\x1b\x81\x53\xd0\x03",
    // メモリーカードが初期化されていません。 (Memory card is not initialized.)
    "\x82\x41\x82\x42\x82\x4a\xd0\x06\x82\x0b\xd0\x06\x82\x29\x81\x0c\x91\x10\x91\x11\x90\x64\x81\x15\x81\x4c\x81\x26\x81\x04\x81\x3e\x81\x1b\x81\x53\xd0\x03",
    // セーブしました。 (Saved.)
    "\x82\x1b\xd0\x06\x82\x36\x81\x17\x81\x3e\x81\x17\x81\x1f\xd0\x03",
    // フォーマットに失敗しました。 (Failed to format.)
    "\x82\x35\xc2\x09\xd0\x06\x82\x3e\xc2\x23\x82\x28\x81\x2b\x91\x09\x91\x0a\x81\x17\x81\x3e\x81\x17\x81\x1f\xd0\x03",
    // メモリーカードがさされていません。 (Memory card is not inserted.)
    "\x82\x41\x82\x42\x82\x4a\xd0\x06\x82\x0b\xd0\x06\x82\x29\x81\x0c\x81\x15\x81\x15\x81\x4c\x81\x26\x81\x04\x81\x3e\x81\x1b\x81\x53\xd0\x03",
    // セーブ中です。 (Saving.)
    "\x82\x1b\xd0\x06\x82\x36\x90\xcd\x81\x27\x81\x19\xd0\x03",
    // メモリーカードをチェックしています。 (Checking memory card.)
    "\x82\x41\x82\x42\x82\x4a\xd0\x06\x82\x0b\xd0\x06\x82\x29\x81\x52\x82\x21\xc2\x07\xc2\x23\x82\x0f\x81\x17\x81\x26\x81\x04\x81\x3e\x81\x19\xd0\x03",
    // フォーマットしています。 (Formatting.)
    "\x82\x35\xc2\x09\xd0\x06\x82\x3e\xc2\x23\x82\x28\x81\x17\x81\x26\x81\x04\x81\x3e\x81\x19\xd0\x03",
};

const char *loadCaptions_8009EB7C[] = {
    "\x00", // Different from the other empty strings used below for some reason
    // ロードが完了しました。 (Load completed.)
    "\x82\x4d\xd0\x06\x82\x29\x81\x0c\x91\x07\x91\x08\x81\x17\x81\x3e\x81\x17\x81\x1f\xd0\x03",
    // ロードできませんでした。 (Could not load.)
    "\x82\x4d\xd0\x06\x82\x29\x81\x27\x81\x0d\x81\x3e\x81\x1b\x81\x53\x81\x27\x81\x17\x81\x1f\xd0\x03",
    // エラーが発生しました。 (An error occurred.)
    "\x82\x08\x82\x49\xd0\x06\x81\x0c\x90\x7e\x90\xca\x81\x17\x81\x3e\x81\x17\x81\x1f\xd0\x03",
    // セーブファイルがありません。 (There is no save file.)
    "\x82\x1b\xd0\x06\x82\x36\x82\x35\xc2\x01\x82\x04\x82\x4b\x81\x0c\x81\x02\x81\x4a\x81\x3e\x81\x1b\x81\x53\xd0\x03",
    // メモリーカードが初期化されていません。 (Memory card is not initialized.)
    "\x82\x41\x82\x42\x82\x4a\xd0\x06\x82\x0b\xd0\x06\x82\x29\x81\x0c\x91\x10\x91\x11\x90\x64\x81\x15\x81\x4c\x81\x26\x81\x04\x81\x3e\x81\x1b\x81\x53\xd0\x03",
    // ロードしました。 (Loaded.)
    "\x82\x4d\xd0\x06\x82\x29\x81\x17\x81\x3e\x81\x17\x81\x1f\xd0\x03",
    // フォーマットに失敗しました。 (Failed to format.)
    "\x82\x35\xc2\x09\xd0\x06\x82\x3e\xc2\x23\x82\x28\x81\x2b\x91\x09\x91\x0a\x81\x17\x81\x3e\x81\x17\x81\x1f\xd0\x03",
    // メモリーカードがさされていません。 (Memory card is not inserted.)
    "\x82\x41\x82\x42\x82\x4a\xd0\x06\x82\x0b\xd0\x06\x82\x29\x81\x0c\x81\x15\x81\x15\x81\x4c\x81\x26\x81\x04\x81\x3e\x81\x1b\x81\x53\xd0\x03",
    // ロード中です。 (Loading.)
    "\x82\x4d\xd0\x06\x82\x29\x90\xcd\x81\x27\x81\x19\xd0\x03",
    // メモリーカードをチェックしています。 (Checking memory card.)
    "\x82\x41\x82\x42\x82\x4a\xd0\x06\x82\x0b\xd0\x06\x82\x29\x81\x52\x82\x21\xc2\x07\xc2\x23\x82\x0f\x81\x17\x81\x26\x81\x04\x81\x3e\x81\x19\xd0\x03",
    // フォーマットしています。 (Formatting.)
    "\x82\x35\xc2\x09\xd0\x06\x82\x3e\xc2\x23\x82\x28\x81\x17\x81\x26\x81\x04\x81\x3e\x81\x19\xd0\x03",
};
#endif

static int menu_cardman_load_file(MEMCARD *card, int idx)
{
    int   success;
    int   optionFlag;
    short optionFlagTmp;
    int   retries;
    void *buf;

    GM_PadResetDisable = TRUE;
    buf = GV_AllocMemory(GV_PACKET_MEMORY0, MEMCARD_BLOCK_SIZE);
    if (buf == NULL)
    {
        printf("NO MEMORY FOR FILE BODY\n");
    }

    success = 0;
    for (retries = 4; retries > 0; retries--)
    {
        memcard_read(card->port, card->files[idx].name, 0, buf, MEMCARD_BLOCK_SIZE);

        while (memcard_status() > 0)
        {
            mts_wait_vbl(2);
        }

        if (memcard_status() == 0)
        {
            optionFlagTmp = GM_Configuration & ~GM_CONFIG_RADAR_OFF;
            optionFlag = optionFlagTmp;
            // 256: start position (offset) of game data (as there is only one icon).
            if (GCL_SetLoadFile(buf + 256) != 0)
            {
                success = 1;
                if (optionFlag & GM_CONFIG_UNKNOWN_0010)
                {
                    // 0xE100 == GM_CONFIG_ENGLISH | 0x2000 | GM_CONFIG_CAPTION_OFF | GM_CONFIG_SOUND_MONAURAL
#ifdef PAL
                    GM_Configuration = (GM_Configuration & ~0xE000) | (optionFlag & 0xE000);
#else
                    GM_Configuration = (GM_Configuration & ~0xE100) | (optionFlag & 0xE100);
#endif
                }
                if (optionFlag & GM_CONFIG_UNKNOWN_0008)
                {
                    // 0x1007 == GM_CONFIG_SHUKAN_REVERSE | GM_CONFIG_BUTTON_MASK
                    GM_Configuration = (GM_Configuration & ~0x1007) | (optionFlag & 0x1007);
                }
                GM_Configuration &= ~(GM_CONFIG_UNKNOWN_0008 | GM_CONFIG_UNKNOWN_0010);
                GCL_SaveLinkVar(&GM_Configuration);
                if (GM_Configuration & GM_CONFIG_SOUND_MONAURAL)
                {
                    GM_SetSound(SD_MONORAL, SD_ASYNC);
                }
                else
                {
                    GM_SetSound(SD_STEREO, SD_ASYNC);
                }
            }
            break;
        }
    }

    GV_FreeMemory(GV_PACKET_MEMORY0, buf);
    GM_PadResetDisable = FALSE;
    return success;
}

#ifdef PAL
const char *save_prompt_msg_jp_8009EBAC[] = {
    "\x1f" "ASobreescribir?",
    "\x1f" "AFormatear Tarjeta de Memoria?",
};
#else
const char *save_prompt_msg_jp_8009EBAC[] = {
    // 上書きしてよろしいですか？
    "\x91\x0b\x90\x27\x81\x0d\x81\x17\x81\x26\x81\x48\x81\x4d\x81\x17\x81\x04\x81\x27\x81\x19\x81\x0b\xc0\x3f",
    // フォーマットしますか？
    "\x82\x35\xc2\x09\xd0\x06\x82\x3e\xc2\x23\x82\x28\x81\x17\x81\x3e\x81\x19\x81\x0b\xc0\x3f",
};
#endif

const char *save_prompt_msg_en_8009EBB4[] = {"OVERWRITE OK?", "FORMAT OK?"};

static int menu_cardman_send_result(int param_1)
{
    dword_800ABB58 = param_1;
    printf("REQUEST %X\n", param_1);
    mts_slp_tsk();
    printf("RESULT %X\n", dword_800ABB5C);
    return dword_800ABB5C;
}

STATIC int dword_800AB6FC = -1;
STATIC int dword_800AB700 = 0;

STATIC void menu_cardman_task(void)
{
    int temp_a0;
    int temp_a0_2;
    int temp_s0;
    int err;
    int temp_v0;
    int temp_v0_2;
    int fidx;
    int temp_v1;
    int temp_v1_2;
    int port;
    int var_s2;
    MEMCARD *card;
    int negone;
    int one;
#ifdef PAL
    int *pLastCheck;
#endif

    mts_set_vsync_task();
    dword_800ABB54 = 1;

loop_3:
    menu_cardman_send_result(0x100000A);

    temp_a0 = dword_800AB6FC;
    var_s2 = 0;

    if (temp_a0 == -1)
    {
        int mask;
        dword_800AB700 = 0;

        for (port = 0; port < 2; port++)
        {
            mask = 0x1000000;
            temp_v0 = memcard_check(port);
            temp_v1 = temp_v0 & 0xFF;
            mcd_last_check_800ABB60[port] = temp_v1;

            if ((temp_v0 & mask) && dword_800AB6F0 == port)
            {
                dword_800AB6F0 = -1;
            }

            if (temp_v1 != 3)
            {
                var_s2 += 1;
                dword_800AB700 |= 1 << port;
            }
        }

        if (var_s2 == 0)
        {
            menu_cardman_send_result(0x41000008);

            for (port = 0; port < 2; port++)
            {
                if ((memcard_check(port) & 0xFF) != 3)
                {
                    dword_800ABB54 = 1;
                    goto loop_3;
                }
            }

            dword_800ABB54 = 2;
            dword_800AB6F0 = -1;
            goto block_73;
        }

        dword_800ABB5C = -2;
        dword_800ABB58 = 0x20000001;
        dword_800AB700 &= ~0x80;
#ifdef PAL
        pLastCheck = mcd_last_check_800ABB60;
#endif
        one = 1;
        negone = -1;

loop_18:
        for (port = 0; port < 2; port++)
        {
            temp_a0_2 = memcard_check(port) & 0xFF;
#ifdef PAL
            if (temp_a0_2 != pLastCheck[port])
            {
                pLastCheck[port] = temp_a0_2;
#else
            if (temp_a0_2 != mcd_last_check_800ABB60[port])
            {
                mcd_last_check_800ABB60[port] = temp_a0_2;
#endif
                if (temp_a0_2 == 3)
                {
                    dword_800AB700 &= ~(one << port);
                    if (dword_800AB6F0 == port)
                    {
                        dword_800AB6F0 = negone;
                    }
                }
                else if (temp_a0_2 != 0x80000000)
                {
                    dword_800AB700 |= (one << port);
                }
                dword_800ABB54 = one;
                dword_800AB700 |= 0x80;
            }
        }

        temp_v1_2 = dword_800ABB5C;

        if (temp_v1_2 >= 0)
        {
            if ((dword_800AB700 == 0) || !(dword_800AB700 & (one << temp_v1_2)))
            {
                dword_800AB6FC = negone;
                dword_800AB6F0 = negone;
                dword_800ABB54 = 1;
                goto loop_3;
            }
            dword_800AB6FC = temp_v1_2;
            if (dword_800AB6F0 != temp_v1_2)
            {
                dword_800AB6EC = negone;
            }
            dword_800AB6F0 = temp_v1_2;
            goto block_34;
        }

        if (temp_v1_2 != negone)
        {
block_34:
            port = 0;
            if (dword_800ABB5C == -2)
            {
                goto loop_18;
            }

            goto block_40;
        }
        menu_cardman_send_result(0x80000000);
        return;
    }
    else
    {
        temp_v0_2 = memcard_check(temp_a0);
        if (temp_v0_2 & 0x1000000)
        {
            dword_800AB6EC = -1;
        }
        temp_v0_2 &= 0xFF;

        mcd_last_check_800ABB60[dword_800AB6FC] = temp_v0_2;
        if (mcd_last_check_800ABB60[dword_800AB6FC] == 3)
        {
            dword_800AB6FC = -1;
            dword_800AB6EC = -1;
            goto loop_3;
        }

block_40:
        temp_s0 = mcd_last_check_800ABB60[dword_800AB6FC];
        if (temp_s0 != 0x80000000)
        {
            if (temp_s0 == 1)
            {
                menu_cardman_send_result(0x43000005);
                if (cardman_task_mode == 0)
                {
                    if (menu_cardman_send_result(0x10000001) == 0)
                    {
                        err = memcard_check(dword_800AB6FC) & 0xFF;
                        if (err != temp_s0)
                        {
                            menu_cardman_send_result(0x45000003);
                            goto loop_3;
                        }

                        menu_cardman_send_result(0x0100000B);

                        if (!memcard_format(dword_800AB6FC))
                        {
                            dword_800AB6FC = -1;
                            menu_cardman_send_result(0x45000007);
                            goto block_72;
                        }

                        mcd_last_check_800ABB60[dword_800AB6FC] = memcard_check(dword_800AB6FC) & 0xFF;

                        if (mcd_last_check_800ABB60[dword_800AB6FC] == 0)
                        {
                            dword_800AB6F4 = err;
                            goto block_51;
                        }
                        else
                        {
                            menu_cardman_send_result(0x45000003);
                            goto block_72;
                        }
                    }

                    dword_800ABB54 = 4;
                    dword_800AB6FC = -1;
                    goto loop_3;
                }
                else
                {
                    dword_800ABB54 = 4;
                    dword_800AB6FC = -1;
                    goto loop_3;
                }
            }
block_51:
            card = memcard_files(dword_800AB6FC);
            mcd_last_file_800ABB68[dword_800AB6FC] = card;

            if (card == NULL)
            {
                menu_cardman_send_result(0x45000003);
                goto loop_3;
            }

loop_52:
            fidx = menu_cardman_send_result(0x20000000);

            if (fidx < 0)
            {
                dword_800AB6FC = -1;
                goto loop_3;
            }

            if (memcard_check(dword_800AB6FC) != 0)
            {
                menu_cardman_send_result(0x45000003);
                goto loop_3;
            }

            if (cardman_task_mode == 0)
            {
                if (fidx < 16)
                {
                    if (menu_cardman_send_result(0x10000000) != 0)
                    {
                        goto loop_52;
                    }

                    if (memcard_check(dword_800AB6FC) != 0)
                    {
                        menu_cardman_send_result(0x45000003);
                        goto loop_3;
                    }

                    if (memcard_delete(dword_800AB6FC, card->files[fidx].name) == 0)
                    {
                        menu_cardman_send_result(0x45000003);
                        goto block_72;
                    }

                    card = memcard_files(dword_800AB6FC);
                    mcd_last_file_800ABB68[dword_800AB6FC] = card;
                }

                if (card->free_blocks == 0)
                {
                    menu_cardman_send_result(0x43200004);
                    goto block_72;
                }

                menu_cardman_send_result(0x01000009);

                if (menu_cardman_save_file(card) != 0)
                {
                    goto block_75;
                }
            }
            else
            {
                menu_cardman_send_result(0x01000009);

                if (menu_cardman_load_file(card, fidx) != 0)
                {
                    goto block_69;
                }
            }
        }

        menu_cardman_send_result(0x45000003);
        goto block_72;

block_69:
        cardman_task_mode = 2;
block_75:
        dword_800ABB54 = 0;
        menu_cardman_send_result(0xC1000001);
        return;

block_72:
        dword_800ABB54 = 5;

block_73:
        menu_cardman_send_result(0xC5000002);
    }
}

STATIC void init_file_mode_helper_8004A424( int mode )
{
    stack_800ABB50 = GV_AllocMemory( GV_PACKET_MEMORY0, 2048 );
    if ( stack_800ABB50 == NULL )
    {
        printf( "NO MEMORY FOR STACK\n" );
    }

    cardman_task_mode = mode;
    mts_start_task( MTSID_MEMORY_CARD, menu_cardman_task, stack_800ABB50 + 2048, 2048 );
}

//file may be split here

const char *dword_8009EBBC[] = {
    NULL,
    NULL,
    "COMPLETE",
    NULL,
    "ERROR"
};

// The small triangle above the files list suggesting that there are more entries.
MENU_TRI upperTriangle_8009EBD0 = {155, 79, 160, 74, 165, 79, 0x80808080};
// The small triangle below the files list suggesting that there are more entries.
MENU_TRI lowerTriangle_8009EBE0 = {156, 184, 160, 188, 164, 184, 0x80808080};

static void add_select_info(MenuPrim *prim, SELECT_INFO *info);

static void move_coord( int *coord, int num )
{
    int i;

    for ( i = 0; i < num; i++, coord += 2 )
    {
        coord[ 0 ] += coord[ 1 ];
    }
}

static void menu_do_obj_moji( MenuPrim *prim, MENU_OBJENT *obj )
{
    TextConfig config;
    MOJI_OBJ *moji; 

    moji = obj->data;

    if ( obj->state == 1 )
    {
        move_coord( &moji->x, 2 );
        moji->color = 0x3d482e;
    }

    config.xpos = moji->x >> 16;
    config.ypos = moji->y >> 16;
    config.flags = 0x12;
    config.color = moji->color | 0x66000000;
    _menu_number_draw_string2( prim, &config, moji->message );
}

static void menu_do_obj_line( MenuPrim *prim, MENU_OBJENT *obj )
{
    LINE_OBJ *line;
    LINE_F2 *pack;

    line = obj->data;

    if ( obj->state == 1 )
    {
        move_coord( &line->x0, 4 );
    }

    if ( line->x0 != line->x1 || line->y0 != line->y1 )
    {
        _NEW_PRIM( pack, prim );
        LSTORE( line->color, &pack->r0 );
        pack->x0 = line->x0 >> 16;
        pack->y0 = line->y0 >> 16;
        pack->x1 = line->x1 >> 16;
        pack->y1 = line->y1 >> 16;
        setLineF2( pack );
        addPrim( prim->ot, pack );
    }
}

static void menu_do_cursor( MenuPrim *prim, MENU_OBJENT *obj )
{
    CURSOR_OBJ *cursor;
    int x, y, w, h;
    TILE *pack;

    cursor = obj->data;

    if ( obj->state == 1 )
    {
        move_coord( &cursor->x, 4 );
    }

    x = cursor->x >> 16;
    y = cursor->y >> 16;
    w = cursor->w >> 16;
    h = cursor->h >> 16;

    x -= w / 2;
    y -= h / 2;

    _NEW_PRIM( pack, prim );
    LSTORE( 0x72A452, &pack->r0 );
    setTile( pack );
    setXY0( pack, x, y );
    setWH( pack, w, h );
    setSemiTrans( pack, 0 );
    addPrim( prim->ot, pack );

    radio_draw_face_frame( prim, x, y, w, h );
    radio_draw_face_frame( prim, x, y, w, h );
}

static void menu_do_obj_menu( MenuPrim *prim, MENU_OBJENT *obj )
{
    MENU_OBJ *menu;

    menu = obj->data;

    if ( obj->state == 1 )
    {
        move_coord( &menu->x, 2 );
    }

    menu->info->xofs = menu->x >> 16;
    menu->info->yofs = menu->y >> 16;
    add_select_info( prim, menu->info );
}

static void menu_init_objects( void )
{
    int i;

    objbuf = GV_AllocMemory( GV_PACKET_MEMORY0, sizeof(MENU_OBJBUF) );
    if ( objbuf == NULL )
    {
        printf( "NO MEMORY FOR OBJ\n" );
    }

    for ( i = 0; i < 12; i++ )
    {
        objbuf->obj[ i ].state = 0;
    }
}

static void menu_close_objects( void )
{
    GV_FreeMemory(GV_PACKET_MEMORY0, objbuf);
}

static void menu_set_moji_obj( int index, int x, int y, int time, int message )
{
    MENU_OBJENT *obj;
    MOJI_OBJ *moji;

    obj = &objbuf->obj[ index ];
    moji = &objbuf->moji[ index ];

    moji->message = dword_8009EBBC[ message ];

    obj->func = menu_do_obj_moji;
    obj->data = moji;

    if ( message < 0 )
    {
        obj->state = 0;
        return;
    }

    if ( time <= 0 )
    {
        moji->x = x << 16;
        moji->y = y << 16;
        obj->state = 2;
    }
    else
    {
        moji->dx = ( ( x << 16 ) - moji->x ) / time;
        moji->dy = ( ( y << 16 ) - moji->y ) / time;
        obj->state = 1;
    }

    moji->color = 0x748956;
    obj->time = time;
}

static void menu_set_menu_obj( int index, int x, int y, int time, SELECT_INFO *info )
{
    MENU_OBJENT *obj;
    MENU_OBJ *menu;

    obj = &objbuf->obj[ index ];
    menu = &objbuf->menu;

    obj->func = menu_do_obj_menu;
    obj->data = menu;

    if ( time <= 0 )
    {
        menu->x = x << 16;
        menu->y = y << 16;
        obj->state = 2;
    }
    else
    {
        menu->dx = ( ( x << 16 ) - menu->x ) / time;
        menu->dy = ( ( y << 16 ) - menu->y ) / time;
        obj->state = 1;
    }

    menu->info = info;
    obj->time = time;
}

static void menu_set_line_obj( int index, int x0, int y0, int x1, int y1, int time )
{
    MENU_OBJENT *obj;
    LINE_OBJ *line;

    obj = &objbuf->obj[ index ];
    line = &objbuf->line[ index - 5 ];

    obj->func = menu_do_obj_line;
    obj->data = line;

    if ( time <= 0 )
    {
        line->x0 = x0 << 16;
        line->y0 = y0 << 16;
        line->x1 = x1 << 16;
        line->y1 = y1 << 16;
        obj->state = 2;
    }
    else
    {
        line->dx0 = ( ( x0 << 16 ) - line->x0 ) / time;
        line->dy0 = ( ( y0 << 16 ) - line->y0 ) / time;
        line->dx1 = ( ( x1 << 16 ) - line->x1 ) / time;
        line->dy1 = ( ( y1 << 16 ) - line->y1 ) / time;
        obj->state = 1;
    }

    line->color = 0x3d482e;
    obj->time = time;
}

static void menu_set_obj_off( int index )
{
    objbuf->obj[ index ].state = 0;
}

static void menu_set_cursor( int x, int y, int w, int h, int time )
{
    MENU_OBJENT *obj;
    CURSOR_OBJ *cursor;

    obj = &objbuf->obj[ 11 ];
    cursor = &objbuf->cursor;

    obj->func = menu_do_cursor;
    obj->data = cursor;

    if ( time <= 0 )
    {
        cursor->x = x << 16;
        cursor->y = y << 16;
        cursor->w = w << 16;
        cursor->h = h << 16;
        obj->state = 2;
    }
    else
    {
        cursor->dx = ( ( x << 16 ) - cursor->x ) / time;
        cursor->dy = ( ( y << 16 ) - cursor->y ) / time;
        cursor->dw = ( ( w << 16 ) - cursor->w ) / time;
        cursor->dh = ( ( h << 16 ) - cursor->h ) / time;
        obj->state = 1;
    }

    obj->time = time;
}

static void menu_do_objects( MenuPrim *prim )
{
    MENU_OBJENT *obj;
    int i;

    obj = objbuf->obj;

    for ( i = 0; i < 12; i++, obj++ )
    {
        if ( obj->state != 0 )
        {
            if ( obj->time < 0 )
            {
                obj->time++;
            }
            else
            {
                obj->func( prim, obj );

                if ( obj->state == 1 && --obj->time == 0 )
                {
                    obj->state = 2;
                }
            }
        }
    }
}

static void set_sprt_default(SPRT *sprt)
{
    LSTORE( 0x80808080, &sprt->r0 );
    setSprt( sprt );
    setClut( sprt, 960, 510 );
}

// See also drawCaption_800C5EB4() in camera.c
static void menu_init_radio_message_board(MenuWork *menuWork, const char *caption)
{
    int height;
    KCB  *kcb;

    kcb = menuWork->kcb;

    height = kcb->height;
    kcb->height = 14;
    font_clear(kcb);
    kcb->height = height;

    font_draw_string(kcb, 0, 0, caption, 0);
    font_update(kcb);
}

#define FONT_SIZE       14

static void menu_draw_string(SELECT_INFO *info)
{
    int   top;
    int   i, y;
    int   count;
    int   x, val2;
    KCB  *kcb;
    char  mes[32]; // Uses MGS custom encoding.
    char *base;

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

    for (i = 0; i < count; i++, y += FONT_SIZE)
    {
        if (i == 4)
        {
            x = 128;
            y = val2;
        }

// clang-format off
        base = info->menu[ i + top ].mes;
        if( base[ 0 ] != '\0' ){
            //long c;
            data_info->make_menu( mes, base );
            font_draw_string( kcb, x, y, mes, 2 );
        }
        //y += FONT_SIZE;
    }

    font_draw_string( kcb, 0, 0, info->message, 0 );

    font_update( kcb );
}

#define SAVE_MES_X      160
#define SAVE_MES_Y      200

static void show_message( MenuWork *work, u_long *ot, SELECT_INFO *info )
{
    SPRT *sprt;
    KCB *kcb;

    kcb = GET_KCB( work );

    /* メッセージ本体の描画 */

    NEW_PRIM( sprt, work );

    set_sprt_default( sprt );
    setXY0( sprt, SAVE_MES_X - kcb->max_width / 2, SAVE_MES_Y );
    setUV0( sprt, 0, 4 );
    setWH( sprt, 252, 14 );
    addPrim( ot, sprt );
}
// clang-format on

#ifdef PAL
#define DS_ROW_H 16 /* 256-line layout */
#else
#define DS_ROW_H 18
#endif

static void menu_show_menu(MenuWork *work, u_long *ot, SELECT_INFO *info)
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

    int                  sp88;
    int                  freeBlocksCount;
    int                  difficulty;
    int                  sp8C;
    int                  sp90;
    int                  sp94;
    int                  sp98;
    int                  sp9C;
    int                  spA0;
    MENU_CURPOS         *pos;
    MenuPrim            *prim;

    int var_a2;
    int var_s5;
    int i;
    int var_s0;
    int var_t0;

    int mult;
    int mult2;

    unsigned int s8;
    unsigned int s6;

    int new_var;
    int new_var2, new_var3;

    do
    {
    } while (0);

    prim = work->prim;
    s8 = 0;

    if (info->max_num == 0)
    {
        return;
    }

    sp90 = info->top;
    sp8C = info->max_num - info->top;

    s6 = 200;
    if (sp8C > 6)
    {
        sp8C = 6;
    }
    sp94 = 0;
    sp98 = 274;

    var_s5 = 80;

#ifndef PAL
    mult = 52;
#endif
    mult2 = DS_ROW_H;

    new_var2 = DS_ROW_H;
    if (info->open_count > 0)
    {
        if (--info->open_count >= 5)
        {
            return;
        }

#ifdef PAL
        sp9C = (4 - info->open_count) * ((s6 + 10) / 4);
#else
        sp9C = (4 - info->open_count) * mult;
#endif
    }
    else
    {
        sp9C = s6 + 10;
    }

    if (info->field_18 > 0)
    {
        spA0 = --info->field_18 * (mult2 / 4);
    }
#ifdef PAL
    else if (info->field_18 == 0)
    {
        spA0 = 0;
    }
    else
    {
        spA0 = mult2;
    }
#else
    else if (info->field_18 == 0)
    {
        spA0 = 0;
    }
    else
    {
        spA0 = DS_ROW_H;
    }
#endif

    new_var3 = 210;
    for (sp88 = 0; sp88 < sp8C; sp88++)
    {
        new_var = 'A' - 1;

        _NEW_PRIM(pTile, prim);
        LSTORE(0, &pTile->r0);

        setXY0(pTile, s8, s6);
        setWH(pTile, new_var3, new_var2);

        setTile(pTile);
        addPrim(prim->ot, pTile);

        var_a2 = 293;
        if (GV_Clock == 0)
        {
            var_a2 = 288;
        }

        _NEW_PRIM(pPoly, prim);
        LSTORE(0x80808080, &pPoly->r0);

        if ((sp90 + sp88) == info->current)
        {
#ifdef PAL
            var_s0 = mult2;
#else
            var_s0 = DS_ROW_H;
#endif
        }
        else
        {
            var_s0 = spA0;
        }

        pPoly->x0 = 160 - (sp9C / 2);
        pPoly->y0 = var_s5;

        pPoly->x1 = 160 - (sp9C / 2) + sp9C;
        pPoly->y1 = var_s5;

        pPoly->x2 = 160 - (sp9C / 2);
        pPoly->y2 = var_s5 + var_s0;

        pPoly->x3 = 160 - (sp9C / 2) + sp9C;
        pPoly->y3 = var_s5 + var_s0;

        setUVWH(pPoly, s8, s6, 210, DS_ROW_H);

        pPoly->tpage = var_a2;

        setPolyFT4(pPoly);
        setSemiTrans(pPoly, 1);

        addPrim(prim->ot, pPoly);

        if (((sp90 + sp88) == info->current) && (info->enable != 0))
        {
            do
            {
                menu_set_cursor(160, var_s5 + 9, info->height, 16, 2);
            } while (0);
        }

        config.color = 0x66748956;
        config.flags = 0;
        var_s5 += var_s0;

        if ((info->menu[sp90 + sp88].num >= 0) && (info->menu[sp90 + sp88].num < 16))
        {
            pos = &info->menu[sp90 + sp88];

            if (pos->mes[0] == 'G')
            {
                config.xpos = s8 + 178;
                config.ypos = s6 + 3;
                sprintf(discnum, "DISC %d", ((pos->mes[5] - new_var) >> 3) + 1);
                _menu_number_draw_string(prim, &config, discnum);
            }
            else
            {
                config.xpos = s8 + 178;
                config.ypos = s6 + 3;
                _menu_number_draw_string(prim, &config, "TIME");
            }

            if (pos->mes[0] == 'G')
            {
                static const char *difficulty_str_8009EBF0[] = {"EZ", "NM", "HD", "EX"};
                difficulty = ((pos->mes[3] & 0x40) >> 5) | ((pos->mes[4] & 0x40) >> 6);

                config.xpos = s8 + 164;
                config.ypos = s6 + 10;

#ifdef PAL
                _menu_number_draw_string(prim, &config, difficulty_str_8009EBF0[difficulty]);
#else
                if (pos->mes[1] & 0x40)
                {
                    _menu_number_draw_string(prim, &config, "VE");
                }
                else
                {
                    _menu_number_draw_string(prim, &config, difficulty_str_8009EBF0[difficulty]);
                }
#endif
            }

            config.xpos = s8 + 180;
            config.ypos = s6 + 10;

#ifdef PAL
            saveid[0] = pos->mes[1];
            saveid[1] = pos->mes[2];
            saveid[2] = ':';
            saveid[3] = pos->mes[3] & 0x3F;
            saveid[4] = pos->mes[4] & 0x3F;
            saveid[5] = 0;
#else
            saveid[0] = pos->mes[1];
            saveid[1] = pos->mes[2];
            saveid[2] = ':';
            saveid[3] = pos->mes[3] & 0x3F;
            saveid[4] = pos->mes[4] & 0x3F;

            saveid[0] = saveid[0] & 0x3F;

            if (saveid[0] == ':')
            {
                memcpy(saveid, "CLEAR", 6);
            }

            saveid[5] = 0;
#endif
            _menu_number_draw_string(prim, &config, saveid);
        }
        else
        {
            char *msg;
            char *dst = newfile;
            char *plural;
            unsigned char blocksCount;
            long          blocksCount_long; // Why?
            config.ypos = s6 + 8;
            config.flags = 0x2;
            config.xpos = s8 + (sp9C / 2);
            msg = "NEW FILE [ NEED %d BLOCK%s ]";
            blocksCount = data_info->blocks_count;
            blocksCount_long = blocksCount;
            if (blocksCount_long >= 2)
                plural = "S";
            else
                plural = "";

            sprintf(dst, msg, blocksCount, plural);

            _menu_number_draw_string2(prim, &config, newfile);
        }

        if (sp88 == 4)
        {
            sp94 = 128;
            sp98 = 274;
        }

        _NEW_PRIM(pSprt, prim);
        set_sprt_default(pSprt);

        setUV0(pSprt, sp94, sp98);
        setWH(pSprt, 128, 14);
        setXY0(pSprt, s8, s6 + 2);

        addPrim(ot, pSprt);

        _NEW_PRIM(pTpage, prim);
        setDrawTPage(pTpage, 0, 1, getTPage(0, 1, 960, 256));
        addPrim(prim->ot, pTpage);

        sp98 += 14;
    }

    var_t0 = -(sp9C + 10) / 2;

    for (i = 0; i < 2; i++)
    {
        _NEW_PRIM(pLine, prim);

        pLine->x0 = pLine->x1 = var_t0 + 160;
        pLine->y0 = 78;
        pLine->y1 = var_s5 + 4;

        LSTORE(0x748956, &pLine->r0);

        setLineF2(pLine);
        setSemiTrans(pLine, 1);
        addPrim(prim->ot, pLine);

        var_t0 += 10 + sp9C;
    }

    if (info->field_18 >= 0)
    {
        return;
    }

    freeBlocksCount = mcd_last_file_800ABB68[dword_800AB6FC]->free_blocks;

    if (dword_800ABB74->max_num == 1)
    {
        config.xpos = 160;
    }
    else if (dword_800AB6FC == 0)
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

    sprintf(freeBlocksText, "FREE: %d BLOCK%s", freeBlocksCount, (freeBlocksCount > 1) ? "S" : "");
    _menu_number_draw_string2(prim, &config, freeBlocksText);

    // Blinking effect.
    if ((GV_Time % 32) > 10)
    {
        // If the list scrolled up at least once, it means there are more
        // entries above the visible ones, so show the upper triangle.
        if (sp90 > 0)
        {
            menu_draw_triangle(work->prim, &upperTriangle_8009EBD0);
        }

        // If there are more entries below the visible ones
        // (which are always six), show the lower triangle.
        if ((sp90 + 6) < info->max_num)
        {
            menu_draw_triangle(work->prim, &lowerTriangle_8009EBE0);
        }
    }
}

STATIC void menu_radio_do_file_mode_helper12_helper_8004B8FC(char *param_1, char *param_2)
{
    strcpy(param_1, param_2 + 0xc);
}

STATIC void menu_close_select_info(SELECT_INFO *selectInfo)
{
    printf("close info\n");
    if (selectInfo)
    {
        GV_FreeMemory(GV_PACKET_MEMORY0, selectInfo);
    }
}

STATIC void menu_alloc_select_info(SELECT_INFO **selectInfo, int num)
{
    if (!*selectInfo)
    {
        *selectInfo = GV_AllocMemory(GV_PACKET_MEMORY0, (sizeof(MENU_CURPOS) * num) + sizeof(SELECT_INFO));

        if (!*selectInfo)
        {
            printf("NO MEMORY FOR INFO\n");
        }

        printf("alloc info %X\n", (unsigned int)*selectInfo);
    }
}

// See also updateCurrentEntry_800C6984() in camera.c
STATIC void updateCurrentEntry_8004B9C4(SELECT_INFO *info, int dir)
{
    short top;
    short newIndex;
    int   previousIndex;

    previousIndex = info->current;
#ifdef PAL
    info->current += dir;
    newIndex = info->current;
#else
    newIndex = info->current + dir;
    info->current = newIndex;
#endif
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
    menu_draw_string(info);
}

STATIC int menu_radio_do_file_mode_helper12_8004BA80(MenuWork *work, MEMCARD *card, const char *param_3,
                                              SELECT_INFO *info)
{
    MENU_CURPOS *pIter;
    MEMCARD_FILE       *pMcFile;
    int                  i;

    pIter = info->menu;

    strcpy(memoryCardFileName, MGS_MemoryCardName);
    memoryCardFileName[12] = data_info->field_0[0];

    for (i = 0; i < card->file_count; i++)
    {
        pMcFile = &card->files[i];
        printf("FILE %s\n", pMcFile->name);

        if (strncmp(pMcFile->name, memoryCardFileName, 13) == 0)
        {
            menu_radio_do_file_mode_helper12_helper_8004B8FC(pIter->mes, pMcFile->name);
            pIter->num = i;
            pIter++;
        }
    }

    if (cardman_task_mode == 0 && card->free_blocks >= data_info->blocks_count)
    {
        memcpy(pIter->mes, "", 1);
        pIter->num = 16;
        pIter++;
    }

    info->kcb = work->kcb;
    info->max_num = pIter - info->menu;

    if (data_info->field_0[0] != 71)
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
    else if (dword_800AB6EC == -1 || dword_800AB6EC >= info->max_num)
    {
        if (cardman_task_mode == 0 && info->max_num && pIter[-1].num == 16)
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
        info->current = dword_800AB6EC;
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
    updateCurrentEntry_8004B9C4(info, 0);
    return info->max_num != 0;
}

// See also SelectAct_800C32D8() in select.c
STATIC int menu_radio_do_file_mode_helper13_8004BCF8(GV_PAD *pad, int *pOut, SELECT_INFO *info)
{
    int newDir;
    int field_20;
    int press;
    int status;

    if (dword_800AB6F4 != 0)
    {
        dword_800AB6F4 = 0;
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
                        updateCurrentEntry_8004B9C4(info, newDir);
                        info->move_dir_delay = 2;
                    }
                }
                else
                {
                    updateCurrentEntry_8004B9C4(info, newDir);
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
        if (data_info->field_0[0] == 71)
        {
            if (field_20 < 16)
            {
                dword_800AB6EC = info->current;
            }
            else
            {
                dword_800AB6EC = -1;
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

STATIC const char *gMemoryCardNames_8009EC00[] = {
    "MEMORY CARD 1",    // 0
    "MEMORY CARD 2"     // 1
};

STATIC void menu_radio_do_file_mode_helper14_8004BE98(MenuWork *work, char *param_2, SELECT_INFO *info)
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
        bit = 1;
        bit <<= memoryCardNo;

        if (dword_800AB700 & bit)
        {
            strcpy(infoChild->mes, gMemoryCardNames_8009EC00[memoryCardNo]);
            infoChild->num = memoryCardNo;
            if (memoryCardNo == dword_800AB6F0)
            {
                idx = infoChild - info->menu;
            }
            infoChild++;
        }
    }

#ifndef PAL
    idx_copy = idx;
#endif
    if (infoChild == info->menu)
    {
        memcpy(&info->menu[0].mes, "NO CARD", 8);
        infoChild->num = 2;
        infoChild = &info->menu[1];
    }
#ifdef PAL
    idx_copy = idx;
#endif

    info->kcb = work->kcb;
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

STATIC void menu_radio_do_file_mode_helper15_8004C04C(MenuWork *work, const char **srcs, int cnt, int index, const char *field_20,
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

#ifdef PAL
    kcb = work->kcb;

    info->max_num = dest - info->menu;
    info->xofs = 160;
    info->yofs = 128;
    info->width = 64;
    info->current = index;
    info->top = 0;
    info->message = field_20;
    info->field_E = 1;
    info->move_dir = 0;
    info->height = 32;
    info->enable = 1;
    info->kcb = kcb;
}
#else
    kcb = work->kcb;

    info->max_num = dest - info->menu;
    info->current = index;
    info->top = 0;
    info->message = field_20;
    info->field_E = 1;
    info->xofs = 160;
    info->move_dir = 0;
    info->enable = 1;
    info->yofs = 128;
    info->width = 64;
    info->height = 32;
    info->open_count = 4;
    info->kcb = kcb;
}
#endif

static void add_select_info(MenuPrim *prim, SELECT_INFO *info)
{
    int        i;
    int        xpos, ypos;
    TextConfig config;

    config.flags = 0x12;
    if (info->enable != 0)
    {
        config.color = 0x66748956;
    }
    else
    {
        config.color = 0x663d482e;
    }
    config.xpos = info->xofs;
    config.ypos = info->yofs;
    _menu_number_draw_string2(prim, &config, info->message);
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
        config.xpos = xpos;
        ypos = info->yofs;
        config.ypos = ypos + 12;

        if (i == info->current)
        {
            config.color = 0x66748956;
            if (info->enable != 0)
            {
                ypos += 16;
                menu_set_cursor(config.xpos, ypos, info->height, 12, 2);
            }
        }
        else
        {
            config.color = 0x663d482e;
        }
        _menu_number_draw_string2(prim, &config, info->menu[i].mes);
    }
}

STATIC int menu_radio_do_file_mode_helper17_8004C2E4(GV_PAD *pad, int *outParam, SELECT_INFO *info)
{
    short status;

#ifndef PAL
    if (info->open_count > 0)
    {
        info->open_count--;
        return 0;
    }
#endif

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
    if (pad->press & PAD_CIRCLE)
    {
        *outParam = info->menu[info->current].num;
        GM_SeSet2(0, 0x3F, SE_MENU_SELECT);
        return 1;
    }
    if (pad->press & PAD_CROSS)
    {
        GM_SeSet2(0, 0x3F, SE_MENU_EXIT);
        *outParam = info->field_E;
        return 1;
    }
    return 0;
}

int menu_radio_do_file_mode(MenuWork *work, GV_PAD *pad)
{
#ifdef PAL
    TextConfig     textConfig1;
    int            res1, res2;
#else
    TextConfig     textConfig1, textConfig2;
    int            res1, res2, res3;
#endif
    char         **captions;
    SELECT_INFO *info;
    int            xpos;
    int            divisor;
    int            var_v0_2; // ypos?
    unsigned int   flags;
    DR_TPAGE      *tpage;
    u_long        *ot;
    int            flagsExtracted;

    ot = work->prim->ot;
    if (cardman_task_mode == 0)
    {
        captions = (char **)saveCaptions_8009EB4C;
        dword_8009EBBC[0] = data_info->field_4_name;
        dword_8009EBBC[1] = "SAVING...";
        dword_8009EBBC[3] = "NO SPACE";
    }
    else
    {
        captions = (char **)loadCaptions_8009EB7C;
        dword_8009EBBC[0] = "LOAD DATA";
        dword_8009EBBC[1] = "LOADING...";
        dword_8009EBBC[3] = "NO FILE";
    }
    switch (dword_800ABB80)
    {
    case 0:
        sub_80048124();
        dword_800ABB84 = 0;
        font_set_color(work->kcb, 1, 0x19F2, 0);
        font_clut_update(work->kcb);
        dword_800ABB80 = 1;
        dword_800ABB88 = NULL;
        dword_800ABB78 = NULL;
        dword_800ABB74 = NULL;
        dword_800ABB70 = NULL;
        menu_set_moji_obj(0, 160, 100, 0, 0);
        menu_set_cursor(160, 0x67, 0x60, 0xC, 0);
        GM_SeSet2(0, 0x3F, SE_MENU_SELECT);
        dword_800AB6F4 = 0;
        dword_800AB6FC = -1;
        break;
    case 1:
        menu_set_moji_obj(3, 160, 0x80, 0, -1);
        flags = dword_800ABB58;
        if (flags == 0)
        {
            break;
        }
        if (flags == 0xC1000001)
        {
            if (cardman_task_mode == 0)
            {
                strcpy(dword_800ABB70->menu[dword_800ABB70->current].mes, memoryCardFileName + 0xc);
                dword_800ABB70->menu[dword_800ABB70->current].num = 0;
                menu_draw_string(dword_800ABB70);
            }
            menu_set_moji_obj(2, 160, 0x80, 0, 2);
        }
        if (flags == 0x1000009)
        {
            menu_set_moji_obj(2, 160, 0x80, 0, 1);
            menu_set_line_obj(8, 160, 0x6E, 160, 0x7A, 0);
            menu_set_cursor(160, 0x83, 0x60, 0xC, 4);
        }
        if (flags & 0x04000000)
        {
            menu_set_moji_obj(2, 160, 0x80, 0, 4);
            menu_set_cursor(160, 0x83, 0x60, 0xC, 4);
        }
        if (flags & 0x01000000)
        {
            menu_init_radio_message_board(work, captions[(unsigned char)dword_800ABB58]);
            dword_800ABB84 = 0xF;
        }
        if (flags & 0x40000000)
        {
            dword_800ABB80 = 2;
            dword_800ABB84 = 1;
        }
        else if (flags & 0x20000000)
        {
            dword_800ABB84 = 0;
            switch ((unsigned char)dword_800ABB58)
            {
            case 0:
                dword_800ABB80 = 4;
                menu_alloc_select_info(&dword_800ABB70, 0x11);
                dword_800ABB88 = dword_800ABB70;
                if (menu_radio_do_file_mode_helper12_8004BA80(work, mcd_last_file_800ABB68[dword_800AB6FC], "", dword_800ABB70) == 0)
                {
                    menu_init_radio_message_board(work, captions[4]);
                    dword_800ABB84 = 1;
                    menu_set_moji_obj(3, 160, 0x80, 0, 3);
                    menu_set_cursor(160, 0x83, 0x60, 0xC, 4);
                    dword_800ABB54 = 3;
                }
                if (dword_800ABB74 == NULL)
                {
                    menu_alloc_select_info(&dword_800ABB74, 3);
                    menu_radio_do_file_mode_helper14_8004BE98(work, "SELECT MEMORY CARD", dword_800ABB74);
                    divisor = -4;
                    dword_800ABB74->enable = 0;
                }
                else
                {
                    divisor = 4;
                }
                menu_set_moji_obj(0, 0x40, 0x18, 4, 0);
                menu_set_menu_obj(4, 160, 0x28, divisor, dword_800ABB74);
                menu_set_line_obj(5, 0x6C, 0x1A, 160, 0x1A, divisor);
                menu_set_line_obj(6, 160, 0x1A, 160, 0x24, divisor);
                info = dword_800ABB74;
                if (dword_800ABB74->max_num == 1)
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

                if (dword_800ABB88->max_num == 0)
                {
                    xpos = info->xofs;
                    var_v0_2 = 0x7A;
                }
                else
                {
                    var_v0_2 = 0x40;
                }
                menu_set_line_obj(7, xpos, 0x3C, xpos, var_v0_2, -4);
                menu_set_obj_off(8);
                break;
            case 1:
                if (dword_800ABB74 != NULL)
                {
                    divisor = 4;
                }
                else
                {
                    divisor = -4;
                }
                if (dword_800ABB70 != NULL)
                {
                    menu_close_select_info(dword_800ABB70);
                    dword_800ABB70 = NULL;
                }
                menu_alloc_select_info(&dword_800ABB74, 3);
                dword_800ABB88 = dword_800ABB74;
                menu_radio_do_file_mode_helper14_8004BE98(work, "SELECT MEMORY CARD", dword_800ABB74);
                dword_800ABB80 = 3;
                menu_set_moji_obj(0, 160, 0x18, 4, 0);
                menu_set_menu_obj(4, 160, 100, divisor, dword_800ABB74);
                menu_set_line_obj(5, 160, 0x1A, 160, 0x1A, divisor);
                menu_set_line_obj(6, 160, 0x20, 160, 0x60, divisor);
                menu_set_obj_off(7);
                menu_set_obj_off(8);
                break;
            }
        }
        else if (flags & 0x10000000)
        {
            static const char *off_8009EC08[] = {"YES", "NO"};

            flagsExtracted = ((flags >> 20) ^ 1);
            flagsExtracted &= 1;
            dword_800ABB80 = 5;
            menu_alloc_select_info(&dword_800ABB78, 2);
            dword_800ABB88 = dword_800ABB78;
            menu_radio_do_file_mode_helper15_8004C04C(work, off_8009EC08, 2, flagsExtracted,
                                                      save_prompt_msg_en_8009EBB4[(unsigned char)dword_800ABB58], dword_800ABB78);
            menu_init_radio_message_board(work, save_prompt_msg_jp_8009EBAC[(unsigned char)dword_800ABB58]);
            dword_800ABB84 = 1;
        }
        else if ((int)flags < 0)
        {
            dword_800ABB80 = 6;
            dword_800ABB58 = 0;
            mts_wup_tsk(MTSID_MEMORY_CARD);
        }
        else
        {
            dword_800ABB80 = 1;
            dword_800ABB58 = 0;
            mts_wup_tsk(MTSID_MEMORY_CARD);
        }
        break;
    case 2:
        if (pad->press & (PAD_TRIANGLE | PAD_CROSS | PAD_SQUARE | PAD_CIRCLE))
        {
            dword_800ABB84 = 0;
            if (dword_800ABB58 < 0)
            {
                dword_800ABB80 = 6;
                dword_800ABB58 = 0;
            }
            else
            {
                dword_800ABB80 = 1;
                dword_800ABB58 = 0;
            }
            mts_wup_tsk(MTSID_MEMORY_CARD);
            menu_set_moji_obj(3, 160, 0x80, 0, -1);
            menu_set_moji_obj(2, 160, 0x80, 0, -1);
        }
        else
        {
            draw_radio_wait_mark(work, ot);
        }
        break;
    case 3:
        if (dword_800AB700 & 0x80)
        {
            menu_radio_do_file_mode_helper14_8004BE98(work, "SELECT MEMORY CARD", dword_800ABB74);
            dword_800AB700 &= ~0x80;
        }
        textConfig1.xpos = 160;
        textConfig1.ypos = 0xC8;
        textConfig1.flags = 0x12;
        textConfig1.color = 0x66748956;
        _menu_number_draw_string2(work->prim, &textConfig1, "PRESS * TO EXIT");
        if (menu_radio_do_file_mode_helper17_8004C2E4(pad, &res1, dword_800ABB74) != 0)
        {
            printf("Res %d\n", res1);
            dword_800ABB58 = 0;
            dword_800ABB80 = 1;
            dword_800ABB84 = 0;
            dword_800ABB74->enable = 0;
            dword_800ABB5C = res1;
        }
        break;
    case 5:
        if (menu_radio_do_file_mode_helper17_8004C2E4(pad, &res2, dword_800ABB78) != 0)
        {
            printf("Res %d\n", res2);
            dword_800ABB78->enable = 0;
            if (res2 == -1)
            {
                menu_set_obj_off(8);
            }
            dword_800ABB58 = 0;
            dword_800ABB5C = res2;
            mts_wup_tsk(MTSID_MEMORY_CARD);
            dword_800ABB80 = 1;
            dword_800ABB84 = 0;
        }
        else
        {
            add_select_info(work->prim, dword_800ABB88);
            if (dword_800ABB70 != NULL)
            {
                menu_set_line_obj(8, 160, 0x6E, 160, 0x7A, 0);
            }
        }
        break;
    case 4:
#ifdef PAL
    {
        TextConfig textConfig2;
        int        res3;
#endif
        if (dword_800ABB70->max_num != 0)
        {
            textConfig2.xpos = 160;
            textConfig2.ypos = 0xC8;
            textConfig2.flags = 0x12;
            textConfig2.color = 0x66748956;
            _menu_number_draw_string2(work->prim, &textConfig2, "PRESS * TO SELECT MEMORY CARD");
        }
        if (menu_radio_do_file_mode_helper13_8004BCF8(pad, &res3, dword_800ABB70) != 0)
        {
            printf("Res %d\n", res3);
            dword_800ABB70->enable = 0;
            if (res3 == -1)
            {
                menu_close_select_info(dword_800ABB70);
                dword_800ABB70 = NULL;
            }
            else
            {
                dword_800ABB70->field_18 = 4;
            }
            dword_800ABB5C = res3;
            if (dword_800ABB80 == 4)
            {
                dword_800ABB58 = 0;
                mts_wup_tsk(MTSID_MEMORY_CARD);
            }
            dword_800ABB80 = 1;
            dword_800ABB84 = 0;
        }
#ifdef PAL
    }
#endif
        break;
    case 6:
        if (mts_get_task_status(MTSID_MEMORY_CARD) == 0)
        {
            printf("END SAVE MODE\n");
            menu_close_select_info(dword_800ABB70);
            menu_close_select_info(dword_800ABB74);
            menu_close_select_info(dword_800ABB78);
            menu_close_objects();
            GV_FreeMemory(GV_PACKET_MEMORY0, stack_800ABB50);
            GM_Result = dword_800ABB54;
            printf("END STATE %d\n", GM_Result);
            if (cardman_task_mode != 2)
            {
                font_set_color(work->kcb, 1, 0x3BEF, 0);
                return 1;
            }
            return 2;
        }
        break;
    }
    if (dword_800ABB84 >= 2)
    {
        dword_800ABB84--;
    }
    else if (dword_800ABB84 > 0)
    {
        show_message(work, ot, dword_800ABB88);
    }
    NEW_PRIM(tpage, work);
    setDrawTPage(tpage, 0, 1, getTPage(0, 1, 960, 256));
    addPrim(ot, tpage);
    if (dword_800ABB70 != NULL)
    {
        menu_show_menu(work, ot, dword_800ABB70);
    }
    menu_do_objects(work->prim);
    return 0;
}

/*
pAreaNameForMenu uses MGS custom encoding.
pAreaNameForSaveData uses Shift-JIS encoding.

Example for "Heliport":
MGS      : 80 48 80 65 80 6C 80 69 80 70 80 6F 80 72 80 74
Shift-JIS: 82 67 82 85 82 8C 82 89 82 90 82 8F 82 92 82 94
           Ｈ    ｅ    ｌ    ｉ    ｐ    ｏ    ｒ    ｔ
*/
STATIC void getAreaName_8004CF20(int code, char **pAreaNameForMenu, char **pAreaNameForSaveData)
{
    int i;

    if (code == 0)
    {
        *pAreaNameForMenu = "NO PLACE";
        *pAreaNameForSaveData = "\x81\x40";
    }
    GCL_SetArgTop((char *)dword_800ABB8C);
    printf("code %d\n", code);
    for (i = 0; i < code; i++) {
        if (GCL_NextStr() == 0)
        {
            return;
        }
        *pAreaNameForMenu = GCL_GetString(GCL_NextStr());
        if (dword_800ABB90 > 0 && cardman_task_mode == 0)
        {
            *pAreaNameForSaveData = GCL_GetString(GCL_NextStr());
        }
    }
}

char dockAreaName_8009EC10[] = "\x82\x63\x82\x8F\x82\x83\x82\x8B"; // Ｄｏｃｋ

const char *diff_names_8009EC1C[] = {
#ifndef PAL
    "\x81\x6D\x82\x75\x82\x64\x81\x6E", /* ［ＶＥ］ */
#endif
    "\x81\x6D\x82\x64\x82\x79\x81\x6E", /* ［ＥＺ］ */
    "\x81\x6D\x82\x6D\x82\x6C\x81\x6E", /* ［ＮＭ］ */
    "\x81\x6D\x82\x67\x82\x63\x81\x6E", /* ［ＨＤ］ */
    "\x81\x6D\x82\x64\x82\x77\x81\x6E"  /* ［ＥＸ］ */
};

// Called by data_info->make_title
STATIC void makeTitle_8004D008(char *title, MEMCARD *pUnused, int hours, int minutes)
{
    char  playTime[11];
    char *discard;
    char *areaName;

    // 0x824F is the '０' Shift-JIS character.
    playTime[0] = 0x82;
    playTime[1] = (hours / 10) + 0x4f;
    playTime[2] = 0x82;
    playTime[3] = (hours % 10) + 0x4f;
    playTime[4] = 0x81;
    playTime[5] = 0x46;
    playTime[6] = 0x82;
    playTime[7] = (minutes / 10) + 0x4f;
    playTime[8] = 0x82;
    playTime[9] = (minutes % 10) + 0x4f;
    playTime[10] = '\0';
    if (dword_800ABB90 == 0)
    {
        getAreaName_8004CF20(1, &discard, &areaName);
        areaName = dockAreaName_8009EC10;
    }
    else
    {
        getAreaName_8004CF20(dword_800ABB90, &discard, &areaName);
    }

#ifdef PAL
    /* ＭＧＳ */
    sprintf(title, "%s%s%s%s%s%s%s", "\x82\x6C\x82\x66\x82\x72", "\x81\x40", diff_names_8009EC1C[GM_GameLevel], "\x81\x40", playTime, "\x81\x40", areaName);
#else
    /* ＭＧＳ∫ */
    sprintf(title, "%s%s%s%s%s%s", "\x82\x6C\x82\x66\x82\x72\x81\xE7", diff_names_8009EC1C[GM_GameLevel + 1], "\x81\x40", playTime, "\x81\x40", areaName);
#endif
}

// Called by data_info->make_menu
STATIC void getAreaNameForMenu_8004D14C(char *areaNameForMenu, char *param_2)
{
    char *areaName;
    char *discard;
    int   val;

    getAreaName_8004CF20(param_2[6] - 0x40, &areaName, &discard);

    val = (param_2[5] - 0x40) & 7;
    if (val == 0)
    {
        val = 2;
    }
    else if (val < 3)
    {
        val = 1;
    }
    else
    {
        val = 3;
    }
    sprintf(areaNameForMenu, "\f%c%s", val | 0x30, areaName);
}

// Called by data_info->make_game_data
STATIC void writeGameData(char *saveBuf)
{
    int   currentOffset;
    int   size;
    char *saveBufIter;

    currentOffset = 0x100;
    saveBufIter = saveBuf;
    // Note: the counter is incremented here, but the memory card
    // has not been written yet. If a write error occurs and
    // then you save again (this time successfully), the
    // counter is wrong because it is never decremented.
    GM_SaveCount++;
    for (;;)
    {
        size = GCL_MakeSaveFile(saveBufIter);
        currentOffset += size;

        if (currentOffset + size > MEMCARD_BLOCK_SIZE)
        {
            break;
        }

        saveBufIter += size;
        printf("*");
    }
}

static void init_file_mode(DATA_INFO *info, int param_2)
{
    dword_800ABB80 = 0;
    data_info = info;
    menu_init_objects();
    init_file_mode_helper_8004A424(param_2);
}

DATA_INFO dataInfo_8009EC30 = {
    {0x47, 0},                              // field_0
    0,                                      // field_2
    1,                                      // blocks_count
    "SAVE DATA",                            // field_4_name
    (void *)makeTitle_8004D008,             // make_title
    (void *)getAreaNameForMenu_8004D14C,    // make_menu
    (void *)writeGameData                   // make_game_data
};

void init_save_file_mode(int param_1, int param_2)
{
    dataInfo_8009EC30.field_0[1] = 0;
    if (param_2 == 0)
    {
        dataInfo_8009EC30.field_2 = 1;
    }
    else
    {
        dataInfo_8009EC30.field_2 = param_2;
    }
    dword_800ABB8C = param_1;
    dword_800ABB90 = param_2;
    init_file_mode(&dataInfo_8009EC30, 0);
}

void init_load_file_mode(int param_1)
{
    dword_800ABB8C = param_1;
    init_file_mode(&dataInfo_8009EC30, 1);
}

void init_save_image_mode( DATA_INFO *info )
{
    init_radio_message_board( &Work );
    init_file_mode( info, 0 );
}

int menu_radio_8004D334( GV_PAD *pad )
{
    return menu_radio_do_file_mode( &Work, pad );
}

void menu_radio_8004D35C(void)
{
    sub_8004124C(&Work);
}
