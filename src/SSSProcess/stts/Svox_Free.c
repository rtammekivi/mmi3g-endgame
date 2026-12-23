/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

struct SvoxEngine {
    void *system;
    int f4;
    void *bufferMutex;
    void *buffers;
    void *mutex;
    void *list;
    int count;
    void *lingwareMutex;
};

int StarRec_LL_isEmpty(void *list, int *empty);
int StarRec_LL_deInit(void **list);
int SVOX_Terminate(void **system);

static __inline__ int Svox_FreeBuffers(void **list)
{
    int err = 0;
    void *buffer = 0;
    int empty = 0;
    int next;

    if (StarRec_LL_isEmpty(*list, &empty) != 0) {
        err = 1;
    } else if (empty == 0) {
        if (StarRec_LL_getFirst(*list, (struct PlayItem **)&buffer) != 0) {
            err = 1;
        } else {
            while (buffer != 0) {
                internStarRec_PAL_free(buffer);
                buffer = 0;
                next = StarRec_LL_getNext(*list, (struct PlayItem **)&buffer);
                if (next != 0 && next != 3) {
                    err = 1;
                    buffer = 0;
                }
            }
        }
    }
    if (StarRec_LL_deInit(list) != 0)
        err = 1;
    return err;
}

static __inline__ int Svox_CloseAll(struct SvoxEngine *engine)
{
    int err = 0;
    struct Svox *svox = 0;
    int empty = 0;
    void *list;
    int next;

    if (engine == 0) {
        err = 1;
    } else {
        list = engine->list;
        if (StarRec_LL_isEmpty(list, &empty) != 0) {
            err = 1;
        } else if (empty == 0) {
            if (StarRec_LL_getFirst(list, (struct PlayItem **)&svox) != 0) {
                err = 1;
            } else {
                while (svox != 0) {
                    if (Svox_Close(engine, &svox) != 0)
                        err = 1;
                    next = StarRec_LL_getNext(list, (struct PlayItem **)&svox);
                    if (next != 0 && next != 3) {
                        svox = 0;
                        err = 1;
                    }
                }
            }
        }
        if (StarRec_LL_deInit(&engine->list) != 0)
            err = 1;
    }
    return err;
}

int Svox_Free(struct SttsItem *item, void **svox)
{
    struct SvoxEngine **engine = (struct SvoxEngine **)svox;
    int ret = 0;
    void *buffers = 0;
    struct DynString *name = 0;

    if (engine == 0 || item == 0) {
        ret = 1;
    } else {
        if (*engine != 0) {
            if ((*engine)->bufferMutex != 0) {
                if (StarRec_PAL_MutexWait((*engine)->bufferMutex) != 0) {
                    ret = 1;
                } else {
                    if ((*engine)->buffers != 0) {
                        buffers = (*engine)->buffers;
                        if (Svox_FreeBuffers(&buffers) != 0)
                            ret = 1;
                    }
                    if (StarRec_PAL_MutexSignal((*engine)->bufferMutex) != 0)
                        ret = 1;
                }
            }
            if ((*engine)->mutex != 0) {
                if (StarRec_PAL_MutexWait((*engine)->mutex) != 0) {
                    ret = 1;
                } else {
                    if ((*engine)->list != 0) {
                        if (Svox_CloseAll(*engine) != 0)
                            ret = 1;
                    }
                    if (StarRec_PAL_MutexSignal((*engine)->mutex) != 0)
                        ret = 1;
                }
            }
            if ((*engine)->system != 0 && SVOX_Terminate(&(*engine)->system) != 0)
                ret = 1;
            if ((*engine)->lingwareMutex != 0 && StarRec_PAL_MutexDeInit(&(*engine)->lingwareMutex) != 0)
                ret = 1;
            if ((*engine)->mutex != 0 && StarRec_PAL_MutexDeInit(&(*engine)->mutex) != 0)
                ret = 1;
            if ((*engine)->bufferMutex != 0 && StarRec_PAL_MutexDeInit(&(*engine)->bufferMutex) != 0)
                ret = 1;
            internStarRec_PAL_free(*engine);
            *engine = 0;
        }
        if (dynstring_init(&name) != 0 || SttsConfig_GetDll((struct SttsConfig *)item, name) != 0)
            ret = 1;
        if (name != 0)
            dynstring_deInit(&name);
    }
    return ret;
}
