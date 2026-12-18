/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

extern const char msg_matrix[] __asm__("s_08172074");
extern const char msg_name[] __asm__("s_081720b0");
extern const char msg_name0[] __asm__("s_081720ec");
extern const char msg_type[] __asm__("s_08172128");

int sAmx_CallModeSwitchCbs(struct AmxMatrix *m, const char *name, unsigned int type) __asm__("FUN_080f29d4");

int sAmx_CallModeSwitchCbs(struct AmxMatrix *m, const char *name, unsigned int type)
{
    int ret = 0;
    struct AmxInChan *in;
    struct AmxOutChan *out;
    struct AmxExOutChan *ex;

    if (m == 0) {
        CDC_ThrowMsg(0, msg_matrix, str_amx_file, 1749, 1, 1);
        ret = 1;
    } else if (name == 0) {
        CDC_ThrowMsg(0, msg_name, str_amx_file, 1755, 1, 1);
        ret = 1;
    } else if (*name == 0) {
        CDC_ThrowMsg(0, msg_name0, str_amx_file, 1761, 1, 1);
        ret = 1;
    } else if (type > 1) {
        CDC_ThrowMsg(0, msg_type, str_amx_file, 1767, 1, 1);
        ret = 1;
    } else {
        for (in = m->inputs; in != 0; in = in->next) {
            if (in->cbpending == 1) {
                if (type == 0) {
                    if (in->cb[0].fn != 0)
                        in->cb[0].fn(in->cb[0].arg, name);
                } else {
                    if (in->cb[1].fn != 0)
                        in->cb[1].fn(in->cb[1].arg, name);
                    in->cbpending = 0;
                }
            }
        }
        for (out = m->outputs; out != 0; out = out->next) {
            if (out->cbpending == 1) {
                if (type == 0) {
                    if (out->cb[0].fn != 0)
                        out->cb[0].fn(out->cb[0].arg, name);
                } else {
                    if (out->cb[1].fn != 0)
                        out->cb[1].fn(out->cb[1].arg, name);
                    out->cbpending = 0;
                }
            }
        }
        for (ex = m->exoutputs; ex != 0; ex = ex->next) {
            if (ex->cbpending == 1) {
                if (type == 0) {
                    if (ex->cb[0].fn != 0)
                        ex->cb[0].fn(ex->cb[0].arg, name);
                } else {
                    if (ex->cb[1].fn != 0)
                        ex->cb[1].fn(ex->cb[1].arg, name);
                    ex->cbpending = 0;
                }
            }
        }
    }
    return ret;
}
