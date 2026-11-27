#include <alloca.h>
#include <unistd.h>
#include <sys/stat.h>
#include "mmeint.h"

struct mss_probe_info {
    const char *mountpath;
    int slottype;
};

struct mss_sync_target {
    char pad[16];
    uint64_t folderid;
};

struct mss {
    uint64_t msid;
    int pad8[2];
    const char *mountpath;
    void **db;
    struct mss_sync_target *target;
};

int md5_file_hash(const char *path, char *hash, int len);
int fs_volume_get(const char *path, char *buf, unsigned size, int flags);
int sync_ms_metadata(struct mss *ms, int flags);
int mmpl_folders_set_synced(void **db, uint64_t msid, int synced, int recursive, uint64_t folderid);

int mss_dvdvideo_unused(void) __asm__("FUN_08174300");

int mss_dvdvideo_init(void)
{
    return 1;
}

int mss_dvdvideo_iswritable(void)
{
    return 0;
}

int mss_dvdvideo_mount(void)
{
    return 1;
}

int mss_dvdvideo_umount(void)
{
    return 1;
}

int mss_dvdvideo_getCapabilities(void *mss, uint64_t msid, uint64_t *caps)
{
    *caps |= 1;
    return 1;
}

int mss_dvdvideo_probe(void *mss, struct mss_probe_info *info, int **res)
{
    struct stat64 st;
    char infopath[4000];
    char lower[4000];
    char upper[4000];
    int retries;
    int t;

    retries = 25;
    t = info->slottype;
    if (t != 2 && t != 5 && t != 6 && t != 7 && t != 0) {
        MME_LOG(2, "mss_dvdvideo_probe", 107, 0, "DVDVIDEO PROBE... NOT a DVD VIDEO, based on slottype");
        return 0;
    }
    sprintf(lower, "%s/video_ts", info->mountpath);
    sprintf(upper, "%s/VIDEO_TS", info->mountpath);
    sprintf(infopath, "%s/.info.", info->mountpath);
    do {
        if (stat64(infopath, &st) == 0 && (stat64(lower, &st) == 0 || stat64(upper, &st) == 0)) {
            **res = 6;
            return 50;
        }
        if (errno != ENOENT) {
            MME_LOG(2, "mss_dvdvideo_probe", 123, 0, "stat error, %s", strerror(errno));
            sleep(2);
        }
        if (errno == ENOENT)
            break;
    } while (retries-- > 0);
    MME_LOG(2, "mss_dvdvideo_probe", 127, 0, "DVDVIDEO PROBE... stat tried... NOT a DVD VIDEO, errno = %d, retries remaining = %d", errno, retries);
    return 0;
}

int mss_dvdvideo_sync(struct mss *ms, int stage)
{
    if (stage == 1 || stage == 2) {
        if (mmpl_folders_set_synced(ms->db, ms->msid, 1, stage == 1 ? 2 : 4, ms->target->folderid) == -1)
            return 6;
        return 0;
    }
    return sync_ms_metadata(ms, 0);
}

int mss_dvdvideo_getid(void *mss, const char *path, char *buf, unsigned size)
{
    char hash[16];
    char *p;
    unsigned i;

    if (size <= 32) {
        MME_LOG(2, "mss_dvdvideo_getid", 174, 0, "Space for ID string too small (%u); need minimum %u bytes.", size, 33);
        return -1;
    }
    p = alloca(strlen(path) + 24);
    if (p == NULL) {
        MME_LOG(2, "mss_dvdvideo_getid", 180, 0, "Could not allocate memory!");
        return -1;
    }
    p[0] = '\0';
    strcpy(p, path);
    strcat(p, "/VIDEO_TS/VIDEO_TS.IFO");
    if (md5_file_hash(p, hash, 0xc800) == -1) {
        MME_LOG(2, "mss_dvdvideo_getid", 191, 0, "Could not calculate has on %s: %s", p, strerror(errno));
        if (fs_volume_get(path, buf, size, 0) < 0) {
            MME_LOG(2, "mss_dvdvideo_getid", 194, 0, "Failed to get disc name for identifier.");
            return -1;
        }
    } else {
        for (i = 0; i < 16; i++)
            sprintf(buf + i * 2, "%02hhX", hash[i]);
    }
    return 1;
}

int mss_dvdvideo_getname(struct mss *ms, char *buf)
{
    if (fs_volume_get(ms->mountpath, buf, 128, 0) < 0)
        return -1;
    return 1;
}

int mss_dvdvideo_unused(void)
{
    return 1;
}
