#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/slog.h>
#include "mme-update.h"

int handle_usb(int insert, struct device *dev)
{
    int rc;
    char path[50];
    char *p = NULL;
    struct link_entry *e;
    int i = 0;

    if (dev == NULL)
        return -1;
    switch (insert) {
    case 1:
        if (usb_links < max_usb_links) {
            do {
                memset(path, 0, 50);
                sprintf(path, "/fs/usb%d", i++);
            } while (not_in_link_map(path) == 0);
            if ((e = add_to_link_map(path, dev->mountpath)) == NULL)
                return -1;
            if (strcmp(dev->serialnumber, "<unknown>") == 0) {
                if (signature != NULL)
                    snprintf(dev->serialnumber, 50, signature);
                else
                    snprintf(dev->serialnumber, 50, "NOSERIAL%04X%04X", dev->vendor, dev->product_id);
            }
            if ((p = strstr(dev->mountpath, "umass")) != NULL)
                snprintf(dev->serialnumber, 64, "%s%s", dev->serialnumber, p + 5);
            memset(dev->mountpath, 0, 50);
            strncpy(dev->mountpath, path, 50);
            if (use_qdb == 1) {
                rc = update_device(insert, dev);
                if (rc != 0)
                    slogf(0x8000, 1, "%s: Database operation failed! : %s\n", progname, strerror(rc));
            }
            link_created(path, e->target, &usb_links);
        } else {
            printf("Maximum allowed filesystems with MME reached!\n");
            return -1;
        }
        break;
    case 0:
        e = remove_from_link_map(dev->mountpath);
        if (e != NULL) {
            memset(dev->mountpath, 0, 50);
            strncpy(dev->mountpath, e->path, 50);
            link_removed(e->path, &usb_links);
            if (use_qdb == 1) {
                rc = update_device(insert, dev);
                if (rc != 0)
                    slogf(0x8000, 1, "%s: Database operation failed! : %s\n", progname, strerror(rc));
            }
            free(e);
        }
        break;
    }
    return 0;
}
