#include "radio.h"

#include <stdio.h>
#include <stdlib.h>
#include <libapi.h>

#include "mgstype.h"
#include "mts.h"
#include "taskid.h"
#include "libgv.h"
#include "libfs.h"
#include "libgcl.h"
#include "menuman.h"
#include "game.h"
#include "strcode.h"

#define MakeVoxCode(x)  ((unsigned int)x[0] << 24) | \
                        ((unsigned int)x[1] << 16) | \
                        ((unsigned int)x[2] <<  8) | \
                        ((unsigned int)x[3])

#define load_big_endian_int(addr) ((int)((addr[0] << 24) | (addr[1] << 16) | (addr[2] << 8) | addr[3]))
#define load_big_endian_short_1(addr) ((short)((addr[0] << 8) | addr[1]))
#define load_big_endian_short_2(addr) (((addr)[1] | ((addr)[0] << 8)))

#define CODEC_TASK_STACK_SIZE 0x800

void radio_anim_with_subtitles_800471AC(RADIO_T *unk, unsigned char *pScript)
{
    int            faceCharaCode;
    int            faceImageName;
    int            faceUnk;
    unsigned char *ptr;
    int            isSnake;

    ptr = menu_gcl_read_word_80047098(&faceCharaCode, pScript);
    ptr = menu_gcl_read_word_80047098(&faceImageName, ptr);
    ptr = menu_gcl_read_word_80047098(&faceUnk, ptr);
    isSnake = faceCharaCode == SNAKE_NAME;
    unk->field_C_pScript = ptr;
    printf("set chara code %d\n", faceCharaCode);
    if (faceUnk >= 1)
    {
        menu_800470B4(isSnake, unk, faceCharaCode, faceImageName, faceUnk, 1);
        mts_slp_tsk();
    }
    else
    {
        menu_800470B4(isSnake, unk, faceCharaCode, faceImageName, faceUnk, 0);
    }
    unk->field_0_state = 1;
    mts_slp_tsk();
}

void radio_anim_face_80047280(RADIO_T *unk, unsigned char *pScript)
{
    int faceCharaCode;
    int faceImageName;
    int faceUnk;
    int faceUnk_cond;

    pScript = menu_gcl_read_word_80047098(&faceCharaCode, pScript);
    pScript = menu_gcl_read_word_80047098(&faceImageName, pScript);
    pScript = menu_gcl_read_word_80047098(&faceUnk, pScript);
    if (faceUnk < 0x101)
    {
        faceUnk_cond = 1;
    }
    else
    {
        faceUnk_cond = 0;
        faceUnk -= 0x100;
    }
    menu_800470B4(faceCharaCode == SNAKE_NAME, unk, faceCharaCode, faceImageName, faceUnk, faceUnk_cond);
    if (faceUnk_cond)
    {
        mts_slp_tsk();
    }
    printf("ANIME CHARA %d CODE %d\n", faceCharaCode, faceImageName);
}

void radio_voice_80047330(RADIO_T *unk, unsigned char *pScript)
{
    unsigned int voxCode = MakeVoxCode(pScript);

    pScript += sizeof(unsigned int);
    printf("voxcode %X\n", voxCode);
    if ((unk->field_18 & 0x100) == 0)
    {
        SwEnterCriticalSection();
        sub_80037EE0(voxCode, 0);
        SwExitCriticalSection();
        unk->field_14_bInExecBlock = 1;
        menu_gcl_exec_block_800478B4(unk, pScript);
        unk->field_14_bInExecBlock = 0;
        while (GM_StreamStatus() != -1) // wait vox finish ?
        {
            mts_wait_vbl(2);
        }
    }
    else
    {
        menu_gcl_exec_block_800478B4(unk, pScript);
    }
}

void radio_sound_80047414(RADIO_T *unk, unsigned char *pScript)
{
    unsigned char *ptr;
    int            val;
    int            i;

    switch (*pScript)
    {
    case 0x00:
        ptr = pScript;
        ptr++;
        GM_SetSound(MakeVoxCode(ptr), SD_ASYNC);
        break;

    case 0x01:
        val = pScript[1];
        i = (signed short int)(pScript[3] | (pScript[2] << 8));
        for (; i > 0; i--)
        {
#ifdef PAL
            mts_set_pad_vibration(1, 2);
            mts_set_pad_vibration2(1, val);
#else
            if (val > 0)
            {
                mts_set_pad_vibration(1, 2);
                mts_set_pad_vibration2(1, val);
            }
#endif
            mts_wait_vbl(1);
        }
        break;
    }
}

