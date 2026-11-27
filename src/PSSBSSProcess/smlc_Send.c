/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "smlc.h"

extern const char smlc_typeWbxml[] __asm__("s_082e3aa8");
extern const char smlc_typeNotification[] __asm__("s_082e3ac8");

unsigned char bt_os_strcmp(const char *a, const char *b) __asm__("FUN_081d5c94");
void smlc_Queue(void *wbx, void *data) __asm__("FUN_080c7348");

int smlc_Send(void *data, const char *type, int arg, int quiet) __asm__("FUN_080c4748");

int smlc_Send(void *data, const char *type, int arg, int quiet)
{
    int ret = 1;

    if (data == 0 || type == 0)
        return 18;
    if (smlc.state <= 14) {
        if (smlc.cb->mode <= 3 && bt_os_strcmp(smlc_typeWbxml, type) != 0
            && bt_os_strcmp(smlc_typeNotification, type) != 0) {
            ret = 18;
        } else {
            smlc_Queue(smlc.wbx, data);
            if (quiet == 0) {
                smlc.flags |= 0x100;
                smlc_Notify(14, 200);
            }
            ret = 2;
        }
    }
    return ret;
}
