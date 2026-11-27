#include "mmeint.h"
#include <pthread.h>
#include <sys/neutrino.h>

struct ntfy_reg {
    int rcvid;
    struct sigevent ev;
};

typedef struct {
    int type;
    union {
        char data[88];
        uint64_t align;
    } u;
} ntfy_ev_t;

struct ntfy_event {
    ntfy_ev_t ev;
    struct ntfy_event *next;
};

struct ntfy_client {
    pthread_mutex_t mux;
    uint64_t id;
    int coid;
    struct ntfy_event *events;
    struct ntfy_reg reg1;
    struct ntfy_reg reg2;
    struct ntfy_reg reg4;
    struct ntfy_reg reg8;
    struct ntfy_reg reg16;
    struct ntfy_client *next;
};

struct ntfy_play_error {
    int err;
    uint64_t fid;
    uint64_t rsvd;
};

struct ntfy_copy_error {
    int code;
    uint64_t msid;
    uint64_t fid;
};

struct ntfy_copy_info {
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

extern pthread_mutex_t ntfy_global_mutex __asm__("d_0822bc30");
extern struct ntfy_client *ntfy_clients __asm__("d_0822bc38");

void ntfy_event_dump(int type, void *data) __asm__("FUN_0819a8e0");
int ntfy_add_event(uint64_t id, int cls, int type, void *data, int len);

struct ntfy_client *ntfy_allocateClient(uint64_t id, int coid)
{
    struct ntfy_client *c;

