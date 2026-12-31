#ifndef __MGS_TAKABE_DEMOCAME_H__
#define __MGS_TAKABE_DEMOCAME_H__

#include "game.h"

struct _DemoCameraWork;

typedef void ( *DEMOFUNC )( struct _DemoCameraWork *work );
typedef int  ( *INTERPINT )( int, int, int );
typedef void ( *INTERPVEC )( SVECTOR *, SVECTOR *, int );

typedef struct _DEMOCAMKEY {
    int     mode;
    int     time;
    int     type;
    SVECTOR pos;
    SVECTOR arg;
    int     flag;
} DEMOCAMKEY;

typedef struct _DEMOCAMCMD {
    int      frame;
    DEMOFUNC func;
} DEMOCAMCMD;

typedef struct _DemoCameraWork {
    GV_ACT      actor;
    SVECTOR     position;
    SVECTOR     target;
    SVECTOR     rotate;
    int         track;
    int         type;
    SVECTOR    *set_position;
    SVECTOR    *set_target;
    SVECTOR    *set_rotate;
    int        *set_track;
    SVECTOR     key_position;
    SVECTOR     key_target;
    SVECTOR     key_rotate;
    int         key_track;
    int         mode;
    int         time;
    int         flag;
    INTERPINT   interp1;
    INTERPVEC   interp2;
    INTERPVEC   interp3;
    DEMOCAMKEY *key;
    int         done;
    int         n_keys;
    int         frame;
    DEMOCAMCMD *cmd;
    char        pad1[20];
} DemoCameraWork;

#endif // __MGS_TAKABE_DEMOCAME_H__
