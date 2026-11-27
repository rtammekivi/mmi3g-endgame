#include "mmeint.h"
#include <ctype.h>

extern const char *ms_instance_sep __asm__("d_0822bc28");

int ms_id_instance_get(const char *id) __asm__("FUN_08194a60");
int ms_id_instance_set(char **id, int instance) __asm__("FUN_08194ac0");

int ms_id_instance_get(const char *id)
{
    size_t len;

    len = strlen(id);
    if (len > 4) {
        id = id + len - 4;
        if (strncmp(id, ms_instance_sep, 3) == 0)
            return atoi(id + 3);
    }
    return 0;
}

int ms_id_instance_set(char **id, int instance)
{
    char *old, *p, *new;
    size_t len;
    int n;

    old = *id;
    if (instance == 0)
        return 0;
    if (instance > 9) {
        MME_LOG(2, "ms_id_instance_set", 815, 0, "Too many instances; cannot support more than 10.");
        return -1;
    }
    len = strlen(old);
    p = old + len - 1;
    while (isdigit(*p) && p > old)
        p--;
    if (p != old + len) {
        p++;
        n = atoi(p);
        if (n > 0 && n < 10 && strncmp(p - 3, ms_instance_sep, 3) == 0) {
            sprintf(p, "%d", instance);
            if (verbose > 0)
                MME_LOG(5, "ms_id_instance_set", 840, 1, "Media store identifier changed to \"%s\".", *id);
            return 0;
        }
    }
    new = realloc(old, len + 4);
    if (new == NULL) {
        MME_LOG(1, "ms_id_instance_set", 849, 0, "Unable to allocate space for new ID.");
        return -1;
    }
    p = new + len;
    memcpy(p, ms_instance_sep, 3);
    p += 3;
    sprintf(p, "%u", instance);
    *id = new;
    if (verbose > 0)
        MME_LOG(5, "ms_id_instance_set", 863, 1, "Identifier changed from \"%s\" to \"%s\".", old, new);
    return 0;
}