unsigned char *radio_getNextValue_800474EC(int *retValue, unsigned char *pScript)
{
    int code;

    return GCL_GetNextValue(pScript, &code, retValue);
}

#ifdef PAL
void radio_if_80047514(RADIO_T *unk, unsigned char *pScript)
{
    int expr_result;
    int code;

loop:
    pScript = radio_getNextValue_800474EC(&expr_result, pScript);
loop2:
    if (expr_result)
    {
        menu_gcl_exec_block_800478B4(unk, pScript);
        return;
    }
    pScript = radio_moveToNext_80047880(unk, pScript);
    if (*pScript == RDCODE_ENDLINE)
    {
        code = pScript[1];
        pScript += 2;
        if (code == RDCODE_ELSEIF)
        {
            goto loop;
        }
        else if (code != RDCODE_ELSE)
        {
            return;
        }
        expr_result = 1;
        goto loop2;
    }
    else
    {
        if (*pScript)
        {
            printf("illegal code %x\n", *pScript);
        }
        return;
    }
}
#else
void radio_if_80047514(RADIO_T *unk, unsigned char *pScript)
{
    int expr_result;
    int code;

    for (;;)
    {
        pScript = radio_getNextValue_800474EC(&expr_result, pScript);
        for (;;)
        {
            if (expr_result)
            {
                menu_gcl_exec_block_800478B4(unk, pScript);
                return;
            }
            pScript = radio_moveToNext_80047880(unk, pScript);
            if (*pScript == RDCODE_ENDLINE)
            {
                code = pScript[1];
                pScript += 2;
                if (code == RDCODE_ELSEIF)
                {
                    break;
                }
                else if (code != RDCODE_ELSE)
                {
                    return;
                }
                expr_result = 1;
            }
            else
            {
                if (*pScript)
                {
                    printf("illegal code %x\n", *pScript);
                }
                return;
            }
        }
    }
}
#endif

void radio_switch_800475B8(RADIO_T *unk, unsigned char *pScript)
{
    int switchValue;
    int caseValue;
    int code;

    pScript = radio_getNextValue_800474EC(&switchValue, pScript);
    for (;;)
    {
        code = *pScript;
        pScript++;
        if (code == RDCODE_SWITCH_CASE)
        {
            pScript = menu_gcl_read_word_80047098(&caseValue, pScript);
            if (switchValue == caseValue)
            {
                menu_gcl_exec_block_800478B4(unk, pScript);
                return;
            }
            else
            {
                pScript = radio_moveToNext_80047880(unk, pScript);
            }
        }
        else if (code == RDCODE_SWITCH_DEFAULT)
        {
            menu_gcl_exec_block_800478B4(unk, pScript);
            return;
        }
        else if (code == RDCODE_NULL)
        {
            return;
        }
        else
        {
            printf("illegal code %x\n", code);
        }
    }
}

void radio_randSwitch_80047660(RADIO_T *unk, unsigned char *pScript)
{
    int randValue;
    int caseValue;
    int code;

    pScript = menu_gcl_read_word_80047098(&randValue, pScript);
    randValue = rand() % randValue;
    for (;;)
    {
        code = *pScript;
        pScript++;
        if (code == RDCODE_RANDSWITCH_CASE)
        {
            pScript = menu_gcl_read_word_80047098(&caseValue, pScript);
            randValue -= caseValue;
            if (randValue < 1)
            {
                menu_gcl_exec_block_800478B4(unk, pScript);
                return;
            }
            pScript = radio_moveToNext_80047880(unk, pScript);
        }
        else
        {
            if (code == RDCODE_NULL)
            {
                return;
            }
            printf("illegal code %x\n", code);
        }
    }
}

void radio_eval_80047748(RADIO_T *unk, unsigned char *pScript)
{
    int value;

    radio_getNextValue_800474EC(&value, pScript);
}

