/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gcfgdm.h"

struct GdmChan {
    int f0;
    int f4;
    int f8;
    int f12;
    struct GdmData *ctx;
};

struct GdmPending {
    int id;
    void *data;
    int f8;
    struct GdmPending *next;
};

int StarRec_PAL_TimerStop(void *timer, int id);
void internStarRec_PAL_free(void *p);
int GcfGdmData_GetF56F60(struct GdmData *d, void **a, int *b) __asm__("FUN_0804eef4");
int GcfGdmData_SetF60(struct GdmData *d, int v) __asm__("FUN_0804eeb4");
int GcfGdmData_GetF68(struct GdmData *d, struct GdmPending **out) __asm__("FUN_0804f0a8");
int GcfGdmData_SetMode(struct GdmData *d, int v) __asm__("FUN_0804e7c4");
int GcfGdmData_FreeHandle(struct GdmData *d) __asm__("FUN_0804ec44");

void GcfGdm_Reset(struct GdmChan *c) __asm__("FUN_0804c298");

void GcfGdm_Reset(struct GdmChan *c)
{
    void *timer = 0;
    int timerId = 0;
    struct GdmPending *p = 0;
    struct GdmData *d;

    if (c != 0) {
        d = c->ctx;
        if (GcfGdmData_GetF56F60(d, &timer, &timerId) == 0 && timer != 0 && timerId > 0
            && StarRec_PAL_TimerStop(timer, timerId) == 0)
            GcfGdmData_SetF60(d, -1);
        if (GcfGdmData_GetF68(d, &p) == 0) {
            for (; p != 0; p = p->next) {
                p->id = -1;
                p->f8 = 0;
                if (p->data != 0) {
                    internStarRec_PAL_free(p->data);
                    p->data = 0;
                }
            }
        }
        GcfGdmData_SetMode(d, 1);
        GcfGdmData_FreeHandle(d);
    }
}
