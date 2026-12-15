#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <devctl.h>
#include <sys/select.h>
#include <sys/slog.h>
#include "hblog.h"
#include "mme-update.h"

int main(int argc, char *argv[])
{
    fd_set rfds;
    int done;
    int rc;
    int i;
    int j;
    int n;
    char buf[1024];
    char line[50];
    char name[50];
    char sigpath[50];
    struct device dev;
    char *p;

    memset(buf, 0, 200);
    memset(name, 0, 50);
    progname = strdup("mme-update");
    hb_process_started();
    hb_info("Label: %s QNX: %s Built: %s", hb_get_info("PLABEL"), hb_get_info("QNX_LABEL"), hb_get_info("DATE"));
    if ((fd = open("/dev/medialauncher", O_RDWR)) == -1) {
        hb_error("%s:  open( %s ) failed: %s \n", progname, "/dev/medialauncher", strerror(errno));
        exit(1);
    }
    if (parse_options(argc, argv) != 0)
        exit(0);
    printf("Performing select(): \n ");
    FD_ZERO(&rfds);
    FD_SET(fd, &rfds);
    done = 0;
    while (!done) {
        switch (select(fd + 1, &rfds, NULL, NULL, NULL)) {
        case -1:
            printf("Error: %s \n ", strerror(errno));
            done = 1;
            break;
        case 0:
            break;
        default:
            if (FD_ISSET(fd, &rfds)) {
                while ((n = read(fd, buf, 1024)) != 0) {
                    if (n == -1) {
                        printf("Error: -1 bytes recd from vdev-medialauncher\n");
                        break;
                    }
                    printf("MediaLauncher: [%d bytes]:\t%s", n, buf);
                    for (i = 0; buf[i] != '\0'; i++) {
                        j = 0;
                        while (buf[i] != '\n' && buf[i] != '\0')
                            line[j++] = buf[i++];
                        line[j] = '\0';
                        if (line[12] != 'I') {
                            switch (line[0]) {
                            case 'A':
                                memset(name, 0, 50);
                                memset(sigpath, 0, 50);
                                p = &line[12];
                                sprintf(name, "%s", strsep(&p, "_"));
                                strncpy(dev.mountpath, name, 50);
                                if (exclude_set == 1) {
                                    if (exclude != NULL) {
                                        sprintf(sigpath, "%s/%s", name, exclude);
                                        if (access(sigpath, F_OK) == 0) {
                                            slogf(0x8000, 1, "Found exclude signature file [%s] on the inserted USB device : Ignoring this device for MME\n", exclude);
                                        } else if ((rc = devctl(fd, __DIOTF(_DCMD_MISC, 3, struct device), &dev, sizeof(dev), NULL)) != 0) {
                                            slogf(0x8000, 1, "%s: devctl() failed : %s \n", progname, strerror(rc));
                                        } else {
                                            switch (line[4]) {
                                            case 'U':
                                                if (handle_usb(1, &dev) == -1)
                                                    slogf(0x8000, 1, "%s: update() failed !\n", progname);
                                                break;
                                            case 'S':
                                                if (handle_sdcard(1, &dev) == -1)
                                                    slogf(0x8000, 1, "%s: update() failed !\n", progname);
                                                break;
                                            }
                                        }
                                    } else {
                                        slogf(0x8000, 1, "%s: signature_to_check is NULL!\n", progname);
                                    }
                                } else if ((rc = devctl(fd, __DIOTF(_DCMD_MISC, 3, struct device), &dev, sizeof(dev), NULL)) != 0) {
                                    slogf(0x8000, 1, "%s: devctl() failed : %s \n", progname, strerror(rc));
                                } else {
                                    switch (line[4]) {
                                    case 'U':
                                        if (handle_usb(1, &dev) == -1)
                                            slogf(0x8000, 1, "%s: update() failed !\n", progname);
                                        break;
                                    case 'S':
                                        if (handle_sdcard(1, &dev) == -1)
                                            slogf(0x8000, 1, "%s: update() failed !\n", progname);
                                        break;
                                    }
                                }
                                break;
                            case 'R':
                                memset(name, 0, 50);
                                p = &line[12];
                                sprintf(name, "%s", strsep(&p, "_"));
                                strncpy(dev.mountpath, name, 50);
                                switch (line[4]) {
                                case 'U':
                                    if (handle_usb(0, &dev) == -1)
                                        slogf(0x8000, 1, "%s: update() failed !\n", progname);
                                    break;
                                case 'S':
                                    if (handle_sdcard(0, &dev) == -1)
                                        slogf(0x8000, 1, "%s: update() failed !\n", progname);
                                    break;
                                }
                                break;
                            default:
                                slogf(0x8000, 1, "%s: Unknown reply received!\n", progname);
                                break;
                            }
                        }
                        memset(line, 0, 50);
                    }
                    memset(buf, 0, 200);
                }
            }
            break;
        }
        FD_SET(fd, &rfds);
    }
    close(fd);
    return 0;
}
