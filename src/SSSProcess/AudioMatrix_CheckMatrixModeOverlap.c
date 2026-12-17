/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

extern const char msg_matrix[] __asm__("s_08175700");
extern const char msg_name[] __asm__("s_08175748");
extern const char msg_name0[] __asm__("s_08175790");
extern const char msg_wait[] __asm__("s_081757d8");
extern const char msg_check[] __asm__("s_08175820");
extern const char msg_signal[] __asm__("s_0817586c");

int sAmx_CheckMatrixModeOverlap(struct AmxMatrix *m, const char *name) __asm__("FUN_080f2fcc");

int AudioMatrix_CheckMatrixModeOverlap(struct AmxMatrix *m, const char *name) __asm__("FUN_080f6eac");

int AudioMatrix_CheckMatrixModeOverlap(struct AmxMatrix *m, const char *name)
{
    int ret;

    if (m == 0) {
        CDC_ThrowMsg(0, msg_matrix, str_amx_file, 11605, 1, 1);
        ret = 1;
    } else if (name == 0) {
        CDC_ThrowMsg(0, msg_name, str_amx_file, 11611, 1, 1);
        ret = 1;
    } else if (*name == 0) {
        CDC_ThrowMsg(0, msg_name0, str_amx_file, 11617, 1, 1);
        ret = 1;
    } else if (StarRec_PAL_MutexWait(m->mutex) != 0) {
        CDC_ThrowMsg(0, msg_wait, str_amx_file, 11626, 1, 1);
        ret = 2;
    } else {
        ret = sAmx_CheckMatrixModeOverlap(m, name);
        if (ret != 0 && ret != 3 && ret != 8)
            CDC_ThrowMsg(0, msg_check, str_amx_file, 11639, 1, 1);
        if (StarRec_PAL_MutexSignal(m->mutex) != 0) {
            CDC_ThrowMsg(0, msg_signal, str_amx_file, 11647, 1, 1);
            ret = 2;
        }
    }
    return ret;
}
