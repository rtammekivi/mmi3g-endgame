#include "sync.h"

int sync_fid_immediately(void *db, uint64_t fid)
{
    struct sync_file f;
    struct md md;
    uint64_t msid;

    memset(&md, 0, sizeof md);
    if (sync_fid_get_metadata(db, fid, &md, &msid) == -1)
        goto fail;
    memset(&f, 0, sizeof f);
    f.fid = fid;
    f.msid = msid;
    f.year = md.year;
    f.discnum = md.discnum;
    f.tracknum = md.tracknum;
    f.f32 = md.f32;
    f.bitrate = md.bitrate;
    f.f80 = md.f80;
    f.num_channels = md.num_channels;
    f.samplerate = md.samplerate;
    f.last_sync = mmpl_get_time_now();
    f.accurate = 1;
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
    if (sync_addSecondPassFile(&f) == -1)
        goto fail;
    sync_merge(1);
    return 0;
fail:
    return -1;
}
