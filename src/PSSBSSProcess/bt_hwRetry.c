/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dlist.h"

struct bt_retryTimer {
    struct dl dl;
    int left;
    void (*cb)(struct bt_retryTimer *t);
};

void bt_timerStart(struct bt_retryTimer *t, unsigned int ms, int lock) __asm__("FUN_081e99e8");
int bt_hwPoll(void) __asm__("FUN_081f12f8");
void bt_hwReady(int err) __asm__("FUN_081f14b8");

void bt_hwRetry(struct bt_retryTimer *t) __asm__("FUN_081ed600");

void bt_hwRetry(struct bt_retryTimer *t)
{
    int n = t->left;

    if (n && bt_hwPoll()) {
        t->left = n - 1;
        t->cb = bt_hwRetry;
        bt_timerStart(t, 50, 1);
        return;
    }
    bt_hwReady(0);
}
