#include <alloca.h>
#include <unistd.h>
#include <dirent.h>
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

int mme_util_getLowerCaseExtension(char *ext, const char *path, int size);

int mss_dvdaudio_unused(void) __asm__("FUN_08174700");

int mss_dvdaudio_init(void)
{
    return 1;
}

int mss_dvdaudio_iswritable(void)
{
    return 0;
}

int mss_dvdaudio_getCapabilities(void *mss, uint64_t msid, uint64_t *caps)
{
    *caps |= 1;
    return 1;
}

int mss_dvdaudio_probe(void *mss, struct mss_probe_info *info, int **res)
{
    char path[4000];
    char ext[8];
    DIR *dir;
    struct dirent64 *d;
    int t;

    t = info->slottype;
    if (t != 2 && t != 5 && t != 6 && t != 7 && t != 0)
        return 0;
    sprintf(path, "%s/audio_ts", info->mountpath);
    dir = opendir(path);
    if (dir == NULL) {
        sprintf(path, "%s/AUDIO_TS", info->mountpath);
        dir = opendir(path);
        if (dir == NULL)
            return 0;
    }
    while ((d = readdir64(dir)) != NULL) {
        if (d->d_name[0] == '.')
            continue;
        mme_util_getLowerCaseExtension(ext, d->d_name, 5);
        if (ext[0] != '\0' && strcmp(ext, "ifo") == 0) {
            closedir(dir);
            **res = 3;
            return 51;
        }
    }
    closedir(dir);
    return 0;
}

int mss_dvdaudio_sync(struct mss *ms, int stage)
{
    if (stage == 1 || stage == 2) {
        if (mmpl_folders_set_synced(ms->db, ms->msid, 1, stage == 1 ? 2 : 4, ms->target->folderid) == -1)
            return 6;
        return 0;
    }
    return sync_ms_metadata(ms, 0);
}

int mss_dvdaudio_getid(void *mss, const char *path, char *buf, unsigned size)
{
    char hash[16];
    char *p;
    unsigned i;

    if (size <= 32) {
        MME_LOG(2, "mss_dvdaudio_getid", 163, 0, "Space for ID string too small (%u); need minimum %u bytes.", size, 33);
        return -1;
    }
    p = alloca(strlen(path) + 24);
    if (p == NULL) {
        MME_LOG(2, "mss_dvdaudio_getid", 169, 0, "Could not allocate memory!");
        return -1;
    }
    p[0] = '\0';
    strcpy(p, path);
    strcat(p, "/AUDIO_TS/AUDIO_TS.IFO");
    if (md5_file_hash(p, hash, 0xc800) == -1) {
        MME_LOG(2, "mss_dvdaudio_getid", 180, 0, "Could not calculate has on %s: %s", p, strerror(errno));
        return -1;
    }
    for (i = 0; i < 16; i++)
        sprintf(buf + i * 2, "%02hhX", hash[i]);
    return 1;
}

int mss_dvdaudio_getname(struct mss *ms, char *buf)
{
    if (fs_volume_get(ms->mountpath, buf, 128, 0) < 0)
        return -1;
    return 1;
}

int mss_dvdaudio_unused(void)
{
    return 1;
}
