#include "iomedia.h"

int iom_set_dvd_region_code(const char *path, unsigned char region)
{
    char ctrl[250];
    int rc = -1;
    int fd;

    if (path)
        snprintf(ctrl, sizeof ctrl, "%s/controls/dvd", path);
    fd = iom_open_ctrlpnt(path ? ctrl : "dvd", 4);
    if (fd >= 0) {
        rc = iom_set_resource(fd, "region_code", &region, 1);
        iom_close_ctrlpnt(fd);
    }
    return rc;
}

int iom_set_parental_control(const char *path, const unsigned char *pc)
{
    char ctrl[250];
    int rc = -1;
    int fd;

    if (pc[2] > 8) {
        errno = ERANGE;
    } else {
        if (path)
            snprintf(ctrl, sizeof ctrl, "%s/controls/dvd", path);
        fd = iom_open_ctrlpnt(path ? ctrl : "dvd", 4);
        if (fd >= 0) {
            rc = iom_set_resource(fd, "parental_control", pc, 4);
            iom_close_ctrlpnt(fd);
        }
    }
    return rc;
}

int iom_set_cppm_crypted_key(const char *path, const void *key, int size)
{
    char ctrl[250];
    int rc = -1;
    int fd;

    if (path)
        snprintf(ctrl, sizeof ctrl, "%s/controls/dvd", path);
    fd = iom_open_ctrlpnt(path ? ctrl : "dvd", 4);
    if (fd >= 0) {
        rc = iom_set_resource(fd, "cppm_crypted_key", key, size);
        if (rc < 0 && errno == EIO)
            errno = EINVAL;
        iom_close_ctrlpnt(fd);
    }
    return rc;
}
