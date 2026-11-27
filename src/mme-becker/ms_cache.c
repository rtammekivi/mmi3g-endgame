#include "mmeint.h"
#include <pthread.h>

struct ms_cache {
    struct ms_cache *next;
    int pad4;
    uint64_t msid;
    char *id;
    char *name;
    char *path;
    char *str28;
    int state;
    int pad36;
    void *plugin;
    char *drvid;
    char *str48;
    char *str52;
};

int qdb_rows(void *res);
int qdb_freeresult(void *res);

extern pthread_mutex_t ms_cache_mux __asm__("d_0822bc20");
extern struct ms_cache *ms_cache_head __asm__("d_0822bc1c");

int ms_cache_find(uint64_t msid, struct ms_cache **out) __asm__("FUN_08193d00");
int ms_cache_find_by_id(const char *id, struct ms_cache **out) __asm__("FUN_08193d60");
int ms_cache_find_by_drvid(const char *id, struct ms_cache **out) __asm__("FUN_08193dc0");
int ms_cache_add(struct ms_cache *e) __asm__("FUN_08193e20");
int ms_cache_remove(struct ms_cache *e) __asm__("FUN_08193e80");
void ms_cache_free(struct ms_cache *e) __asm__("FUN_08193ec0");

const char *mme_ms_state_str(int state)
{
    const char *s;

    s = "<invalid>";
    switch (state) {
    case 0:
        s = "non-existent";
        break;
    case 1:
        s = "unavailable";
        break;
    case 2:
        s = "available";
        break;
    case 3:
        s = "active";
        break;
    }
    return s;
}

int ms_cache_find(uint64_t msid, struct ms_cache **out)
{
    struct ms_cache *e;

    for (e = ms_cache_head; e != NULL; e = e->next) {
        if (e->msid == msid) {
            *out = e;
            break;
        }
    }
    return e != NULL ? 0 : -1;
}

int ms_cache_find_by_id(const char *id, struct ms_cache **out)
{
    struct ms_cache *e;

    for (e = ms_cache_head; e != NULL; e = e->next) {
        if (e->id != NULL && strcmp(e->id, id) == 0) {
            *out = e;
            break;
        }
    }
    return e != NULL ? 0 : -1;
}

int ms_cache_find_by_drvid(const char *id, struct ms_cache **out)
{
    struct ms_cache *e;

    for (e = ms_cache_head; e != NULL; e = e->next) {
        if (e->drvid != NULL && strcmp(e->drvid, id) == 0) {
            *out = e;
            break;
        }
    }
    return e != NULL ? 0 : -1;
}

int ms_cache_add(struct ms_cache *e)
{
    struct ms_cache *p;

    p = ms_cache_head;
    if (p != NULL) {
        while (p->next != NULL)
            p = p->next;
        p->next = e;
    } else
        ms_cache_head = e;
    e->next = NULL;
    return 0;
}

int ms_cache_remove(struct ms_cache *e)
{
    struct ms_cache *p;
    int rc;

    rc = -1;
    p = ms_cache_head;
    if (p == e) {
        ms_cache_head = p->next;
        rc = 0;
    } else {
        for (; p != NULL; p = p->next) {
            if (p->next == e) {
                p->next = e->next;
                rc = 0;
                break;
            }
        }
    }
    return rc;
}

void ms_cache_free(struct ms_cache *e)
{
    free(e->str48);
    free(e->id);
    free(e->str52);
    free(e->drvid);
    free(e->name);
    free(e->path);
    free(e->str28);
    free(e);
}

int ms_state_get(void *db, uint64_t msid)
{
    struct sql_arg args[1];
    struct ms_cache *e;
    void *res;
    int state;

    state = 0;
    if (pthread_mutex_lock(&ms_cache_mux) != 0) {
        MME_LOG(1, "ms_state_get", 301, 0, "Could not lock ms cache mutex");
        return -1;
    }
    if (ms_cache_find(msid, &e) == -1) {
        pthread_mutex_unlock(&ms_cache_mux);
        args[0].idx = 1;
        args[0].type = 1;
        args[0].len = 8;
        args[0].data = &msid;
        if (sql_exec(db, 0xe4, "SELECT 1  FROM mediastores WHERE msid=?1 LIMIT 1;", args, 1, &res) == -1)
            MME_LOG(2, "ms_state_get", 319, 0, "Error looking for media store with ID %llu.", msid);
        else {
            state = qdb_rows(res) == 1;
            qdb_freeresult(res);
        }
    } else {
        state = e->state;
        pthread_mutex_unlock(&ms_cache_mux);
    }
    return state;
}

__asm__(".global s_0820def0\n\t.set s_0820def0, .LC6");
