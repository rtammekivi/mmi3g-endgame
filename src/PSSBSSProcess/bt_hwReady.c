/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

int bt_hwPoll(void) __asm__("FUN_081f12f8");
int bt_stackStop(void) __asm__("FUN_081e9bbc");
void bt_hwRetry(struct bt_retryTimer *t) __asm__("FUN_081ed600");
void bt_timerStart(struct bt_retryTimer *t, unsigned int ms, int lock) __asm__("FUN_081e99e8");

int bt_hwReady(unsigned int ms) __asm__("FUN_081f14b8");

int bt_hwReady(unsigned int ms)
{
    int err;

    bt_glob.hciState = 3;
    if (ms == 0 || (err = bt_hwPoll()) == 0)
        return bt_stackStop();
    bt_glob.hwErr = err;
    bt_glob.hwTmr.left = ms / 50;
    bt_glob.hwTmr.cb = bt_hwRetry;
    bt_timerStart(&bt_glob.hwTmr, 50, 1);
    return 2;
}
