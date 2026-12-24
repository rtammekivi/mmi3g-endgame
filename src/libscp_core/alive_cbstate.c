#include "scp.h"

typedef struct AliveCall {
    int messageType;
} AliveCall;

typedef struct AliveSvc AliveSvc;

typedef struct AliveEvent {
    AliveSvc *svc;
    int timer;
    char *addr;
    struct AliveEvent *next;
} AliveEvent;

struct AliveSvc {
    void *disp;
    int a4[2];
    AliveEvent *events;
    void *timer;
};

extern const char kErrorCallList[] __attribute__((visibility("hidden")));

int CDispatcher_SendError2Router(void *d, const char *text);
int CDispatcher_SendGCFStruct2Router(void *d, void *gcf);
int GCFStruct_CreateRespHeader(void *call, void **out);
int GCFStruct_AppendIdentFV(void *list, const char *a, const char *b);
int GCFStruct_FreeGCFStruct(void *gcf);
int GCFStruct_GetIdentifier(void *call, const char *name, const char **out);
int GCFStruct_GetString(void *call, const char *name, const char **out);
int GCFStruct_GetInteger(void *call, const char *name, int **out);
int StarRec_PAL_TimerStart(void *timer, int ms, int (*cb)(void *, AliveEvent *), void *arg, int *id);
int StarRec_PAL_TimerStop(void *timer, int id);
int sAlive_CBSendEvent(void *timer, AliveEvent *ev) __asm__("FUN_0002bda0") __attribute__((visibility("hidden")));
int sAlive_CBGetState(AliveSvc *s, AliveCall *call) __asm__("FUN_0002bf74");
int sAlive_CBSetEvent(void *p, AliveCall *call) __asm__("FUN_0002c0b4");

int sAlive_CBGetState(AliveSvc *s, AliveCall *call)
{
    int ret = 0;
    void *list = NULL;

    if (s == NULL) {
        ret = 1;
    } else if (call == NULL) {
        CDispatcher_SendError2Router(s->disp, "sAlive_CBGetState(): invalid parameter 'pCallGCFStruct'.");
        ret = 1;
    } else if (call->messageType != 1) {
        CDispatcher_SendError2Router(
            s->disp, "sAlive_CBGetState(): invalid parameter 'pCallGCFStruct->gcfheader.messageType'.");
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(call, &list) != 0) {
        CDispatcher_SendError2Router(s->disp, "sAlive_CBGetState(): GCFStruct_CreateRespHeader() failed.");
        ret = 1;
    } else if (GCFStruct_AppendIdentFV(list, kErrorCallList, "{}") != 0) {
        CDispatcher_SendError2Router(s->disp, "sAlive_CBGetState(): GCFStruct_AppendIdentFV() failed.");
        ret = 1;
    } else if (GCFStruct_AppendIdentFV(list, "alive_error", "ALIVE_OK") != 0) {
        CDispatcher_SendError2Router(s->disp, "sAlive_CBGetState(): GCFStruct_AppendIdentFV() failed.");
        ret = 1;
    } else if (CDispatcher_SendGCFStruct2Router(s->disp, list) != 0) {
        CDispatcher_SendError2Router(s->disp, "sAlive_CBGetState(): CDispatcher_SendGCFStruct2Router() failed.");
        ret = 1;
    }
    if (ret != 0 && list != NULL) {
        GCFStruct_FreeGCFStruct(list);
    }
    return ret;
}

static __inline__ int sAlive_SetEvent(AliveSvc *s, const char *addr, int cycle)
{
    int ret = 0;
    AliveEvent *ev = NULL;
    AliveEvent *it;

    if (addr == NULL) {
        ret = 1;
    } else if (*addr == '\0') {
        ret = 1;
    } else if (cycle == 0) {
        ret = 1;
    } else {
        it = s->events;
        while (it != NULL && ret == 0) {
            if (StarRec_PAL_strcmp(it->addr, addr) == 0) {
                ret = 4;
            } else {
                it = it->next;
            }
        }
        if (ret == 0) {
            ev = internStarRec_PAL_calloc(1, sizeof(AliveEvent));
            if (ev == NULL) {
                ret = 2;
            } else {
                ev->addr = internStarRec_PAL_calloc(StarRec_PAL_strlen(addr) + 1, 1);
                if (ev->addr == NULL) {
                    ret = 2;
                } else {
                    StarRec_PAL_strcpy(ev->addr, addr);
                    ev->svc = s;
                    if (StarRec_PAL_TimerStart(s->timer, cycle, sAlive_CBSendEvent, ev, &ev->timer) != 0) {
                        ret = 4;
                    } else {
                        ev->next = s->events;
                        s->events = ev;
                    }
                }
            }
        }
    }
    if (ret != 0) {
        if (ev != NULL) {
        if (ev->addr != NULL) {
            internStarRec_PAL_free(ev->addr);
            ev->addr = NULL;
        }
        internStarRec_PAL_free(ev);
        }
    }
    return ret;
}

