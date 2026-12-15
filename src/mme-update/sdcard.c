#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/slog.h>
#include "mme-update.h"

int handle_sdcard(int insert, struct device *dev)
{
    char path[50];
    char *p = NULL;
    struct link_entry *e;
    int i = 0;

    if (dev == NULL)
        return -1;
    switch (insert) {
    case 1:
        if (strcmp(dev->serialnumber, "<unknown>") == 0) {
            if (signature != NULL)
                snprintf(dev->serialnumber, 50, signature);
            else
                snprintf(dev->serialnumber, 50, "NOSERIAL%04X%04X", dev->vendor, dev->product_id);
        }
        p = strstr(dev->mountpath, "sdcard");
        if (p != NULL)
            snprintf(dev->serialnumber, 64, "%s%s", dev->serialnumber, p + 6);
        switch (mode) {
        case 1:
            if ((dev->mountpath[11] == '1' && sd0_links < max_sd0_links) || (dev->mountpath[11] == '2' && sd1_links < max_sd1_links)) {
                memset(path, 0, 50);
                sprintf(path, "/fs/sd%c", dev->mountpath[11] == '1' ? '0' : '1');
                if ((e = add_to_link_map(path, dev->mountpath)) == NULL) {
                    slogf(0x8000, 1, "%s: add_to_link_map() failed!\n", progname);
                    return -1;
                }
                memset(dev->mountpath, 0, 50);
                strncpy(dev->mountpath, path, 50);
                link_created(path, e->target, e->target[11] == '1' ? &sd0_links : &sd1_links);
            } else {
                printf("Maximum allowed filesystems with MME for SDCard device reached!\n");
                return -1;
            }
            break;
        case 2:
            if (sd_links < max_sd_links) {
                do {
                    memset(path, 0, 50);
                    sprintf(path, "/fs/sd%d", i++);
                } while (not_in_link_map(path) == 0);
                if ((e = add_to_link_map(path, dev->mountpath)) == NULL) {
                    slogf(0x8000, 1, "%s: add_to_link_map() failed!\n", progname);
                    return -1;
                }
                memset(dev->mountpath, 0, 50);
                strncpy(dev->mountpath, path, 50);
                link_created(path, e->target, &sd_links);
            } else {
                printf("Maximum allowed filesystems with MME for SDCard device reached!\n");
                return -1;
            }
            break;
        }
        break;
    case 0:
        e = remove_from_link_map(dev->mountpath);
        if (e != NULL) {
            if (mode == 2)
                link_removed(e->path, &sd_links);
            else
                link_removed(e->path, dev->mountpath[11] == '1' ? &sd0_links : &sd1_links);
            memset(dev->mountpath, 0, 50);
            strncpy(dev->mountpath, e->path, 50);
            if (e != NULL) {
                free(e);
                e = NULL;
            }
        }
        break;
    }
    return 0;
}
