/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

extern const char msg_matrix[] __asm__("s_08172360");
extern const char msg_name[] __asm__("s_08172398");
extern const char msg_name0[] __asm__("s_081723d0");
extern const char msg_out[] __asm__("s_08172408");
extern const char msg_out0[] __asm__("s_08172440");

int sAmx_GetMatrixMode(struct AmxMatrix *m, const char *name, struct AmxMode **pp) __asm__("FUN_080f2ed0");

int sAmx_GetMatrixMode(struct AmxMatrix *m, const char *name, struct AmxMode **pp)
{
    int ret = 3;
    struct AmxMode *p;

    if (m == 0) {
        CDC_ThrowMsg(0, msg_matrix, str_amx_file, 2422, 1, 1);
        ret = 1;
    } else if (name == 0) {
        CDC_ThrowMsg(0, msg_name, str_amx_file, 2428, 1, 1);
        ret = 1;
    } else if (*name == 0) {
        CDC_ThrowMsg(0, msg_name0, str_amx_file, 2434, 1, 1);
        ret = 1;
    } else if (pp == 0) {
        CDC_ThrowMsg(0, msg_out, str_amx_file, 2440, 1, 1);
        ret = 1;
    } else if (*pp != 0) {
        CDC_ThrowMsg(0, msg_out0, str_amx_file, 2446, 1, 1);
        ret = 1;
    } else {
        p = m->modes;
        while (p != 0 && ret == 3) {
            if (StarRec_PAL_strcmp(p->name, name) == 0) {
                *pp = p;
                ret = 0;
            } else
                p = p->next;
        }
    }
    return ret;
}
