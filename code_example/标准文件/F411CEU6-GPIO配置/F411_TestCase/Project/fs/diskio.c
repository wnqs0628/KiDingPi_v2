#include "diskio.h"
#include "sd_spi.h"
#include "ff.h"

/* ?????? */
DSTATUS disk_status (BYTE pdrv) {
    if(pdrv) return STA_NOINIT;  // ?????0:ml-citation{ref="2,6" data="citationList"}
    return (SD_GetType() == SD_TYPE_ERR) ? STA_NOINIT : 0;
}

/* ????? */
DSTATUS disk_initialize (BYTE pdrv) {
    if(pdrv) return STA_NOINIT;
    return (SD_Init() == SD_OK) ? 0 : STA_NOINIT;
}

/* ???? */
DRESULT disk_read (BYTE pdrv, BYTE* buff, LBA_t sector, UINT count) {
    if(pdrv || !buff) return RES_PARERR;
    
    for(UINT i = 0; i < count; i++) {
        if(SD_ReadSingleBlock(buff + i * 512, sector + i) != SD_OK)
            return RES_ERROR;
    }
    return RES_OK;
}

/* ???? */
DRESULT disk_write (BYTE pdrv, const BYTE* buff, LBA_t sector, UINT count) {
    if(pdrv || !buff) return RES_PARERR;
    
    for(UINT i = 0; i < count; i++) {
        if(SD_WriteSingleBlock((BYTE*)buff + i * 512, sector + i) != SD_OK)
            return RES_ERROR;
    }
    return RES_OK;
}

/* ???? */
DRESULT disk_ioctl (BYTE pdrv, BYTE cmd, void* buff) {
    if(pdrv) return RES_PARERR;
    
    switch(cmd) {
        case GET_SECTOR_COUNT:  // ??????
            *(DWORD*)buff = (SD_GetType() == SD_TYPE_V2HC) ? 
                           (16*1024*1024) :  // ???,?????????:ml-citation{ref="7" data="citationList"}
                           (2*1024*1024);    // ????2GB??
            break;
            
        case GET_SECTOR_SIZE:   // ??????
            *(WORD*)buff = 512; // SD???512??:ml-citation{ref="4,8" data="citationList"}
            break;
            
        case GET_BLOCK_SIZE:    // ???????
            *(DWORD*)buff = 1;  // SD???????:ml-citation{ref="8" data="citationList"}
            break;
            
        case CTRL_SYNC:         // ????
            SD_ReadWriteByte(0xFF); // ??8?????:ml-citation{ref="8" data="citationList"}
            break;
            
        default:
            return RES_PARERR;
    }
    return RES_OK;
}
