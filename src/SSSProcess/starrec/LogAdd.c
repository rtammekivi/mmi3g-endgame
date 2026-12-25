/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

extern const int LogAdd_table[] __asm__("d_0817b2a8");
extern int LogAdd_underflows __asm__("d_0817fe60");

int LogAdd(int a, int b)
{
    int ret;
    int x = a;
    int y = b;

    if (a > b) {
        ret = a - b;
        if (ret > 766) {
            ret = b;
        } else {
            ret = LogAdd_table[ret];
            if (ret > x) {
                ret = 0;
                LogAdd_underflows++;
            } else {
                a -= ret;
                ret = a;
            }
        }
    } else {
        ret = b - a;
        if (ret > 766) {
            ret = a;
        } else {
            ret = LogAdd_table[ret];
            b -= ret;
            if (ret > y) {
                ret = 0;
                LogAdd_underflows++;
            } else {
                ret = b;
            }
        }
    }
    return ret;
}
