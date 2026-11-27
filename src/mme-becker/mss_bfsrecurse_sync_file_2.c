#include "sync.h"

int mss_bfsrecurse_sync_file_2(struct sync_ctx *c, const char *path, uint64_t fid) __asm__("FUN_0816fa40");

int mss_bfsrecurse_sync_file_2(struct sync_ctx *c, const char *path, uint64_t fid)
{
    char ext[32];
    struct md md;
    struct sync_file f;
    struct mds_plugin *mds;
    struct sync_file *p;
    int rc = 6;

    if (sync_thread_is_cancelled(c->thread))
        return 0x85;
    memset(&f, 0, sizeof f);
    memset(&md, 0, sizeof md);
    if (verbose > 3)
        MME_LOG(5, "_mss_bfsrecurse_sync_file_2", 1957, 4, "msid=%lld getting metadata for %s", c->msid, path);
    mme_util_getLowerCaseExtension(ext, path, 30);
    f.op = 2;
    f.ctx = (void *)((struct sync_thread *)c->thread)->status;
    f.fid = fid;
    f.msid = c->msid;
    f.last_sync = *(uint64_t *)((struct sync_thread *)c->thread)->pad10;
    mds = getMdsPlugin(c->db, c->mss, c->storagetype, ext, c->msid, 0);
    if (mds == NULL && sync_addSecondPassFile(&f) == -1)
        goto out;
    if (mds->get_metadata == NULL && sync_addSecondPassFile(&f) == -1)
        goto out;
    if (mds->get_metadata(c->db, &md, path) == -1) {
        if (device_mountpath_valid(c->mountpath) == -1) {
            rc = 0x82;
            goto out;
        }
        p = &f;
    } else {
        f.year = md.year;
        f.discnum = md.discnum;
        f.tracknum = md.tracknum;
        f.f32 = md.f32;
        f.bitrate = md.bitrate;
        f.num_channels = md.num_channels;
        f.samplerate = md.samplerate;
        f.f80 = md.f80;
        f.f104 = md.f104;
        if (*md.title)
            f.title = strdup(md.title);
        if (*md.artist)
            f.artist = strdup(md.artist);
        if (*md.album)
            f.album = strdup(md.album);
        if (*md.genre)
            f.genre = strdup(md.genre);
        if (*md.composer)
            f.composer = strdup(md.composer);
        if (*md.description)
            f.description = strdup(md.description);
        p = &f;
        p->accurate = 1;
    }
    if (sync_addSecondPassFile(p) != -1)
        rc = 0;
out:
    return rc;
}
