/* asmtree-cflags: -gcc=2.95 -O1 -fno-function-cse */
#include "mme.h"

#define OPTION_UPDATE_LIBRARY (*(char *)0x0822baa4)
#define ROW_FID(r) (*(u64 *)(r))

struct play_error {
    int code;
    int pad;
    u64 fid;
    u64 fid2;
};

void _trk_savestate(void *cc, int x) __asm__("FUN_081b4060");
int mmpl_lib_setplayable(void *lib, u64 fid, int playable);
int mmpl_lib_setprotected(void *lib, u64 fid, int prot);

int play_error(void *cc, unsigned *row, struct play_error *e) __asm__("FUN_081b9f80");

int play_error(void *cc, unsigned *row, struct play_error *e)
{
    int unplayable = 0;
    int prot = 0;
    int reload = 0;
    int r = -1;

    switch (e->code) {
    case 0:
        e->code = 1;
    case 1:
    case 3:
    case 5:
    case 6:
    case 7:
    case 9:
    case 11:
    case 12:
    case 13:
    case 15:
    case 16:
    case 17:
    case 20:
        e->fid = ROW_FID(row);
        break;
    case 18:
    case 19:
        *(int *)&e->fid = 1;
        e->fid2 = ROW_FID(row);
        break;
    case 4:
        e->fid = ROW_FID(row);
        _trk_savestate(cc, 1);
        r = -2;
        break;
    case 2:
    case 8:
    case 10:
        e->fid = ROW_FID(row);
        unplayable = 1;
        break;
    case 14:
        e->fid = ROW_FID(row);
        prot = 1;
        unplayable = 1;
        break;
    }
    if (unplayable) {
        mmpl_lib_setplayable(CC_TRK(cc), ROW_FID(row), 0);
        reload = 1;
    }
    if (prot && OPTION_UPDATE_LIBRARY) {
        mmpl_lib_setprotected(CC_TRK(cc), ROW_FID(row), 1);
        reload = 1;
    }
    if (reload)
        trk_cache_clear(cc, CC_RELOAD(cc));
    ntfy_add_event(CC_NTFY(cc), 1, 22, e, 24);
    return r;
}
