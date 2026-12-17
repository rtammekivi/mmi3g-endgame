/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

struct AmxValueDef {
    int id;
    int type;
};

extern struct AmxValueDef amx_value_defs[] __asm__("d_0817fd74");
extern const char msg_type[] __asm__("s_08172690");
extern const char msg_id[] __asm__("s_081726e4");

int sAmx_DynHeaderCheckValueDef(int id, int type) __asm__("FUN_080f3404");

int sAmx_DynHeaderCheckValueDef(int id, int type)
{
    int ret = 0;
    int found = 0;
    struct AmxValueDef *d = amx_value_defs;

    while (d->id != 0 && ret == 0 && found == 0) {
        if (d->id == id) {
            if (d->type != type) {
                CDC_ThrowMsg(0, msg_type, str_amx_file, 2918, 1, 1);
                ret = 3;
            } else
                found = 1;
        } else {
            d++;
            if (d->id == 0) {
                CDC_ThrowMsg(0, msg_id, str_amx_file, 2935, 1, 1);
                ret = 3;
            }
        }
    }
    return ret;
}
