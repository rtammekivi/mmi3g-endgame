#include "cc.h"

int trk_fid_lookup(struct cc *cc, int dir, uint64_t *fid) __asm__("FUN_081ba660");
int _samegraph(struct cc *cc, struct cc_track *t) __asm__("FUN_081b5b60");
int _appendinput(struct cc *cc, uint64_t fid, struct cc_track *t) __asm__("FUN_081b4c80");
int _queuenexttrack(struct cc *cc) __asm__("FUN_081ba100");

int _queuenexttrack(struct cc *cc)
{
    struct cc_track t;
    uint64_t fid;
    uint64_t copyfid;
    int copied;

    fid = 0;
    copied = 0;
    if (cc->trksid == 0)
        return 0;
    if (!*(char *)0x0822ba78) {
        if (VERBOSE > 4)
            MME_LOG(5, "_queuenexttrack", 5395, 5, "Prequeueing disabled; not playing gapless.");
        return 0;
    }
    if (*(int *)0x0822ba3c && cc->seekpos != 1000) {
        if (VERBOSE > 4)
            MME_LOG(5, "_queuenexttrack", 5399, 5, "Prequeueing disabled; current track speed not 1000: %d", cc->seekpos);
        return 0;
    }
    if (cc->trk.flags & 0x40) {
        if (VERBOSE > 4)
            MME_LOG(5, "_queuenexttrack", 5403, 5, "Prequeueing disabled; MEDIAFD_2WIRE");
        return 0;
    }
    if (trk_fid_lookup(cc, cc->seekpos >= 0 ? 1 : -1, &fid) == -1)
        fid = 0;
    if (fid == 0) {
        if (VERBOSE > 4)
            MME_LOG(5, "_queuenexttrack", 5416, 5, "No next file ID; not playing gapless.");
        return -1;
    }
    copyfid = trk_copied_fid(&cc->db, fid);
    if (copyfid != fid && copyfid != 0) {
        if (_getsingleparams(cc, &t, copyfid) == -1) {
            MME_LOG(2, "_queuenexttrack", 5425, 0, "Could not get single params for copied fid %lld", copyfid);
        } else {
            t.copyfid = fid;
            copied = 1;
        }
    }
    if (!copied && _getfileparams(cc, fid, &t) == -1) {
        if (VERBOSE > 4)
            MME_LOG(5, "_queuenexttrack", 5436, 5, "Unable to get parameters for file ID %llu; not playing gapless.", fid);
        return -1;
    }
    if (_samegraph(cc, &t) == 0) {
        if (VERBOSE > 4)
            MME_LOG(5, "_queuenexttrack", 5443, 5, "Next file ID %llu not contiguous; not playing gapless.", fid);
        return -1;
    }
    return _appendinput(cc, fid, &t);
}

int iom_detach_input(int graph);

int _validatenexttrack(struct cc *cc)
{
    struct iom_status status;

    if (cc->x25d0 != 0 && iom_detach_input(cc->graph) != -1) {
        cc->inputattached = 0;
        if (iom_get_status(cc->graph, &status) == -1) {
            MME_LOG(1, "_validatenexttrack", 5481, 0, (const char *)0x0821a6dc, errno);
            return -1;
        }
        if (status.fid == cc->trk.fid) {
            cc->x25d0 = 0;
            return _queuenexttrack(cc);
        }
    }
    return 0;
}

struct cc_trkcache {
    uint64_t offset;
    char loaded;
    char valid;
    char pada[0x10 - 0xa];
    struct cc_track trk;
};

extern short option_debug;

int _getfileparams(struct cc *cc, uint64_t fid, struct cc_track *trk)
{
    int i;

    for (i = 0; i <= 30; i++) {
        if (((struct cc_trkcache *)cc->trkcache)[i].valid && ((struct cc_trkcache *)cc->trkcache)[i].trk.fid == fid) {
            *trk = ((struct cc_trkcache *)cc->trkcache)[i].trk;
            return 0;
        }
    }
    if (option_debug > 4)
        fprintf(stderr, "%s:%d couldn't get params for fid from cache %lld\n", "_trkcache_get_params", 5522, fid);
    if (_getsingleparams(cc, trk, fid) == -1) {
        MME_LOG(2, "_trkcache_get_params", 5526, 0, "Unable to get params for fid %lld", fid);
        return -1;
    }
    MsgSendPulse(cc->coid, -1, 3, 0);
    return 1;
}

