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

struct GdmError {
    int src;
    int code;
    int result;
    int withText;
    const char *msg;
};

int GcfGdm_Dispatch(void *disp, char *msg, struct GdmChan *c, int flags) __asm__("FUN_0804dcb4");
const char *GDM_GetErrorText(int handle) __asm__("FUN_0805144a");
int dynstring_init(dynstring_t **ds);
int dynstring_append(dynstring_t *ds, const char *fmt, ...);
int dynstring_deInit(dynstring_t **ds);

extern struct GdmError gdm_errors[] __asm__("d_0817f9f4");
extern const char fmt_internalError[] __asm__("s_0811c008");
extern const char fmt_ctrlErro[] __asm__("s_0811c02c");

int GcfGdm_SendError(struct GdmChan *c, int src, int code, int *result) __asm__("FUN_0804e3a0");

int GcfGdm_SendError(struct GdmChan *c, int src, int code, int *result)
{
    int ret = 0;
    dynstring_t *cmd = 0;
    dynstring_t *text = 0;
    struct GdmError *e = gdm_errors;
    int found = 0;
    struct GdmData *d;
    int res;

    if (c == 0 || c->ctx == 0) {
        ret = 1;
    } else {
        d = c->ctx;
        StarRec_PAL_MutexWait(d->mutex);
        if (d->f44 == 0 || d->name == 0) {
            ret = 1;
        } else {
            ret = 1;
            if (dynstring_init(&text) == 0) {
                if (dynstring_init(&cmd) == 0) {
                    while (e->code >= 0 && e->src >= 0 && found == 0) {
                        if (e->src == src && e->code == code)
                            found = 1;
                        else
                            e++;
                    }
                    if (found == 1) {
                        if (e->withText != 0)
                            dynstring_append(text, e->msg, GDM_GetErrorText(d->handle));
                        else
                            dynstring_append(text, e->msg);
                        res = e->result;
                    } else {
                        dynstring_append(text, fmt_internalError, src, code);
                        res = 1;
                    }
                    if (result != 0)
                        *result = res;
                    ret = 1;
                    if (dynstring_append(cmd, fmt_ctrlErro, *d->name, text->str) == 0)
                        ret = GcfGdm_Dispatch(d->f44, cmd->str, c, 1);
                    if (dynstring_deInit(&cmd) != 0)
                        ret = 1;
                }
                if (dynstring_deInit(&text) != 0)
                    ret = 1;
            }
        }
        StarRec_PAL_MutexSignal(d->mutex);
    }
    return ret;
}
