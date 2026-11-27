/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpconn.h"

struct dl *a2dp_q1Get(struct a2dp_conn *c, int wait) __asm__("FUN_08206edc");
void a2dp_q0Put(struct a2dp_conn *c, struct dl *buf) __asm__("FUN_08206de4");
struct dl *a2dp_q3Get(struct a2dp_conn *c, int wait) __asm__("FUN_082073e0");
void a2dp_q2Put(struct a2dp_conn *c, struct dl *buf) __asm__("FUN_082072e8");
struct dl *a2dp_q5Get(struct a2dp_conn *c, int wait) __asm__("FUN_08207120");
void a2dp_q4Put(struct a2dp_conn *c, struct dl *buf) __asm__("FUN_08207030");

int a2dp_bufFlush(struct a2dp_conn *c) __asm__("FUN_0820753c");

int a2dp_bufFlush(struct a2dp_conn *c)
{
    struct dl *b;

    if (c == 0)
        return 11;
    for (;;) {
        b = a2dp_q1Get(c, 0);
        if (b == 0)
            break;
        a2dp_q0Put(c, b);
    }
    for (;;) {
        b = a2dp_q5Get(c, 0);
        if (b == 0)
            break;
        a2dp_q4Put(c, b);
    }
    for (;;) {
        b = a2dp_q3Get(c, 0);
        if (b == 0)
            break;
        a2dp_q2Put(c, b);
    }
    return 0;
}
