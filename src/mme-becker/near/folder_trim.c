#include "sync.h"
#include <dirent.h>
#include <sys/statvfs.h>

struct dirent_entry {
    char *name;
    char isfile;
    char matched;
};

struct trim_item {
    uint64_t id;
    char matched;
};

extern unsigned max_folder_items;

int folder_has_changed(struct sync_ctx *c, uint64_t folderid, const char *path, uint64_t *nfiles, uint64_t *ndirs, uint64_t *size, char *sig);
int populate_dirent_block(const char *dirpath, DIR *dir, struct dirent_entry *entries, unsigned max, char **buf, int *bufsize, int *count, int *nread);
uint64_t sync_get_prioritized_folderid(uint64_t msid, unsigned depth);
int sync_priority_folder(struct sync_ctx *c, uint64_t folderid, int size, uint64_t current, void *ent, int *first, int depth);
int db_files_delete(void *db, uint64_t *ids, unsigned n) __asm__("FUN_081714a0");
int db_playlists_delete(void *db, uint64_t *ids, unsigned n) __asm__("FUN_08171640");
int db_folders_delete(void *db, uint64_t msid, uint64_t *ids, unsigned n) __asm__("FUN_08171700");
int qdb_rows(void *res);
void *qdb_cell(void *res, int row, int col);
int qdb_freeresult(void *res);

int folder_trim(struct sync_ctx *c, uint64_t folderid, char *path, int depth) __asm__("FUN_08171dc0");

