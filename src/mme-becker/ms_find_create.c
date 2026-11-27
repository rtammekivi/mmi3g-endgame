#include "mmeint.h"

struct ms_cache {
    char pad[8];
    uint64_t msid;
};

int ms_active_find(void **db, struct ms_cache *e, uint64_t *out) __asm__("FUN_081972a0");
uint64_t ms_create(void **db, struct ms_cache *e);

int ms_find_create(void **db, struct ms_cache *e) __asm__("FUN_08197d40");

int ms_find_create(void **db, struct ms_cache *e)
{
    int rc;

    rc = ms_active_find(db, e, &e->msid);
    if (rc == -1)
        return rc;
    if (e->msid == 0) {
        e->msid = ms_create(db, e);
        if (e->msid == 0)
            return -1;
        return 1;
    }
    return 0;
}
