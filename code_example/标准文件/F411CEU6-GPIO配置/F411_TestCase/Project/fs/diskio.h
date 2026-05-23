#ifndef __DISKIO_H
#define __DISKIO_H

#include "stm32f4xx.h"
#include "ff.h"

/* ???? */
typedef BYTE DSTATUS;

/* ???? */
typedef enum {
    RES_OK = 0,     /* ?? */
    RES_ERROR,      /* ???? */
    RES_NOTRDY,     /* ????? */
    RES_PARERR      /* ???? */
} DRESULT;

/* ???? */
DSTATUS disk_initialize (BYTE pdrv);
DSTATUS disk_status (BYTE pdrv);
DRESULT disk_read (BYTE pdrv, BYTE* buff, LBA_t sector, UINT count);
DRESULT disk_write (BYTE pdrv, const BYTE* buff, LBA_t sector, UINT count);
DRESULT disk_ioctl (BYTE pdrv, BYTE cmd, void* buff);

/* ?????? */
#define CTRL_SYNC        0   /* ???? */
#define GET_SECTOR_COUNT 1   /* ????? */
#define GET_SECTOR_SIZE  2   /* ?????? */
#define GET_BLOCK_SIZE   3   /* ??????? */

#endif
