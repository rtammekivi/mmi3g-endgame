/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btmgr.h"

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");

int bt_stackEnable(const char *name, int on) __asm__("FUN_082021c0");

int bt_stackEnable(const char *name, int on)
{
    struct btmgr_module *m;
    int ret;

    if (name != 0) {
        for (m = btmgr_modules; m->start != 0; m++) {
            if (StarRec_PAL_strcmp(m->name, name) == 0) {
                ret = 0;
                if (btmgr.state == 1) {
                    if ((on == 1 && m->started != 1) || (on == 0 && m->started == 1)) {
                        if (on == 1) {
                            if (m->start(m->name) != 0)
                                ret = 5;
                        } else {
                            if (m->stop() != 0)
                                ret = 5;
                        }
                        if (ret == 0) {
                            if (on == 1)
                                m->started = 1;
                            else
                                m->started = 0;
                        }
                    }
                }
                if (ret == 0)
                    m->enabled = on == 1;
                return ret;
            }
        }
    }
    return 3;
}