void radio_add_contact_80047768(RADIO_T *unk, unsigned char *pScript)
{
    int contact_freq;

    pScript = menu_gcl_read_word_80047098(&contact_freq, pScript);
    printf("set %d %s\n", contact_freq, pScript);
    MENU_SetRadioMesg(contact_freq, pScript);
}

void radio_memsave_800477B0(RADIO_T *unk, unsigned char *pScript)
{
    int stageIndex = GCL_StrToInt(pScript);

    unk->field_0_state = 3;
    unk->field_C_pScript = GCL_NextStr();
    unk->field_1A_index = stageIndex;
    mts_slp_tsk();
    unk->field_18 &= ~0x100;
}

void radio_prompt_8004780C(RADIO_T *unk, unsigned char *pScript)
{
    unk->field_0_state = BAR_STATE_FORCE_HIDE;
    unk->field_C_pScript = pScript;
    unk->field_1A_index = 0;
    mts_slp_tsk();
}

void radio_varsave_80047838(RADIO_T *unk, unsigned char *pScript)
{
    while (*pScript)
    {
        pScript = GCL_VarSaveBuffer(pScript);
    }
}

unsigned char *radio_moveToNext_80047880(RADIO_T *unk, unsigned char *pScript)
{
    int size;

    pScript++;
    menu_gcl_read_word_80047098(&size, pScript);
    return pScript + size;
}

unsigned char *menu_gcl_exec_block_800478B4(RADIO_T *unk, unsigned char *pScript)
{
#ifdef PAL
    const int      totalSize = (pScript[2] | (pScript[1] << 8));
#else
    const int      totalSize = ((pScript[1] << 8) | (pScript[2]));
#endif
    unsigned char *ptr = pScript + 3;
    int            code;
    int            size;

    while (*ptr)
    {
        if (*ptr == RDCODE_ENDLINE)
        {
            code = ptr[1];
            ptr = menu_gcl_read_word_80047098(&size, ptr + 2);
            switch (code)
            {
            case RDCODE_TALK:
                radio_anim_with_subtitles_800471AC(unk, ptr);
                break;

            case RDCODE_VOICE:
                radio_voice_80047330(unk, ptr);
                break;

            case RDCODE_ANIM:
                radio_anim_face_80047280(unk, ptr);
                break;

            case RDCODE_ADD_CONTACT:
                radio_add_contact_80047768(unk, ptr);
                break;

            case RDCODE_MEMSAVE:
                radio_memsave_800477B0(unk, ptr);
                break;

            case RDCODE_SOUND:
                radio_sound_80047414(unk, ptr);
                break;

            case RDCODE_PROMPT:
                radio_prompt_8004780C(unk, ptr);
                break;

            case RDCODE_VARSAVE:
                radio_varsave_80047838(unk, ptr);
                break;

            case RDCODE_IF:
                radio_if_80047514(unk, ptr);
                break;

            case RDCODE_SWITCH: // not seen yet
                radio_switch_800475B8(unk, ptr);
                break;

            case RDCODE_RANDSWITCH:
                radio_randSwitch_80047660(unk, ptr);
                break;

            case RDCODE_EVAL:
                radio_eval_80047748(unk, ptr);
                break;

            default:
                printf("block exec error\n");
                break;
            }
            ptr += size - sizeof(short);
        }
        else
        {
            printf("illegal code %x\n", *ptr);
        }
    }
    return totalSize + 1 + pScript;
}

RADIO_T *SECTION(".sbss") dword_800ABB38;

