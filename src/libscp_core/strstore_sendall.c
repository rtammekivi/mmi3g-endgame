#include "scp.h"

typedef struct SendIf {
    int (*alloc)(struct SendIf *s, int size, char **out);
    int (*release)(struct SendIf *s, char *buf);
    int (*send)(struct SendIf *s, int arg, char *buf, int size);
} SendIf;

typedef struct SendOwner {
    SendIf *iface;
    int a[16];
    int arg;
} SendOwner;

int sStore_SendAll(SendOwner *o, const char **list) __asm__("FUN_000161f8");

int sStore_SendAll(SendOwner *o, const char **list)
{
    int ret = 0;
    char *buf = NULL;

    if (o == NULL) {
        ret = 1;
    } else if (o->iface == NULL) {
        ret = 1;
    } else if (list == NULL) {
        ret = 1;
    } else if (*list == NULL) {
        ret = 1;
    } else {
        do {
            if (o->iface->alloc(o->iface, StarRec_PAL_strlen(*list), &buf) != 0) {
                ret = 4;
            } else {
                StarRec_PAL_strcpy(buf, *list);
                if (o->iface->send(o->iface, o->arg, buf, 256) != 0) {
                    ret = 4;
                } else {
                    buf = NULL;
                    list++;
                }
            }
        } while (*list != NULL && ret == 0);
        if (ret != 0) {
            if (buf != NULL) {
                o->iface->release(o->iface, buf);
            }
        }
    }
    return ret;
}
