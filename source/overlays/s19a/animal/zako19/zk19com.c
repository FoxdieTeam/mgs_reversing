#define ZAKO19_COM_C
#include "zako19.h"
#include "mgstype.h"
#include "libgcl/libgcl.h"
#include "libhzd/libhzd.h"
#include "game/game.h"
#include "libgv/libgv.h"
#include "g_sound.h"
#include "game/camera.h"
#include "include/linkvar.h"

/* .bss definitions (must precede first use to preserve exact section layout) */
SVECTOR   SECTION(".bss") s19a_svec_800E0CC0;
COMMANDER SECTION(".bss") ZAKO14Command;
int       SECTION(".bss") s19a_dword_800E0DE4;   /* unreferenced, pads the command block to 0x120 */
TOP       SECTION(".bss") ZAKO14TOPCOMMAND;
int       SECTION(".bss") ZAKO14_Unknown;
int       SECTION(".bss") ZAKO14_GameFlag;
int       SECTION(".bss") ZAKO14_PlayerAddress;
int       SECTION(".bss") ZAKO14_PlayerMap;
SVECTOR   SECTION(".bss") ZAKO14_PlayerPosition;

/* Forward declarations */
int s19a_800D6558( Work *work );
void s19a_800D659C( int id );
void s19a_800D65BC( int alert );
void s19a_800D65C8( int mode );
void s19a_800D65D4( void );
void s19a_800D6620( void );
int s19a_800D6698( int map, int id );
int s19a_800D670C( char *opt, JDATA *list );
int s19a_800D676C( char *opt, short *zones );
void s03d_800D42DC(void);
int s19a_800D68B4( int mod );
void s19a_800D6DF4( COMMANDER *comm );
int InitWatchers( char *opt );
void s19a_800D7470( CommanderWork *work );
void s19a_800D74B0( CommanderWork *work );
void s19a_800D74B8( SVECTOR *pos );


int s19a_800D6558( Work *work )
{
    int i;

    for ( i = 0; i < 8; i++ )
    {
        if ( ZAKO14Command.watchers[ i ].work == NULL )
        {
            ZAKO14Command.watchers[ i ].work = work;
            ZAKO14Command.watchers[ i ].field_4 = 2;
            return i;
        }
    }

    return -1;
}

void s19a_800D659C( int id )
{
    ZAKO14Command.watchers[ id ].work = NULL;
    ZAKO14Command.watchers[ id ].field_4 = 1;
}

void s19a_800D65BC( int alert )
{
    ZAKO14TOPCOMMAND.alert = alert;
}

void s19a_800D65C8( int mode )
{
    ZAKO14TOPCOMMAND.mode = mode;
}

void s19a_800D65D4( void )
{
    ZAKO14Command.target_addr = ZAKO14_PlayerAddress;
    ZAKO14Command.target_pos = ZAKO14_PlayerPosition;
    ZAKO14Command.target_map = ZAKO14_PlayerMap;
}

void s19a_800D6620( void )
{
    ZAKO14Command.target_addr = HZD_GetAddress( GM_WhereList[ 0 ]->map->hzd, &GM_NoisePosition, -1 );
    ZAKO14Command.target_pos = GM_NoisePosition;
    ZAKO14Command.target_map = GM_PlayerMap;
}

int s19a_800D6698( int map, int id )
{
    JDATA *list;
    int    i;

    list = &ZAKO14Command.jdata;
    if ( list->map == map )
    {
        for ( i = 0; i < list->count; i++ )
        {
            if ( list->data[ i ][ 0 ] == id )
            {
                return list->data[ i ][ 1 ];
            }
        }
    }
    else
    {
        return 0;
    }

    return -1;
}

int s19a_800D670C( char *opt, JDATA *list )
{
    int count;

    count = 0;
    do
    {
        list->data[ count ][ 0 ] = GCL_StrToInt( GCL_NextStr() );
        list->data[ count ][ 1 ] = GCL_StrToInt( GCL_NextStr() );
        count++;
    } while ( GCL_NextStr() != NULL );

    return count;
}

int s19a_800D676C( char *opt, short *zones )
{
    int   count;
    char *str;

    count = 0;
    while ( ( str = GCL_NextStr() ) != NULL )
    {
        *zones = GCL_StrToInt( str );
        zones++;
        count++;
    }

    return count;
}



