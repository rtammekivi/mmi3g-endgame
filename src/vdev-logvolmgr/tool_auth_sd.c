#include <devctl.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/dcmd_blk.h>
#include "lvm.h"
#include "tool_auth.h"

#define SD_CID_SIZE 16

typedef struct sd_cid_info {
    unsigned int flags;
    unsigned int reserved;
    unsigned char cid[SD_CID_SIZE];
} sd_cid_info_t;

#define DCMD_SD_GET_CID __DIOTF(0x1a, 0x10, sd_cid_info_t)

int tool_auth_sd(const char *path, int fd, tool_media_id_t *id)
{
    sd_cid_info_t info;
    int ret = -1;
    int dev;
    int i;

    if (id == NULL)
        return -1;
    LVM_TRACE(LVM_LOG_NOTICE, 23, "Attempting to open %s to check for CID\n", path);
    do {
        if (path == NULL) {
            path = calloc(0x401, 1);
            if (path == NULL)
                break;
            if (devctl(fd, DCMD_FSYS_MOUNTED_AT, (char *)path, 0x400, NULL) != 0) {
                free((char *)path);
                break;
            }
        }
        dev = open(path, O_RDONLY);
        if (dev == -1) {
            ret = -19;
            break;
        }
        info.flags |= 1;
        if (devctl(dev, DCMD_SD_GET_CID, &info, sizeof(info), NULL) == 0) {
            id->present = -1;
            id->loaded = -1;
            id->type = TOOL_MEDIA_SD;
            for (i = 0; i < TOOL_MEDIA_ID_SIZE / SD_CID_SIZE; i++)
                memcpy(id->data + i * SD_CID_SIZE, info.cid, SD_CID_SIZE);
            ret = 0;
        }
        close(dev);
    } while (0);
    return ret;
}
