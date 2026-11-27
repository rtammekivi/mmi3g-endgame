#ifndef MMEINT_H
#define MMEINT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <inttypes.h>

extern short verbose;
extern unsigned maximum_playlist_lines;

void mme_log(int level, const char *fn, int line, int verbosity, const char *fmt, ...);
#define MME_LOG(args...) do { mme_log(args); } while (0)
#define MME_VLOG(v, args...) do { if (verbose > (v)) mme_log(args); } while (0)
char *mme_util_getextension(const char *path);
int mme_util_decodeextension(const char *ext);
int mme_util_playlistextension(const char *ext);
int mme_trim_line(char *line);
int device_mountpath_valid(const char *path);
int sync_thread_is_cancelled(void *thread);
void *conf_get_element(const char *path);
int conf_get_bool_from_element_attr(void *e, const char *name, const char *attr, char *value, char def);

struct sync_ctx {
    uint64_t msid;
    uint64_t storagetype;
    const char *mountpath;
    void *db;
    void *thread;
    void *mss;
};

struct sql_arg {
    int idx;
    int type;
    int len;
    void *data;
    uint64_t value;
};

int sql_exec(void *db, int flags, const char *sql, struct sql_arg *args, int nargs, void *result);
void *sync_target_folder_get(void *thread);
uint64_t mmpl_ms_root_folder_id_get(void *db, uint64_t msid);
uint64_t mmpl_get_folderid(void *db, uint64_t msid, const char *folder);
int mmpl_folders_set_unsynced(void *db, uint64_t id, char all, unsigned short flags);
int mmpl_folderid_get_make(void *db, uint64_t msid, const char *path, const char *name, uint64_t *folderid);
int mss_bfsrecurse_folder_trim(struct sync_ctx *c, uint64_t folderid, const char *path);
int mss_sync_file(struct sync_ctx *c, const char *folder, const char *file);
int mss_fsrecurse_syncplaylists(struct sync_ctx *c);
int mss_fsrecurse_sync_files(struct sync_ctx *c) __asm__("FUN_0816c940");
int mss_fsrecurse_sync_metadata(struct sync_ctx *c);
int mss_bfs_sync_folder_pass1(struct sync_ctx *c, const char *folder);
int mss_bfs_sync_device_pass1(struct sync_ctx *c);
int mss_bfsrecurse_sync_folder(struct sync_ctx *c, uint64_t folderid, const char *folder);
int mss_bfsrecurse(struct sync_ctx *c, char *path, int size, void *ent, uint64_t folderid, int *first, int depth) __asm__("FUN_0816dcc0");
int mss_bfs_sync_pass2(struct sync_ctx *c, uint64_t folderid, int depth) __asm__("FUN_0816f400");
int how_process_file(const char *name, int *type);

int plss_get_playlist_filename(void *db, uint64_t plid, char *buf, int size);
int plss_delete_playlistdata(void *db, uint64_t plid);
int plss_get_playlist_info(void *db, uint64_t plid, char *file, int filesize, char *dir, int dirsize, uint64_t *msid);
int plss_match_filename(void *db, const char *line, const char *dir, uint64_t *fid, uint64_t msid);
int plss_insert_playlistdata(void *db, uint64_t plid, uint64_t msid, uint64_t fid);

#endif