typedef struct
{
    char   pad00[0x38];
    short  n_zones;
    short  far_zone;
    short  zones[4];
    char   pad44[0x24];
    MAP   *map;
} ZAKO_COMMAND;


void s03d_800D42DC(void)
{
    int      i;
    int      dist1;
    int      dist2;
    int      reset_pos;
    HZD_ZON *zone;
    SVECTOR  svec;

    i = dist1 = reset_pos = 0;

    for (; i < ZAKO14Command.n_zones; i++)
    {
        zone = &ZAKO14Command.map->hzd->def->zones[ZAKO14Command.zones[i]];

        svec.vx = zone->x;
        svec.vy = GM_PlayerPosition.vy;
        svec.vz = zone->z;

        dist2 = GV_DiffVec3(&svec, &GM_PlayerPosition);
        if (dist1 < dist2)
        {
            dist1 = dist2;
            reset_pos = i;
        }
    }

    ZAKO14Command.far_zone = reset_pos;
}


extern int       fprintf( int, const char *, ... );

/* zk19com.c data (zako14com.c layout) */
SVECTOR ZAKO14_TARGET_SIZE = {300, 1500, 300};
SVECTOR ZAKO14_TARGET_FORCE = {0, 0, 0};
SVECTOR ZAKO14_ATTACK_SIZE = {800, 500, 800};
SVECTOR ZAKO14_ATTACK_FORCE = {100, 0, 0};
SVECTOR ZAKO14_TOUCH_SIZE = {300, 800, 300};
SVECTOR ZAKO14_TOUCH_FORCE = {0, 0, 0};
SVECTOR ZAKO14_NO_POINT = {30000, 30000, 30000};
int     ZAKO14_EYE_LENGTH = 4000;



int ChaseDis[ 8 ] = {
    3000, 4000, 7000, 8000,
    8000, 8000, 8000, 8000,
};

int SoundPlayTime = 0;

extern void CleanAsiato( void );

int s19a_800D68B4( int mod )
{
    return ZAKO14Command.time % mod;
}

static void s19a_800D68F4( int *id )
{
    switch ( s19a_800D68B4( 2 ) )
    {
    case 0:
        fprintf( 1, "dareda!!\n" );
        *id = SE_V_ENE_FOUND01;
        break;
    case 1:
        fprintf( 1, "dareda!!\n" );
        *id = SE_V_ENE_FOUND01;
        break;
    }
}

static void s19a_800D6948( int *id )
{
    switch ( s19a_800D68B4( 2 ) )
    {
    case 0:
        fprintf( 1, "nanno otoda!!\n" );
        *id = SE_V_ENE_NOISE;
        break;
    case 1:
        fprintf( 1, "nanno otoda!!\n" );
        *id = SE_V_ENE_NOISE;
        break;
    }
}

static void s19a_800D699C( int *id )
{
    switch ( s19a_800D68B4( 2 ) )
    {
    case 0:
        fprintf( 1, "tadano hakoka\n" );
        *id = SE_V_ENE_JUSTABOX;
        break;
    case 1:
        fprintf( 1, "tadano hakoka\n" );
        *id = SE_V_ENE_JUSTABOX;
        break;
    }
}

static void s19a_800D69F0( int *id )
{
    switch ( s19a_800D68B4( 2 ) )
    {
    case 0:
        fprintf( 1, "kono asiatoha??\n" );
        *id = SE_V_ENE_FOOTPRINTS;
        break;
    case 1:
        fprintf( 1, "kono asiatoha??\n" );
        *id = SE_V_ENE_FOOTPRINTS;
        break;
    }
}

static void s19a_800D6A44( int *id )
{
    switch ( s19a_800D68B4( 2 ) )
    {
    case 0:
        fprintf( 1, "kinoseika !!\n" );
        *id = SE_V_ENE_NOTHING;
        break;
    case 1:
        fprintf( 1, "kinoseika !!\n" );
        *id = SE_V_ENE_NOTHING;
        break;
    }
}

static void s19a_800D6A98( int *id )
{
    switch ( s19a_800D68B4( 3 ) )
    {
    case 0:
        fprintf( 1, "itazo \n" );
        *id = SE_V_ENE_FOUND03;
        break;
    case 1:
        fprintf( 1, "kottida!!\n" );
        *id = SE_V_ENE_FOUND02;
        break;
    case 2:
        fprintf( 1, "kottida!!\n" );
        *id = SE_V_ENE_FOUND02;
        break;
    }
}

