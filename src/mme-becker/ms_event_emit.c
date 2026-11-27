#include "mmeint.h"

struct ms_cache {
    char pad[56];
    short type;
    char pad58[6];
    short caps;
};

struct ms_event {
    uint64_t msid;
    int state;
    int prev;
    short caps;
    short type;
    char pad[68];
};

struct ms_ievent {
    int type;
    int pad;
    uint64_t msid;
    int state;
    int prev;
};

int ms_cache_find(uint64_t msid, struct ms_cache **out) __asm__("FUN_08193d00");
int ntfy_add_event(uint64_t ntfy, int type, int event, void *data, int len);
int ievent_raise(void *hdl, void *event, int *action);

int ms_type_caps_get(uint64_t msid, short *caps, short *type) __asm__("FUN_08194780");
int ms_event_emit(void *hdl, uint64_t msid, int state, int prev, int *action) __asm__("FUN_081947e0");

int ms_type_caps_get(uint64_t msid, short *caps, short *type)
{
    struct ms_cache *e;

    e = NULL;
    if (ms_cache_find(msid, &e) == -1) {
        *caps = 0;
        *type = 0;
        return -1;
    }
    *type = e->type;
    *caps = e->caps;
    return 0;
}

int ms_event_emit(void *hdl, uint64_t msid, int state, int prev, int *action)
{
    struct ms_event ev;
    struct ms_ievent iev;
    int act;

    ev.msid = msid;
    ev.state = state;
    ev.prev = prev;
    ms_type_caps_get(msid, &ev.caps, &ev.type);
    if (ntfy_add_event(0, 2, 40, &ev, sizeof ev) == -1) {
        if (verbose > 0)
            MME_LOG(3, "ms_event_emit", 667, 1, "Error emitting state change event for media store with ID %llu.", msid);
        return -1;
    }
    if (action == NULL)
        action = &act;
    iev.type = 3;
    iev.msid = ev.msid;
    iev.state = ev.state;
    iev.prev = ev.prev;
    if (ievent_raise(hdl, &iev, action) == -1) {
        if (verbose > 0)
            MME_LOG(3, "ms_event_emit", 685, 1, "Error emitting internal state change event for media store with ID %llu.", msid);
        return -1;
    }
    return 0;
}

__asm__(".global s_0820e574\n\t.set s_0820e574, .LC1");