//alloc mem for face dat file
void menu_radio_codec_task_proc_80047AA0()
{
    int      field_18;
    unsigned sectorAndSize;
    char    *radioDatIter;
    unsigned startSector;

    faces_group *pFacesGroup;
    unsigned     pFacesGroupSize;

    unsigned fontAddrOffset;

    mts_set_vsync_task();
    radioDatIter = dword_800ABB38->field_8_radioDatFragment;
    radioDatIter += 2;

    sectorAndSize = load_big_endian_int(radioDatIter);
    radioDatIter += 4;

    field_18 = load_big_endian_short_1(radioDatIter);
    radioDatIter += 2;

    while (FS_StreamTaskState())
    {
        mts_wait_vbl(2);
    }

    pFacesGroupSize = (sectorAndSize / 0x1000000) * 2048;
    sectorAndSize &= 0xFFFFFF; // % 0x1000000
    startSector = sectorAndSize;

    dword_800ABB38->field_20_pFacesGroup = GV_AllocMemory(GV_PACKET_MEMORY0, pFacesGroupSize);
    if (dword_800ABB38->field_20_pFacesGroup == NULL)
    {
        printf("NO MEMORY FOR FACE %d\n", pFacesGroupSize);
    }

    // pFacesGroup is parsed in menu_radio_codec_task_proc_helper_80046F3C
    pFacesGroup = dword_800ABB38->field_20_pFacesGroup;

    // At the start of the game if you manually call
    // after the initial call, pFacesGroup is 0x25800 bytes
    // large and it is read from FACE.DAT offset 0x13a800.
    FS_LoadFileRequest(FS_FILE_FACE, startSector, pFacesGroupSize, pFacesGroup);
    while (FS_LoadFileSync() > 0)
    {
        mts_wait_vbl(1);
    }

    menu_radio_codec_task_proc_helper_80046F3C(dword_800ABB38, pFacesGroup);
    printf("face data num %d\n", dword_800ABB38->field_30_face_count);

    dword_800ABB38->field_14_bInExecBlock = 0;
    field_18 &= ~0x1;
    dword_800ABB38->field_18 = field_18;

    fontAddrOffset = load_big_endian_short_2(radioDatIter + 1) + 1;
    font_set_font_addr(1, radioDatIter + fontAddrOffset);

    dword_800ABB38->field_0_state = 0;
    menu_gcl_exec_block_800478B4(dword_800ABB38, radioDatIter);
    dword_800ABB38->field_0_state = 2;

    mts_ext_tsk();
}

void menu_radio_codec_start_task_80047C3C(void)
{
    char *stack_bottom;

    dword_800ABB38->stack = GV_AllocMemory(GV_PACKET_MEMORY0, CODEC_TASK_STACK_SIZE);
    if (!dword_800ABB38->stack)
    {
        printf("NO MEMORY FOR STACK\n");
    }
    dword_800ABB38->field_0_state = 5;

    stack_bottom = dword_800ABB38->stack + CODEC_TASK_STACK_SIZE;
    mts_start_task(MTSID_CD_READ, menu_radio_codec_task_proc_80047AA0, stack_bottom, CODEC_TASK_STACK_SIZE);
}

/**
 * @brief Reset the Character Codec struct by zeroing out the memory.
 * Invoked when the conversation is over.
 *
 * @param pChara Pointer to the struct to clear.
 */
void ResetCharacterCodecStruct(RADIO_T *pChara)
{
    GV_ZeroMemory(pChara, sizeof(RADIO_T));
    pChara->anims[0].field_0_animState = 0;
    pChara->anims[1].field_0_animState = 0;
}

void menu_radio_codec_create_state_80047CE4(MenuWork *work)
{
    RADIO_T *pAllocated = GV_AllocMemory(GV_PACKET_MEMORY0, sizeof(RADIO_T));
    if (!pAllocated)
    {
        printf("no memory\n");
    }
    work->radio = pAllocated;
    dword_800ABB38 = pAllocated;
    ResetCharacterCodecStruct(pAllocated);
    pAllocated->field_38 = 0;
}

void menu_radio_update_helper6_80047D40(MenuWork *work)
{
    GV_FreeMemory(GV_PACKET_MEMORY0, work->radio);
    work->radio = NULL;
}