static void s19a_800D6B28( int *id )
{
    switch ( s19a_800D68B4( 2 ) )
    {
    case 0:
        fprintf( 1, "haitini modoruzo!!\n" );
        *id = SE_V_ENE_RETURN;
        break;
    case 1:
        fprintf( 1, "haitini modoruzo!!\n" );
        *id = SE_V_ENE_RETURN;
        break;
    }
}

static void s19a_800D6B7C( int *id )
{
    switch ( s19a_800D68B4( 2 ) )
    {
    case 0:
        fprintf( 1, "kottida !!\n" );
        *id = SE_V_ENE_FOUND02;
        break;
    case 1:
        *id = SE_DUMMY;
        return;
    }
}

static int GetSoundId( int id )
{
    switch ( id )
    {
    case 240:
        s19a_800D68F4( &id );
        break;
    case 241:
        s19a_800D6948( &id );
        break;
    case 242:
        s19a_800D699C( &id );
        break;
    case 243:
        s19a_800D69F0( &id );
        break;
    case 244:
        s19a_800D6A44( &id );
        break;
    case 245:
        s19a_800D6B28( &id );
        break;
    case 246:
        s19a_800D6A98( &id );
        break;
    case 247:
        s19a_800D6B7C( &id );
        break;
    }

    return id;
}

static void ChangePrio( COMMANDER *com )
{
    int dis[ 8 ];
    int i, iter, next, tmp;
    Work *work;

    for ( i = 0; i < com->n_watchers; i++ )
    {
        work = com->watchers[ ZAKO14Command.prio[ i ] ].work;
        dis[ i ] = work->sn_dis;
    }

    for ( iter = com->n_watchers - 1; iter >= 0; iter = next )
    {
        next = -1;
        for ( i = 1; i <= iter; i++ )
        {
            if ( dis[ i - 1 ] > dis[ i ] )
            {
                tmp = dis[ i - 1 ];
                dis[ i - 1 ] = dis[ i ];
                dis[ i ] = tmp;

                tmp = ZAKO14Command.prio[ i - 1 ];
                ZAKO14Command.prio[ i - 1 ] = ZAKO14Command.prio[ i ];
                ZAKO14Command.prio[ i ] = tmp;

                next = i - 1;
            }
        }
    }

    for ( i = 0; i < com->n_watchers; i++ )
    {
        work = com->watchers[ ZAKO14Command.prio[ i ] ].work;
        work->chase_dis = ChaseDis[ ZAKO14Command.prio[ i ] ];
    }
}

void s19a_800D6DF4( COMMANDER *comm )
{
    int id, dist, i;
    Work *work;

    if ( --SoundPlayTime < 0 ) SoundPlayTime = 0;
    if ( SoundPlayTime > 0 ) return;

    id = 0;
    dist = 100000;

    for ( i = 0; i < comm->n_watchers; i++ )
    {
        if ( comm->watchers[ i ].field_4 == 2 )
        {
            work = comm->watchers[ i ].work;
            if ( work->pad.sound != 0 && work->sn_dis < dist )
            {
                id = work->pad.sound;
                dist = work->sn_dis;
            }
            work->pad.sound = 0;
        }
    }

    if ( id != 0 )
    {
        SoundPlayTime = 30;
        GM_SeSet2( 0, 48, GetSoundId( id ) );
    }
}

static void UpdateWatcher( WATCHER *watcher, int index )
{
    switch ( watcher->field_8 )
    {
    case 0:
        if ( watcher->field_4 == 1 )
        {
            watcher->field_8 = 1;
            watcher->field_0 = 1;
            ZAKO14Command.field_60++;
        }
        break;
    case 1:
        if ( --watcher->field_0 <= 0 )
        {
            watcher->field_8 = 2;
            watcher->field_0 = 0;
        }
        break;
    case 2:
        switch ( ZAKO14Command.alert_mode )
        {
        case 0:
            if ( ZAKO14Command.field_10C & 0x1 )
            {
                s03d_800D42DC();
                watcher->field_4 = 2;
                watcher->field_8 = 0;
            }
            break;
        case 1:
            if ( ZAKO14Command.field_60 < 255 )
            {
                s03d_800D42DC();
                watcher->field_4 = 2;
                watcher->field_8 = 0;
            }
            break;
        }
        break;
    }
}

