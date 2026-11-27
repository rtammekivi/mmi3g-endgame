#ifndef SYNC_H
#define SYNC_H

#include "mmeint.h"
#include <pthread.h>

struct sync_thread {
    struct sync_thread *next;
    struct sync_thread *prev;
    uint64_t msid;
    char pad10[8];
    char mountpath[4000];
    char folder[4000];
    pthread_t tid;
    int status;
    unsigned flags;
    short type;
    short state;
    char cancelled;
    char pad1f69;
    char file[4000];
    char pad2f0a[6];
    uint64_t id;
    int lib_entries;
    int max_lib_entries;
};

struct md {
    uint64_t ftype;
    uint64_t f8;
    uint64_t f16;
    uint64_t copyright;
    uint64_t f32;
    uint64_t year;
    uint64_t discnum;
    uint64_t f56;
    uint64_t tracknum;
    uint64_t bitrate;
    uint64_t f80;
    uint64_t num_channels;
    uint64_t samplerate;
    uint64_t f104;
    char title[1024];
    char artist[1024];
    char album[1024];
    char genre[1024];
    char composer[1024];
    char description[1024];
};

struct sync_file {
    void *ctx;
    int op;
    uint64_t fid;
    uint64_t msid;
    uint64_t copyright;
    uint64_t year;
    uint64_t discnum;
    uint64_t tracknum;
    uint64_t f32;
    uint64_t last_played;
    uint64_t fullplay_count;
    uint64_t bitrate;
    uint64_t last_sync;
    uint64_t accurate;
    uint64_t num_channels;
    uint64_t samplerate;
    uint64_t f80;
    uint64_t f104;
    char *title;
    char *artist;
    char *album;
    char *genre;
    char *composer;
    char *pad9c;
    char *description;
    int type;
};

struct mds_plugin {
    int pad[5];
    int (*get_metadata)(void *db, struct md *md, const char *path);
};

void *getMssPlugin(const char *name);
struct mds_plugin *getMdsPlugin(void *db, void *mss, int type, char *ext, uint64_t msid, int flags);
int mme_util_getLowerCaseExtension(char *ext, const char *path, int size);

struct sync_pass1 {
    void *ctx;
    int op;
    uint64_t fid;
    uint64_t msid;
    uint64_t folderid;
    uint64_t f32;
    uint64_t f40;
    uint64_t ino;
    uint64_t f56;
    uint64_t f64;
    char *f72;
    char *filename;
    int type;
    int pad54;
};

int sync_addFirstPassFile(struct sync_pass1 *f);
int sync_suspend_on_ms(uint64_t msid, char wait);
int sync_resume_on_ms(uint64_t msid);
int sync_fid_immediately(void *db, uint64_t fid);
int mmpl_folderid_get_make(void *db, uint64_t msid, const char *path, const char *name, uint64_t *folderid);
char *qdb_geterrmsg(void *hdl);

int sync_fid_get_metadata(void *db, uint64_t fid, struct md *md, uint64_t *msid);
int sync_addSecondPassFile(struct sync_file *f);
int sync_merge(char wait);
uint64_t mmpl_get_time_now(void);

int qdb_rows(void *res);
void *qdb_cell(void *res, int row, int col);
int qdb_freeresult(void *res);

struct sync_context_data {
    pthread_mutex_t mutex;
    pthread_cond_t cond;
    unsigned count;
    unsigned active;
    struct sync_thread *threads;
    struct sync_thread *pending;
};

extern struct sync_context_data sync_context_data __asm__("d_08233c50");

struct sync_thread *sync_active_add(uint64_t msid, const char *mountpath, const char *folder, int status, unsigned flags, const char *file, uint64_t id) __asm__("FUN_081a0900");
int sync_cancel_by_status(int status) __asm__("FUN_081a09c0");
int ntfy_add_event(uint64_t ctrlid, int type, int event, void *data, int len);

#endif
