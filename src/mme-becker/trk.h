#ifndef TRK_H
#define TRK_H

#include <pthread.h>
#include <sys/queue.h>
#include "mmeint.h"

struct trk_entry {
    uint64_t fid;
    int rpos;
    int ridx;
};

struct trk_session {
    LIST_ENTRY(trk_session) link;
    char pad8[8];
    uint64_t sid;
    uint64_t ccid;
    struct trk_entry *table;
    int pad24;
    uint64_t done;
    uint8_t pad30;
    uint8_t flush;
    char pad32[6];
    uint64_t total;
    uint64_t offset;
    uint64_t saved_fid;
    void *save_data;
    int save_size;
    char pad58[8];
    int mode;
    int random;
    int repeat;
    int tvcomplete;
    char *statement;
    void *res;
};

struct trk_req {
    TAILQ_ENTRY(trk_req) link;
    int type;
    int pad0c;
    uint64_t sid;
    uint64_t arg;
    char pad20[8];
};

TAILQ_HEAD(trk_queue, trk_req);
LIST_HEAD(trk_list, trk_session);

extern pthread_rwlock_t trk_rwlock __asm__("d_0822bd08");
extern pthread_mutex_t trk_mutex __asm__("d_0822bd38");
extern pthread_cond_t trk_cond __asm__("d_0822bd40");
extern struct trk_list trk_sessions __asm__("d_0822bd48");
extern struct trk_queue trk_reqs __asm__("d_0822bd4c");
extern char trksessionview_autowrite;

int trk_findoffset(void *db, uint64_t sid, uint64_t fid, uint64_t *offset);
int trk_saveoffset(uint64_t sid, uint64_t offset);
int trk_getfid(void *db, uint64_t sid, uint64_t *buf, int64_t start, int *count, int size);
struct trk_session *trk_find(uint64_t sid) __asm__("FUN_081a6c40");
int trk_step(uint64_t total, int64_t delta, int repeat, uint64_t *pos) __asm__("FUN_081a7720");
struct trk_session *trk_findcc(uint64_t ccid) __asm__("FUN_081a6c80");
struct trk_session *trk_load(void **db, uint64_t ccid, uint64_t sid, char reload) __asm__("FUN_081a6e20");
void trk_free(struct trk_session *t) __asm__("FUN_081a6da0");
int trk_unload(void *db, uint64_t sid) __asm__("FUN_081a75a0");
int sql_lock(void *db, int mode);
int sql_commit(void *db);
int sql_rollback(void *db);
int ntfy_add_event(uint64_t ntfy, int c, int type, void *data, int size);
int qdb_rows(void *res);
void *qdb_cell(void *res, int row, int col);
int qdb_freeresult(void *res);
int qdb_statement(void *hdl, const char *fmt, ...);
void *qdb_getresult(void *hdl);
char *qdb_geterrmsg(void *hdl);
uint64_t qdb_rowchanges(void *hdl, void *res);

#endif
