#include <stdio.h>
#include <stdlib.h>

#include "libgcl.h"

#include "game.h"           // for linkvar.h, etc.
#include "menu/menuman.h"   // for RadioMemory

short        linkvarbuf[ MAX_LINKVARBUF ];
static short var_buf[ 1024 ];

static short sv_linkvarbuf[ MAX_LINKVARBUF ];
static short sv_var_buf[ 1024 ];

static char stage_name[ 16 ];

extern RadioMemory radio_memory[RADIO_MEMORY_COUNT];

#define SAVE_LINKVAR(buf, var)  (buf[((short*)&var - (short*)&linkvarbuf)])

/*---------------------------------------------------------------------------*/

#ifdef PAL
#define SAVE_VERSION    0x5f
#define SAVE_LINKVAR_COUNT  0x5f
#else
#define SAVE_VERSION    0x60
#define SAVE_LINKVAR_COUNT  0x60
#endif
#define SAVE_VERSION2   0x800

typedef struct SAVE_DATA
{
    int         version;
    int         version2;
    int         totalFrameTime;
    int         padding[3];
    char        stage_name[16];
    short       area_history[8];
    short       linkvar[SAVE_LINKVAR_COUNT];
    short       varbuf[1024];
    RadioMemory radio_memory[RADIO_MEMORY_COUNT];
} SAVE_DATA; // size 0xA38

typedef struct SAVE_FILE
{
    int         size;
    int         checksum;
    SAVE_DATA   data;
} SAVE_FILE;

/*---------------------------------------------------------------------------*/

void GCL_SaveLinkVar( short *ptr )
{
    char *addr;
    int   offset;

    addr = (char *)sv_linkvarbuf;
    offset = (char *)ptr - (char *)linkvarbuf;
    *(short *)(addr + offset) = *ptr;
}

static unsigned int calc_crc32( int len, void *data )
{
    unsigned int i, j;
    unsigned int r;
    char *p;

    r = 0xFFFFFFFF;
    p = data;

    for( i = len; i != 0 ; i-- ){
        r ^= *p++;
        for( j = 8; j != 0; j-- ){
            if( r & 1 ){
                r = ( r >> 1 ) ^ 0xEDB88320;
            } else {
                r >>= 1;
            }
        }
    }
    return r ^ 0xFFFFFFFF;
}

int GCL_MakeSaveFile( char *save_buf )
{
    typedef struct { short f[sizeof(radio_memory) / sizeof(short)]; } RdMem;

    SAVE_FILE *save_file;
    SAVE_DATA *save_data;

    save_file = (SAVE_FILE *)save_buf;
    save_data = &save_file->data;

    save_data->version = SAVE_VERSION;
    save_data->version2 = SAVE_VERSION2;
    save_data->totalFrameTime = gTotalFrameTime;

    GM_LastSaveHours = GM_PlayTimeHours;
    GM_LastSaveSeconds = GM_PlayTimeSeconds;
#ifdef PAL
    SAVE_LINKVAR( sv_linkvarbuf, GM_SaveCount ) = GM_SaveCount;
    SAVE_LINKVAR( sv_linkvarbuf, GM_LastSaveHours ) = GM_PlayTimeHours;
    SAVE_LINKVAR( sv_linkvarbuf, GM_LastSaveSeconds ) = GM_PlayTimeSeconds;
#else
    SAVE_LINKVAR( sv_linkvarbuf, GM_LastSaveHours ) = GM_PlayTimeHours;
    SAVE_LINKVAR( sv_linkvarbuf, GM_LastSaveSeconds ) = GM_PlayTimeSeconds;
    SAVE_LINKVAR( sv_linkvarbuf, GM_SaveCount ) = GM_SaveCount;
#endif

    save_data->padding[0] = 0;
    save_data->padding[1] = 0;
    save_data->padding[2] = 0;

    strcpy( save_data->stage_name, stage_name );
    GM_GetAreaHistory( save_data->area_history );

#ifdef PAL
    memcpy( save_data->linkvar, sv_linkvarbuf, SAVE_LINKVAR_COUNT * sizeof(short) );
    memcpy( save_data->varbuf, sv_var_buf, 1024 * sizeof(short) );
#else
    memcpy( save_data->linkvar, sv_linkvarbuf, 0xC0 );
    memcpy( save_data->varbuf, sv_var_buf, 1024 * sizeof(short) );
#endif

    *(RdMem *)&save_data->radio_memory = *(RdMem *)&radio_memory;

    save_file->size = (void *)save_data + sizeof(SAVE_DATA) - (void *)save_buf;
    save_file->checksum = calc_crc32( sizeof(SAVE_DATA), save_data );

    return save_file->size;
}

