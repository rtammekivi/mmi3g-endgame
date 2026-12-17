/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

extern const char msg_matrix[] __asm__("s_0817247c");
extern const char msg_name[] __asm__("s_081724c0");
extern const char msg_name0[] __asm__("s_08172500");
extern const char msg_unknown[] __asm__("s_08172544");
extern const char msg_get[] __asm__("s_08172580");

int sAmx_GetMatrixMode(struct AmxMatrix *m, const char *name, struct AmxMode **pp) __asm__("FUN_080f2ed0");

int sAmx_CheckMatrixModeOverlap(struct AmxMatrix *m, const char *name) __asm__("FUN_080f2fcc");

int sAmx_CheckMatrixModeOverlap(struct AmxMatrix *m, const char *name)
{
    int ret = 0;
    struct AmxMode *mode = 0;
    struct AmxMode *p;
    struct AmxModeNode *a;
    struct AmxModeNode *b;

    if (m == 0) {
        CDC_ThrowMsg(0, msg_matrix, str_amx_file, 2286, 1, 1);
        ret = 1;
    } else if (name == 0) {
        CDC_ThrowMsg(0, msg_name, str_amx_file, 2292, 1, 1);
        ret = 1;
    } else if (*name == 0) {
        CDC_ThrowMsg(0, msg_name0, str_amx_file, 2298, 1, 1);
        ret = 1;
    } else {
        ret = sAmx_GetMatrixMode(m, name, &mode);
        if (ret != 0) {
            if (ret == 3)
                CDC_ThrowMsg(0, msg_unknown, str_amx_file, 2313, 1, 1);
            else
                CDC_ThrowMsg(0, msg_get, str_amx_file, 2317, 1, 1);
        } else {
            p = m->modes;
            while (p != 0 && ret == 0) {
                if (mode != p && p->count != 0) {
                    a = mode->nodes;
                    while (a != 0 && ret == 0) {
                        b = p->nodes;
                        while (b != 0 && ret == 0) {
                            if (StarRec_PAL_strcmp(a->in, b->in) == 0 || StarRec_PAL_strcmp(a->out, b->out) == 0)
                                ret = 8;
                            else
                                b = b->next;
                        }
                        a = a->next;
                    }
                }
                p = p->next;
            }
        }
    }
    return ret;
}