    c = calloc(1, sizeof *c);
    if (c == NULL) {
        MME_LOG(2, "ntfy_allocateClient", 45, 0, "Not enough memory to allocate a client");
        return NULL;
    }
    if (pthread_mutex_init(&c->mux, NULL) != 0) {
        MME_LOG(2, "ntfy_allocateClient", 51, 0, "Could not initialize client mutex");
        free(c);
        return NULL;
    }
    pthread_mutex_lock(&ntfy_global_mutex);
    c->next = ntfy_clients;
    ntfy_clients = c;
    pthread_mutex_unlock(&ntfy_global_mutex);
    c->id = id;
    c->coid = coid;
    c->reg1.rcvid = 0;
    c->reg2.rcvid = 0;
    c->reg4.rcvid = 0;
    c->reg8.rcvid = 0;
    c->reg16.rcvid = 0;
    return c;
}

void ntfy_freeClient(struct ntfy_client *client)
{
    struct ntfy_client *c;
    struct ntfy_client *prev;
    struct ntfy_event *e;

    if (pthread_mutex_lock(&ntfy_global_mutex) != 0) {
        MME_LOG(2, "ntfy_freeClient", 85, 0, "Failed to lock ntfy_global_mutex");
        return;
    }
    for (c = ntfy_clients, prev = NULL; c != NULL; prev = c, c = c->next) {
        if (c == client) {
            if (client == ntfy_clients)
                ntfy_clients = client->next;
            else
                prev->next = c->next;
            break;
        }
    }
    pthread_mutex_unlock(&ntfy_global_mutex);
    if (c != NULL) {
        pthread_mutex_lock(&client->mux);
        while ((e = client->events) != NULL) {
            client->events = e->next;
            free(e);
        }
        pthread_mutex_destroy(&client->mux);
        free(client);
    } else
        MME_LOG(2, "ntfy_freeClient", 113, 0, "Freeing a non registered client");
}

void ntfy_add_event_play_error(uint64_t id, int err, uint64_t fid)
{
    struct ntfy_play_error ev;

    ev.err = err;
    ev.fid = fid;
    ntfy_add_event(id, 1, 22, &ev, sizeof ev);
}

void ntfy_add_event_copy_error(uint64_t id, int code, uint64_t msid, uint64_t fid)
{
    struct ntfy_copy_error ev;

    ev.code = code;
    ev.msid = msid;
    ev.fid = fid;
    ntfy_add_event(id, 4, 24, &ev, sizeof ev);
}

void ntfy_add_event_copy_info(uint64_t id, int type, uint64_t c, uint64_t a, uint64_t b)
{
    struct ntfy_copy_info ev;

    ev.a = a;
    ev.b = b;
    ev.c = c;
    ntfy_add_event(id, 4, type, &ev, sizeof ev);
}

int ntfy_add_event(uint64_t id, int cls, int type, void *data, int len)
{
    struct ntfy_client *c;
    struct ntfy_event *n;
    struct ntfy_event *prev;
    struct ntfy_event *e;
    struct ntfy_reg *reg;
    int found;
    int i;

    reg = NULL;
    if (verbose > 2)
        ntfy_event_dump(type, data);
    if (pthread_mutex_lock(&ntfy_global_mutex) != 0) {
        MME_LOG(2, "ntfy_add_event", 200, 0, "Failed to lock ntfy_global_mutex");
        return -1;
    }
    for (c = ntfy_clients; c != NULL; c = c->next) {
        if (id != 0 && id != c->id)
            continue;
        if (pthread_mutex_lock(&c->mux) != 0) {
            if (verbose > 0)
                MME_LOG(3, "ntfy_add_event", 212, 1, "Mutex lock failed underfoot, skipping client");
            continue;
        }
        found = 0;
        switch (cls) {
        case 1:
            if (c->reg1.rcvid != 0) {
                found = 1;
                reg = &c->reg1;
            }
            break;
        case 4:
            if (c->reg4.rcvid != 0) {
                found = 1;
                reg = &c->reg4;
            }
            break;
        case 2:
            if (c->reg2.rcvid != 0) {
                found = 1;
                reg = &c->reg2;
            }
            break;
        case 8:
            if (c->reg8.rcvid != 0) {
                found = 1;
                reg = &c->reg8;
            }
            break;
        case 16:
            if (c->reg16.rcvid != 0) {
                found = 1;
                reg = &c->reg16;
            }
            break;
        }
        if (found) {
            prev = NULL;
            n = c->events;
            e = NULL;
            for (i = 0; i < 80; i++) {
                if (n == NULL) {
                    e = calloc(1, sizeof *e);
                    if (prev == NULL)
                        c->events = e;
                    else
                        prev->next = e;
                    break;
                }
                if (type == 1 && n->ev.type == 1) {
                    e = n;
                    break;
                }
                prev = n;
                n = n->next;
            }
            if (e == NULL) {
                if (verbose > 0)
                    MME_LOG(3, "ntfy_add_event", 298, 1, "Notification message dropped (%d).  Count=%d, Max=%d", type, i, 80);
            } else {
                e->ev.type = type;
                if (data != NULL)
                    memcpy(e->ev.u.data, data, len);
                if (MsgDeliverEvent(reg->rcvid, &reg->ev) == -1 && verbose >= 0)
                    MME_LOG(3, "ntfy_add_event", 310, 0, "Could not deliver event to ccid %lld, class %d, type %d", c->id, cls, type);
            }
        }
        pthread_mutex_unlock(&c->mux);
    }
    pthread_mutex_unlock(&ntfy_global_mutex);
    return 1;
}

int ntfy_get_event(struct ntfy_client *client, ntfy_ev_t *ev)
{
    struct ntfy_event *e;

    if (client == NULL || ev == NULL) {
        MME_LOG(1, "ntfy_get_event", 333, 0, "Getting event for client %p and mme_event %p is invalid", client, ev);
        return -1;
    }
    if (pthread_mutex_lock(&client->mux) != 0) {
        MME_LOG(2, "ntfy_get_event", 338, 0, "Failed to lock ntfy_global_mutex");
        return -1;
    }
    if (client->events == NULL) {
        ev->type = 0;
    } else {
        *ev = client->events->ev;
        e = client->events;
        client->events = e->next;
        free(e);
    }
    pthread_mutex_unlock(&client->mux);
    return 1;
}

int ntfy_register(struct ntfy_client *c, int classes, int rcvid, struct sigevent *ev)
{
    if (c == NULL)
        return -1;
    if (pthread_mutex_lock(&c->mux) != 0) {
        MME_LOG(2, "ntfy_register", 366, 0, "Failed to lock ntfy_global_mutex");
        return -1;
    }
    if (classes & 1) {
        if (ev == NULL)
            c->reg1.rcvid = 0;
        else {
            c->reg1.rcvid = rcvid;
            c->reg1.ev = *ev;
        }
    }
    if (classes & 4) {
        if (ev == NULL)
            c->reg4.rcvid = 0;
        else {
            c->reg4.rcvid = rcvid;
            c->reg4.ev = *ev;
        }
    }
    if (classes & 2) {
        if (ev == NULL)
            c->reg2.rcvid = 0;
        else {
            c->reg2.rcvid = rcvid;
            c->reg2.ev = *ev;
        }
    }
    if (classes & 8) {
        if (ev == NULL)
            c->reg8.rcvid = 0;
        else {
            c->reg8.rcvid = rcvid;
            c->reg8.ev = *ev;
        }
    }
    if (classes & 16) {
        if (ev == NULL)
            c->reg16.rcvid = 0;
        else {
            c->reg16.rcvid = rcvid;
            c->reg16.ev = *ev;
        }
    }
    pthread_mutex_unlock(&c->mux);
    return 0;
}
