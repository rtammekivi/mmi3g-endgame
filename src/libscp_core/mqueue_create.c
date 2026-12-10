#include "scp.h"

typedef struct MqSub {
    int a0;
    const char *name;
    int f8;
    int f12;
    int f16;
    int f20;
    int f24;
    int f28;
    int f32;
    int f36;
    int f40;
    int f44;
    int f48;
    int f52;
    StarRec_PAL_Mutex m56;
    StarRec_PAL_Mutex m60;
} MqSub;

typedef struct MqObj {
    void *fn[7];
    MqSub *sub;
    MqSub data;
} MqObj;

int sMq_Fn4(void) __asm__("FUN_00039b58");
int sMq_Fn0(void) __asm__("FUN_00039b48");
int sMq_Fn16(void) __asm__("FUN_0003a17c");
int sMq_Fn20(void) __asm__("FUN_00039e60");
int sMq_Fn12(void) __asm__("FUN_00039cd8");
int sMq_Fn8(void) __asm__("FUN_0003a3c0");
int sMq_Fn24(void) __asm__("FUN_0003a098");
MqObj *sMQueue_Create(const char *name) __asm__("FUN_000390f4");

MqObj *sMQueue_Create(const char *name)
{
    MqObj *o;
    MqSub *s;

    o = internStarRec_PAL_calloc(1, 96);
    if (o != NULL) {
        o->fn[1] = (void *)sMq_Fn4;
        s = &o->data;
        o->fn[0] = (void *)sMq_Fn0;
        o->fn[4] = (void *)sMq_Fn16;
        o->fn[5] = (void *)sMq_Fn20;
        o->fn[3] = (void *)sMq_Fn12;
        o->fn[2] = (void *)sMq_Fn8;
        o->fn[6] = (void *)sMq_Fn24;
        o->sub = s;
        o->data.a0 = 0;
        s->f8 = 0;
        s->f12 = 0;
        s->f24 = 0;
        s->f16 = 0;
        s->f20 = 0;
        s->f28 = 0;
        s->f32 = 0;
        s->f52 = 0;
        s->m56 = NULL;
        s->m60 = NULL;
        s->f36 = 0;
        s->f40 = 0;
        s->f44 = 0;
        s->f48 = 0;
        s->name = name;
        if (StarRec_PAL_MutexInit(&s->m56) != 0) {
            internStarRec_PAL_free(o);
            o = NULL;
        }
        if (StarRec_PAL_MutexInit(&s->m60) != 0) {
            internStarRec_PAL_free(o);
            o = NULL;
        }
    }
    return o;
}
