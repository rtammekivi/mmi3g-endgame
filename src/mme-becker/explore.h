#ifndef EXPLORE_H
#define EXPLORE_H

#include <pthread.h>
#include "mmeint.h"

struct msx {
    const char *name;
    void *pad4;
    int (*init)(void);
    void *pad12;
    int (*probe)(const char *path, unsigned *rate);
    int (*start)(void *db, const char *path, uint64_t msid);
    int (*end)(void *db, int hdl);
    int (*get_items)(void *db, int hdl);
    int (*set_pos)(void *db, int hdl, unsigned offset, unsigned count);
    int (*get)(void *db, int hdl, void *buf, void *data, unsigned size);
};

struct md_buf {
    void *data;
    unsigned size;
    unsigned len;
};

struct explore_session {
    uint64_t msid;
    char *path;
    unsigned pathsize;
    struct msx *msx;
    int hdl;
    char *reply;
    unsigned replysize;
    char *metadata;
    unsigned mdsize;
    struct md_buf md;
    int client;
};

struct explore_msg {
    int f0;
    int f4;
    int type;
    struct explore_session *session;
    int f16;
    union {
        uint64_t msid;
        struct {
            unsigned offset;
            unsigned count;
        } pos;
    } u;
    char path[4];
};

struct md_hdr {
    void *data;
    unsigned len;
    unsigned size;
};

extern struct msx *msx_table[];
extern int max_sync_threads;

int mme_ms_mountpath_get(uint64_t msid, char *buf, int size);
int ms_state_get(void *db, uint64_t msid);
int ms_is_capability_supported(void *db, uint64_t msid, unsigned cap);
int metadata_parse(struct md_buf *md, int *fd, const char *types);

extern struct explore_session *sessions;
extern unsigned nsessions;
extern pthread_mutex_t sessions_mutex;
extern const char explore_str_mutex[];
extern const char explore_str_end_error[];

struct msx *msx_find(const char *path) __asm__("FUN_08184960");
struct explore_session *explore_session_add(int client, uint64_t msid, const char *path, int hdl, struct msx *msx) __asm__("FUN_08184aa0");
struct explore_session *explore_session_find(struct explore_session *s) __asm__("FUN_08184ce0");
int explore_start(int client, void *db, void *ctp, struct explore_msg *msg, int msglen, void *reply) __asm__("FUN_08184e80");
int explore_end(void *db, void *ctp, struct explore_session *session) __asm__("FUN_08185220");
int explore_get_items(void *db, void *ctp, struct explore_msg *msg, void *reply);
int explore_set_pos(void *db, void *ctp, struct explore_msg *msg);
int explore_get(void *db, void *ctp, struct explore_msg *msg, void **reply, unsigned replysize);

#endif
