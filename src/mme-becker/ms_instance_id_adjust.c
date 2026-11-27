#include "mmeint.h"

struct ms_cache {
    char pad[16];
    char *id;
    char pad20[24];
    char *drvid;
};

int ms_id_instance_get(const char *id) __asm__("FUN_08194a60");
int ms_id_instance_set(char **id, int instance) __asm__("FUN_08194ac0");

int ms_instance_id_adjust(struct ms_cache *e) __asm__("FUN_081971e0");

int ms_instance_id_adjust(struct ms_cache *e)
{
    int n;
    char *s;

    if ((s = e->id) != NULL || (s = e->drvid) != NULL) {
        n = ms_id_instance_get(s);
        if (n == -1)
            return -1;
    } else {
        MME_LOG(2, "ms_instance_id_adjust", 2681, 0, "No identifiers found; cannot adjust instance.");
        return -1;
    }
    n++;
    if (e->id != NULL && ms_id_instance_set(&e->id, n) == -1)
        return -1;
    if (e->drvid != NULL && ms_id_instance_set(&e->drvid, n) == -1)
        return -1;
    return 0;
}