static __inline__ int sAlive_ResetEvent(const char *addr, AliveSvc *s)
{
    int ret = 3;
    AliveEvent *it;
    AliveEvent *prev;

    if (addr == NULL || *addr == '\0') {
        ret = 1;
    } else {
        it = s->events;
        prev = it;
        while (it != NULL && ret != 0) {
            if (StarRec_PAL_strcmp(it->addr, addr) == 0) {
                ret = 0;
            } else {
                prev = it;
                it = it->next;
            }
        }
        if (ret == 0 && it != NULL) {
            if (StarRec_PAL_TimerStop(s->timer, it->timer) != 0) {
                ret = 4;
            } else {
                if (it == prev) {
                    s->events = it->next;
                } else {
                    prev->next = it->next;
                }
                internStarRec_PAL_free(it->addr);
                it->addr = NULL;
                internStarRec_PAL_free(it);
            }
        }
    }
    return ret;
}

int sAlive_CBSetEvent(void *p, AliveCall *call)
{
    int ret = 0;
    void *list = NULL;
    const char *error = "ALIVE_OK";
    const char *mode = NULL;
    const char *addr = NULL;
    int *cycle = NULL;
    AliveSvc *s = p;

    if (s == NULL) {
        ret = 1;
    } else if (call == NULL) {
        CDispatcher_SendError2Router(s->disp, "sAlive_CBSetEvent(): invalid parameter 'pCallGCFStruct'.");
        ret = 1;
    } else if (call->messageType != 1) {
        CDispatcher_SendError2Router(
            s->disp, "sAlive_CBSetEvent(): invalid parameter 'pCallGCFStruct->gcfheader.messageType'.");
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(call, &list) != 0) {
        CDispatcher_SendError2Router(s->disp, "sAlive_CBSetEvent(): GCFStruct_CreateRespHeader() failed.");
        ret = 1;
    } else {
        if (GCFStruct_GetIdentifier(call, "mode", &mode) != 0) {
            CDispatcher_SendError2Router(s->disp, "sAlive_CBSetEvent(): GCFStruct_GetIdentifier() failed.");
            ret = 1;
        } else if (GCFStruct_GetString(call, "evnt_dest_addr", &addr) != 0) {
            CDispatcher_SendError2Router(s->disp, "sAlive_CBSetEvent(): GCFStruct_GetString() failed.");
            ret = 1;
        } else if (StarRec_PAL_strcmp("ALIVE_MODE_SET", mode) == 0) {
            if (GCFStruct_GetInteger(call, "evnt_cycle_time", &cycle) != 0) {
                CDispatcher_SendError2Router(s->disp, "sAlive_CBSetEvent(): GCFStruct_GetInteger() failed.");
                ret = 1;
            } else if (sAlive_SetEvent(s, addr, *cycle) != 0) {
                CDispatcher_SendError2Router(s->disp, "sAlive_CBSetEvent(): sAlive_SetEvent() failed.");
                ret = 1;
            }
        } else if (StarRec_PAL_strcmp("ALIVE_MODE_RESET", mode) == 0) {
            if (sAlive_ResetEvent(addr, s) != 0) {
                CDispatcher_SendError2Router(s->disp, "sAlive_CBSetEvent(): sAlive_ResetEvent() failed.");
                ret = 1;
            }
        } else {
            CDispatcher_SendError2Router(s->disp, "sAlive_CBSetEvent(): invalid mode parameter.");
            ret = 1;
        }
        if (ret != 0) {
            error = "ALIVE_ERROR";
        }
        if (GCFStruct_AppendIdentFV(list, "alive_error", error) != 0) {
            CDispatcher_SendError2Router(s->disp, "sAlive_CBSetEvent(): GCFStruct_AppendIdentFV() failed.");
            ret = 1;
        } else if (CDispatcher_SendGCFStruct2Router(s->disp, list) != 0) {
            CDispatcher_SendError2Router(s->disp, "sAlive_CBSetEvent(): CDispatcher_SendGCFStruct2Router() failed.");
            ret = 1;
        } else {
            list = NULL;
        }
    }
    if (ret != 0 && list != NULL) {
        GCFStruct_FreeGCFStruct(list);
    }
    return ret;
}
