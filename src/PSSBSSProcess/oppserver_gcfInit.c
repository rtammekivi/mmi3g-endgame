/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppserver_gcf.h"

struct oppgcf_listener {
    int msg;
    int a;
    int b;
    int c;
};

extern struct oppgcf_listener oppgcf_listeners[] __asm__("d_083b615c");

extern const char msg_instanceNull[] __asm__("s_0837b3a8");
extern const char msg_instanceSet[] __asm__("s_0837b3f0");
extern const char msg_cdispatcher[] __asm__("s_0837a998");
extern const char msg_config[] __asm__("s_0837b460");
extern const char msg_dispatcher[] __asm__("s_0837b4a4");
extern const char msg_addFailed[] __asm__("s_0837b4e8");

int StarRec_DynArray_Init(void **array, int n) __asm__("FUN_08046a90");

static inline int oppserver_gcfRegister(struct oppgcf_server *instance)
{
    int ok = 1;
    int i;

    do {
        OPPGCF_CHECK_SELF(instance, 1069, oppgcf_msgInstNull, oppgcf_msgInstFreed, oppgcf_msgInstBad, return 0)
    } while (oppgcf_busy);
    for (i = 0; ok && oppgcf_listeners[i].msg != 0; i++) {
        if (CDispatcher_AddCallMsgListener(instance->cdispatcher, *instance->dispatcher, oppgcf_listeners[i].msg,
                oppgcf_listeners[i].a, oppgcf_listeners[i].b, oppgcf_listeners[i].c, instance) != 0) {
            ok = 0;
            CDispatcher_SendError2Router(instance->cdispatcher, msg_addFailed);
        }
    }
    return ok;
}

int oppserver_gcfInit(struct oppgcf_server **pInstance, void *cdispatcher, void *config, void **dispatcher) __asm__("FUN_081c82cc");

int oppserver_gcfInit(struct oppgcf_server **pInstance, void *cdispatcher, void *config, void **dispatcher)
{
    int ret = 1;
    struct oppgcf_server *instance;

    do {
        if (pInstance == 0) {
            internStarRec_PAL_assert(0, oppgcf_file, 240, msg_instanceNull);
            return 1;
        } else if (*pInstance != 0) {
            internStarRec_PAL_assert(0, oppgcf_file, 240, msg_instanceSet);
            return 1;
        }
    } while (oppgcf_busy);
    do {
        OPPGCF_CHECK_PTR(cdispatcher, 241, msg_cdispatcher, return 1)
    } while (oppgcf_busy);
    do {
        OPPGCF_CHECK_PTR(config, 242, msg_config, return 1)
    } while (oppgcf_busy);
    do {
        OPPGCF_CHECK_PTR(dispatcher, 243, msg_dispatcher, return 1)
    } while (oppgcf_busy);
    instance = internStarRec_PAL_calloc(1, 20);
    if (instance != 0) {
        *pInstance = instance;
        instance->pSelf = instance;
        instance->cdispatcher = cdispatcher;
        instance->config = config;
        instance->dispatcher = dispatcher;
        instance->instances = 0;
        if (StarRec_DynArray_Init(&instance->instances, 1) == 0) {
            if (oppserver_gcfRegister(instance))
                ret = 0;
        }
    }
    if (ret != 0)
        oppserver_gcfDeInit(pInstance);
    return ret;
}