int trk_fid_next(struct cc *cc, uint64_t *fid) __asm__("FUN_081ba600");
int trk_fid_prev(struct cc *cc, uint64_t *fid) __asm__("FUN_081ba620");
int trk_fid_current(struct cc *cc, uint64_t *fid) __asm__("FUN_081ba640");

int trk_fid_next(struct cc *cc, uint64_t *fid)
{
    return trk_fid_lookup(cc, 1, fid);
}

int trk_fid_prev(struct cc *cc, uint64_t *fid)
{
    return trk_fid_lookup(cc, -1, fid);
}

int trk_fid_current(struct cc *cc, uint64_t *fid)
{
    return trk_fid_lookup(cc, 0, fid);
}

int trk_getoffset(uint64_t trksid, int dir, uint64_t *offset);
int trk_offsettofid(struct cc_db *db, uint64_t trksid, uint64_t offset, uint64_t *fid);

int trk_fid_lookup(struct cc *cc, int dir, uint64_t *fid)
{
    uint64_t offset;
    int i;

    if (trk_getoffset(cc->trksid, dir, &offset) == -1)
        return -1;
    for (i = 0; i <= 30; i++) {
        if (((struct cc_trkcache *)cc->trkcache)[i].valid && ((struct cc_trkcache *)cc->trkcache)[i].offset == offset) {
            *fid = ((struct cc_trkcache *)cc->trkcache)[i].trk.fid;
            return 0;
        }
    }
    return trk_offsettofid(&cc->db, cc->trksid, offset, fid);
}

int trk_findoffset(struct cc_db *db, uint64_t trksid, uint64_t fid, uint64_t *offset);
int trk_saveoffset(uint64_t trksid, uint64_t offset);
int trk_cache_clear(struct cc *cc, uint64_t fid) __asm__("FUN_081ba880");

int trk_set_current(struct cc *cc, uint64_t fid)
{
    uint64_t offset;
    int i;

    if (option_debug > 4)
        fprintf(stderr, "setting current = %lld", fid);
    for (i = 0; i <= 30; i++) {
        if (((struct cc_trkcache *)cc->trkcache)[i].valid && ((struct cc_trkcache *)cc->trkcache)[i].trk.fid == fid) {
            cc->current_fid = fid;
            cc->trkcache_index = i;
            trk_saveoffset(cc->trksid, ((struct cc_trkcache *)cc->trkcache)[i].offset);
            if (cc->trkcache_index < 3 || cc->trkcache_index > 28)
                MsgSendPulse(cc->coid, -1, 3, 0);
            return 0;
        }
    }
    if (trk_findoffset(&cc->db, cc->trksid, fid, &offset) != -1)
        trk_saveoffset(cc->trksid, offset);
    if (option_debug > 4)
        fprintf(stderr, "%s:%d fid wasn't found in cache.\n", "_trkcache_set_current", 5609);
    trk_cache_clear(cc, fid);
    return 0;
}

int trk_cache_clear(struct cc *cc, uint64_t fid)
{
    int i;

    if (option_debug > 4)
        fprintf(stderr, "clearing trkcache\n");
    cc->current_fid = fid;
    cc->trkcache_index = -1;
    for (i = 0; i < 31; i++) {
        ((struct cc_trkcache *)cc->trkcache)[i].valid = 0;
        ((struct cc_trkcache *)cc->trkcache)[i].offset = -1;
        ((struct cc_trkcache *)cc->trkcache)[i].loaded = 0;
    }
    return 0;
}

int _trkcache_fill(struct cc *cc) __asm__("FUN_081bacc0");
int _trkcache_update(struct cc *cc) __asm__("FUN_081ba920");
int trk_getinfo(void *db, uint64_t trksid, uint64_t *position, uint64_t *count, void *a, void *b, void *c);

