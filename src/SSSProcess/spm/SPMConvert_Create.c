/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "callback.h"

struct Tracer;

struct SPMConvert {
    void *cdispatcher;
    void *spellm;
    int state;
    int error;
    void *doneSema;
    void *abortSema;
    void *abortMutex;
    int abortFlag;
    void *thread;
    void *queue;
    void *lists;
    int tracing;
    void *traceMutex;
    struct Tracer *tracer;
    void *confMatrix;
    int f60;
    void *f64;
    void *f68;
    void *f72;
    void *f76;
    void *f80;
    void *f84;
    void *f88;
    void *f92;
    int f96;
    int f100;
    int f104;
    int f108;
    char **text;
};

extern char s_0814888c[];

int StarRec_PAL_MutexInit(void **mutex);
int StarRec_PAL_SemaInit(void **sema, int count);
int StarRec_PAL_ThreadInit(void **thread, const char *name, int priority);
int StarRec_PAL_ThreadCreate(void *thread, int (*run)(struct SPMConvert *conv), struct SPMConvert *conv);
int MsgQueue_Init(void **queue, int size);
int dynstring_init(char ***str);
int Spellm_Init(void **spellm) __asm__("FUN_080d4994");
int Spellm_SetParam(void *spellm, int param, int index, int value) __asm__("FUN_080d45d0");
int SPMConvertThread(struct SPMConvert *conv) __asm__("FUN_08078398");
int SPMConvert_Destroy(struct SPMConvert **conv) __asm__("FUN_08077c28");
struct SPMConvert *SPMConvert_Create(int queueSize, void *lists, void *cdispatcher, void *traceMutex,
                                     struct Tracer *tracer, int f96, int f100, int f104,
                                     int f108) __asm__("FUN_08077d68");

struct SPMConvert *SPMConvert_Create(int queueSize, void *lists, void *cdispatcher, void *traceMutex,
                                     struct Tracer *tracer, int f96, int f100, int f104, int f108)
{
    struct SPMConvert *conv = 0;

    if (queueSize <= 0)
        return 0;
    else if (lists == 0)
        return 0;
    if ((conv = internStarRec_PAL_calloc(1, sizeof(struct SPMConvert))) == 0)
        return 0;
    if (cdispatcher == 0) {
        internStarRec_PAL_free(conv);
        conv = 0;
        return 0;
    }
    if (traceMutex == 0 && tracer == 0) {
        conv->tracing = 0;
    } else if (traceMutex != 0 && tracer != 0) {
        conv->tracing = 1;
    } else {
        internStarRec_PAL_free(conv);
        conv = 0;
        return conv;
    }
    conv->f96 = f96;
    conv->lists = lists;
    conv->abortFlag = 0;
    conv->queue = 0;
    conv->spellm = 0;
    conv->thread = 0;
    conv->state = 0;
    conv->doneSema = 0;
    conv->abortSema = 0;
    conv->abortMutex = 0;
    conv->cdispatcher = cdispatcher;
    conv->traceMutex = traceMutex;
    conv->tracer = tracer;
    conv->confMatrix = 0;
    conv->f60 = 0;
    conv->f88 = 0;
    conv->f92 = 0;
    conv->f68 = 0;
    conv->f64 = 0;
    conv->f80 = 0;
    conv->f72 = 0;
    conv->f76 = 0;
    conv->f84 = 0;
    conv->error = 1;
    conv->f100 = f100;
    conv->f104 = f104;
    conv->f108 = f108;
    conv->text = 0;
    if (MsgQueue_Init(&conv->queue, queueSize) != 0) {
        SPMConvert_Destroy(&conv);
        return 0;
    } else if (Spellm_Init(&conv->spellm) != 0) {
        SPMConvert_Destroy(&conv);
        return 0;
    } else if (Spellm_SetParam(conv->spellm, 5, 0, 106) != 0) {
        SPMConvert_Destroy(&conv);
        return 0;
    } else if (StarRec_PAL_SemaInit(&conv->doneSema, 0) != 0) {
        SPMConvert_Destroy(&conv);
        return 0;
    } else if (StarRec_PAL_SemaInit(&conv->abortSema, 0) != 0) {
        SPMConvert_Destroy(&conv);
        return 0;
    } else if (dynstring_init(&conv->text) != 0) {
        SPMConvert_Destroy(&conv);
        return 0;
    } else if (StarRec_PAL_MutexInit(&conv->abortMutex) != 0) {
        SPMConvert_Destroy(&conv);
        return 0;
    } else if (StarRec_PAL_ThreadInit(&conv->thread, s_0814888c, 3) != 0) {
        SPMConvert_Destroy(&conv);
        return 0;
    } else if (StarRec_PAL_ThreadCreate(conv->thread, SPMConvertThread, conv) != 0) {
        SPMConvert_Destroy(&conv);
        return 0;
    }
    return conv;
}
