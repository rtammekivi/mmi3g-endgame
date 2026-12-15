/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdm.h"

void GDM_SetLastError(struct Gdm *g, int code, int src) __asm__("FUN_0804f2bc");
int GdmRes_Lookup(void *res, void **target, int *slot, int *id) __asm__("FUN_080a8628");
int GdmDb_GetF20(void *db) __asm__("FUN_0805363c");
int GdmDb_GetF24(void *db) __asm__("FUN_08053652");
int GdmDb_GetF28(void *db) __asm__("FUN_08053668");
int GdmDb_GetF32(void *db) __asm__("FUN_0805367e");
int GdmDb_GetSlot(void *db, int id) __asm__("FUN_08053606");
int GDM_BuildRequest(int *out, void *db, void *from, void *target) __asm__("FUN_08051f5c");
int GDM_BuildEvent(int *out, void *db, int id, int slot, void *from, void *target) __asm__("FUN_08052048");

int GDM_BuildCommand(struct Gdm *g, void *from, int *out, int *kind, int *slot, int *dslot)
    __asm__("FUN_08050e04");

int GDM_BuildCommand(struct Gdm *g, void *from, int *out, int *kind, int *slot, int *dslot)
{
    int ret = 0;
    int id = 0;
    int s = 0;
    void *target = 0;
    int r;
    int send;

    if (g == 0 || from == 0 || out == 0 || kind == 0 || slot == 0 || dslot == 0)
        return 7;
    *out = 0;
    *kind = 0;
    *slot = -1;
    r = GdmRes_Lookup(g->f0, &target, &s, &id);
    if (r != 0) {
        GDM_SetLastError(g, r, 2);
        *kind = 5;
        return 12;
    }
    *slot = s;
    *dslot = -1;
    if (GdmDb_GetF20(g->f8) == id) {
        *kind = 1;
        send = 0;
        *out = 0;
    } else if (GdmDb_GetF24(g->f8) == id) {
        *kind = 2;
        send = 1;
    } else if (GdmDb_GetF28(g->f8) == id) {
        *kind = 3;
        send = 0;
        *out = 0;
    } else if (GdmDb_GetF32(g->f8) == id) {
        *kind = 4;
        *dslot = GdmDb_GetSlot(g->f8, id);
        send = 1;
    } else {
        *kind = 0;
        *dslot = GdmDb_GetSlot(g->f8, id);
        send = 1;
    }
    if (send == 1) {
        if (*kind == 2)
            ret = GDM_BuildRequest(out, g->f8, from, target);
        else
            ret = GDM_BuildEvent(out, g->f8, id, s, from, target);
        if (ret != 0) {
            GDM_SetLastError(g, ret, 3);
            return 25;
        }
    }
    return 0;
}
