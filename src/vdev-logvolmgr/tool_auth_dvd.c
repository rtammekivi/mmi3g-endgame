#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "lvm.h"
#include "tool_auth.h"

#define SCSI_READ_DVD_STRUCTURE 0xad
#define DVD_STRUCT_PHYSICAL 0
#define DVD_STRUCT_BCA 3
#define DVD_PHYSICAL_SIZE 0x30
#define DVD_BCA_SIZE 0x100
#define SENSE_SIZE 18

int tool_auth_dvd_has_bca(int fd)
{
    unsigned char buf[DVD_PHYSICAL_SIZE];
    unsigned char cdb[12] = { 0 };
    unsigned char sense[SENSE_SIZE] = { 0 };

    cdb[0] = SCSI_READ_DVD_STRUCTURE;
    cdb[1] = 0;
    cdb[6] = 0;
    cdb[7] = DVD_STRUCT_PHYSICAL;
    cdb[8] = sizeof(buf) >> 8;
    cdb[9] = sizeof(buf) & 0xff;
    if (tool_cam_scsi_command(fd, cdb, sizeof(cdb), 1, buf, sizeof(buf), sense, sizeof(sense)) != 0)
        return -2;
    if (buf[16] & 0x80)
        return 1;
    return 0;
}

int tool_auth_dvd_read_bca(int fd, void *data, int size, int *length)
{
    unsigned char buf[DVD_BCA_SIZE] = { 0 };
    unsigned char cdb[12] = { 0 };
    unsigned char sense[SENSE_SIZE] = { 0 };

    cdb[0] = SCSI_READ_DVD_STRUCTURE;
    cdb[1] = 0;
    cdb[6] = 0;
    cdb[7] = DVD_STRUCT_BCA;
    cdb[8] = sizeof(buf) >> 8;
    cdb[9] = sizeof(buf) & 0xff;
    if (tool_cam_scsi_command(fd, cdb, sizeof(cdb), 1, buf, sizeof(buf), sense, sizeof(sense)) != 0)
        return -2;
    memcpy(data, buf + 4, size);
    *length = (buf[0] << 8) + buf[1] - 2;
    return 3;
}

int tool_auth_dvd(const char *path, int fd, tool_media_id_t *id)
{
    int opened = 0;

    if (id != NULL)
        return -1;
    LVM_TRACE(LVM_LOG_NOTICE, 108, "Attempting to open %s to check for BCA\n", path);
    if (fd == -1) {
        if (path == NULL)
            return -1;
        opened = 1;
        fd = open(path, O_RDWR);
    }
    if (fd != -1) {
        switch (tool_auth_dvd_has_bca(fd)) {
        case 1:
            id->present = -1;
            id->type = TOOL_MEDIA_DVD;
            LVM_TRACE(LVM_LOG_DEBUG, 132, "BCA info is present on disc.\n");
            break;
        case 0:
            id->present = 0;
            break;
        case -1:
        case -2:
            id->present = 0;
            break;
        }
        if (id->type == TOOL_MEDIA_DVD) {
            int length = 0;

            if (tool_auth_dvd_read_bca(fd, id->data, TOOL_MEDIA_ID_SIZE, &length) == 3) {
                LVM_TRACE(LVM_LOG_DEBUG, 163, "BCA info loaded successfully.\n");
                id->loaded = -1;
            }
        }
    }
    if (opened)
        close(fd);
    return 0;
}