int GCL_SetLoadFile( char *save_buf )
{
    typedef struct { short f[sizeof(radio_memory) / sizeof(short)]; } RdMem;

    SAVE_FILE *save_file;
    SAVE_DATA *save_data;

    save_file = (SAVE_FILE *)save_buf;
    save_data = &save_file->data;

    if( ( save_data->version != SAVE_VERSION ) || ( save_data->version2 != SAVE_VERSION2 ) ){
        printf("SAVE DATA VERSION ERROR!!\n");
    }
    if( save_file->checksum != calc_crc32( sizeof(SAVE_DATA), save_data ) ){
        printf("CRC ERROR !!\n");
        return 0;
    }

    gTotalFrameTime = save_data->totalFrameTime;
    strcpy( stage_name, save_data->stage_name );
    GM_SetAreaHistory( save_data->area_history );

#ifdef PAL
    memcpy( sv_linkvarbuf, save_data->linkvar, SAVE_LINKVAR_COUNT * sizeof(short) );
    memcpy( sv_var_buf, save_data->varbuf, 1024 * sizeof(short) );
    memcpy( linkvarbuf, save_data->linkvar, SAVE_LINKVAR_COUNT * sizeof(short) );
    memcpy( var_buf, save_data->varbuf, 1024 * sizeof(short) );
#else
    memcpy( sv_linkvarbuf, save_data->linkvar, 0xC0 );
    memcpy( sv_var_buf, save_data->varbuf, 1024 * sizeof(short) );
    memcpy( linkvarbuf, save_data->linkvar, 0xC0 );
    memcpy( var_buf, save_data->varbuf, 1024 * sizeof(short) );
#endif

    *(RdMem *)&radio_memory = *(RdMem *)&save_data->radio_memory;

    return 1;
}

/*---------------------------------------------------------------------------*/

void GCL_InitVar( void )
{
    int option;
    int level;

    option = GM_Configuration;
    level = GM_GameLevel;

    memset( var_buf, 0, 1024 * sizeof(short) );
#ifdef PAL
    memset( linkvarbuf, 0, (MAX_LINKVARBUF - 1) * sizeof(short) );
#else
    memset( linkvarbuf, 0, MAX_LINKVARBUF * sizeof(short) );
#endif

    GM_GameLevel = level;
    GM_Configuration = option;
}

void GCL_InitClearVar( void )
{
    memset( var_buf, 0, 1024 * sizeof(short) );
#ifdef PAL
    memset( &GM_SaveArea, 0, 0xb2 );
#else
    memset( &GM_SaveArea, 0, 0xb4 );
#endif

    GCL_SaveVar();
}

void GCL_SaveVar( void )
{
#ifdef PAL
    memcpy( sv_linkvarbuf, linkvarbuf, SAVE_LINKVAR_COUNT * sizeof(short) );
#else
    memcpy( sv_linkvarbuf, linkvarbuf, MAX_LINKVARBUF * sizeof(short) );
#endif
    memcpy( sv_var_buf, var_buf, 1024 * sizeof(short) );
    strcpy( stage_name, GM_GetArea( 0 ) );
}

