#include "mmeint.h"

int fs_dev_id_get(void *dev, char *id, int size);
int fs_volume_get(const char *path, char *name, int size, int flags);
int bfs_getCapabilities(void *mss, uint64_t msid, uint64_t *caps);
int mss_avrcp_enabled(void);

struct mss {
    char pad[0x10];
    const char *path;
};

int mss_devb_init(void *mss)
{
    return 1;
}

int mss_devb_probe(void *mss, char **path, int **storagetype)
{
    if ((int)path[1] == 9 && mss_avrcp_enabled())
        return 0;
    **storagetype = 2;
    return 1;
}

int mss_devb_getid(void *mss, void *dev, char *id, int size)
{
    return fs_dev_id_get(dev, id, size);
}

int mss_devb_iswritable(void *mss)
{
    return 0;
}

int mss_devb_mount(void *mss)
{
    return 1;
}

int mss_devb_umount(void *mss)
{
    return 1;
}

int mss_devb_getCapabilities(void *mss, uint64_t msid, uint64_t *caps)
{
    return bfs_getCapabilities(mss, msid, caps);
}

int mss_devb_getname(struct mss *mss, char *name)
{
    if (fs_volume_get(mss->path, name, 128, 1) >= 0)
        return 1;
    return -1;
}

int bfs_getCapabilities(void *mss, uint64_t msid, uint64_t *caps)
{
    *caps |= 0x2017;
    return 0;
}
