/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

extern const char msg_matrix[] __asm__("s_081754f0");
extern const char msg_name[] __asm__("s_08175534");
extern const char msg_name0[] __asm__("s_08175578");
extern const char msg_option[] __asm__("s_081755bc");
extern const char msg_wait[] __asm__("s_08175604");
extern const char msg_unknown[] __asm__("s_08175644");
extern const char msg_get[] __asm__("s_08175680");
extern const char msg_signal[] __asm__("s_081756bc");

int sAmx_GetMatrixMode(struct AmxMatrix *m, const char *name, struct AmxMode **pp) __asm__("FUN_080f2ed0");

int AudioMatrix_GetMatrixModeState(struct AmxMatrix *m, const char *name, unsigned int *option) __asm__("FUN_080f6d4c");

int AudioMatrix_GetMatrixModeState(struct AmxMatrix *m, const char *name, unsigned int *option)
{
    int ret = 0;
    struct AmxMode *mode = 0;

    if (m == 0) {
        CDC_ThrowMsg(0, msg_matrix, str_amx_file, 11508, 1, 1);
        ret = 1;
    } else if (name == 0) {
        CDC_ThrowMsg(0, msg_name, str_amx_file, 11514, 1, 1);
        ret = 1;
    } else if (*name == 0) {
        CDC_ThrowMsg(0, msg_name0, str_amx_file, 11520, 1, 1);
        ret = 1;
    } else if (option == 0) {
        CDC_ThrowMsg(0, msg_option, str_amx_file, 11526, 1, 1);
        ret = 1;
    } else if (StarRec_PAL_MutexWait(m->mutex) != 0) {
        CDC_ThrowMsg(0, msg_wait, str_amx_file, 11535, 1, 1);
        ret = 2;
    } else {
        ret = sAmx_GetMatrixMode(m, name, &mode);
        if (ret != 0) {
            if (ret == 3)
                CDC_ThrowMsg(0, msg_unknown, str_amx_file, 11550, 1, 1);
            else
                CDC_ThrowMsg(0, msg_get, str_amx_file, 11554, 1, 1);
        } else if (mode->count != 0)
            *option = 0;
        else
            *option = 1;
        if (StarRec_PAL_MutexSignal(m->mutex) != 0) {
            CDC_ThrowMsg(0, msg_signal, str_amx_file, 11576, 1, 1);
            ret = 2;
        }
    }
    return ret;
}
