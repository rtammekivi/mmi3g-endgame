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

int mss_vcd_iswritable(void)
{
    return 0;
}

int mss_vcd_getCapabilities(void *mss, uint64_t msid, uint64_t *caps)
{
    *caps |= 1;
    return 1;
}

int mss_vcd_probe(void *mss, struct mss_probe_info *info, int **res)
{
    struct stat64 st;
    char info1[4000];
    char av1[4000];
    char av2[4000];
    int t;

    t = info->slottype;
    if (t != 2 && t != 5 && t != 6 && t != 7 && t != 0)
        return 0;
    sprintf(info1, "%s/vcd/info.vcd", info->mountpath);
    sprintf(av1, "%s/mpegav/avseq01.dat", info->mountpath);
    sprintf(av2, "%s/mpegav/music01.dat", info->mountpath);
    if (stat64(info1, &st) == 0 || stat64(av1, &st) == 0 || stat64(av2, &st) == 0) {
        **res = 4;
        return 52;
    }
    sprintf(info1, "%s/svcd/info.svd", info->mountpath);
    sprintf(av1, "%s/mpegav/avseq01.mpg", info->mountpath);
    sprintf(av2, "%s/mpeg2/avseq01.mpg", info->mountpath);
    if (stat64(info1, &st) == 0 || stat64(av1, &st) == 0 || stat64(av2, &st) == 0) {
        **res = 5;
        return 52;
    }
    return 0;
}

int mss_vcd_sync(struct mss *ms, unsigned stage)
{
    if (stage != 0) {
        if (stage <= 2)
            return 0;
    }
    return sync_ms_metadata(ms, 0);
}

int mss_vcd_getid(void *mss, const char *path, char *buf, unsigned size)
{
    char hash[16];
    char *p;
    unsigned i;

    if (size <= 16) {
        MME_LOG(2, "mss_vcd_getid", 112, 0, "Space for ID string too small (%u); need minimum %u bytes.", size, 17);
        return -1;
    }
    p = alloca(strlen(path) + 16);
    if (p == NULL) {
        MME_LOG(2, "mss_vcd_getid", 118, 0, "Could not allocate memory!");
        return -1;
    }
    p[0] = '\0';
    strcpy(p, path);
    strcat(p, "/svcd/info.svd");
    if (md5_file_hash(p, hash, 0) == -1) {
        p[0] = '\0';
        strcpy(p, path);
        strcat(p, "/vcd/info.vcd");
        if (md5_file_hash(p, hash, 0) == -1) {
            MME_LOG(2, "mss_vcd_getid", 136, 0, "Could not calculate vcd id on %s: %s", p, strerror(errno));
            return -1;
        }
    }
    for (i = 0; i < 16; i++)
        sprintf(buf + i * 2, "%02hhX", hash[i]);
    return 1;
}

int mss_vcd_getname(struct mss *ms, char *buf)
{
    if (fs_volume_get(ms->mountpath, buf, 128, 0) < 0)
        return -1;
    return 1;
}
