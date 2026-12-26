#include <devctl.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/dcmd_cam.h>

int main(int argc, char **argv)
{
    int fd, ret;

    if (argc == 2)
        fd = open(argv[1], O_RDONLY);
    else
        fd = open("/dev/cd0", O_RDONLY);
    if (fd == -1) {
        printf("Can not open CD device\n");
        return -1;
    }
    ret = devctl(fd, DCMD_CAM_EJECT_MEDIA, NULL, 0, NULL);
    printf("CD ejected =%s\n", strerror(ret));
    close(fd);
    return 0;
}