int _trkcache_update(struct cc *cc)
{
    uint64_t pos;
    uint64_t count;
    int changed;
    unsigned i;
    unsigned n;

    changed = 0;
    if (option_debug > 4)
        fprintf(stderr, "%s:%d here\n", "_trkcache_update", 5645);
    if (trk_getinfo(&cc->db, cc->trksid, &pos, &count, 0, 0, 0) == -1) {
        MME_LOG(1, "_trkcache_update", 5652, 0, "Could not get track information.  failing to update cache");
        return -1;
    }
    if ((unsigned)cc->trkcache_index > 31) {
        changed = 1;
        memset(cc->trkcache, 0, 31 * sizeof(struct cc_trkcache));
    } else if ((unsigned)cc->trkcache_index > 28) {
        i = 30;
        while (1) {
            if (((struct cc_trkcache *)cc->trkcache)[i].valid == 1) {
                if (((struct cc_trkcache *)cc->trkcache)[i].offset == count - 1)
                    return 0;
                break;
            }
            i--;
        }
        n = 41 - cc->trkcache_index;
        for (i = 0; i < n; i++)
            ((struct cc_trkcache *)cc->trkcache)[i] = ((struct cc_trkcache *)cc->trkcache)[cc->trkcache_index + i - 10];
        for (i = n; i < 31; i++)
            memset(&((struct cc_trkcache *)cc->trkcache)[i], 0, sizeof(struct cc_trkcache));
        changed = 1;
        cc->trkcache_index = 10;
    } else {
        if ((unsigned)cc->trkcache_index > 2)
            goto out;
        if (((struct cc_trkcache *)cc->trkcache)[0].valid && ((struct cc_trkcache *)cc->trkcache)[0].offset == 0)
            return 0;
        n = 10 - cc->trkcache_index;
        for (i = 0; i < 31 - n; i++)
            ((struct cc_trkcache *)cc->trkcache)[30 - i] = ((struct cc_trkcache *)cc->trkcache)[31 - n - i - 1];
        for (i = 0; i < n; i++)
            memset(&((struct cc_trkcache *)cc->trkcache)[i], 0, sizeof(struct cc_trkcache));
        changed = 1;
        cc->trkcache_index = 10;
    }
out:
    if (changed)
        return _trkcache_fill(cc);
    return 0;
}

int _trkcache_dump(struct cc *cc) __asm__("FUN_081babe0");

int _trkcache_dump(struct cc *cc)
{
    unsigned i;

    if (option_debug > 4) {
        fprintf(stderr, "debug dump.\n");
        fprintf(stderr, "current_fid = %lld current_index=%d\n", cc->current_fid, cc->trkcache_index);
        for (i = 0; i < 31; i++)
            fprintf(stderr, "ccid=%lld\t%02d\tvalid=%s\toffset=%lld\tfid=%lld\n", cc->id, i,
                    ((struct cc_trkcache *)cc->trkcache)[i].valid ? "y" : "n",
                    ((struct cc_trkcache *)cc->trkcache)[i].offset,
                    ((struct cc_trkcache *)cc->trkcache)[i].trk.fid);
    }
    return 0;
}

int _setparams(struct cc *cc, struct cc_track *trk, void *res, int row) __asm__("FUN_081bb3e0");
int trk_getoffset(uint64_t trksid, int dir, uint64_t *offset);

