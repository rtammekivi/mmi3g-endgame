/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "../audiomatrix.h"

int AudioMatrix_FindInput(struct AmxMatrix *m, const char *name, struct AmxInChan **out) __asm__("FUN_080f2b3c");
int AudioMatrix_FindOutput(struct AmxMatrix *m, const char *name, struct AmxOutChan **out) __asm__("FUN_080f2bb0");
int AudioMatrix_FindExOutput(struct AmxMatrix *m, const char *name, struct AmxExOutChan **out) __asm__("FUN_080f2c24");
int sAmx_SetOutputLink(struct AmxMatrix *m, struct AmxInChan *c, void *out, unsigned int reset) __asm__("FUN_080f3ad8");
int sAmx_SetExOutputLink(struct AmxMatrix *m, struct AmxInChan *c, void *out,
                         unsigned int reset) __asm__("FUN_080f3b9c");

int sAmx_SetMatrixNode(struct AmxMatrix *m, const char *in, const char *out,
                       unsigned int option) __asm__("FUN_080f3c60");

extern char s_08171f54[], s_08172a08[], s_08172a40[], s_08172a78[], s_08172ab4[], s_08172aec[], s_08172b28[],
    s_08172b64[], s_08172bac[], s_08172bf8[], s_08172c34[], s_08172c88[], s_08172ce0[];

int sAmx_SetMatrixNode(struct AmxMatrix *m, const char *in, const char *out, unsigned int option)
{
    int ret = 0;
    int link = 1;
    struct AmxInChan *c = 0;
    struct AmxOutChan *o = 0;
    struct AmxExOutChan *ex = 0;

    if (m == 0) {
        CDC_ThrowMsg(0, s_08172a08, s_08171f54, 2534, 1, 1);
        ret = 1;
    } else if (in == 0) {
        CDC_ThrowMsg(0, s_08172a40, s_08171f54, 2540, 1, 1);
        ret = 1;
    } else if (*in == 0) {
        CDC_ThrowMsg(0, s_08172a78, s_08171f54, 2546, 1, 1);
        ret = 1;
    } else if (out == 0) {
        CDC_ThrowMsg(0, s_08172ab4, s_08171f54, 2552, 1, 1);
        ret = 1;
    } else if (*out == 0) {
        CDC_ThrowMsg(0, s_08172aec, s_08171f54, 2558, 1, 1);
        ret = 1;
    } else if (option > 1) {
        CDC_ThrowMsg(0, s_08172b28, s_08171f54, 2564, 1, 1);
        ret = 1;
    } else {
        ret = AudioMatrix_FindInput(m, in, &c);
        if (ret != 0) {
            if (ret == 3) {
                if (option == 0) {
                    CDC_ThrowMsg(0, s_08172b64, s_08171f54, 2588, 1, 1);
                } else {
                    CDC_ThrowMsg(0, s_08172bac, s_08171f54, 2592, 0, 0);
                    ret = 0;
                    link = 0;
                }
            } else {
                CDC_ThrowMsg(0, s_08172bf8, s_08171f54, 2599, 1, 1);
            }
        }
        if (ret == 0 && link != 0) {
            ret = AudioMatrix_FindOutput(m, out, &o);
            switch (ret) {
            case 0:
                ret = sAmx_SetOutputLink(m, c, o, option);
                break;
            case 3:
                ret = AudioMatrix_FindExOutput(m, out, &ex);
                if (ret != 0) {
                    if (ret == 3) {
                        if (option == 0) {
                            CDC_ThrowMsg(0, s_08172c34, s_08171f54, 2648, 1, 1);
                        } else {
                            CDC_ThrowMsg(0, s_08172c88, s_08171f54, 2652, 0, 0);
                            ret = 0;
                            link = 0;
                        }
                    } else {
                        CDC_ThrowMsg(0, s_08172ce0, s_08171f54, 2659, 1, 1);
                    }
                }
                if (ret == 0 && link != 0)
                    ret = sAmx_SetExOutputLink(m, c, ex, option);
                break;
            }
        }
    }
    return ret;
}