void menu_init_radio_call( MenuWork *work, int freq, int code )
{
    char pad[8]; // unused stack...
    int offset, size, i, j, r, g, b;
    void *data;
    RADIO_T *radio;
    FACE_ANIM *anim;
    short  *clut;
#ifdef PAL
    int     startSector;
#endif

#ifdef PAL
    // PAL radio codes: low 24 bits = byte offset into RADIO.DAT,
    // high byte = sector count - 1.
    offset = code & 0xffffff;
    size = (((unsigned int)code >> 24) + 1) * 2048;
    startSector = offset / 2048;
    offset -= startSector * 2048;
#else
    offset = code & 0xffff;

    if ( GM_Configuration & GM_CONFIG_ENGLISH )
    {
        size = ( ( code >> 16 ) & 0xff ) * 2048;
        offset += (u_int)code >> 24;
    }
    else
    {
        size = ( (u_int)code >> 24 ) * 2048;
    }
#endif

    data = GV_AllocMemory( GV_PACKET_MEMORY0, size );
    if ( data == NULL )
    {
        printf( "no memory\n" );
        HANGUP();
    }

    radio = work->radio;

    sub_80048124();
    sub_800469F0( radio );

    radio->field_1C_radioDatFragment = data;
#ifdef PAL
    radio->field_8_radioDatFragment = (char *)data + offset;
#else
    radio->field_8_radioDatFragment = data;
#endif
    radio->field_C_pScript = NULL;
    radio->field_4 = freq;
    radio->field_0_state = 0;
    radio->field_38 = 0;

    for ( i = 0; i < 2; i++ )
    {
        anim = &radio->anims[ i ];
        anim->field_0_animState = 0;
        anim->field_4 = 0;
    }

#ifdef PAL
    FS_LoadFileRequest( FS_FILE_RADIO, startSector, size, data );
#else
    FS_LoadFileRequest( FS_FILE_RADIO, offset, size, data );
#endif

    radio->clut = GV_AllocMemory( GV_PACKET_MEMORY0, 512 );
    if ( radio->clut == NULL )
    {
        printf( "no memory\n" );
        HANGUP();
    }

    clut = radio->clut;
    for ( j = 0; j < 256; j++ )
    {
        r = ( j % 6 ) * 4 + 2;
        g = r * 48;
        b = r << 10;
        g &= 31 << 5;
        clut[ j ] = 0x8000 | b | g | r;
    }
}

void menu_radio_codec_helper_helper10_80047EFC(MenuWork *work, int param_2)
{
    int                    i;
    RADIO_T     *pStru;
    FACE_ANIM *pSub;

    pStru = work->radio;
    pStru->field_38 = 1;

    for (i = 0; i < 2; i++)
    {
        pSub = &pStru->anims[i];
        if (param_2 != 0)
        {
            pSub->field_6 = 1;
        }
        else
        {
            pSub->field_6 = 10;
        }
    }
}

void menu_radio_codec_helper_helper3_80047F44(MenuWork *work, int param_2)
{
    int                    i;
    RADIO_T     *pStru;
    FACE_ANIM *pSub;

    pStru = work->radio;

    for (i = 0; i < 2; i++)
    {
        pSub = &pStru->anims[i];
        if (pSub->field_0_animState != 0)
        {
            pSub->field_0_animState = 4;
            if (param_2 != 0)
            {
                pSub->field_6 = -1;
                GM_SeSet2(0, 63, SE_RADIO_DISCONNECT);
            }
            else
            {
                pSub->field_4 = 0;
            }
        }
    }
}

int menu_radio_codec_helper_helper9_80047FF4()
{
    int iVar1;

    iVar1 = FS_LoadFileSync();
    if (iVar1 >= 1)
    {
        return iVar1;
    }

    return 0;
}

void menu_radio_codec_state_2_helper_80048024(void)
{
    menu_radio_codec_start_task_80047C3C();
}

void menu_radio_codec_helper_helper8_80048044(void)
{
    if (mts_get_task_status(MTSID_CD_READ))
    {
        mts_wup_tsk(MTSID_CD_READ);
        dword_800ABB38->field_0_state = 0;
    }
}

//free memory for face dat
void menu_radio_codec_helper_helper7_80048080()
{
    menu_radio_codec_helper_helper7_helper_80046A98(dword_800ABB38);
    GV_FreeMemory(GV_PACKET_MEMORY0, dword_800ABB38->clut);
    GV_FreeMemory(GV_PACKET_MEMORY0, dword_800ABB38->stack);
    GV_FreeMemory(GV_PACKET_MEMORY0, dword_800ABB38->field_20_pFacesGroup);
    GV_FreeMemory(GV_PACKET_MEMORY0, dword_800ABB38->field_1C_radioDatFragment);
    dword_800ABB38->field_1C_radioDatFragment = NULL;
}

void ResetCodecState(void)
{
    ResetCharacterCodecStruct(dword_800ABB38);
}
