/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gcfgdm.h"

typedef struct {
    char *str;
} dynstring_t;

struct GdmChan {
    int f0;
    int f4;
    int f8;
    int f12;
    struct GdmData *ctx;
};

int GcfGdm_Dispatch(void *disp, char *msg, struct GdmChan *c, int flags) __asm__("FUN_0804dcb4");
int dynstring_init(dynstring_t **ds);
int dynstring_append(dynstring_t *ds, const char *fmt, ...);
int dynstring_deInit(dynstring_t **ds);

extern const char fmt_ctrlErro[] __asm__("s_0811c02c");

int GcfGdm_Error(struct GdmChan *c, const char *msg) __asm__("FUN_0804e50c");

int GcfGdm_Error(struct GdmChan *c, const char *msg)
{
    int ret = 0;
    dynstring_t *ds = 0;
    struct GdmData *d;

    if (c == 0 || c->ctx == 0 || msg == 0) {
        ret = 1;
    } else {
        d = c->ctx;
        StarRec_PAL_MutexWait(d->mutex);
        if (d->f44 == 0 || d->name == 0) {
            ret = 1;
        } else {
            ret = 1;
            if (dynstring_init(&ds) == 0) {
                if (dynstring_append(ds, fmt_ctrlErro, *d->name, msg) == 0)
                    ret = GcfGdm_Dispatch(d->f44, ds->str, c, 1);
                if (dynstring_deInit(&ds) != 0)
                    ret = 1;
            }
        }
        StarRec_PAL_MutexSignal(d->mutex);
    }
    return ret;
}