static int Max( int a, int b )
{
    return ( a >= b ) ? a : b;
}

static void AlertSetCom( int alert, COMMANDER *comm )
{
    if ( ( comm->alert_level - alert ) > 4 )
    {
        comm->alert_level -= 4;
    }
    else
    {
        comm->alert_level = alert;
    }

    if ( comm->alert_level < ZAKO14TOPCOMMAND.alert )
    {
        comm->alert_level = ZAKO14TOPCOMMAND.alert;
    }

    s19a_800D65BC( 0 );
}

static void ChangeAlert( COMMANDER *comm )
{
    int level;

    switch ( comm->alert_mode )
    {
    case 0:
        if ( comm->alert_level >= 255 )
        {
            comm->alert_level = 255;
            GM_AlertModeSet( 3 );
            comm->alert_mode = 1;
            GM_SeSet2( 0, 63, 42 );
            ZAKO14Command.field_60 = 0;
        }
        break;
    case 1:
        if ( comm->alert_level <= 0 )
        {
            GM_AlertModeSet( 2 );
            comm->alert_mode = 2;
            comm->alert_time = 300;
        }

        level = comm->alert_level;
        if ( level > 256 ) level = 256;
        if ( level > GM_AlertMax ) GM_AlertMax = level;
        break;
    case 2:
        if ( --comm->alert_time <= 0 )
        {
            GM_AlertModeSet( 0 );
            comm->alert_mode = 0;
            comm->alert_time = 0;
        }

        if ( comm->alert_level >= 255 )
        {
            comm->alert_level = 255;
            GM_AlertModeSet( 3 );
            comm->alert_mode = 1;
            ZAKO14Command.field_60 = 0;
        }

        level = comm->alert_time;
        if ( level > 256 ) level = 256;
        if ( level > GM_AlertMax ) GM_AlertMax = level;
        break;
    }

    ZAKO14TOPCOMMAND.mode = comm->alert_mode;
}

static void s19a_800D71C0( void )
{
}

static int s19a_800D71C8( void )
{
    return 0;
}

static void UpdateAlert( CommanderWork *work )
{
    int alert, i;

    s19a_800D71C0();
    s19a_800D71C8();

    alert = 0;

    for ( i = 0; i < ZAKO14Command.n_watchers; i++ )
    {
        if ( ZAKO14Command.watchers[ i ].field_4 == 2 )
        {
            alert = Max( alert, ZAKO14Command.watchers[ i ].work->alert_level );
        }
        else if ( ZAKO14Command.watchers[ i ].field_4 == 1 )
        {
            UpdateWatcher( &ZAKO14Command.watchers[ i ], i );
        }
    }

    AlertSetCom( alert, &ZAKO14Command );
    ChangeAlert( &ZAKO14Command );
    ChangePrio( &ZAKO14Command );

    ZAKO14Command.field_10C = 0;
}

static void UpdatePlayerPosition( void )
{
    int z1, z2;

    z1 = HZD_Zone1( GM_PlayerAddress );
    z2 = HZD_Zone2( GM_PlayerAddress );
    if ( z1 == z2 && z1 != 255 )
    {
        ZAKO14_PlayerAddress = GM_PlayerAddress;
        ZAKO14_PlayerPosition = GM_PlayerPosition;
        ZAKO14_PlayerMap = GM_PlayerMap;
    }
}

int InitWatchers( char *opt )
{
    int count, proc;

    count = 0;
    while ( opt != NULL )
    {
        proc = GCL_StrToInt( opt );
        opt = GCL_NextStr();
        GCL_ExecProc( proc, NULL );
        count++;
    }

    return count;
}

static int s19a_800D739C( void )
{
    GV_MSG *msg;

    if ( GV_ReceiveMessage( ZAKO14Command.field_0, &msg ) > 0 )
    {
        return msg->message[ 0 ];
    }

    return -1;
}

