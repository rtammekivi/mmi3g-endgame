#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <devctl.h>
#include <sys/dcmd_cam.h>
#include <errno.h>
int main(int argc, char *argv[]) {
    int hndl;
    printf("**HDDSpinDown\n");
    hndl = open("/dev/hd0", O_RDONLY);
    printf("hndl = %d\n", hndl);
    if (hndl == -1)
    {
        printf("HDDSpinDown: error: could not open /dev/hd0\n");
        return 1;
    }

    long devctlResult;
    CAM_PASS_THRU PassThroughData;


    memset(&PassThroughData, 0, sizeof(PassThroughData));
    PassThroughData.cam_timeout = 0;
    PassThroughData.cam_flags = CAM_DIR_NONE;
    PassThroughData.cam_cdb_len = 6;

    PassThroughData.cam_cdb[0] = 0x1b;
    PassThroughData.cam_cdb[4] = 0;
    devctlResult = devctl(hndl, DCMD_CAM_PASS_THRU, &PassThroughData, sizeof(PassThroughData), NULL);

    if (devctlResult == EOK)
    {
        printf("HDDSpinDown: Ata Sleep command successfully sent\n");
    }
    else
    {
        printf("HDDSpinDown: error: Ata Sleep command not sent");
        return 1;
    }
    close(hndl);
    return 0;
}
