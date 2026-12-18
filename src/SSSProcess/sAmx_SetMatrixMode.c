/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

extern const char msg_matrix[] __asm__("s_08172d20");
extern const char msg_mode[] __asm__("s_08172d58");
extern const char msg_option[] __asm__("s_08172d90");
extern const char msg_node[] __asm__("s_08172dcc");

int sAmx_SetMatrixNode(struct AmxMatrix *m, const char *in, const char *out, unsigned int option) __asm__("FUN_080f3c60");

int sAmx_SetMatrixMode(struct AmxMatrix *m, struct AmxMode *mode, unsigned int option) __asm__("FUN_080f3e84");

int sAmx_SetMatrixMode(struct AmxMatrix *m, struct AmxMode *mode, unsigned int option)
{
    int ret = 0;
    struct AmxModeNode *n;

    if (m == 0) {
        CDC_ThrowMsg(0, msg_matrix, str_amx_file, 1132, 1, 1);
        ret = 1;
    } else if (mode == 0) {
        CDC_ThrowMsg(0, msg_mode, str_amx_file, 1138, 1, 1);
        ret = 1;
    } else if (option > 1) {
        CDC_ThrowMsg(0, msg_option, str_amx_file, 1144, 1, 1);
        ret = 1;
    } else {
        n = mode->nodes;
        while (n != 0 && ret == 0) {
            ret = sAmx_SetMatrixNode(m, n->in, n->out, option);
            if (ret != 0)
                CDC_ThrowMsg(0, msg_node, str_amx_file, 1176, 1, 1);
            else
                n = n->next;
        }
        if (ret == 0) {
            if (option == 0)
                mode->count++;
            else {
                mode->count = 0;
                mode->f12 = 0;
            }
        }
    }
    return ret;
}