static void UpdateGameFlag( void )
{
    if ( ZAKO14_GameFlag == 1 )
    {
    }
    else if ( ZAKO14_GameFlag < 2 )
    {
        if ( ZAKO14_GameFlag == 0 )
        {
            if ( s19a_800D739C() == 1 )
            {
                ZAKO14_GameFlag = 1;
                GM_EnemyWatchCount++;
            }
        }
    }

    ZAKO14Command.time2++;
}

void s19a_800D7470( CommanderWork *work )
{
    UpdateGameFlag();
    UpdatePlayerPosition();
    UpdateAlert( work );

    ZAKO14Command.time++;
}

void s19a_800D74B0( CommanderWork *work )
{
}

void s19a_800D74B8( SVECTOR *pos )
{
    s19a_svec_800E0CC0 = *pos;
    GM_Camera.mode = 2;
    GM_Camera.time = 4;
}


/* zk19com.c: zako19 commander resource setup and actor factory. */





/* InitWatchers has external linkage in s19a_800D68B4.c; only the
   zako19 commander TU calls it. */
/* retail calls it with no arguments (cf. zk10com_a.c) */
extern void NewAsiato( void );

static void GetResources( CommanderWork *work, int name, int where )
{
    int i;
    char *opt;

    ZAKO14_GameFlag = 0;
    ZAKO14Command.field_20 = 0;
    ZAKO14Command.alert_level = 0;
    ZAKO14Command.field_0 = name;

    for ( i = 0; i < 8; i++ )
    {
        ZAKO14Command.watchers[ i ].field_0 = 0;
        ZAKO14Command.watchers[ i ].field_4 = 0;
        ZAKO14Command.watchers[ i ].field_8 = 0;
        ZAKO14Command.watchers[ i ].work = NULL;
    }

    for ( i = 7; i >= 0; i-- )
    {
        ZAKO14Command.prio[ i ] = i;
    }

    ZAKO14Command.time = 0;
    ZAKO14Command.alert_mode = 0;

    ZAKO14TOPCOMMAND.mode = 0;
    ZAKO14TOPCOMMAND.alert = 0;

    ZAKO14Command.map = GM_GetMap( where );

    opt = GCL_GetOption( 'v' );
    if ( opt )
    {
        ZAKO14Command.n_zones = s19a_800D676C( opt, ZAKO14Command.zones );
    }
    else
    {
        ZAKO14Command.n_zones = 1;
        ZAKO14Command.zones[ 0 ] = 0;
    }

    for ( i = 0; i < ZAKO14Command.n_zones; i++ )
    {
        fprintf( 1, "zone=%d ", ZAKO14Command.zones[ i ] );
    }

    ZAKO14Command.far_zone = 0;

    /* the flag store is written in both arms: retail keeps a single
       shared store whose base is also materialised in the delay slot */
    opt = GCL_GetOption( 'f' );
    if ( opt )
    {
        GCL_StrToInt( opt );
        ZAKO14_Unknown = 1;
    }
    else
    {
        ZAKO14_Unknown = 1;
    }

    NewAsiato();

    opt = GCL_GetOption( 'j' );
    if ( opt )
    {
        ZAKO14Command.jdata.count = s19a_800D670C( opt, &ZAKO14Command.jdata );
    }
    else
    {
        ZAKO14Command.jdata.count = 1;
        ZAKO14Command.jdata.data[ 0 ][ 0 ] = 0;
        ZAKO14Command.jdata.data[ 0 ][ 1 ] = 0;
    }

    ZAKO14Command.jdata.map = where;

    ZAKO14Command.n_watchers = 0;
    opt = GCL_GetOption( 'n' );
    if ( opt ) ZAKO14Command.n_watchers = InitWatchers( opt );

    ZAKO14Command.field_4 = 0;
    opt = GCL_GetOption( 'c' );
    if ( opt ) ZAKO14Command.field_4 = InitWatchers( opt );

    ZAKO14Command.field_8 = 0;
    opt = GCL_GetOption( 's' );
    if ( opt ) ZAKO14Command.field_8 = InitWatchers( opt );

    ZAKO14Command.field_110 = 0;
}

void *NewZako19Com( int name, int where )
{
    CommanderWork *work;

    work = GV_NewActor( GV_ACTOR_PREV, sizeof(CommanderWork) );
    if ( work != NULL )
    {
        GV_SetNamedActor( work, s19a_800D7470, s19a_800D74B0, "zk19com.c" );
        GetResources( work, name, where );
    }
    return (void *)work;
}
