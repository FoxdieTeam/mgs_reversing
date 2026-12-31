#ifndef __MGS_GAME_CAMERA_H__
#define __MGS_GAME_CAMERA_H__

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#include "libhzd.h"     // for HZD_HDL
#include "game.h"       // for CONTROL

typedef void (*CAMERAFUNC)(void);

typedef struct _GM_CameraSystemWork {
    SVECTOR    position;
    SVECTOR    target;
    SVECTOR    rotate;
    int        flag;
    int        track;
    short      zoom; // 320 to 3200
    short      first_person;
    short      alert_mask;
    short      time;
    short      type;
    short      mode;
    SVECTOR    pan;
    SVECTOR    bound1[2];
    SVECTOR    bound2[2];
    SVECTOR    limit1[2];
    SVECTOR    limit2[2];
    CAMERAFUNC callback[2];
} GM_CameraSystemWork;

typedef struct _GM_SnakeCameraWork {
    SVECTOR position;
    SVECTOR target;
    SVECTOR rotate;
    int     track;
    SVECTOR pan;
    int     time;
    SVECTOR subject_rotate;
} GM_SnakeCameraWork;

typedef struct _GM_CameraSet {
    SVECTOR position;
    SVECTOR target;
    SVECTOR rotate;
    int     track;
    int     zoom;
    int     type;
} GM_CameraSet;

typedef struct _GM_EventCamera {
    SVECTOR     pos;
    SVECTOR     trg;  // pad = alert mask
    signed char flag; // CAM_NORMAL, CAM_FIX
    u_char      mode; // CAM_INTERP_LINER, CAM_INTERP_EXP2
    char        type; // CAM_CAM_TO_TRG, CAM_TRG_AND_ROT
    char        pad_type;
} GM_EventCamera;

extern int     GM_CameraTrackSave;
extern SVECTOR GM_CameraRotateSave;
extern int     GM_CameraTrackOrg;

#ifndef __GAME_CAMERA_C__
extern int GM_CameraShakeOffset;
extern int GM_event_camera_flag;

extern GM_EventCamera GM_CameraList[ 8 ];
extern GM_SnakeCameraWork GM_SnakeCamera;
extern GM_CameraSystemWork GM_Camera;
extern GM_CameraSet GM_RenderCamera;
#endif

/* camera.c */
void *GM_StartCamera(void);
void GM_SetCameraCallbackFunc(int which, CAMERAFUNC func);
void GM_PanCamera(SVECTOR *pan);
void GM_ResetCamera(void);
void GM_ResetSubjectCamera(void);
void GM_CameraSetAlertMask(u_int id, u_int mask);
void GM_SetCameraBound(SVECTOR *min, SVECTOR *max, int which);
void GM_SetCameraLimit(SVECTOR *min, SVECTOR *max, int which);
void GM_SetCameraRotate(SVECTOR *rot);
void GM_SetCameraTrack(int track);
void GM_CameraEventReset(void);
void GM_SetCameraInterpMode(int mode, int time);
void GM_CameraBoundTrace(int which);
void GM_CameraLimitTrace(int which);
void GM_ExitBehindCamera(void);
void GM_CheckBehindCamera(HZD_HDL *hzd, CONTROL *control);

#endif // __MGS_GAME_CAMERA_H__