int _trkcache_fill(struct cc *cc)
{
    struct sql_arg args[3];
    struct sql_arg *a;
    uint64_t offset;
    uint64_t limit = 31;
    void *res;
    unsigned i;
    int rc;

    if (option_debug > 4)
        fprintf(stderr, "%s:%d updating!!\n", "_trkcache_update_invalid", 5757);
    rc = trk_getoffset(cc->trksid, 0, &offset);
    if (rc == -1) {
        MME_LOG(2, "_trkcache_update_invalid", 5763, 0, "Could not get the offset of the fid that is playing, failing to update to the cache");
        return -1;
    }
    for (i = 0; i < 31; i++) {
        if (((struct cc_trkcache *)cc->trkcache)[i].valid && ((struct cc_trkcache *)cc->trkcache)[i].offset == offset) {
            offset -= i;
            break;
        }
    }
    if (i == 31)
        offset -= 10;
    if ((int64_t)offset < 0)
        offset = 0;
    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &offset;
    a = &args[1];
    a->idx = 2;
    a->type = 1;
    a->len = 8;
    a->data = &limit;
    a[1].idx = 3;
    a[1].type = 1;
    a[1].len = 8;
    a[1].data = &cc->trksid;
    if (cc->x58 == 0) {
        if (cc->randommode == 0)
            rc = sql_exec(&cc->db, 0xa2, "SELECT library.fid, library.msid,library.ftype,library.folderid,library.tracknum,       library.titlenum,library.audio_index,library.accurate,       mediastores.mountpath,        mediastores.mountpath || '/' || folders.basepath || '/' || library.filename AS filename,       mediastores.mssname, mediastores.storage_type, slots.slottype, library.accurate,       library.num_channels, library_extra.playable  FROM trksessionview, library, mediastores, folders, slots, library_extra WHERE trksessionview.trksessionid = ?3   AND library.fid = trksessionview.fid   AND library.folderid = folders.folderid   AND library.msid = mediastores.msid   AND library.msid = slots.msid   AND library_extra.fid = library.fid ORDER BY trksessionview.sequentialid  LIMIT ?2 OFFSET ?1", args, 3, &res);
        else
            rc = sql_exec(&cc->db, 0xa1, "SELECT library.fid, library.msid,library.ftype,library.folderid,library.tracknum,       library.titlenum,library.audio_index,library.accurate,       mediastores.mountpath,       mediastores.mountpath || '/' || folders.basepath || '/' || library.filename AS filename,       mediastores.mssname, mediastores.storage_type, slots.slottype, library.accurate,       library.num_channels, library_extra.playable  FROM trksessionview, library, mediastores, folders, slots, library_extra WHERE trksessionview.trksessionid = ?3   AND library.fid = trksessionview.fid   AND library.folderid = folders.folderid   AND library.msid = mediastores.msid   AND library.msid = slots.msid   AND library_extra.fid = library.fid ORDER BY trksessionview.randomid  LIMIT ?2 OFFSET ?1", args, 3, &res);
    } else {
        if (cc->randommode == 0)
            sql_exec(&cc->db, 0xa0, "SELECT browse.bid, browse.msid, NULL AS ftype, NULL AS folderid, NULL AS tracknum,       NULL AS titlenum, NULL AS audio_index, 0 AS accurate,       mediastores.mountpath,        NULL AS filename,       mediastores.mssname, mediastores.storage_type, slots.slottype, 0 AS accurate,       0 AS num_channels, 1 AS playable  FROM trksessionview, browse, mediastores, slots WHERE trksessionview.trksessionid = ?3   AND browse.bid = trksessionview.fid   AND browse.msid = mediastores.msid   AND browse.msid = slots.msid ORDER BY trksessionview.sequentialid  LIMIT ?2 OFFSET ?1", args, 3, &res);
        else
            sql_exec(&cc->db, 0x9f, "SELECT browse.bid, browse.msid, NULL AS ftype, NULL AS folderid, NULL AS tracknum,       NULL AS titlenum, NULL AS audio_index, 0 AS accurate,       mediastores.mountpath,        NULL AS filename,       mediastores.mssname, mediastores.storage_type, slots.slottype, 0 AS accurate,       0 AS num_channels, 1 AS playable  FROM trksessionview, browse, mediastores, slots WHERE trksessionview.trksessionid = ?3   AND browse.bid = trksessionview.fid   AND browse.msid = mediastores.msid   AND browse.msid = slots.msid ORDER BY trksessionview.randomid  LIMIT ?2OFFSET ?1", args, 3, &res);
    }
    if (rc == -1) {
        MME_LOG(2, "_trkcache_update_invalid", 5863, 0, "Unable to get information for updating the trkview for trksessionid %lld trkoffset %lld", cc->trksid, offset);
        return -1;
    }
    if (option_debug > 4)
        fprintf(stderr, "updating.  trkoffset = %lld, rows = %d\n", offset, qdb_rows(res));
    for (i = 0; i < 31 && i < qdb_rows(res); i++, offset++) {
        if (!((struct cc_trkcache *)cc->trkcache)[i].valid) {
            ((struct cc_trkcache *)cc->trkcache)[i].offset = offset;
            rc = _setparams(cc, &((struct cc_trkcache *)cc->trkcache)[i].trk, res, i);
            if (rc == -1)
                MME_LOG(2, "_trkcache_update_invalid", 5884, 0, "Failed to set params for entry %lld", ((struct cc_trkcache *)cc->trkcache)[i].offset);
            else
                ((struct cc_trkcache *)cc->trkcache)[i].valid = 1;
        }
    }
    qdb_freeresult(res);
    return 0;
}

int _getsingleparams_for_filename(struct cc *cc, struct cc_track *trk, uint64_t fid, const char *filename) __asm__("FUN_081bb0e0");