void GCL_RestoreVar( void )
{
    memcpy( linkvarbuf, sv_linkvarbuf, 0x9C );
    memcpy( var_buf, sv_var_buf, 1024 * sizeof(short) );

    GM_SetArea( GV_StrCode( stage_name ), stage_name );
}

// This function takes a GCL variable and return the associated C variable
//
// gcl_variable example: 0x11800002 (difficulty_level)
//     1 = type variable
//     1 = type short
//    80 = linkvarbuf
//  0002 = offset (not index) into linkvarbuf

char *GCL_GetVar( char *top, int *type_p, int *value_p )
{
    int   gcl_var;
    int   gcl_code;
    char *ptr;

    gcl_var = GCL_GetLong( top );
    gcl_code = GCL_GetVarTypeCode( gcl_var );

    *type_p = gcl_code;
    if( GCL_IsGameStateVar( gcl_var ) ){
        ptr = (char *)linkvarbuf;
    } else {
        ptr = (char *)&var_buf;
    }
    ptr += GCL_GetVarOffset( gcl_var );

    switch( gcl_code ){
    case GCL_SHORT: // $w:
    case GCL_STRID: // $s:
    case GCL_PROCID:
        if( gcl_code == GCL_SHORT ){
            *value_p = *(short *)ptr;
        } else {
            *value_p = *(unsigned short *)ptr;
        }
        break;
    case GCL_BYTE: // $b:
    case GCL_CHAR: // $c:
        *value_p = (unsigned char)*ptr;
        break;
    case GCL_BOOL: // $f:
        *value_p = ( *ptr & GCL_GetFlagBitFlag( gcl_var ) ) != 0;
        break;
    default:
        break;
    }
    return top + sizeof(gcl_var);
}

char *GCL_SetVar( char *top, int value )
{
    int   gcl_var, gcl_code;
    char *ptr;
    char  bitFlag;

    gcl_var = GCL_GetLong( top );
    gcl_code = GCL_GetVarTypeCode( gcl_var );

    if( GCL_IsGameStateVar( gcl_var ) ){
        ptr = (char *)linkvarbuf;
    } else {
        ptr = (char *)&var_buf;
    }
    ptr += GCL_GetVarOffset( gcl_var );

    switch( gcl_code ){
    case GCL_SHORT: // $w:
    case GCL_STRID: // $s:
    case GCL_PROCID:
        *(unsigned short *)ptr = value;
        break;
    case GCL_BYTE: // $b:
    case GCL_CHAR: // $c:
        *ptr = value;
        break;
    case GCL_BOOL: // $f:
        bitFlag = GCL_GetFlagBitFlag( gcl_var );
        if( value ){
            *ptr |= bitFlag;
        } else {
            *ptr &= ~(char)bitFlag;
        }
        break;
    default:
        break;
    }
    return top + sizeof(gcl_var);
}

char *GCL_VarSaveBuffer( char *top )
{
    int   gcl_var, gcl_code, value;
    char *ptr;
    char  bitFlag;

    GCL_GetVar( top, &gcl_code, &value );
    gcl_var = GCL_GetLong( top );
    gcl_code = GCL_GetVarTypeCode( gcl_var );

    if( GCL_IsGameStateVar( gcl_var ) ){
        ptr = (char *)sv_linkvarbuf;
    } else {
        ptr = (char *)&sv_var_buf;
    }
    ptr += GCL_GetVarOffset( gcl_var );

    switch( gcl_code ){
    case GCL_SHORT: // $w:
    case GCL_STRID: // $s:
    case GCL_PROCID:
        *(short *)ptr = (short)value;
        break;
    case GCL_BYTE: // $b:
    case GCL_CHAR: // $c:
        *ptr = (char)value;
        break;
    case GCL_BOOL: // $f:
        bitFlag = GCL_GetFlagBitFlag( gcl_var );
        if( value ){
            *ptr |= bitFlag;
        } else {
            *ptr &= ~bitFlag;
        }
    case GCL_VECTOR:
    case GCL_STRING:
    default:
        break;
    }
    return top + sizeof(gcl_var);
}
