/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "../audiomatrix.h"

int AudioMatrix_FindInput(struct AmxMatrix *m, const char *name, struct AmxInChan **out) __asm__("FUN_080f2b3c");
int AudioMatrix_FindOutput(struct AmxMatrix *m, const char *name, struct AmxOutChan **out) __asm__("FUN_080f2bb0");
int AudioMatrix_FindExOutput(struct AmxMatrix *m, const char *name, struct AmxExOutChan **out) __asm__("FUN_080f2c24");

int sAmx_MarkModeChannels(struct AmxMatrix *m, struct AmxMode *mode, unsigned int option) __asm__("FUN_080f2c98");

extern char s_08171f54[], s_08172164[], s_081721a0[], s_081721d8[], s_08172214[], s_08172254[], s_08172298[],
    s_081722d8[], s_08172318[];

int sAmx_MarkModeChannels(struct AmxMatrix *m, struct AmxMode *mode, unsigned int option)
{
    int ret = 0;
    int pending = 1;
    struct AmxInChan *in = 0;
    struct AmxOutChan *out = 0;
    struct AmxExOutChan *ex = 0;
    struct AmxModeNode *n;
    struct AmxLink *l;

    if (m == 0) {
        CDC_ThrowMsg(0, s_08172164, s_08171f54, 1394, 1, 1);
        ret = 1;
    } else if (mode == 0) {
        CDC_ThrowMsg(0, s_081721a0, s_08171f54, 1400, 1, 1);
        ret = 1;
    } else if (option > 1) {
        CDC_ThrowMsg(0, s_081721d8, s_08171f54, 1406, 1, 1);
        ret = 1;
    } else {
        if (option == 1)
            pending = 0;
        n = mode->nodes;
        while (n != 0 && ret == 0) {
            ret = AudioMatrix_FindInput(m, n->in, &in);
            if (ret != 0) {
                CDC_ThrowMsg(0, s_08172214, s_08171f54, 1431, 1, 1);
            } else {
                in->cbpending = pending;
                ret = AudioMatrix_FindOutput(m, n->out, &out);
                switch (ret) {
                case 0:
                    out->cbpending = pending;
                    break;
                case 3:
                    ret = AudioMatrix_FindExOutput(m, n->out, &ex);
                    switch (ret) {
                    case 0:
                        ex->cbpending = pending;
                        break;
                    case 3:
                        ret = 0;
                        m->f12 = 1;
                        break;
                    default:
                        CDC_ThrowMsg(0, s_08172254, s_08171f54, 1480, 1, 1);
                        break;
                    }
                    break;
                default:
                    CDC_ThrowMsg(0, s_08172214, s_08171f54, 1487, 1, 1);
                    break;
                }
                n = n->next;
            }
        }
        l = mode->innotify;
        while (l != 0 && ret == 0) {
            if (l->out == 0) {
                CDC_ThrowMsg(0, s_08172298, s_08171f54, 1506, 1, 1);
                ret = 2;
            } else {
                ((struct AmxInChan *)l->out)->cbpending = pending;
                l = l->next;
            }
        }
        l = mode->outnotify;
        while (l != 0 && ret == 0) {
            if (l->out == 0) {
                CDC_ThrowMsg(0, s_081722d8, s_08171f54, 1523, 1, 1);
                ret = 2;
            } else {
                ((struct AmxOutChan *)l->out)->cbpending = pending;
                l = l->next;
            }
        }
        l = mode->exnotify;
        while (l != 0 && ret == 0) {
            if (l->out == 0) {
                CDC_ThrowMsg(0, s_08172318, s_08171f54, 1540, 1, 1);
                ret = 2;
            } else {
                ((struct AmxExOutChan *)l->out)->cbpending = pending;
                l = l->next;
            }
        }
    }
    return ret;
}
