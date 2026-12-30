#ifndef __MGS_MEMCARD_H__
#define __MGS_MEMCARD_H__

#include <sys/types.h>

#define MEMCARD_BLOCK_SIZE  8192 /* 8 KiB */
#define MEMCARD_NAME_MAX    20
#define MEMCARD_BLOCK_MAX   15

typedef struct _MEMCARD_FILE {
    char name[ MEMCARD_NAME_MAX + 1 ];
    int size;
} MEMCARD_FILE;

typedef struct _MEMCARD {
    u_char port;
    u_char last_op;
    u_char file_count;
    u_char free_blocks;
    MEMCARD_FILE files[ MEMCARD_BLOCK_MAX ];
} MEMCARD;

extern void memcard_reset_status(void);
extern int memcard_check(int port);
extern void memcard_init(void);
extern void memcard_exit(void);
extern void memcard_retry(int port);
extern MEMCARD *memcard_get_files(int port);
extern int memcard_delete(int port, const char *filename);
extern void memcard_write(int port, const char *filename, int offset, char *buffer, int size);
extern void memcard_read(int port, const char *filename, int offset, char *buffer, int size);
extern int memcard_get_status(void);
extern int memcard_format(int port);

#endif // __MGS_MEMCARD_H__