int _getsingleparams_for_filename(struct cc *cc, struct cc_track *trk, uint64_t fid, const char *filename)
{
    struct sql_arg args[2];
    struct sql_arg *a;
    void *res;
    int rc;

    if (option_debug > 4)
        fprintf(stderr, "%s:%d  fid=%lld\n", "_getsingleparams_for_filename", 5902, fid);
    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &fid;
    a = &args[1];
    a->idx = 2;
    a->type = 3;
    a->len = strlen(filename);
    a->data = (void *)filename;
    if (sql_exec(&cc->db, 0xa4, "SELECT library.fid, library.msid, NULL AS ftype, NULL AS folderid, NULL AS tracknum,       NULL AS titlenum, NULL AS audio_index, 0 AS accurate,       mediastores.mountpath,       mediastores.mountpath || '/' || ?2 AS filename,       mediastores.mssname, mediastores.storage_type, slots.slottype, 0 AS accurate,       0 AS num_channels, 1 AS playable  FROM library, mediastores, slots WHERE library.fid=?1   AND library.msid = mediastores.msid   AND library.msid = slots.msid LIMIT 1", args, 2, &res) == -1) {
        MME_LOG(2, "_getsingleparams_for_filename", 5922, 0, "Could not get single params for fid %lld", fid);
    } else {
        if (qdb_rows(res) == 1) {
            rc = _setparams(cc, trk, res, 0);
            qdb_freeresult(res);
            return rc;
        }
        MME_LOG(2, "_getsingleparams_for_filename", 5926, 0, "No rows for get single params for fid %lld", fid);
        qdb_freeresult(res);
    }
    return -1;
}

int _getsingleparams(struct cc *cc, struct cc_track *trk, uint64_t fid)
{
    struct sql_arg arg;
    void *res;
    int rc;

    if (option_debug > 4)
        fprintf(stderr, "%s:%d  fid=%lld\n", "_getsingleparams", 5943, fid);
    arg.idx = 1;
    arg.type = 1;
    arg.len = 8;
    arg.data = &fid;
    if (cc->trksid == 0 || cc->x58 == 0)
        rc = sql_exec(&cc->db, 0xa3, "SELECT library.fid, library.msid,library.ftype,library.folderid,library.tracknum,       library.titlenum,library.audio_index,library.accurate,       mediastores.mountpath,        mediastores.mountpath || '/' || folders.basepath || '/' || library.filename AS filename,       mediastores.mssname, mediastores.storage_type, slots.slottype, library.accurate,       library.num_channels, library_extra.playable  FROM library, mediastores, folders, slots, library_extra WHERE library.fid=?1   AND library.folderid = folders.folderid   AND library.msid = mediastores.msid   AND library.msid = slots.msid   AND library_extra.fid = library.fid LIMIT 1", &arg, 1, &res);
    else
        rc = sql_exec(&cc->db, 0xa5, "SELECT browse.bid, browse.msid, NULL AS ftype, NULL AS folderid, NULL AS tracknum,       NULL AS titlenum, NULL AS audio_index, 0 AS accurate,       mediastores.mountpath,        NULL AS filename,       mediastores.mssname, mediastores.storage_type, slots.slottype, 0 AS accurate,       0 AS num_channels, 1 AS playable  FROM browse, mediastores, slots WHERE browse.bid=?1   AND browse.msid = mediastores.msid   AND browse.msid = slots.msid LIMIT 1", &arg, 1, &res);
    if (rc == -1) {
        MME_LOG(2, "_getsingleparams", 5981, 0, "Could not get single params for fid %lld", fid);
    } else {
        if (qdb_rows(res) == 1) {
            rc = _setparams(cc, trk, res, 0);
            qdb_freeresult(res);
            return rc;
        }
        MME_LOG(2, "_getsingleparams", 5985, 0, "No rows for get single params for fid %lld", fid);
        qdb_freeresult(res);
    }
    return -1;
}

int mme_util_getLowerCaseExtension(char *ext, const char *path, int size);
int browse_getpath(void *db, uint64_t bid, char *path, int size);
struct mss_driver *getMssPlugin(const char *name);
const char *_getgraphtype(struct cc *cc, struct cc_track *t) __asm__("FUN_081b56e0");