int folder_trim(struct sync_ctx *c, uint64_t folderid, char *path, int depth)
{
    char sig[36];
    struct sql_arg args[4];
    struct statvfs64 st;
    int first;
    uint64_t off_files;
    void *res_files;
    uint64_t off_pl;
    void *res_pl;
    uint64_t off_dirs;
    void *res_dirs;
    char *namebuf;
    int namesize;
    int count;
    int nread;
    uint64_t off;
    void *res;
    char *pathend;
    unsigned size;
    int rc;
    int eof;
    DIR *dir;
    int nfiles;
    int ndirs;
    int npl;
    uint64_t *fileids;
    uint64_t *dirids;
    uint64_t *plids;
    int fmatched;
    int dmatched;
    int pmatched;
    int fdone;
    int ddone;
    int pdone;
    struct dirent_entry *ents;
    struct trim_item *flist;
    struct trim_item *plist;
    struct trim_item *dlist;
    unsigned total;
    unsigned max;
    uint64_t id;
    int i;
    int j;
    unsigned nf;
    unsigned np;
    unsigned nd;
    int r;
    int n;
    int k;
    int flags;
    unsigned namemax = 3999;

    first = 1;
    rc = 0;
    if (verbose > 2)
        mme_log(5, "folder_trim", 679, 3, "Checking folder %llu \"%s\".", folderid, path);
    size = namemax + strlen(path);
    if (statvfs64(c->mountpath, &st) == -1) {
        MME_LOG(2, "folder_trim", 687, 0, "Unable to statvfs '%s'", c->mountpath);
        return 2;
    }
    if ((id = sync_get_prioritized_folderid(c->msid, depth)) != 0) {
        if ((rc = sync_priority_folder(c, id, 4000, folderid, &st, &first, depth)) & 0x80)
            return 0x80;
    }
    if (folder_has_changed(c, folderid, path, NULL, NULL, NULL, sig)) {
        dir = NULL;
        flist = NULL;
        plist = NULL;
        dlist = NULL;
        namebuf = NULL;
        fileids = NULL;
        dirids = NULL;
        plids = NULL;
        res_files = NULL;
        res_dirs = NULL;
        res_pl = NULL;
        if (verbose > 2)
            mme_log(5, "folder_trim", 739, 3, "Starting trim of folder \"%s\" (ID %llu).", path, folderid);
        if ((dir = opendir(path)) == NULL) {
            MME_LOG(2, "folder_trim", 743, 0, "Error opening directory '%s'", path);
            return 6;
        }
        if ((flags = dircntl(dir, D_GETFLAG)) == -1) {
            if (verbose > 0)
                mme_log(3, "folder_trim", 750, 1, "Could not request stat information in dirent %s. %s", path, strerror(errno));
        } else if (dircntl(dir, D_SETFLAG, flags | D_FLAG_STAT) == -1 && verbose > 0)
            mme_log(3, "folder_trim", 753, 1, "Could not request stat information for dir %s. (%s)", path, strerror(errno));
        max = max_folder_items;
        if (max > 512)
            max = 512;
        if ((ents = malloc(max * sizeof(*ents))) == NULL) {
            MME_LOG(2, "folder_trim", 760, 0, "Error allocating dirent memory block");
            rc = 6;
            goto out;
        }
        flist = malloc(512 * sizeof(*flist));
        dlist = malloc(512 * sizeof(*dlist));
        plist = malloc(512 * sizeof(*plist));
        if (flist == NULL || dlist == NULL || plist == NULL) {
            MME_LOG(2, "folder_trim", 771, 0, "Error allocating list memory");
            rc = 6;
            goto out;
        }
        fileids = malloc(64 * sizeof(*fileids));
        dirids = malloc(64 * sizeof(*dirids));
        plids = malloc(64 * sizeof(*plids));
        if (fileids == NULL || dirids == NULL || plids == NULL) {
            MME_LOG(2, "folder_trim", 781, 0, "Error allocating id memory");
            rc = 6;
            goto out;
        }
        if ((namebuf = malloc(0x10000)) == NULL) {
            MME_LOG(2, "folder_trim", 789, 0, "Error allocating dirent name memory");
            rc = 6;
            goto out;
        }
        namesize = 0x10000;
        args[0].idx = 1;
        args[0].type = 1;
        args[0].len = 8;
        args[0].data = &folderid;
        args[1].idx = 2;
        args[1].type = 1;
        args[1].value = 512;
        args[1].len = 8;
        args[1].data = &args[1].value;
        args[3].idx = 4;
        args[3].type = 1;
        args[3].value = 5;
        args[3].len = 8;
        args[3].data = &args[3].value;
        fdone = 0;
        ddone = 0;
        pdone = 0;
        off_files = 0;
        off_dirs = 0;
        off_pl = 0;
        do {
            if (sync_thread_is_cancelled(c->thread)) {
                rc = 0x85;
                goto out;
            }
            if ((id = sync_get_prioritized_folderid(c->msid, depth)) != 0) {
                if ((rc = sync_priority_folder(c, id, 4000, folderid, &st, &first, depth)) & 0x80)
                    goto out;
            }
            nfiles = 0;
            npl = 0;
            ndirs = 0;
            res_files = NULL;
            res_pl = NULL;
            res_dirs = NULL;
            if (!fdone) {
                args[2].idx = 3;
                args[2].type = 1;
                args[2].len = 8;
                args[2].data = &off_files;
                if (sql_exec(c->db, 277, "SELECT fid,filename FROM library WHERE folderid=?1 AND ftype!=?4 LIMIT ?2 OFFSET ?3", args, 4, &res_files) == -1) {
                    rc = 6;
                    goto out;
                }
                nfiles = qdb_rows(res_files);
            }
            if (!pdone) {
                args[2].idx = 3;
                args[2].type = 1;
                args[2].len = 8;
                args[2].data = &off_pl;
                if (sql_exec(c->db, 278, "SELECT plid,filename FROM playlists WHERE folderid=?1 LIMIT ?2 OFFSET ?3", args, 3, &res_pl) == -1) {
                    rc = 6;
                    goto out;
                }
                npl = qdb_rows(res_pl);
            }
            if (!ddone) {
                args[2].idx = 3;
                args[2].type = 1;
                args[2].len = 8;
                args[2].data = &off_dirs;
                if (sql_exec(c->db, 279, "SELECT folderid,foldername FROM folders WHERE parentid=?1 LIMIT ?2 OFFSET ?3", args, 3, &res_dirs) == -1) {
                    rc = 6;
                    goto out;
                }
                ndirs = qdb_rows(res_dirs);
            }
            eof = 0;
            total = 0;
            closedir(dir);
            if ((dir = opendir(path)) == NULL) {
                MME_LOG(2, "folder_trim", 905, 0, "Error opening directory '%s'", path);
                rc = 6;
                goto out;
            }
            if ((flags = dircntl(dir, D_GETFLAG)) == -1) {
                if (verbose > 0)
                    mme_log(3, "folder_trim", 912, 1, "Could not request stat information in dirent %s. %s", path, strerror(errno));
            } else if (dircntl(dir, D_SETFLAG, flags | D_FLAG_STAT) == -1 && verbose > 0)
                mme_log(3, "folder_trim", 915, 1, "Could not request stat information for dir %s. (%s)", path, strerror(errno));
            r = populate_dirent_block(path, dir, ents, max, &namebuf, &namesize, &count, &nread);
            if (r == 1)
                eof = 1;
            else if (r == -1) {
                rc = 6;
                goto out;
            }
            total += nread;
            for (i = 0; i < 512; i++) {
                flist[i].id = 0;
                dlist[i].id = 0;
                plist[i].id = 0;
                flist[i].matched = 0;
                dlist[i].matched = 0;
                plist[i].matched = 0;
                if ((i & 31) == 0 && sync_thread_is_cancelled(c->thread)) {
                    rc = 0x85;
                    goto out;
                }
                if ((id = sync_get_prioritized_folderid(c->msid, depth)) != 0) {
                    if ((rc = sync_priority_folder(c, id, 4000, folderid, &st, &first, depth)) & 0x80)
                        goto out;
                }
                if (i < nfiles)
                    flist[i].id = *(uint64_t *)qdb_cell(res_files, i, 0);
                if (i < ndirs)
                    dlist[i].id = *(uint64_t *)qdb_cell(res_dirs, i, 0);
                if (i < npl)
                    plist[i].id = *(uint64_t *)qdb_cell(res_pl, i, 0);
            }
            fmatched = 0;
            pmatched = 0;
            dmatched = 0;
            for (;;) {
                for (i = 0; i < nfiles && nfiles != fmatched; i++) {
                    if ((i & 7) == 0 && sync_thread_is_cancelled(c->thread)) {
                        rc = 0x85;
                        goto out;
                    }
                    if ((id = sync_get_prioritized_folderid(c->msid, depth)) != 0) {
                        if ((rc = sync_priority_folder(c, id, 4000, folderid, &st, &first, depth)) & 0x80)
                            goto out;
                    }
                    if (!flist[i].matched) {
                        for (j = 0; j < count; j++) {
                            if (!ents[j].matched && ents[j].isfile) {
                                if (strcmp(ents[j].name, qdb_cell(res_files, i, 1)) == 0) {
                                    flist[i].matched = 1;
                                    ents[j].matched = 1;
                                    fmatched++;
                                    break;
                                }
                            }
                        }
                    }
                }
                for (i = 0; i < npl && pmatched != npl; i++) {
                    if ((i & 7) == 0 && sync_thread_is_cancelled(c->thread)) {
                        rc = 0x85;
                        goto out;
                    }
                    if ((id = sync_get_prioritized_folderid(c->msid, depth)) != 0) {
                        if ((rc = sync_priority_folder(c, id, 4000, folderid, &st, &first, depth)) & 0x80)
                            goto out;
                    }
                    if (!plist[i].matched) {
                        for (j = 0; j < count; j++) {
                            if (!ents[j].matched && ents[j].isfile) {
                                if (strcmp(ents[j].name, qdb_cell(res_pl, i, 1)) == 0) {
                                    plist[i].matched = 1;
                                    ents[j].matched = 1;
                                    pmatched++;
                                    break;
                                }
                            }
                        }
                    }
                }
                for (i = 0; i < ndirs && dmatched != ndirs; i++) {
                    if ((i & 7) == 0 && sync_thread_is_cancelled(c->thread)) {
                        rc = 0x85;
                        goto out;
                    }
                    if ((id = sync_get_prioritized_folderid(c->msid, depth)) != 0) {
                        if ((rc = sync_priority_folder(c, id, 4000, folderid, &st, &first, depth)) & 0x80)
                            goto out;
                    }
                    if (!dlist[i].matched) {
                        for (j = 0; j < count; j++) {
                            if (!ents[j].isfile && !ents[j].matched) {
                                if (strcmp(ents[j].name, qdb_cell(res_dirs, i, 1)) == 0) {
                                    dlist[i].matched = 1;
                                    ents[j].matched = 1;
                                    dmatched++;
                                    break;
                                }
                            }
                        }
                    }
                }
                if (eof || (fmatched >= nfiles && pmatched >= npl && dmatched >= ndirs))
                    break;
                if (total >= max_folder_items) {
                    if (verbose > 4)
                        mme_log(5, "folder_trim", 1133, 5, "Reached limit of %u folder items (folder \"%s\"), and have unmatched database entries.", max_folder_items - 2, path);
                    break;
                }
                max = max_folder_items - total;
                if (max > 512)
                    max = 512;
                r = populate_dirent_block(path, dir, ents, max, &namebuf, &namesize, &count, &nread);
                if (r == 1)
                    eof = 1;
                else if (r == -1) {
                    rc = 6;
                    goto out;
                }
                total += nread;
            }
            nf = 0;
            np = 0;
            nd = 0;
            memset(fileids, 0, 64 * sizeof(*fileids));
            memset(plids, 0, 64 * sizeof(*plids));
            memset(dirids, 0, 64 * sizeof(*dirids));
            off_files += nfiles;
            off_pl += npl;
            off_dirs += ndirs;
            for (i = 0; i < 512; i++) {
                if ((i & 7) == 0 && sync_thread_is_cancelled(c->thread)) {
                    rc = 0x85;
                    goto out;
                }
                if ((id = sync_get_prioritized_folderid(c->msid, depth)) != 0) {
                    if ((rc = sync_priority_folder(c, id, 4000, folderid, &st, &first, depth)) & 0x80)
                        goto out;
                }
                if (!flist[i].matched && flist[i].id != 0)
                    fileids[nf++] = flist[i].id;
                if (!plist[i].matched && plist[i].id != 0)
                    plids[np++] = plist[i].id;
                if (!dlist[i].matched && dlist[i].id != 0)
                    dirids[nd++] = dlist[i].id;
                if (nf >= 64) {
                    if (db_files_delete(c->db, fileids, 64) == -1) {
                        rc = 6;
                        goto out;
                    }
                    nf = 0;
                    off_files -= 64;
                }
                if (np >= 64) {
                    if (db_playlists_delete(c->db, plids, 64) == -1) {
                        rc = 6;
                        goto out;
                    }
                    np = 0;
                    off_pl -= 64;
                }
                if (nd >= 64) {
                    if (db_folders_delete(c->db, c->msid, dirids, 64) == -1) {
                        rc = 6;
                        goto out;
                    }
                    nd = 0;
                    off_dirs -= 64;
                }
            }
            if (nf != 0) {
                if (db_files_delete(c->db, fileids, nf) == -1) {
                    rc = 6;
                    goto out;
                }
                off_files -= nf;
            }
            if (np != 0) {
                if (db_playlists_delete(c->db, plids, np) == -1) {
                    rc = 6;
                    goto out;
                }
                off_pl -= np;
            }
            if (nd != 0) {
                if (db_folders_delete(c->db, c->msid, dirids, nd) == -1) {
                    rc = 6;
                    goto out;
                }
                off_dirs -= nd;
            }
            qdb_freeresult(res_files);
            qdb_freeresult(res_pl);
            qdb_freeresult(res_dirs);
            res_files = NULL;
            res_pl = NULL;
            res_dirs = NULL;
            if (nfiles != 512)
                fdone = 1;
            if (npl != 512)
                pdone = 1;
            if (ndirs != 512)
                ddone = 1;
        } while (nfiles == 512 || npl == 512 || ndirs == 512);
    out:
        free(ents);
        free(namebuf);
        free(flist);
        free(plist);
        free(dlist);
        free(fileids);
        free(dirids);
        free(plids);
        qdb_freeresult(res_files);
        qdb_freeresult(res_dirs);
        qdb_freeresult(res_pl);
        res_files = NULL;
        res_pl = NULL;
        res_dirs = NULL;
        if (dir != NULL)
            closedir(dir);
        if (rc != 0)
            return rc;
    } else if (verbose > 2)
        mme_log(5, "folder_trim", 1323, 3, "Folder %llu \"%s\" unchanged.", folderid, path);
    if (((struct sync_thread *)c->thread)->flags & 0x4000) {
        res = NULL;
        args[0].idx = 1;
        args[0].type = 1;
        args[0].len = 8;
        args[0].data = &folderid;
        args[1].idx = 2;
        args[1].type = 1;
        args[1].value = 256;
        args[1].len = 8;
        args[1].data = &args[1].value;
        pathend = path + strlen(c->mountpath);
        off = 0;
        do {
            __asm__("");
            args[2].idx = 3;
            args[2].type = 1;
            args[2].len = 8;
            args[2].data = &off;
            if (sql_exec(c->db, 280, "SELECT folderid,basepath FROM folders WHERE parentid=?1 LIMIT ?2 OFFSET ?3;", args, 3, &res) == -1) {
                rc = 6;
                break;
            }
            n = qdb_rows(res);
            for (k = 0; k < n; k++) {
                folderid = *(uint64_t *)qdb_cell(res, k, 0);
                memccpy(pathend, qdb_cell(res, k, 1), 0, size);
                if ((rc = folder_trim(c, folderid, path, depth + 1)) & 0x80)
                    break;
            }
            qdb_freeresult(res);
            res = NULL;
            if (rc & 0x80)
                break;
            off += n;
        } while (n == 256);
    }
    return rc;
}
