#include "sync.h"
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <unistd.h>
#include <devctl.h>

struct mediafs_ops {
    char pad[32];
    int (*getCapabilities)(void *db, uint64_t msid, uint64_t *caps);
};

struct media_info {
    unsigned short year;
    char pad[46];
};

int mediafs_init(void)
{
    return 1;
}

int mediafs_getRating(void *db, struct mediafs_ops *mss, int type, const char *ext, uint64_t msid)
{
    uint64_t caps;

    caps = 0;
    mss->getCapabilities(db, msid, &caps);
    if ((caps & 0x20) || (caps & 0x40))
        return 80;
    return 0;
}

int mediafs_getFileMetaData(void *db, struct md *md, const char *path)
{
    char track[21];
    struct media_info info;
    int len;
    int fd;
    int rc;

    memset(md, 0, sizeof(*md));
    memset(track, 0, sizeof(track));
    fd = open64(path, O_RDONLY);
    if (fd == -1) {
        MME_LOG(2, "mediafs_getFileMetaData", 55, 0, "Could not open file '%s'for reading. error: %s", path, strerror(errno));
        return -1;
    }
    devctl(fd, 0x40010e64, md->title, 1024, &len);
    devctl(fd, 0x40010e66, md->artist, 1024, &len);
    devctl(fd, 0x40010e67, md->genre, 1024, &len);
    devctl(fd, 0x40010e68, md->composer, 1024, &len);
    devctl(fd, 0x40010e65, md->album, 1024, &len);
    devctl(fd, 0x40010e6d, md->description, 1024, &len);
    rc = devctl(fd, 0x40010e6a, track, sizeof(track), &len);
    if (rc == 0) {
        md->tracknum = strtoul(track, NULL, 10);
        if (md->tracknum == ULONG_MAX || md->tracknum == (uint64_t)-1) {
            md->tracknum = 0;
            mme_log(2, "mediafs_getFileMetaData", 82, 0, "Track number overflow setting to 0");
        }
    } else if (rc != ENOSYS) {
        mme_log(2, "mediafs_getFileMetaData", 85, 0, "Could not get track number rc=%d", rc);
    } else if (verbose > 1) {
        mme_log(3, "mediafs_getFileMetaData", 87, 2, "DCMD_MEDIA_TRACK_NUM not supported");
    }
    if (devctl(fd, 0xe6b, NULL, 0, &len) == 0)
        md->f32 = len;
    len = 0;
    devctl(fd, 0x40300e69, &info, sizeof(info), &len);
    if (len == 0)
        info.year = 0;
    md->year = info.year;
    close(fd);
    return 1;
}