int _setparams(struct cc *cc, struct cc_track *trk, void *res, int row)
{
    char ext[30];
    char path[4000];

    memset(trk, 0, sizeof(*trk));
    trk->fid = *(uint64_t *)qdb_cell(res, row, 0);
    trk->copyfid = trk->fid;
    trk->msid = *(uint64_t *)qdb_cell(res, row, 1);
    if (qdb_cell(res, row, 2) == 0) {
        if (mme_util_getLowerCaseExtension(ext, trk->path, 30) == 0)
            trk->state = 0;
        else
            trk->state = mme_util_decodeextension(ext);
    } else {
        trk->state = *(unsigned *)qdb_cell(res, row, 2);
    }
    if (qdb_cell(res, row, 4))
        trk->track = *(unsigned *)qdb_cell(res, row, 4);
    if (qdb_cell(res, row, 5))
        trk->audio1 = *(unsigned *)qdb_cell(res, row, 5);
    if (qdb_cell(res, row, 6))
        trk->audio2 = *(unsigned *)qdb_cell(res, row, 6);
    strncpy(trk->mountpath, qdb_cell(res, row, 8), sizeof(trk->path));
    trk->mountpath[sizeof(trk->path) - 1] = 0;
    if (qdb_cell(res, row, 9)) {
        strncpy(trk->path, qdb_cell(res, row, 9), sizeof(trk->path));
        trk->path[sizeof(trk->path) - 1] = 0;
    } else {
        if (browse_getpath(&cc->db, trk->fid, path, sizeof(path)) == -1) {
            MME_LOG(2, "_setparams", 6042, 0, "Could not get bid %lld's filename", trk->fid);
            return -1;
        }
        snprintf(trk->path, sizeof(trk->path), ((const char *)0x08219fe4), trk->mountpath, path);
    }
    trk->driver = getMssPlugin(qdb_cell(res, row, 10));
    trk->mediatype = *(unsigned *)qdb_cell(res, row, 11);
    trk->slottype = *(unsigned *)qdb_cell(res, row, 12);
    if (*(uint64_t *)qdb_cell(res, row, 13) == 1)
        trk->md_synced = 1;
    else
        trk->md_synced = 0;
    trk->dts = *(uint64_t *)qdb_cell(res, row, 14);
    if (*(uint64_t *)qdb_cell(res, row, 15) != 0)
        trk->playable = 1;
    else
        trk->playable = 0;
    if (trk->driver == 0) {
        MME_LOG(1, "_setparams", 6069, 0, "Could not get mss plugin for msid %llu", trk->msid);
        return -1;
    }
    trk->driver->getinfo(&cc->db, trk->msid, &trk->flags);
    if (trk->flags & 0x800)
        trk->playflags |= 0x10;
    if (trk->flags & 0x80)
        trk->playflags |= 2;
    if (trk->mediatype == 6 && trk->state == 5)
        trk->playflags |= 7;
    else if (trk->mediatype == 6 && trk->state != 5)
        trk->playflags |= 4;
    else if (trk->mediatype == 3 && trk->state == 5)
        trk->playflags |= 3;
    else if ((trk->mediatype == 4 || trk->mediatype == 5) && trk->state == 5)
        trk->playflags |= 7;
    else if (((trk->mediatype == 4 || trk->mediatype == 5) && trk->state != 5) || trk->state == 2)
        trk->playflags |= 4;
    trk->mstype = (char *)_getgraphtype(cc, trk);
    return 0;
}

int iom_get_device_info(int graph, unsigned *info);
int iom_get_chapter_time(int graph, unsigned *chapter, unsigned *time);
int _updatetrackposition(struct cc *cc) __asm__("FUN_081bb800");

int _updatetrackposition(struct cc *cc)
{
    unsigned info[4];
    unsigned chapter[8];
    unsigned time[6];

    if (cc->trksid == 0) {
        cc->position = 0;
        cc->count = 0;
    } else if (trk_getinfo(&cc->db, cc->trksid, &cc->position, &cc->count, 0, 0, 0) == -1) {
        MME_LOG(2, "_updatetrackposition", 6163, 0, ((const char *)0x0821a710));
        return -1;
    }
    if (bt_track(&cc->trk)) {
        cc->x48 = 0;
        cc->x50 = 0;
    } else if (cc->trk.playflags & 2) {
        if (iom_get_device_info(cc->graph, info) == -1) {
            MME_LOG(2, "_updatetrackposition", 6171, 0, "Could not request device info from io-media.  %d", errno);
            return -1;
        }
        if (iom_get_chapter_time(cc->graph, chapter, time) == -1) {
            MME_LOG(2, "_updatetrackposition", 6177, 0, "Could not request current track info from io-media.  %d", errno);
            return -1;
        }
        cc->x48 = time[0];
        cc->x50 = info[0];
    } else {
        cc->x48 = 0;
        cc->x50 = 0;
    }
    return 0;
}
